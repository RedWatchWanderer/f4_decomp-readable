// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <float.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatPathDestination.h"
#include "shared/CombatPathDestinationActor.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathDestinationPoint.h"
#include "shared/CombatPathDestinationRef.h"
#include "shared/CombatPathIntrusiveObject.h"
#include "shared/CombatPathIntrusivePointer.h"
#include "shared/CombatPathPolicyPointer.h"
#include "shared/CombatPathRefCounted.h"
#include "shared/CombatPathRefObject.h"
#include "shared/CombatPathRefOffset.h"
#include "shared/CombatPathRequestCovered.h"
#include "shared/CombatPathRequestFlight.h"
#include "shared/CombatPathRequestLanding.h"
#include "shared/CombatPathRequestMultiGoal.h"
#include "shared/CombatPathRequestOrbit.h"
#include "shared/CombatPathRequestRotatePath.h"
#include "shared/CombatPathRequestStandard.h"
#include "shared/CombatPathRequestStraightPath.h"
#include "shared/CombatPathSmartPointer.h"
#include "shared/CombatPathingGoalPolicyAvoidThreat.h"
#include "shared/CombatPathingGoalPolicyFindCover.h"
#include "shared/CombatPathingGoalPolicyFindFlankCover.h"
#include "shared/CombatPathingGoalPolicyFindValidLocation.h"
#include "shared/CombatPathingGoalPolicyFlee.h"
#include "shared/CombatPathingGoalPolicyRetreat.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/NullPtr_.h"
#include "shared/Range2_.h"
#include "shared/Range2_b.h"
#include "shared/Vector3.h"
#include "shared/Zero_.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatSharedPathT.h"
#include "shared/CombatPathingGoalPolicySearch.h"
#include "shared/CombatPathingGoalPolicyFindAttackLocation.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "shared/BSPathingRequest.h"
#include "shared/MovementMessage.h"
#include "types/CombatPathRequestWeightedMultiGoal.h"
#include "TESForm.h"
#include "types/CombatPathingGoalPolicyReturnToCombatArea.h"
#include "types/CombatPathingGoalPolicyInvestigateLocation.h"
#include "types/CombatPathingGoalPolicyDistract.h"
#include "types/CombatPathingGoalPolicyFindTargetLocation.h"
#include "types/CombatPathingGoalPolicyFlank.h"
#include "Actor.h"
#include "shared/CombatPathController.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BGSLoadGameBuffer.h"
#include "shared/CombatPathT.h"
#include "types/BGSWorldLocation.h"
#include "AITimer.h"
#include "types/BSNavmesh.h"
#include "types/CombatNavmeshSearch.h"
#include "layout/BSFastNavmeshTriLocation.h"
#include "layout/BSPointerHandle_Actor.h"
#include "layout/BSTArray_BSPathingGoal.h"
#include "layout/BSTSmartPointer_BSPathingSolution.h"
#include "layout/BSTSmartPointer_CombatPathingRequest.h"
#include "layout/CombatPathDestinationLocation.h"
#include "layout/CombatPathRequestHover.h"
#include "layout/CombatPathingRequest.h"

// @f4 0x141209ec0  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor {
// src: PDB 1.10.155

class Actor;
class TESObjectREFR;
class BGSWorldLocation;
// src: PDB 1.10.155 - destination location for combat path
struct CombatPathDestinationLocation
{
    Vector3 Point;
    TESForm* pSpace;
    float fRadius;
};

// src: PDB 1.10.155 - combat path with rotate request and destination
struct CombatPathT
{
    void* _vftable;
    char pad_08[0xd0 - 0x08];
    void* pPtr;       // offset 0xd0 (spRequest.pPtr)
    float Point_x;    // offset 0xd8 (Destination.Point.x)
    float Destination_Point_y;    // offset 0xdc (Destination.Point.y)
    float Destination_Point_z;    // offset 0xe0 (Destination.Point.z)
    void* pSpace;     // offset 0xe8 (Destination.pSpace)
    float fRadius;    // offset 0xf0
};

extern void __fastcall CombatSharedPathT_CombatCoveredPath_ctor_Actor(CombatPathT* rcx, void* rdx, __int64 r9);
extern void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath[];

CombatPathT* __fastcall CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor(
    CombatPathT* pThis,
    void* apActor,
    const CombatPathDestinationLocation* arDestination,
    __int64 aParameters)
{
    CombatSharedPathT_CombatCoveredPath_ctor_Actor(pThis, apActor, aParameters);
    int x = *(int*)&arDestination->Point.x;
    pThis->pPtr = nullptr;
    *(int*)&pThis->Point_x = x;
    pThis->Destination_Point_y = arDestination->Point.y;
    pThis->Destination_Point_z = arDestination->Point.z;
    pThis->pSpace = arDestination->pSpace;
    pThis->fRadius = arDestination->fRadius;
    pThis->_vftable = (void*)&CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath;
    return pThis;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor

// @f4 0x141209f30  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathUtilities {
extern char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(void*);

void* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathUtilities(void* apArg1)
{
    CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(apArg1);
    *(void**)((uint8_t*)apArg1 + 0xd0) = nullptr;
    *(float*)((uint8_t*)apArg1 + 0xd8) = NiPoint3_ZERO;
    *(float*)((uint8_t*)apArg1 + 0xdc) = NiPoint3_ZERO_y;
    *(float*)((uint8_t*)apArg1 + 0xe0) = NiPoint3_ZERO_z;
    *(void**)((uint8_t*)apArg1 + 0xe8) = nullptr;
    *(float*)((uint8_t*)apArg1 + 0xf0) = CombatPath_DEFAULT_RADIUS;
    ((void**)apArg1)[0] = (void*)&CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath;
    return apArg1;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathUtilities

// @f4 0x141209fb0  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};


// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* apActor, const Destination* arDestination, void* aParameters) : Path(apActor, aParameters), Request(), Destination(*arDestination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT(void*, const CombatPathDestinationActor*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor

// @f4 0x14120a070  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPathUtilities_9 {
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;


class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};


struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    int hRef_iBits;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : fHeight(0) {}
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    int fHeight;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120a070
template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_9

// @f4 0x14120a110  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor {
// src: PDB 1.10.155 - 3D point (12 bytes)
struct NiPoint3
{
    int x;
    int y;
    int z;
};

// src: PDB 1.10.155 - destination location for a combat path
struct CombatPathDestinationLocation
{
    NiPoint3 Point;
    TESForm* pSpace;
    float fRadius;
};

// src: PDB 1.10.155 - combat path with a standard request and location destination
struct CombatPathT
{
    const void* vftable;           // 0x00
    char pad08[0xd0 - 0x08];
    void* spRequest;                // 0xd0, spRequest.pPtr
    NiPoint3 Destination;          // 0xd8, Destination.Point
    void* pSpace;                  // 0xe8, Destination.pSpace
    float fRadius;                 // 0xf0
};

// src: PDB 1.10.155 - flags passed to the path constructor (CombatFlagsT<__int64>)
extern void __fastcall CombatSharedPathT_CombatCoveredPath_ctor_Actor(CombatPathT* pThis, void* apActor, __int64 aParameters);
extern const unsigned char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation[];

// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestStandard,CombatPathDestinationLocation>::CombatPathT  // src: PDB 1.10.155
CombatPathT* __fastcall CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor(
    CombatPathT* pThis,
    void* apActor,
    const CombatPathDestinationLocation* arDestination,
    __int64 aParameters)
{
    CombatSharedPathT_CombatCoveredPath_ctor_Actor(pThis, apActor, aParameters);
    int x = arDestination->Point.x;
    pThis->spRequest = nullptr;
    pThis->Destination.x = x;
    pThis->Destination.y = arDestination->Point.y;
    pThis->Destination.z = arDestination->Point.z;
    pThis->pSpace = arDestination->pSpace;
    pThis->fRadius = arDestination->fRadius;
    pThis->vftable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;
    return pThis;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor

// @f4 0x14120a180  game/ai/combat/CombatPath.h:252
extern char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(void*);

void* CombatPathT_ctor_CombatPathUtilities_8(void* apArg1)
{
    CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(apArg1);
    *(void**)((uint8_t*)apArg1 + 0xd0) = nullptr;
    *(float*)((uint8_t*)apArg1 + 0xd8) = NiPoint3_ZERO;
    *(float*)((uint8_t*)apArg1 + 0xdc) = NiPoint3_ZERO_y;
    *(float*)((uint8_t*)apArg1 + 0xe0) = NiPoint3_ZERO_z;
    *(void**)((uint8_t*)apArg1 + 0xe8) = nullptr;
    *(float*)((uint8_t*)apArg1 + 0xf0) = CombatPath_DEFAULT_RADIUS;
    ((void**)apArg1)[0] = (void*)&CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;
    return apArg1;
}

// @f4 0x14120a200  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};


// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* apActor, const Destination* arDestination, void* aParameters) : Path(apActor, aParameters), Request(), Destination(*arDestination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::CombatPathT(void*, const CombatPathDestinationRef*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor

// @f4 0x14120a2a0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPathUtilities_11 {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;

class CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement
{
public:
    CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement() throw();
    virtual void Dummy0();

    char pad08[0xd0 - 8];
};

template <class Path>
class CombatSharedPathT : public CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement
{
public:
    CombatSharedPathT() throw();
    virtual void Dummy1();
};

class TESWorldSpace;

class CombatPathDestinationLocation
{
public:
    CombatPathDestinationLocation() throw() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z), pWorldSpace(0), fRadius(CombatPath_DEFAULT_RADIUS) {}
    float x, y, z;
    TESWorldSpace* pWorldSpace;
    float fRadius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation
{
public:
    CombatPathDestinationRef() throw() : hRef(0), UpdateRefTimer_fStartTime(-3.402823466e+38f), UpdateRefTimer_fTargetTime(-3.402823466e+38f) {}
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    uint32_t hRef;
    float UpdateRefTimer_fStartTime, UpdateRefTimer_fTargetTime;
};


template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() throw();
    virtual void Dummy();
};

// src: PC_PDB_2019 0x14120a2a0
template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::CombatPathT() throw()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_11

// @f4 0x14120a340  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor {
struct CombatPathT   // the members used here
{
    char pad00[0xd0];
    layout::BSTSmartPointer_CombatPathingRequest spRequest;   // 0xd0
    BGSWorldLocation Destination;   // 0xd8
    float fRadius;   // 0xf0
};

void CombatSharedPathT_CombatCoveredPath_ctor_Actor(char*, void*, void*);
extern char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor(CombatPathT* self, void* apActor, layout::CombatPathDestinationLocation* arDestination, void* aParameters)
{
    CombatSharedPathT_CombatCoveredPath_ctor_Actor(reinterpret_cast<char*>(self), apActor, aParameters);
    uint32_t v2 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.x);
    self->spRequest.pPtr = nullptr;
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.x) = v2;
    uint32_t v3 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.y);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.y) = v3;
    uint32_t v4 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.z);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.z) = v4;
    self->Destination.pSpace = arDestination->Destination.pSpace;
    *reinterpret_cast<uint32_t*>(&self->fRadius) = *reinterpret_cast<uint32_t*>(&arDestination->fRadius);
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath;
    return reinterpret_cast<char*>(self);
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor

// @f4 0x14120a3b0  game/ai/combat/CombatPath.h:252
extern char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(void*);

void* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathUtilities(void* apArg1)
{
    CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(apArg1);
    *(void**)((uint8_t*)apArg1 + 0xd0) = nullptr;
    *(float*)((uint8_t*)apArg1 + 0xd8) = NiPoint3_ZERO;
    *(float*)((uint8_t*)apArg1 + 0xdc) = NiPoint3_ZERO_y;
    *(float*)((uint8_t*)apArg1 + 0xe0) = NiPoint3_ZERO_z;
    *(void**)((uint8_t*)apArg1 + 0xe8) = nullptr;
    *(float*)((uint8_t*)apArg1 + 0xf0) = CombatPath_DEFAULT_RADIUS;
    ((void**)apArg1)[0] = (void*)&CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath;
    return apArg1;
}

// @f4 0x14120a430  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatPathUtilities_12 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};


// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingSearchPolicyCharge;
class CombatPathingSearchPolicyDistract;
class CombatPathingSearchPolicyFlank;


// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CombatPathT(void*, const CombatPathRequestWeightedMultiGoal*, const CombatPathDestinationLocations*, void*);
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_12

// @f4 0x14120a4b0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPathUtilities_13 {
// Stand-in for the CombatPath base (src: RTTI); its constructor is CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement.
class CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement
{
public:
    CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement() throw();
    virtual ~CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement();

    char pad08[0xd0 - 0x8];
};

struct MemberA_CombatPathRequestWeightedMultiGoal_ctor { MemberA_CombatPathRequestWeightedMultiGoal_ctor() throw(); char data[0x20]; };

class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

class CombatPathDestinationLocations;

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement, public MemberA_CombatPathRequestWeightedMultiGoal_ctor, public LocalBSTArray<void*>
{
public:
    CombatPathT() throw();
    virtual ~CombatPathT();
};

template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CombatPathT() throw()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_13

// @f4 0x14120a500  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;


// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CombatPathT(void*, const CombatPathRequestWeightedMultiGoal*, const CombatPathDestinationRefs*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor

// @f4 0x14120a590  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPathUtilities_14 {
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(void* object);
void CombatPathRequestWeightedMultiGoal_ctor(char*);
void CombatPathDestinationRefs_ctor_CombatPathUtilities_2(char*);
extern char CombatPathT_vftable_68[];
extern char CombatPathT_vftable_69[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathUtilities(char* self)
{
    CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(self);
    CombatPathRequestWeightedMultiGoal_ctor((self + 0x120));
    CombatPathDestinationRefs_ctor_CombatPathUtilities_2((self + 0xD0));
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_68;
    *reinterpret_cast<char**>((self + 0xD0)) = CombatPathT_vftable_69;
    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_14

// @f4 0x14120a5e0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatPathUtilities_15 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};


// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};


// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationFollowActor*, void*);
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_15

// @f4 0x14120a740  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPathUtilities_17 {
// src: RTTI (CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>). Constructor: the path base, then the request
// part's fields (no target, position from the global default point, flags 0/1), then the final vtable.

extern const NiPoint3 NiPoint3_ZERO;   // default point

class CombatPath;

template <class T> class __declspec(novtable) CombatSharedPathT;
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(CombatSharedPathT<CombatPath>* path) throw();   // CombatSharedPathT<CombatPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(this); }
    virtual ~CombatSharedPathT();

    char unk08[0x98 - 0x08];
};


// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric()
        : target(0), targetObject(0), position(NiPoint3_ZERO), unk1c(0), unk20(0), unk28(0), flagA(0), flagB(1),
          done(false) {}

    void* target;          // +00
    void* targetObject;    // +08
    NiPoint3 position;     // +10
    uint32_t unk1c;        // +1c
    void* unk20;           // +20
    void* unk28;           // +28
    uint16_t flagA;        // +30
    uint16_t flagB;        // +32
    bool done;             // +34
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

template CombatPathT<CombatSharedPathT<CombatPath>,
                     CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>,
                     CombatPathDestinationNone>::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_17

// @f4 0x14120a7d0  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};


// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* spRequest;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT(void*, const CombatPathDestinationActor*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor

// @f4 0x14120a940  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};


// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* spRequest;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor

// @f4 0x14120a9b0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_CombatPathUtilities {
// vftable of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>.  src: RTTI
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation[];

extern NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO
extern float CombatPath_DEFAULT_RADIUS;           // default search radius

// CombatPathDestinationLocation: the location, a reference, and the acceptance radius.
struct CombatPathDestinationLocation {
    void Init()
    {
        Destination_Point.x = NiPoint3_ZERO.x;
        Destination_Point.y = NiPoint3_ZERO.y;
        Destination_Point.z = NiPoint3_ZERO.z;
        Destination_pSpace = NULL;
        fRadius = CombatPath_DEFAULT_RADIUS;
    }

    NiPoint3 Destination_Point;  // 00
    char pad0c[4];
    void* Destination_pSpace;          // 10
    float fRadius;             // 18
};

struct LocalCombatPath {
    const void* const* vftable;    // 000
    char pad008[0x90];
    char spRequest[0x8];            // 098
    CombatPathDestinationLocation target;   // 0a0

    LocalCombatPath* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_CombatPathUtilities();
};
// CombatSharedPathT<CombatPath> constructor.
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(LocalCombatPath* path);
// CombatPathRequestFlight constructor.
void CombatPathRequestFlight_ctor(void* request);

// src: RTTI - CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation> constructor.
LocalCombatPath* LocalCombatPath::CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_CombatPathUtilities()
{
    CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(this);
    CombatPathRequestFlight_ctor(spRequest);
    target.Init();
    vftable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;
    return this;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_CombatPathUtilities

// @f4 0x14120aa30  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};


// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* spRequest;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT(void*, const CombatPathDestinationRef*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor

// @f4 0x14120ab80  game/ai/combat/CombatPath.h:254
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor {
extern "C" void CombatSharedPathT_CombatPath_ctor_Actor(void* self, void* arg2, void* arg4);
extern "C" uint8_t CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack[];

// A reference-counted object: vtable at 0x00, refcount at 0x08.  src: PDB 1.10.155 (name)
struct CombatPathingRequest
{
    virtual void Unused();

    uint32_t uiRefCount;  // 0x08
};

// An owning pointer; copying keeps the target alive.  src: reasoned name
struct BSTSmartPointer_CombatPathingRequest
{
    CombatPathingRequest* pPtr;

    BSTSmartPointer_CombatPathingRequest& operator=(const BSTSmartPointer_CombatPathingRequest& rhs)
    {
        pPtr = rhs.pPtr;
        if (rhs.pPtr != NULL)
            _InterlockedIncrement((long*)&rhs.pPtr->uiRefCount);
        return *this;
    }
};

// The object the members are copied from.  src: PDB 1.10.155 (name)
struct CombatPathRequestFlyingAttack
{
    BSTSmartPointer_CombatPathingRequest spRequest;    // 0x00
    uint32_t hTarget;  // 0x08
};

// A flying-attack combat path: base subobject at 0, copied members at 0x98/0xa0.
// src: RTTI (class key ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@
// VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@)
struct CombatPathT
{
    void* m_pVtable;          // 0x000
    uint8_t m_auGap08[0x90];  // 0x008
    BSTSmartPointer_CombatPathingRequest spRequest;        // 0x098
    uint32_t hTarget;     // 0x0a0
};

// src: reasoned name — constructs the base, copies the members, installs the vtable.
CombatPathT* FlyingAttackPath_Ctor(CombatPathT* self, void* apActor,
                                        const CombatPathRequestFlyingAttack* arRequest, void* aParameters)
{
    CombatSharedPathT_CombatPath_ctor_Actor(self, apActor, aParameters);

    self->spRequest = arRequest->spRequest;
    self->hTarget = arRequest->hTarget;

    self->m_pVtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack;

    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor

// @f4 0x14120abd0  game/ai/combat/CombatPath.h:252
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(void* object);
void CombatPathRequestFlyingAttack_ctor(void* member);
extern char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack[];

// src: reasoned name (a constructor body written out: base constructor CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement, member at offset 0x98 built by
// CombatPathRequestFlyingAttack_ctor, then its own vtable CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack).
void** CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack_CombatPathUtilities(void** object)
{
    CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(object);
    CombatPathRequestFlyingAttack_ctor(reinterpret_cast<char*>(object) + 0x98);
    object[0] = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack;
    return object;
}

// @f4 0x14120ac00  game/ai/combat/CombatPath.h:254
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone_Actor {
void CombatSharedPathT_CombatPath_ctor_Actor(char*, void*, void*);
void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover(char*, char*);
extern char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone_Actor(char* self, char* apActor, char* arRequest, char* aParameters)
{
    CombatSharedPathT_CombatPath_ctor_Actor(self, apActor, aParameters);
    *reinterpret_cast<char**>((self + 0x98)) = *reinterpret_cast<char**>(arRequest);
    char* value3 = *reinterpret_cast<char**>(arRequest);
    if (value3 != 0) {
        long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
    }
    BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover((self + 0xA0), (arRequest + 0x8));
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;
    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone_Actor

// @f4 0x14120ac60  game/ai/combat/CombatPath.h:252
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(void* object);
void CombatPathRequestHover_ctor(void* member);
extern char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone[];

// src: reasoned name (a constructor body written out: base constructor CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement, member at offset 0x98 built by
// CombatPathRequestHover_ctor, then its own vtable CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone).
void** CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathUtilities(void** object)
{
    CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(object);
    CombatPathRequestHover_ctor(reinterpret_cast<char*>(object) + 0x98);
    object[0] = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;
    return object;
}

// @f4 0x14120ac90  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};


// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};


// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;


// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* apActor, const Request* arRequest, const Destination* arDestination, void* aParameters)
        : Path(apActor, aParameters), Request(*arRequest), Destination(*arDestination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestLanding*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor

// @f4 0x14120ad40  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathUtilities {
// vftable of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>.  src: RTTI
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestLanding[];

extern NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO
extern float CombatPath_DEFAULT_RADIUS;           // default search radius

// CombatPathDestinationLocation: the location, a reference, and the acceptance radius.
struct CombatPathDestinationLocation {
    void Init()
    {
        Destination_Point.x = NiPoint3_ZERO.x;
        Destination_Point.y = NiPoint3_ZERO.y;
        Destination_Point.z = NiPoint3_ZERO.z;
        Destination_pSpace = NULL;
        fRadius = CombatPath_DEFAULT_RADIUS;
    }

    NiPoint3 Destination_Point;  // 00
    char pad0c[4];
    void* Destination_pSpace;          // 10
    float fRadius;             // 18
};

struct LocalCombatPath {
    const void* const* vftable;    // 000
    char pad008[0x90];
    char request[0x18];            // 098
    CombatPathDestinationLocation target;   // 0b0

    LocalCombatPath* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathUtilities();
};
// CombatSharedPathT<CombatPath> constructor.
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(LocalCombatPath* path);
// CombatPathRequestLanding constructor.
void CombatPathRequestLanding_ctor(void* request);

// src: RTTI - CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation> constructor.
LocalCombatPath* LocalCombatPath::CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathUtilities()
{
    CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(this);
    CombatPathRequestLanding_ctor(request);
    target.Init();
    vftable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestLanding;
    return this;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathUtilities

// @f4 0x14120adc0  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations_Actor {
void CombatSharedPathT_CombatPath_ctor_Actor(char*, void*, void*);
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(char*, void*);
extern char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(char* self, void* apActor, void* arDestination, void* aParameters)
{
    CombatSharedPathT_CombatPath_ctor_Actor(self, apActor, aParameters);
    *reinterpret_cast<char**>((self + 0x98)) = 0;
    BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities((self + 0xA0), arDestination);
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations_Actor

// @f4 0x14120ae10  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPathUtilities_18 {
// src: RTTI (CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal,
// CombatPathDestinationLocations>). Constructor: shared covered-path base, an empty goal pointer and an empty
// location array, then the final vtable.

class CombatPath;

template <class T> class __declspec(novtable) CombatSharedPathT;
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(CombatSharedPathT<CombatPath>* path) throw();   // CombatSharedPathT<CombatPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(this); }
    virtual ~CombatSharedPathT();

    char unk08[0x98 - 0x08];
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator()
void BSTArrayBase_ctor(BSTArrayBase* base) throw();                 // BSTArrayBase()

// A BSTArray<T, BSTArrayHeapAllocator> as its constructor sees it.  src: reasoned name (layout from BSTArray.h)
template <class T>
struct HeapArray
{
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};


// src: RTTI (CombatPathDestinationLocations)
class CombatPathDestinationLocations
{
public:
    HeapArray<NiPoint3> locations;   // +00
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal,
                     CombatPathDestinationLocations>::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_18

// @f4 0x14120ae60  game/ai/combat/CombatPath.h:255
void CombatSharedPathT_CombatPath_ctor_Actor(char*, void*, void*);
void CombatPathDestinationRefs_ctor_CombatPathUtilities(char*, void*);
extern char CombatPathT_vftable_57[];
extern char CombatPathT_vftable_58[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_Actor(char* self, void* apActor, void* arDestination, void* aParameters)
{
    CombatSharedPathT_CombatPath_ctor_Actor(self, apActor, aParameters);
    *reinterpret_cast<char**>((self + 0xE8)) = 0;
    CombatPathDestinationRefs_ctor_CombatPathUtilities((self + 0x98), arDestination);
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_57;
    *reinterpret_cast<char**>((self + 0x98)) = CombatPathT_vftable_58;
    return self;
}

// @f4 0x14120aed0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatPathUtilities {
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(void* object);
void CombatPathDestinationRefs_ctor_CombatPathUtilities_2(char*);
extern char CombatPathT_vftable_57[];
extern char CombatPathT_vftable_58[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathUtilities(char* self)
{
    CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(self);
    *reinterpret_cast<char**>((self + 0xE8)) = 0;
    CombatPathDestinationRefs_ctor_CombatPathUtilities_2((self + 0x98));
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_57;
    *reinterpret_cast<char**>((self + 0x98)) = CombatPathT_vftable_58;
    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatPathUtilities

// @f4 0x14120af20  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* apActor, const Request* arRequest, const Destination* arDestination, void* aParameters)
        : Path(apActor, aParameters), Request(*arRequest), Destination(*arDestination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestOrbit*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor

// @f4 0x14120afb0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestOrbit_CombatPathUtilities {
// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit,
// CombatPathDestinationLocation> initialiser: sets up the base record, the
// orbit-request subobject and the pathing constants.  // src: vtable symbol in the executable

extern "C" {
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(void* self);
void CombatPathRequestOrbit_ctor(void* self);
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;
extern char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestOrbit;
}

struct CombatPathRequest
{
    char reserved[0x10];
};

struct CombatPath
{
    void*            vftable;   // +0x00
    char             base[0x90]; // +0x08
    CombatPathRequest request;  // +0x98
    float            Destination_Point_x;    // +0xa8
    float            Destination_Point_y;   // +0xac
    float            Destination_Point_z;   // +0xb0
    uint64_t         Destination_pSpace;   // +0xb8
    float            fRadius;   // +0xc0
};

CombatPath* InitCombatPathOrbit(CombatPath* self)
{
    CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(self);
    CombatPathRequestOrbit_ctor(&self->request);
    self->Destination_Point_x = NiPoint3_ZERO;
    self->Destination_Point_y = NiPoint3_ZERO_y;
    self->Destination_Point_z = NiPoint3_ZERO_z;
    self->Destination_pSpace = 0;
    float* fieldC0 = &self->fRadius;
    *fieldC0 = CombatPath_DEFAULT_RADIUS;
    self->vftable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestOrbit;
    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestOrbit_CombatPathUtilities

// @f4 0x14120b030  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor {
struct CombatPathT   // the members used here
{
    char pad00[0x98];
    layout::BSTSmartPointer_CombatPathingRequest spRequest;   // 0x98
    BGSWorldLocation Destination;   // 0xa0
    float fRadius;   // 0xb8
};

void CombatSharedPathT_CombatPath_ctor_Actor(char*, void*, void*);
extern char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor(CombatPathT* self, void* apActor, layout::CombatPathDestinationLocation* arDestination, void* aParameters)
{
    CombatSharedPathT_CombatPath_ctor_Actor(reinterpret_cast<char*>(self), apActor, aParameters);
    uint32_t v2 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.x);
    self->spRequest.pPtr = nullptr;
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.x) = v2;
    uint32_t v3 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.y);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.y) = v3;
    uint32_t v4 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.z);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.z) = v4;
    self->Destination.pSpace = arDestination->Destination.pSpace;
    *reinterpret_cast<uint32_t*>(&self->fRadius) = *reinterpret_cast<uint32_t*>(&arDestination->fRadius);
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath;
    return reinterpret_cast<char*>(self);
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor

// @f4 0x14120b0a0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath_CombatPathUtilities {
extern char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(void*);

void* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath_CombatPathUtilities(void* apArg1)
{
    CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(apArg1);
    *(void**)((uint8_t*)apArg1 + 0x98) = nullptr;
    *(float*)((uint8_t*)apArg1 + 0xa0) = NiPoint3_ZERO;
    *(float*)((uint8_t*)apArg1 + 0xa4) = NiPoint3_ZERO_y;
    *(float*)((uint8_t*)apArg1 + 0xa8) = NiPoint3_ZERO_z;
    *(void**)((uint8_t*)apArg1 + 0xb0) = nullptr;
    *(float*)((uint8_t*)apArg1 + 0xb8) = CombatPath_DEFAULT_RADIUS;
    ((void**)apArg1)[0] = (void*)&CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath;
    return apArg1;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath_CombatPathUtilities

// @f4 0x14120b120  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};


// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};


// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* apActor, const Destination* arDestination, void* aParameters) : Path(apActor, aParameters), Request(), Destination(*arDestination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT(void*, const CombatPathDestinationActor*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor

// @f4 0x14120b1e0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_CombatPathUtilities {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;

struct NiPoint3 {
    NiPoint3() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
    float x;
    float y;
    float z;
};

class TESForm;
struct BGSWorldLocation {
    BGSWorldLocation() : point(), space(nullptr) {}
    NiPoint3 point;
    TESForm* space;
};

class CombatPath {};

template <typename T>
class CombatSharedPathT {
public:
    CombatSharedPathT();
    virtual void Stub();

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
};


class __declspec(novtable) CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(), radius(CombatPath_DEFAULT_RADIUS) {}
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);

    BGSWorldLocation location;
    float radius;
};

struct BSPointerHandle {
    BSPointerHandle() : handle(0) {}
    uint32_t handle;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef()
        : refHandle(), minRange(-3.402823466e+38F), maxRange(-3.402823466e+38F) {}

    BSPointerHandle refHandle;
    float minRange;
    float maxRange;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : height(0.0f) {}

    float height;
};

template <typename Path, typename Request, typename Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    CombatPathT();
};

// src: PC_PDB_2019 0x14120b1e0
CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT() {}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_CombatPathUtilities

// @f4 0x14120b280  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor {
struct CombatPathT   // the members used here
{
    char pad00[0x98];
    layout::BSTSmartPointer_CombatPathingRequest spRequest;   // 0x98
    BGSWorldLocation Destination;   // 0xa0
    float fRadius;   // 0xb8
};

void CombatSharedPathT_CombatPath_ctor_Actor(char*, void*, void*);
extern char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor(CombatPathT* self, void* apActor, layout::CombatPathDestinationLocation* arDestination, void* aParameters)
{
    CombatSharedPathT_CombatPath_ctor_Actor(reinterpret_cast<char*>(self), apActor, aParameters);
    uint32_t v2 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.x);
    self->spRequest.pPtr = nullptr;
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.x) = v2;
    uint32_t v3 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.y);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.y) = v3;
    uint32_t v4 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.z);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.z) = v4;
    self->Destination.pSpace = arDestination->Destination.pSpace;
    *reinterpret_cast<uint32_t*>(&self->fRadius) = *reinterpret_cast<uint32_t*>(&arDestination->fRadius);
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;
    return reinterpret_cast<char*>(self);
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor

// @f4 0x14120b2f0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPathUtilities_19 {
// Layout of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard,
// CombatPathDestinationLocation>, the class whose vtable this function installs.
// src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@6B@)
// Only the fields this function touches are named; the rest of the base subobject is
// filled in by the constructor it calls first.

struct CombatPathTVtable;

struct CombatPathT {
    CombatPathTVtable* vftable;   // +0x00: the base subobject's pointer, retargeted here
    char field_08[0x90];          // +0x08: the shared path base, built by the called constructor
    void* spRequest;
    float Destination_Point_x;
    float Destination_Point_y;
    float Destination_Point_z;
    void* Destination_pSpace;
    float fRadius;

    CombatPathT();
};

// The class's vtable; this function only takes its address.
struct CombatPathTVtable {
    void* field_00;
};

extern CombatPathTVtable CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;

extern void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(CombatPathT* self);

CombatPathT::CombatPathT()
{
    CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(this);

    spRequest = 0;
    Destination_Point_x = NiPoint3_ZERO;
    Destination_Point_y = NiPoint3_ZERO_y;
    Destination_Point_z = NiPoint3_ZERO_z;
    Destination_pSpace = 0;

    // This parameter is written while the object is still being filled in; only after it does the
    // object start using this class's own vtable.
    float& lastParameter = fRadius;
    lastParameter = CombatPath_DEFAULT_RADIUS;

    vftable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_19

// @f4 0x14120b370  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor {
struct PathOwner;
struct PathRequest;
struct Location
{
    float x;
    float y;
    float z;
    void* Destination_pSpace;
    float fRadius;
};


struct CombatPathDestinationRef
{
    const void* dispatch;
    Location Destination;
    uint32_t hRef;
    AITimer UpdateRefTimer;
};

struct CombatPathT
{
    const void* dispatch;
    uint8_t sharedPathState[0x90];
    CombatPathDestinationRef destination;
    void* spRequest;
};

extern const void* CombatPathDestinationRef_vftable;
extern const void* CombatPathT_vftable_41;
extern const void* CombatPathT_vftable_42;

void CombatSharedPathT_CombatPath_ctor_Actor(CombatPathT* path, PathOwner* owner, PathRequest* request);

CombatPathT* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor(CombatPathT* path, PathOwner* apActor,
                                const CombatPathDestinationRef* arDestination, PathRequest* aParameters)
{
    CombatSharedPathT_CombatPath_ctor_Actor(path, apActor, aParameters);
    path->spRequest = 0;

    const Location* location = arDestination ? &arDestination->Destination : 0;
    path->destination.Destination.x = location->x;
    path->destination.Destination.y = location->y;
    path->destination.Destination.z = location->z;
    path->destination.Destination.Destination_pSpace = location->Destination_pSpace;
    path->destination.Destination.fRadius = location->fRadius;
    path->destination.dispatch = &CombatPathDestinationRef_vftable;
    path->destination.hRef = arDestination->hRef;
    path->destination.UpdateRefTimer = arDestination->UpdateRefTimer;

    path->dispatch = &CombatPathT_vftable_41;
    path->destination.dispatch = &CombatPathT_vftable_42;
    return path;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor

// @f4 0x14120b410  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_CombatPathUtilities {
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;


class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};


template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};


struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    int hRef_iBits;
    Range2_b range6c;
};


template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120b410
template <>
CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_CombatPathUtilities

// @f4 0x14120b4b0  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor {
struct CombatPathT   // the members used here
{
    char pad00[0x98];
    layout::BSTSmartPointer_CombatPathingRequest spRequest;   // 0x98
    BGSWorldLocation Destination;   // 0xa0
    float fRadius;   // 0xb8
};

void CombatSharedPathT_CombatPath_ctor_Actor(char*, void*, void*);
extern char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor(CombatPathT* self, void* apActor, layout::CombatPathDestinationLocation* arDestination, void* aParameters)
{
    CombatSharedPathT_CombatPath_ctor_Actor(reinterpret_cast<char*>(self), apActor, aParameters);
    uint32_t v2 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.x);
    self->spRequest.pPtr = nullptr;
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.x) = v2;
    uint32_t v3 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.y);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.y) = v3;
    uint32_t v4 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.z);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.z) = v4;
    self->Destination.pSpace = arDestination->Destination.pSpace;
    *reinterpret_cast<uint32_t*>(&self->fRadius) = *reinterpret_cast<uint32_t*>(&arDestination->fRadius);
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath;
    return reinterpret_cast<char*>(self);
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor

// @f4 0x14120b520  game/ai/combat/CombatPath.h:252
extern char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(void*);

void* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath_CombatPathUtilities(void* apArg1)
{
    CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(apArg1);
    *(void**)((uint8_t*)apArg1 + 0x98) = nullptr;
    *(float*)((uint8_t*)apArg1 + 0xa0) = NiPoint3_ZERO;
    *(float*)((uint8_t*)apArg1 + 0xa4) = NiPoint3_ZERO_y;
    *(float*)((uint8_t*)apArg1 + 0xa8) = NiPoint3_ZERO_z;
    *(void**)((uint8_t*)apArg1 + 0xb0) = nullptr;
    *(float*)((uint8_t*)apArg1 + 0xb8) = CombatPath_DEFAULT_RADIUS;
    ((void**)apArg1)[0] = (void*)&CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath;
    return apArg1;
}

// @f4 0x14120b5a0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};


// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};


// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CombatPathT(void*, const CombatPathRequestWeightedMultiGoal*, const CombatPathDestinationLocations*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_Actor

// @f4 0x14120b620  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPathUtilities_20 {
// src: RTTI (CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal,
// CombatPathDestinationLocations>). Constructor: shared covered-path base, the weighted goal list and an empty
// location array, then the final vtable.

class CombatPath;

template <class T> class __declspec(novtable) CombatSharedPathT;
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(CombatSharedPathT<CombatPath>* path) throw();   // CombatSharedPathT<CombatPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(this); }
    virtual ~CombatSharedPathT();

    char unk08[0x98 - 0x08];
};

class CombatPathRequestWeightedMultiGoal;
void CombatPathRequestWeightedMultiGoal_ctor(CombatPathRequestWeightedMultiGoal* request) throw();   // CombatPathRequestWeightedMultiGoal()

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal
{
public:
    CombatPathRequestWeightedMultiGoal() { CombatPathRequestWeightedMultiGoal_ctor(this); }

    char unk00[0x20];
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator()
void BSTArrayBase_ctor(BSTArrayBase* base) throw();                 // BSTArrayBase()

// A BSTArray<T, BSTArrayHeapAllocator> as its constructor sees it.  src: reasoned name (layout from BSTArray.h)
template <class T>
struct HeapArray
{
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};


// src: RTTI (CombatPathDestinationLocations)
class CombatPathDestinationLocations
{
public:
    HeapArray<NiPoint3> locations;   // +00
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal,
                     CombatPathDestinationLocations>::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_20

// @f4 0x14120b670  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};


// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;


// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CombatPathT(void*, const CombatPathRequestWeightedMultiGoal*, const CombatPathDestinationRefs*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor

// @f4 0x14120b700  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPathUtilities_21 {
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(void* object);
void CombatPathRequestWeightedMultiGoal_ctor(char*);
void CombatPathDestinationRefs_ctor_CombatPathUtilities_2(char*);
extern char CombatPathT_vftable_66[];
extern char CombatPathT_vftable_67[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathUtilities(char* self)
{
    CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(self);
    CombatPathRequestWeightedMultiGoal_ctor((self + 0xE8));
    CombatPathDestinationRefs_ctor_CombatPathUtilities_2((self + 0x98));
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_66;
    *reinterpret_cast<char**>((self + 0x98)) = CombatPathT_vftable_67;
    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_21

// @f4 0x14120b750  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatPathUtilities_22 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};



// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};


// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationFollowActor*, void*);
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_22

// @f4 0x14120b8a0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat_CombatPathUtilities {
// src: RTTI (CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>). Constructor: the covered-path base, then the
// request part's fields (no target, position from the global default point, flags 0/1), then the final vtable.

extern const NiPoint3 NiPoint3_ZERO;   // default point

class CombatCoveredPath;
void CombatCoveredPath_ctor(CombatCoveredPath* path) throw();   // CombatCoveredPath()

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath
{
public:
    CombatCoveredPath() { CombatCoveredPath_ctor(this); }
    virtual ~CombatCoveredPath();

    char unk08[0x78 - 0x08];
};


// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric()
        : target(0), targetObject(0), position(NiPoint3_ZERO), unk94(0), unk98(0), unka0(0), flagA(0), flagB(1),
          done(false) {}

    void* target;          // 78
    void* targetObject;    // 80
    NiPoint3 position;     // 88
    uint32_t unk94;        // 94
    void* unk98;           // 98
    void* unka0;           // a0
    uint16_t flagA;        // a8
    uint16_t flagB;        // aa
    bool done;             // ac
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

template CombatPathT<CombatCoveredPath,
                     CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>,
                     CombatPathDestinationNone>::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat_CombatPathUtilities

// @f4 0x14120b930  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};


// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* spRequest;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT(void*, const CombatPathDestinationActor*, void*);
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor

// @f4 0x14120baa0  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};


// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* spRequest;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor

// @f4 0x14120bb10  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {

extern const NiPoint3 NiPoint3_ZERO;   // default point
extern const float CombatPath_DEFAULT_RADIUS;      // default destination radius

class CombatCoveredPath;
void CombatCoveredPath_ctor(CombatCoveredPath* path) throw();   // CombatCoveredPath()

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath
{
public:
    CombatCoveredPath() { CombatCoveredPath_ctor(this); }
    virtual ~CombatCoveredPath();

    char unk08[0x78 - 0x08];
};

class CombatPathRequestFlight;
void CombatPathRequestFlight_ctor(CombatPathRequestFlight* request) throw();   // CombatPathRequestFlight()

// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight
{
public:
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }

    CombatPathingRequest* spRequest_pPtr;   // +00
};

// src: RTTI (CombatPathDestinationLocation)
class CombatPathDestinationLocation
{
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}

    NiPoint3 location;   // +00
    struct Ref { Ref() : p(0) {} void* p; } ref;   // +10
    float radius;        // +18
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

template CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14120bb90  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};


// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* spRequest;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT(void*, const CombatPathDestinationRef*, void*);
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor

// @f4 0x14120bce0  game/ai/combat/CombatPath.h:254
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor {
// vftable installed by this constructor.  src: RTTI symbol in the executable
// (??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@)
extern "C" char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone[];

// CombatCoveredPath base constructor.  src: RTTI (the vftable it installs)
extern "C" void* CombatCoveredPath_ctor_Actor(void* self, void* arg, void* request);

// A counted object whose reference count lives at +8.
struct CombatPathingRequest {
    uint64_t reserved;
    uint32_t uiRefCount;
};

// The request handle: a counted object pointer plus an id.
struct CombatPathRequestFlyingAttack {
    CombatPathingRequest* spRequest;
    uint32_t hTarget;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>
struct CombatPathT {
    void* vtable;
    char reserved[0x78 - sizeof(void*)];
    CombatPathingRequest* spRequest;
    uint32_t hTarget;
};

// ctor: src: RTTI (installed vftable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@)
CombatPathT* ConstructFlyingAttackCombatPath(CombatPathT* self, void* apActor, CombatPathRequestFlyingAttack* arRequest, void* aParameters)
{
    CombatCoveredPath_ctor_Actor(self, apActor, aParameters);
    self->spRequest = arRequest->spRequest;
    if (arRequest->spRequest != nullptr)
        _InterlockedIncrement(reinterpret_cast<long*>(&arRequest->spRequest->uiRefCount));
    self->hTarget = arRequest->hTarget;
    self->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor

// @f4 0x14120bd30  game/ai/combat/CombatPath.h:252
void CombatCoveredPath_ctor(void* object);
void CombatPathRequestFlyingAttack_ctor(void* member);
extern char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone[];

// src: reasoned name (a constructor body written out: base constructor CombatCoveredPath_ctor, member at offset 0x78 built by
// CombatPathRequestFlyingAttack_ctor, then its own vtable CombatPathT_vftable_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone).
void** CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlyingAttack(void** object)
{
    CombatCoveredPath_ctor(object);
    CombatPathRequestFlyingAttack_ctor(reinterpret_cast<char*>(object) + 0x78);
    object[0] = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
    return object;
}

// @f4 0x14120bd60  game/ai/combat/CombatPath.h:254
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone_Actor {
struct CombatPathingRequest {
    const void* dispatch;
    volatile long uiRefCount;
};

struct HoverWaypointArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

class CombatPathRequestHover {
public:
    CombatPathingRequest* spRequest;
    HoverWaypointArray waypoints;
};



typedef CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone> CoveredHoverPath;

extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone[];

void CombatCoveredPath_ctor_Actor(CoveredHoverPath* path, const void* context, uint64_t flags);
void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover(HoverWaypointArray* destination, const HoverWaypointArray* source);

// src: RTTI (path specialization identified by its dispatch table); reasoned construction name.
CoveredHoverPath* ConstructCoveredHoverPath(CoveredHoverPath* path, const void* apActor,
                                          const CombatPathRequestHover* arRequest, uint64_t aParameters)
{
    CombatCoveredPath_ctor_Actor(path, apActor, aParameters);

    unsigned char* storage = reinterpret_cast<unsigned char*>(path);
    *reinterpret_cast<CombatPathingRequest**>(storage + 0x78) = arRequest->spRequest;
    if (arRequest->spRequest) {
        _InterlockedIncrement(&arRequest->spRequest->uiRefCount);
    }
    BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover(reinterpret_cast<HoverWaypointArray*>(storage + 0x80), &arRequest->waypoints);
    *reinterpret_cast<const void* const**>(storage) = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone;
    return path;
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone_Actor

// @f4 0x14120bdc0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestHover {
void CombatCoveredPath_ctor(void* object);
void CombatPathRequestHover_ctor(void* member);
extern char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone[];

// src: reasoned name (a constructor body written out: base constructor CombatCoveredPath_ctor, member at offset 0x78 built by
// CombatPathRequestHover_ctor, then its own vtable CombatPathT_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone).
void** CombatPathT_ctor_CombatCoveredPath_CombatPathRequestHover(void** object)
{
    CombatCoveredPath_ctor(object);
    CombatPathRequestHover_ctor(reinterpret_cast<char*>(object) + 0x78);
    object[0] = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone;
    return object;
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestHover

// @f4 0x14120bdf0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;


// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* apActor, const Request* arRequest, const Destination* arDestination, void* aParameters)
        : Path(apActor, aParameters), Request(*arRequest), Destination(*arDestination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestLanding*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor

// @f4 0x14120bea0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestLanding {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;

class CombatCoveredPath
{
public:
    CombatCoveredPath() throw();
    virtual ~CombatCoveredPath() throw();

    char pad08[0x78 - 8];
};


class RequestData_CombatPathRequestLanding_ctor
{
public:
    RequestData_CombatPathRequestLanding_ctor() throw();

    char pad[0x18];
};

struct DestinationData
{
    DestinationData() throw()
        : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z), target(0), radius(CombatPath_DEFAULT_RADIUS) {}

    float x;                // 0x90
    float y;                // 0x94
    float z;                // 0x98
    char gap[4];
    void* target;           // 0xa0
    float radius;           // 0xa8
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatCoveredPath, public RequestData_CombatPathRequestLanding_ctor, public DestinationData
{
public:
    CombatPathT() throw();
    virtual ~CombatPathT() throw();
};

template <>
CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT() throw()
{
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x14120bf70  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct ArrayAllocatorStorage
{
	void BSTArrayHeapAllocator_ctor();  // construct

	void*    data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
};

struct ArraySizeStorage
{
	void BSTArrayBase_ctor();  // construct

	uint32_t size;   // 00
	uint32_t pad04;  // 04
};

struct LocationArray
{
	LocationArray()
	{
		allocator.BSTArrayHeapAllocator_ctor();
		count.BSTArrayBase_ctor();
	}

	ArrayAllocatorStorage allocator;  // 00
	ArraySizeStorage      count;      // 10
};

class CombatCoveredPath  // src: RTTI
{
public:
	CombatCoveredPath();

	virtual void Unk00();

	uint8_t unk08[0x70];
};


class CombatPathDestinationLocations  // src: RTTI
{
public:
	CombatPathDestinationLocations() : DestinationArray_pBuffer(0) {}

	void*      DestinationArray_pBuffer;      // 00
	LocationArray locations;  // 08
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Destination  // src: RTTI
{
public:
	CombatPathT();

	virtual void Unk00();
};

template <>
CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14120bfc0  game/ai/combat/CombatPath.h:255
void CombatCoveredPath_ctor_Actor(char*, void*, void*);
void CombatPathDestinationRefs_ctor_CombatPathUtilities(char*, void*);
extern char CombatPathT_vftable_55[];
extern char CombatPathT_vftable_56[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_Actor(char* self, void* apActor, void* arDestination, void* aParameters)
{
    CombatCoveredPath_ctor_Actor(self, apActor, aParameters);
    *reinterpret_cast<char**>((self + 0xC8)) = 0;
    CombatPathDestinationRefs_ctor_CombatPathUtilities((self + 0x78), arDestination);
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_55;
    *reinterpret_cast<char**>((self + 0x78)) = CombatPathT_vftable_56;
    return self;
}

// @f4 0x14120c020  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern const void* const CombatPathT_vftable_55[];
extern const void* const CombatPathT_vftable_56[];

struct CombatCoveredPath
{
    const void* const* dispatch;
    uint32_t references;
    uint32_t pathFlags;
    uint64_t routeState[13];
};

struct CombatPathDestinationRefs
{
    const void* const* dispatch;
    uint64_t destinationState[9];
    void* destinationBuffer;
};

CombatCoveredPath* CombatCoveredPath_ctor(CombatCoveredPath* path) throw();
CombatPathDestinationRefs* CombatPathDestinationRefs_ctor_CombatPathUtilities_2(CombatPathDestinationRefs* destinations) throw();

struct MultiGoalCoveredPath : CombatCoveredPath, CombatPathDestinationRefs
{
    MultiGoalCoveredPath* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestMultiGoal();
};

MultiGoalCoveredPath* MultiGoalCoveredPath::CombatPathT_ctor_CombatCoveredPath_CombatPathRequestMultiGoal()
{
    CombatCoveredPath_ctor(this);
    destinationBuffer = 0;
    CombatPathDestinationRefs_ctor_CombatPathUtilities_2(this);
    CombatCoveredPath::dispatch = CombatPathT_vftable_55;
    CombatPathDestinationRefs::dispatch = CombatPathT_vftable_56;
    return this;
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14120c070  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* apActor, const Request* arRequest, const Destination* arDestination, void* aParameters)
        : Path(apActor, aParameters), Request(*arRequest), Destination(*arDestination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestOrbit*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor

// @f4 0x14120c100  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestOrbit {
extern "C" void CombatCoveredPath_ctor(void* self);
extern "C" void CombatPathRequestOrbit_ctor(void* subobject);

extern "C" {
extern float CombatPath_DEFAULT_RADIUS;
extern const unsigned char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
}

struct NiPoint3
{
    float x;
    float y;
    float z;
};

struct CombatPath
{
    void* volatile vtable;
    unsigned char coveredPath[0x78 - 0x08];
    unsigned char requestOrbit[0x10];
    NiPoint3 Destination_Point;
    unsigned char pad94[4];
    void* pSpace;
    float fRadius;
    unsigned char padA4[4];
};

CombatPath* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestOrbit(CombatPath* self)
{
    CombatCoveredPath_ctor(self);
    CombatPathRequestOrbit_ctor(self->requestOrbit);
    self->Destination_Point.x = NiPoint3_ZERO;
    self->Destination_Point.y = NiPoint3_ZERO_y;
    const float z = NiPoint3_ZERO_z;
    self->pSpace = nullptr;
    self->Destination_Point.z = z;
    __m128 rv = _mm_load_ss(&CombatPath_DEFAULT_RADIUS);
    self->fRadius = _mm_cvtss_f32(rv);
    self->vtable = (void*)CombatPathT_vftable_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation;
    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x14120c180  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor {
struct CombatPathT   // the members used here
{
    char pad00[0x78];
    layout::BSTSmartPointer_CombatPathingRequest spRequest;   // 0x78
    BGSWorldLocation Destination;   // 0x80
    float fRadius;   // 0x98
};

void CombatCoveredPath_ctor_Actor(char*, void*, void*);
extern char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor(CombatPathT* self, void* apActor, layout::CombatPathDestinationLocation* arDestination, void* aParameters)
{
    CombatCoveredPath_ctor_Actor(reinterpret_cast<char*>(self), apActor, aParameters);
    uint32_t v2 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.x);
    self->spRequest.pPtr = nullptr;
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.x) = v2;
    uint32_t v3 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.y);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.y) = v3;
    uint32_t v4 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.z);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.z) = v4;
    self->Destination.pSpace = arDestination->Destination.pSpace;
    *reinterpret_cast<uint32_t*>(&self->fRadius) = *reinterpret_cast<uint32_t*>(&arDestination->fRadius);
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation;
    return reinterpret_cast<char*>(self);
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor

// @f4 0x14120c1f0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestRotatePath {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;
extern void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation;

void CombatCoveredPath_ctor(void* self);

// Stand-in for the engine's CombatPathT<...> object; only the layout matters here.
class CombatPathT {
public:
    void*    vtable;
    uint8_t  unk08[0x70];
    void*    spRequest;
    NiPoint3 Destination_Point;
    void*    Destination_pSpace;
    float    fRadius;
};

CombatPathT* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestRotatePath(CombatPathT* path)
{
    CombatCoveredPath_ctor(path);
    path->spRequest = 0;
    path->Destination_Point.x = NiPoint3_ZERO;
    path->Destination_Point.y = NiPoint3_ZERO_y;
    path->Destination_Point.z = NiPoint3_ZERO_z;
    path->Destination_pSpace = 0;
    path->fRadius = CombatPath_DEFAULT_RADIUS;
    ((void**)path)[0] = (void*)&CombatPathT_vftable_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation;
    return path;
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x14120c260  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};



// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* apActor, const Destination* arDestination, void* aParameters) : Path(apActor, aParameters), Request(), Destination(*arDestination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT(void*, const CombatPathDestinationActor*, void*);
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor

// @f4 0x14120c310  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern "C" long NiRefObject_ms_uiObjects;

extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;


class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};


struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    int hRef_iBits;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : fHeight(0) {}
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    int fHeight;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120c310
template <>
CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14120c3b0  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor {
struct CombatPathT   // the members used here
{
    char pad00[0x78];
    layout::BSTSmartPointer_CombatPathingRequest spRequest;   // 0x78
    BGSWorldLocation Destination;   // 0x80
    float fRadius;   // 0x98
};

void CombatCoveredPath_ctor_Actor(char*, void*, void*);
extern char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor(CombatPathT* self, void* apActor, layout::CombatPathDestinationLocation* arDestination, void* aParameters)
{
    CombatCoveredPath_ctor_Actor(reinterpret_cast<char*>(self), apActor, aParameters);
    uint32_t v2 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.x);
    self->spRequest.pPtr = nullptr;
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.x) = v2;
    uint32_t v3 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.y);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.y) = v3;
    uint32_t v4 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.z);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.z) = v4;
    self->Destination.pSpace = arDestination->Destination.pSpace;
    *reinterpret_cast<uint32_t*>(&self->fRadius) = *reinterpret_cast<uint32_t*>(&arDestination->fRadius);
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;
    return reinterpret_cast<char*>(self);
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor

// @f4 0x14120c420  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;
extern void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;

void CombatCoveredPath_ctor(void* self);

// Stand-in for the engine's CombatPathT<...> object; only the layout matters here.
class CombatPathT {
public:
    void*    vtable;
    uint8_t  unk08[0x70];
    void*    spRequest;
    NiPoint3 Destination_Point;
    void*    Destination_pSpace;
    float    fRadius;
};

CombatPathT* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(CombatPathT* path)
{
    CombatCoveredPath_ctor(path);
    path->spRequest = 0;
    path->Destination_Point.x = NiPoint3_ZERO;
    path->Destination_Point.y = NiPoint3_ZERO_y;
    path->Destination_Point.z = NiPoint3_ZERO_z;
    path->Destination_pSpace = 0;
    path->fRadius = CombatPath_DEFAULT_RADIUS;
    ((void**)path)[0] = (void*)&CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;
    return path;
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14120c490  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};



// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* apActor, const Destination* arDestination, void* aParameters) : Path(apActor, aParameters), Request(), Destination(*arDestination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::CombatPathT(void*, const CombatPathDestinationRef*, void*);
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor

// @f4 0x14120c530  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern "C" long NiRefObject_ms_uiObjects;

extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;


class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};


struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    int hRef_iBits;
    Range2_b range6c;
};


template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120c530
template <>
CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14120c5d0  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor {
// A point plus the cell it is expressed in.  // src: PDB 1.10.155

// Where a path should end and how close is close enough.  // src: PDB 1.10.155
struct __declspec(align(8)) CombatPathDestinationLocation
{
    BGSWorldLocation Destination;  // 0x00
    float fRadius;                 // 0x18
};

// CombatPathT<CombatCoveredPath,CombatPathRequestStraightPath,CombatPathDestinationLocation>
// src: PDB 1.10.155
struct __declspec(align(8)) CombatPathT
{
    const void* __vftable;                    // 0x00
    char m_pad0[0x78 - sizeof(const void*)];  // 0x08, CombatCoveredPath
    void* spRequest;                           // 0x78, CombatPathRequestStraightPath
    BGSWorldLocation Destination;             // 0x80, CombatPathDestinationLocation
    float fRadius;                            // 0x98

    CombatPathT(void* pActor, const CombatPathDestinationLocation* pDestination,
                              __int64 uiParameters);
};

// `vftable' of the straight-path combat path  // src: PDB 1.10.155
extern const unsigned char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation[];

// CombatCoveredPath::CombatCoveredPath  // src: PDB 1.10.155
void CombatCoveredPath_ctor_Actor(CombatPathT* pCoveredPath, void* pActor, __int64 uiParameters);

// CombatPathT<CombatCoveredPath,CombatPathRequestStraightPath,CombatPathDestinationLocation>::CombatPathT
// src: PDB 1.10.155
CombatPathT::CombatPathT(void* apActor,
                                                    const CombatPathDestinationLocation* arDestination,
                                                    __int64 aParameters)
{
    CombatCoveredPath_ctor_Actor(this, apActor, aParameters);
    Destination.Point.x = arDestination->Destination.Point.x;
    spRequest = nullptr;
    Destination.Point.y = arDestination->Destination.Point.y;
    Destination.Point.z = arDestination->Destination.Point.z;
    Destination.pSpace = arDestination->Destination.pSpace;
    fRadius = arDestination->fRadius;
    __vftable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor

// @f4 0x14120c640  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStraightPath {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;
extern void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation;

void CombatCoveredPath_ctor(void* self);

// Stand-in for the engine's CombatPathT<...> object; only the layout matters here.
class CombatPathT {
public:
    void*    vtable;
    uint8_t  unk08[0x70];
    void*    spRequest;
    NiPoint3 Destination_Point;
    void*    Destination_pSpace;
    float    fRadius;
};

CombatPathT* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStraightPath(CombatPathT* path)
{
    CombatCoveredPath_ctor(path);
    path->spRequest = 0;
    path->Destination_Point.x = NiPoint3_ZERO;
    path->Destination_Point.y = NiPoint3_ZERO_y;
    path->Destination_Point.z = NiPoint3_ZERO_z;
    path->Destination_pSpace = 0;
    path->fRadius = CombatPath_DEFAULT_RADIUS;
    ((void**)path)[0] = (void*)&CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation;
    return path;
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14120c6b0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};



// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};


// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CombatPathT(void*, const CombatPathRequestWeightedMultiGoal*, const CombatPathDestinationLocations*, void*);
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_Actor

// @f4 0x14120c730  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_CombatPathUtilities {
class CombatCoveredPath
{
public:
    CombatCoveredPath() throw();
    virtual ~CombatCoveredPath() throw();

    char pad08[0x78 - 8];
};

class CombatPathDestinationLocations;

class RequestData_CombatPathRequestWeightedMultiGoal_ctor
{
public:
    RequestData_CombatPathRequestWeightedMultiGoal_ctor() throw();

    char pad[0x20];
};

class Allocator_BSTArrayHeapAllocator_ctor : public BSTArrayHeapAllocator
{
public:
    Allocator_BSTArrayHeapAllocator_ctor() throw();
};

class Count_BSTArrayBase_ctor : public BSTArrayBase
{
public:
    Count_BSTArrayBase_ctor() throw();
};

struct DestinationData
{
    DestinationData() throw() {}

    Allocator_BSTArrayHeapAllocator_ctor allocator;      // 0x98
    Count_BSTArrayBase_ctor count;              // 0xa8
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatCoveredPath, public RequestData_CombatPathRequestWeightedMultiGoal_ctor, public DestinationData
{
public:
    CombatPathT() throw();
    virtual ~CombatPathT() throw();
};

template <>
CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CombatPathT() throw()
{
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_CombatPathUtilities

// @f4 0x14120c780  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;


// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CombatPathT(void*, const CombatPathRequestWeightedMultiGoal*, const CombatPathDestinationRefs*, void*);
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor

// @f4 0x14120c800  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_CombatPathUtilities {
struct CoveredPath;
struct WeightedMultiGoalRequest;
struct DestinationRefs;

CoveredPath* CombatCoveredPath_ctor(CoveredPath* path);
WeightedMultiGoalRequest* CombatPathRequestWeightedMultiGoal_ctor(WeightedMultiGoalRequest* request);
DestinationRefs* CombatPathDestinationRefs_ctor_CombatPathUtilities_2(DestinationRefs* destination);

extern const void* CombatPathT_vftable_64[];
extern const void* CombatPathT_vftable_65[];

struct CoveredPath
{
    const void* dispatch;
    uint32_t references;
    uint32_t pathFlags;
    uint32_t pathIndex;
    float pathScore;
    void* pathRequest;
    float coveredCosts[4];
    void* navigationPath;
    uint32_t navigationFlags;
    void* searchFilter;
    void* waypoints;
    void* coverPoints;
    void* preferredCover;
    void* exposureData;
    void* destinationNode;
    float exposureCost;
    float coveredCost;

    CoveredPath() { CombatCoveredPath_ctor(this); }
};

struct WeightedMultiGoalRequest
{
    void* spRequest;
    void* CostArray_pBuffer;
    uint32_t CostArray_iAllocSize;
    uint32_t goalCount;

    WeightedMultiGoalRequest() { CombatPathRequestWeightedMultiGoal_ctor(this); }
};

struct DestinationRefs
{
    const void* dispatch;
    float position[3];
    void* target;
    float distance;
    uint32_t referenceFlags;
    uint32_t index;
    float minimumCost;
    float maximumCost;
    void* references;
    uint32_t capacity;
    uint32_t count;
    uint32_t searchFlags;

    DestinationRefs() {}
};

struct WeightedCoveredPath : CoveredPath
{
    DestinationRefs destination;
    WeightedMultiGoalRequest request;

    WeightedCoveredPath()
    {
        CombatPathDestinationRefs_ctor_CombatPathUtilities_2(&destination);
        dispatch = CombatPathT_vftable_64;
        destination.dispatch = CombatPathT_vftable_65;
    }

    WeightedCoveredPath* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathUtilities();
};

WeightedCoveredPath* WeightedCoveredPath::CombatPathT_ctor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathUtilities()
{
    this->WeightedCoveredPath::WeightedCoveredPath();
    return this;
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_CombatPathUtilities

// @f4 0x14120c850  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatPathUtilities_24 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};




// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};


// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationFollowActor*, void*);
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_24

// @f4 0x14120ca70  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};



// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* spRequest;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT(void*, const CombatPathDestinationActor*, void*);
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor

// @f4 0x14120cbe0  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor {
struct NavigationSpace;

struct CombatPathDestinationLocation
{
    float Destination_Point_x;
    float Destination_Point_y;
    float Destination_Point_z;
    NavigationSpace* Destination_pSpace;
    uint32_t fRadius;
};

struct CombatPath
{
    const void* dispatch;
    uint32_t references;
    uint32_t actorHandle;
    uint32_t targetHandle;
    void* pathSearch;
    float startCost;
    float endCost;
    float traversalCost;
    float remainingCost;
    CombatPathController* currentSegment;
    uint32_t flags;
};

struct FlightRequest
{
    void* pPtr;
};

struct CombatPathT
{
    CombatPath path;
    FlightRequest request;
    CombatPathDestinationLocation destination;
};

extern const void* CombatPathT_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation[];
CombatPath* CombatPath_ctor(CombatPath* path, Actor* actor, uint64_t mode);
FlightRequest* CombatPathRequestFlight_ctor(FlightRequest* request);

CombatPathT* CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor(CombatPathT* flight, Actor* apActor, const CombatPathDestinationLocation& arDestination, uint64_t aParameters)
{
    CombatPath_ctor(&flight->path, apActor, aParameters);
    CombatPathRequestFlight_ctor(&flight->request);
    flight->destination.Destination_Point_x = arDestination.Destination_Point_x;
    flight->destination.Destination_Point_y = arDestination.Destination_Point_y;
    flight->destination.Destination_Point_z = arDestination.Destination_Point_z;
    flight->destination.Destination_pSpace = arDestination.Destination_pSpace;
    flight->destination.fRadius = arDestination.fRadius;
    flight->path.dispatch = CombatPathT_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;
    return flight;
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor

// @f4 0x14120ccf0  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    virtual ~CombatPath();
    char data[0x38];
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
    CombatPathingRequest* spRequest;
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    virtual ~CombatPathT();
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT(void*, const CombatPathDestinationRef*, void*);
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor

// @f4 0x14120ce50  game/ai/combat/CombatPath.h:254
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor {
void CombatPath_ctor(char*, void*, void*);
extern char CombatPathT_vftable_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor(char* self, char* apActor, char* arRequest, char* aParameters)
{
    CombatPath_ctor(self, apActor, aParameters);
    *reinterpret_cast<char**>((self + 0x40)) = *reinterpret_cast<char**>(arRequest);
    char* value3 = *reinterpret_cast<char**>(arRequest);
    if (value3 != 0) {
        long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
    }
    *reinterpret_cast<uint32_t*>((self + 0x48)) = *reinterpret_cast<uint32_t*>((arRequest + 0x8));
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor

// @f4 0x14120cea0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlyingAttack {
// The count of live reference-counted objects, incremented by NiRefObject's constructor.
extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI (??_7NiRefObject@@6B@ at NiRefObject_vftable)
extern const void* NiRefObject_vftable;
// src: RTTI (??_7CombatPath@@6B@ at CombatPath_vftable)
extern const void* CombatPath_vftable;
// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone, the vtable this constructor installs last).
extern const void* CombatPathT_vftable_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;

// The request part at +0x40 (a pointer and a word, cleared by its constructor CombatPathRequestFlyingAttack_ctor).
struct CombatPathRequestPart
{
	void* spRequest;          // 00
	unsigned int hTarget;   // 08
};

CombatPathRequestPart* CombatPathRequestFlyingAttack_ctor(CombatPathRequestPart* a_part);

// A 32-bit word that starts at zero (the path's members at +0x10 and +0x38).
struct PathWord
{
	unsigned int m_value;

	PathWord* Clear() { m_value = 0; return this; }
};

// A pointer that starts null (the path's member at +0x30).
struct NiPointer_CombatPathController
{
	void* m_pObject;

	NiPointer_CombatPathController* Clear() { m_pObject = 0; return this; }
};

// A combat path (CombatPath base, FlyingAttack request, no destination).
struct CombatPathT
{
	const void* m_vtable;      // 00
	volatile long m_uiRefCount;  // 08
	unsigned int m_unk0c;      // 0c
	PathWord hActor;    // 10
	unsigned int eState;      // 14
	void* m_unk18;             // 18
	float RetryTimer_fStartTime;           // 20
	float RetryTimer_fTargetTime;           // 24
	float WaitTimer_fStartTime;           // 28
	float WaitTimer_fTargetTime;           // 2c
	NiPointer_CombatPathController spPathController;  // 30
	PathWord Flags;      // 38
	CombatPathRequestPart m_request;  // 40

	CombatPathT* CombatPathT_ctor_CombatPath_CombatPathRequestFlyingAttack();
};

// The constructor written out: the NiRefObject part (vtable, count 0, one more live object), the CombatPath part
// (vtable, its members cleared, the bounds at the lowest float), the request part, then the class's vtable.
CombatPathT* CombatPathT::CombatPathT_ctor_CombatPath_CombatPathRequestFlyingAttack()
{
	m_vtable = &NiRefObject_vftable;
	m_uiRefCount = 0;
	_InterlockedIncrement(&NiRefObject_ms_uiObjects);
	m_vtable = &CombatPath_vftable;
	hActor.Clear();
	RetryTimer_fStartTime = -3.402823466e+38F;
	RetryTimer_fTargetTime = -3.402823466e+38F;
	spPathController.Clear();
	WaitTimer_fStartTime = -3.402823466e+38F;
	WaitTimer_fTargetTime = -3.402823466e+38F;
	Flags.Clear();
	CombatPathRequestFlyingAttack_ctor(&m_request);
	m_vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
	return this;
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x14120cf10  game/ai/combat/CombatPath.h:254
void CombatPath_ctor(char*, void*, void*);
void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover(char*, char*);
extern char CombatPathT_vftable_CombatPath_CombatPathRequestHover_CombatPathDestinationNone[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone_Actor(char* self, char* apActor, char* arRequest, char* aParameters)
{
    CombatPath_ctor(self, apActor, aParameters);
    *reinterpret_cast<char**>((self + 0x40)) = *reinterpret_cast<char**>(arRequest);
    char* value3 = *reinterpret_cast<char**>(arRequest);
    if (value3 != 0) {
        long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
    }
    BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover((self + 0x48), (arRequest + 0x8));
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;
    return self;
}

// @f4 0x14120cf60  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestHover {
// The count of live reference-counted objects, incremented by NiRefObject's constructor.
extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI (??_7NiRefObject@@6B@ at NiRefObject_vftable)
extern const void* NiRefObject_vftable;
// src: RTTI (??_7CombatPath@@6B@ at CombatPath_vftable)
extern const void* CombatPath_vftable;
// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatPath@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatPath_CombatPathRequestHover_CombatPathDestinationNone, the vtable this constructor installs last).
extern const void* CombatPathT_vftable_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;

// The request part at +0x40 (a pointer and a word, cleared by its constructor CombatPathRequestHover_ctor).
struct CombatPathRequestPart
{
	void* spRequest;          // 00
	unsigned int m_unk08;   // 08
};

CombatPathRequestPart* CombatPathRequestHover_ctor(CombatPathRequestPart* a_part);

// A 32-bit word that starts at zero (the path's members at +0x10 and +0x38).
struct PathWord
{
	unsigned int m_value;

	PathWord* Clear() { m_value = 0; return this; }
};

// A pointer that starts null (the path's member at +0x30).
struct NiPointer_CombatPathController
{
	void* m_pObject;

	NiPointer_CombatPathController* Clear() { m_pObject = 0; return this; }
};

// A combat path (CombatPath base, Hover request, no destination).
struct CombatPathT
{
	const void* m_vtable;      // 00
	volatile long m_uiRefCount;  // 08
	unsigned int m_unk0c;      // 0c
	PathWord hActor;    // 10
	unsigned int eState;      // 14
	void* m_unk18;             // 18
	float RetryTimer_fStartTime;           // 20
	float RetryTimer_fTargetTime;           // 24
	float WaitTimer_fStartTime;           // 28
	float WaitTimer_fTargetTime;           // 2c
	NiPointer_CombatPathController spPathController;  // 30
	PathWord Flags;      // 38
	CombatPathRequestPart m_request;  // 40

	CombatPathT* CombatPathT_ctor_CombatPath_CombatPathRequestHover();
};

// The constructor written out: the NiRefObject part (vtable, count 0, one more live object), the CombatPath part
// (vtable, its members cleared, the bounds at the lowest float), the request part, then the class's vtable.
CombatPathT* CombatPathT::CombatPathT_ctor_CombatPath_CombatPathRequestHover()
{
	m_vtable = &NiRefObject_vftable;
	m_uiRefCount = 0;
	_InterlockedIncrement(&NiRefObject_ms_uiObjects);
	m_vtable = &CombatPath_vftable;
	hActor.Clear();
	RetryTimer_fStartTime = -3.402823466e+38F;
	RetryTimer_fTargetTime = -3.402823466e+38F;
	spPathController.Clear();
	WaitTimer_fStartTime = -3.402823466e+38F;
	WaitTimer_fTargetTime = -3.402823466e+38F;
	Flags.Clear();
	CombatPathRequestHover_ctor(&m_request);
	m_vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;
	return this;
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestHover

// @f4 0x14120cfd0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* apActor, const Request* arRequest, const Destination* arDestination, void* aParameters)
        : Path(apActor, aParameters), Request(*arRequest), Destination(*arDestination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestLanding*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor

// @f4 0x14120d110  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations_Actor {
void CombatPath_ctor(char*, void*, void*);
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(char*, void*);
extern char CombatPathT_vftable_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations_Actor(char* self, void* apActor, void* arDestination, void* aParameters)
{
    CombatPath_ctor(self, apActor, aParameters);
    *reinterpret_cast<char**>((self + 0x40)) = 0;
    BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities((self + 0x48), arDestination);
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations_Actor

// @f4 0x14120d160  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
// src: RTTI (CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>). Constructor with
// the CombatPath base inline (NiRefObject counted, unset ranges = -FLT_MAX), an empty goal pointer and an empty
// location array, then the final vtable.

extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject live object count

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t m_uiRefCount;   // 08
};

struct AITimer
{
    AITimer() : min(-3.402823466e+38f), max(-3.402823466e+38f) {}
    float min;
    float max;
};

// src: RTTI (CombatPath)
class CombatPath : public NiRefObject
{
public:
    CombatPath() {}
    virtual ~CombatPath();

    struct U32 { U32() : v(0) {} uint32_t v; };
    struct Ptr { Ptr() : p(0) {} void* p; };

    U32 unk10;                    // 10
    char unk14[0x20 - 0x14];
    AITimer first;    // 20
    AITimer second;   // 28
    Ptr unk30;                    // 30
    U32 unk38;                    // 38
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator()
void BSTArrayBase_ctor(BSTArrayBase* base) throw();                 // BSTArrayBase()

template <class T>
struct HeapArray
{
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};


// src: RTTI (CombatPathDestinationLocations)
class CombatPathDestinationLocations
{
public:
    HeapArray<NiPoint3> locations;   // +00
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

template CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14120d1f0  game/ai/combat/CombatPath.h:255
void CombatPath_ctor(char*, void*, void*);
void CombatPathDestinationRefs_ctor_CombatPathUtilities(char*, void*);
extern char CombatPathT_vftable_53[];
extern char CombatPathT_vftable_54[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_Actor(char* self, void* apActor, void* arDestination, void* aParameters)
{
    CombatPath_ctor(self, apActor, aParameters);
    *reinterpret_cast<char**>((self + 0x90)) = 0;
    CombatPathDestinationRefs_ctor_CombatPathUtilities((self + 0x40), arDestination);
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_53;
    *reinterpret_cast<char**>((self + 0x40)) = CombatPathT_vftable_54;
    return self;
}

// @f4 0x14120d250  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct CombatPathT;

struct CombatPathT
{
    void* m0; // +0x0
    int m_uiRefCount; // +0x8
    uint8_t padc[0x4];
    int hActor; // +0x10
    uint8_t pad14[0xc];
    unsigned int RetryTimer_fStartTime; // +0x20
    unsigned int RetryTimer_fTargetTime; // +0x24
    unsigned int WaitTimer_fStartTime; // +0x28
    unsigned int WaitTimer_fTargetTime; // +0x2c
    void* spPathController; // +0x30
    int Flags; // +0x38
    uint8_t pad3c[0x4];
    void* m40; // +0x40
    uint8_t pad48[0x48];
    void* spRequest; // +0x90
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char CombatPath_vftable[];
extern unsigned char CombatPathT_vftable_53[];
extern unsigned char CombatPathT_vftable_54[];
void CombatPathDestinationRefs_ctor_CombatPathUtilities_2(void*);

void* CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(CombatPathT* apArg1)
{
    apArg1->m0 = NiRefObject_vftable;
    apArg1->m_uiRefCount = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    (&apArg1->m0)[0] = CombatPath_vftable;
    apArg1->hActor = 0;
    apArg1->RetryTimer_fStartTime = 0xff7fffff;
    apArg1->RetryTimer_fTargetTime = 0xff7fffff;
    (&apArg1->spPathController)[0] = 0;
    apArg1->WaitTimer_fStartTime = 0xff7fffff;
    (&apArg1->WaitTimer_fTargetTime)[0] = 0xff7fffff;
    apArg1->Flags = 0;
    apArg1->spRequest = 0;
    CombatPathDestinationRefs_ctor_CombatPathUtilities_2(&apArg1->m40);
    apArg1->m0 = CombatPathT_vftable_53;
    apArg1->m40 = CombatPathT_vftable_54;
    return apArg1;
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14120d2e0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};




// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};


// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;


// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* apActor, const Request* arRequest, const Destination* arDestination, void* aParameters)
        : Path(apActor, aParameters), Request(*arRequest), Destination(*arDestination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestOrbit*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor

// @f4 0x14120d410  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor {
struct CombatPathT   // the members used here
{
    char pad00[0x40];
    layout::BSTSmartPointer_CombatPathingRequest spRequest;   // 0x40
    BGSWorldLocation Destination;   // 0x48
    float fRadius;   // 0x60
};

void CombatPath_ctor(char*, void*, void*);
extern char CombatPathT_vftable_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor(CombatPathT* self, void* apActor, layout::CombatPathDestinationLocation* arDestination, void* aParameters)
{
    CombatPath_ctor(reinterpret_cast<char*>(self), apActor, aParameters);
    uint32_t v2 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.x);
    self->spRequest.pPtr = nullptr;
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.x) = v2;
    uint32_t v3 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.y);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.y) = v3;
    uint32_t v4 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.z);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.z) = v4;
    self->Destination.pSpace = arDestination->Destination.pSpace;
    *reinterpret_cast<uint32_t*>(&self->fRadius) = *reinterpret_cast<uint32_t*>(&arDestination->fRadius);
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation;
    return reinterpret_cast<char*>(self);
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor

// @f4 0x14120d500  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};




// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* apActor, const Destination* arDestination, void* aParameters) : Path(apActor, aParameters), Request(), Destination(*arDestination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT(void*, const CombatPathDestinationActor*, void*);
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor

// @f4 0x14120d5a0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern long NiRefObject_ms_uiObjects;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;

// State word that is read and written atomically while the path is in use.
struct BSPointerHandle_Actor
{
    volatile uint32_t iBits;
};

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }

    virtual void Unk_00();

    long refCount;
};

class CombatObjectBase : public NiRefObject
{
public:
    virtual void DeleteThis();
};


template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    virtual void Unk_02();
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual void SaveGame();
};

class CombatPath : public CombatObject
{
public:
    CombatPath()
    {
        hActor.iBits = 0;
        bounds[0] = -FLT_MAX;
        bounds[1] = -FLT_MAX;
        bounds[2] = -FLT_MAX;
        bounds[3] = -FLT_MAX;
        spPathController_m_pObject = 0;
        Flags_Flags = 0;
    }

    virtual void LoadGame();

    BSPointerHandle_Actor hActor;
    uint32_t eState;
    uint64_t unk18;
    float bounds[4];
    CombatPathController* spPathController_m_pObject;
    uint32_t Flags_Flags;
};

class CombatPathingRequest;
class CombatPathRequestStandard
{
public:
    CombatPathRequestStandard() : request(0) {}

    CombatPathingRequest* request;
};

class CombatPathDestination
{
public:
    CombatPathDestination() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z), unk58(0), unk60(CombatPath_DEFAULT_RADIUS) {}

    float x;
    float y;
    float z;
    uint32_t unk54;
    void* unk58;
    float unk60;
};

class CombatPathDestinationLocation : public CombatPathDestination
{
public:
};

class CombatPathDestinationRef : public CombatPathDestinationLocation
{
public:
    CombatPathDestinationRef() : hRef_iBits(0), UpdateRefTimer_fStartTime(-FLT_MAX), UpdateRefTimer_fTargetTime(-FLT_MAX) {}

    virtual void CalculateRefLocation();

    uint32_t hRef_iBits;
    float UpdateRefTimer_fStartTime;
    float UpdateRefTimer_fTargetTime;
};

class CombatPathDestinationActor : public CombatPathDestinationRef
{
public:
    CombatPathDestinationActor() : fHeight(0) {}

    virtual void UpdateRef();

    uint32_t fHeight;
};

// A combat path assembled from a path type, a pathing request and a destination type.
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT();

    virtual void Unk_05();
};

// src: RTTI
template <>
CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14120d660  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor {
struct CombatPathT   // the members used here
{
    char pad00[0x40];
    layout::BSTSmartPointer_CombatPathingRequest spRequest;   // 0x40
    BGSWorldLocation Destination;   // 0x48
    float fRadius;   // 0x60
};

void CombatPath_ctor(char*, void*, void*);
extern char CombatPathT_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor(CombatPathT* self, void* apActor, layout::CombatPathDestinationLocation* arDestination, void* aParameters)
{
    CombatPath_ctor(reinterpret_cast<char*>(self), apActor, aParameters);
    uint32_t v2 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.x);
    self->spRequest.pPtr = nullptr;
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.x) = v2;
    uint32_t v3 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.y);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.y) = v3;
    uint32_t v4 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.z);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.z) = v4;
    self->Destination.pSpace = arDestination->Destination.pSpace;
    *reinterpret_cast<uint32_t*>(&self->fRadius) = *reinterpret_cast<uint32_t*>(&arDestination->fRadius);
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;
    return reinterpret_cast<char*>(self);
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor

// @f4 0x14120d750  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor {
// Base subobject constructor called before the destination fields are filled.
extern void CombatPath_ctor(void* self, uint32_t arg2, uint64_t arg4);

// vtables referenced by this copy constructor
extern char CombatPathDestinationRef_vftable;   // CombatPathDestinationRef::`vftable'
extern char CombatPathT_vftable_37;   // CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::`vftable'
extern char CombatPathT_vftable_38;   // secondary vtable for the destination's base at +0x40

#pragma pack(push, 1)

// The part of a source object copied into the destination's subobject at +0x40.
struct SrcPart {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t unk0c;
    uint64_t d;
    uint32_t e;
    uint32_t unk1c;
};

struct CombatPathDestinationRef {
    void* vptr;
    SrcPart Destination;
    uint32_t hRef;
    uint64_t UpdateRefTimer;
};

struct Dest {
    void* vptr0;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* vptr40;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t unk54;
    uint64_t d;
    uint32_t e;
    uint32_t unk64;
    uint32_t f;
    uint64_t g;
    uint32_t unk74;
    void* h;
};

#pragma pack(pop)

void* CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor(void* self, uint32_t apActor, CombatPathDestinationRef* arDestination, uint64_t aParameters)
{
    CombatPath_ctor(self, apActor, aParameters);

    Dest* d = (Dest*)self;
    d->h = 0;

    SrcPart const* part = arDestination ? &arDestination->Destination : 0;
    d->a = part->a;
    d->b = part->b;
    d->c = part->c;
    d->d = part->d;
    d->e = part->e;

    d->vptr40 = &CombatPathDestinationRef_vftable;
    d->f = arDestination->hRef;
    d->g = arDestination->UpdateRefTimer;

    d->vptr0 = &CombatPathT_vftable_37;
    d->vptr40 = &CombatPathT_vftable_38;
    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor

// @f4 0x14120d7e0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern long NiRefObject_ms_uiObjects;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;
extern uint8_t NiRefObject_vftable[];
extern uint8_t CombatPath_vftable[];
extern uint8_t CombatPathT_vftable_37[];
extern uint8_t CombatPathT_vftable_38[];

struct CombatPathT
{
    void* unk00;
    uint32_t m_uiRefCount;
    uint32_t unk0c;
    uint32_t hActor;
    uint32_t eState;
    uint32_t eLastState;
    uint32_t eSpeed;
    float RetryTimer_fStartTime;
    float RetryTimer_fTargetTime;
    float WaitTimer_fStartTime;
    float WaitTimer_fTargetTime;
    uint64_t spPathController;
    uint32_t Flags;
    uint32_t unk3c;
    void* unk40;
    float Destination_Point_x;
    float Destination_Point_y;
    float Destination_Point_z;
    uint32_t unk54;
    uint64_t Destination_pSpace;
    float fRadius;
    uint32_t unk64;
    uint32_t hRef;
    float UpdateRefTimer_fStartTime;
    float UpdateRefTimer_fTargetTime;
    uint32_t unk74;
    uint64_t spRequest;
};

CombatPathT* CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(CombatPathT* object)
{
    object->unk00 = NiRefObject_vftable;
    object->m_uiRefCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);

    (&object->unk00)[0] = CombatPath_vftable;
    object->hActor = 0;
    object->RetryTimer_fStartTime = -3.4028234663852886e38f;
    object->RetryTimer_fTargetTime = -3.4028234663852886e38f;
    object->WaitTimer_fStartTime = -3.4028234663852886e38f;
    object->WaitTimer_fTargetTime = -3.4028234663852886e38f;
    object->spPathController = 0;
    object->Flags = 0;
    object->spRequest = 0;
    object->Destination_Point_x = NiPoint3_ZERO;
    object->Destination_Point_y = NiPoint3_ZERO_y;
    object->Destination_Point_z = NiPoint3_ZERO_z;
    object->Destination_pSpace = 0;
    object->fRadius = CombatPath_DEFAULT_RADIUS;
    (&object->hRef)[0] = 0;
    object->UpdateRefTimer_fStartTime = -3.4028234663852886e38f;
    (&object->UpdateRefTimer_fTargetTime)[0] = -3.4028234663852886e38f;

    object->unk00 = CombatPathT_vftable_37;
    object->unk40 = CombatPathT_vftable_38;

    return object;
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14120d890  game/ai/combat/CombatPath.h:255
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor {
struct CombatPathT   // the members used here
{
    char pad00[0x40];
    layout::BSTSmartPointer_CombatPathingRequest spRequest;   // 0x40
    BGSWorldLocation Destination;   // 0x48
    float fRadius;   // 0x60
};

void CombatPath_ctor(char*, void*, void*);
extern char CombatPathT_vftable_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor(CombatPathT* self, void* apActor, layout::CombatPathDestinationLocation* arDestination, void* aParameters)
{
    CombatPath_ctor(reinterpret_cast<char*>(self), apActor, aParameters);
    uint32_t v2 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.x);
    self->spRequest.pPtr = nullptr;
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.x) = v2;
    uint32_t v3 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.y);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.y) = v3;
    uint32_t v4 = *reinterpret_cast<uint32_t*>(&arDestination->Destination.Point.z);
    *reinterpret_cast<uint32_t*>(&self->Destination.Point.z) = v4;
    self->Destination.pSpace = arDestination->Destination.pSpace;
    *reinterpret_cast<uint32_t*>(&self->fRadius) = *reinterpret_cast<uint32_t*>(&arDestination->fRadius);
    *reinterpret_cast<char**>(self) = CombatPathT_vftable_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation;
    return reinterpret_cast<char*>(self);
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor

// @f4 0x14120d980  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};




// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};


// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CombatPathT(void*, const CombatPathRequestWeightedMultiGoal*, const CombatPathDestinationLocations*, void*);
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_Actor

// @f4 0x14120da80  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};




// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};


// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;


// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CombatPathT(void*, const CombatPathRequestWeightedMultiGoal*, const CombatPathDestinationRefs*, void*);
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor

// @f4 0x14120db00  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern "C" long NiRefObject_ms_uiObjects;

class NiRefObject
{
public:
    NiRefObject() : refCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

    virtual ~NiRefObject();

private:
    unsigned int refCount;
};

class CombatPath : public NiRefObject
{
public:
    CombatPath() {}
    virtual ~CombatPath();

private:
    struct Limits
    {
        Limits() : first(-FLT_MAX), second(-FLT_MAX) {}

        float first;
        float second;
    };

    struct PathState
    {
        PathState() : flags(0), status(0) {}

        unsigned int flags;
        char padding[0xC];
        Limits costLimits;
        Limits distanceLimits;
        struct PathData
        {
            PathData() : pointer(0) {}
            void* pointer;
        } data;
        unsigned int status;
    };

    PathState state;
};

class CombatPathRequestWeightedMultiGoal
{
public:
    __declspec(nothrow) CombatPathRequestWeightedMultiGoal();
    ~CombatPathRequestWeightedMultiGoal();

private:
    uint64_t requestState[4];
};

class CombatPathDestinationRefs
{
public:
    __declspec(nothrow) CombatPathDestinationRefs();
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);

private:
    uint64_t destinationState[9];
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120db00
template <>
CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14120db90  game/ai/combat/combatpathingrequestgeneric.h:59
namespace ns_CombatPathingRequestGeneric_ctor_CombatPathUtilities {

struct CombatPathingRequestGeneric {
    void** vtable;
    uint8_t base[0x160];
    uint8_t GoalData[0x68];
    CombatPathingSearchPolicyStandard SearchData;
};

void CombatPathingRequest_ctor(CombatPathingRequestGeneric* request);
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* member, void* argument);

extern void* CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFollow[];

// Constructor: runs the base constructor, installs the vtable, initialises the member and copies the goal.
CombatPathingRequestGeneric* CombatPathingRequestGeneric_ctor_CombatPathUtilities(CombatPathingRequestGeneric* request, void* arGoalPolicy, const CombatPathingSearchPolicyStandard* arSearchPolicy)
{
    CombatPathingRequest_ctor(request);
    request->vtable = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFollow;
    CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(request->GoalData, arGoalPolicy);
    request->SearchData = *arSearchPolicy;
    return request;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatPathUtilities

// @f4 0x14120dc00  game/ai/combat/combatpathingrequestgeneric.h:58
namespace ns_CombatPathingRequestGeneric_ctor_CombatPathUtilities_2 {
class CombatPathingRequest_ctor_
{
public:
    CombatPathingRequest_ctor_() throw();
    virtual ~CombatPathingRequest_ctor_();

    char pad008[0x168 - 0x8];
};

class CombatNavmeshSearch;
class CombatPathingGoalPolicyFollow
{
public:
    CombatPathingGoalPolicyFollow() : target(0) {}
    CombatNavmeshSearch* target;           // 0x168
    char pad[0x190 - 0x170];
};

class Allocator_BSTArrayHeapAllocator_ctor : public BSTArrayHeapAllocator
{
public:
    Allocator_BSTArrayHeapAllocator_ctor() throw();
};

class Count_BSTArrayBase_ctor : public BSTArrayBase
{
public:
    Count_BSTArrayBase_ctor() throw();
};

class PolicyArray
{
    Allocator_BSTArrayHeapAllocator_ctor allocator;
    Count_BSTArrayBase_ctor count;
public:
    PolicyArray() throw() : cursor(-1) {}
    int64_t cursor;
};

class CombatPathingRequest;
class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard()
        : a(0), b(0), d(0), e(0), f(0), g(0), flags(0x10000), flag(0)
    {
    }
    CombatNavmeshSearch* a;                // 0x190
    CombatPathingRequest* b;                // 0x198
    PolicyArray array;     // 0x1a0
    void* d;                // 0x1c0
    uint32_t e;             // 0x1c8
    char pad1cc[4];
    void* f;                // 0x1d0
    void* g;                // 0x1d8
    uint32_t flags;         // 0x1e0
    uint8_t flag;           // 0x1e4
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest_ctor_
{
public:
    CombatPathingRequestGeneric();
    virtual ~CombatPathingRequestGeneric();

    GoalPolicy goalPolicy;
    SearchPolicy searchPolicy;
};

template <>
CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric()
{
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatPathUtilities_2

// @f4 0x14120dca0  bspathfinding/BSPathingStart.h:50
extern "C" void BSPathingLocation_ctor_2(void* self);

extern "C" void* BSPathingStart_ctor_BSPathingLocation(void* self, void* unused, uint32_t flags, float value)
{
    BSPathingLocation_ctor_2(self);
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<float*>(p + 0x30) = value;
    p[0x2B] = static_cast<uint8_t>((p[0x2B] & 0xFC) | (flags & 0xFF));
    return self;
}

// @f4 0x14120dd20
namespace ns_CombatPathDestinationFollowActor_ctor_CombatPathUtilities {
extern "C" void* CombatPathDestinationRef_vftable;
extern "C" void* CombatPathDestinationActor_vftable;
extern "C" void* CombatPathDestinationFollowActor_vftable;

struct CombatPathDestinationFollowActor {
    void* vtable;
    uint32_t Destination_Point_x;
    uint32_t Destination_Point_y;
    uint32_t Destination_Point_z;
    uint32_t unk14;
    uint64_t Destination_pSpace;
    uint32_t fRadius;
    uint32_t unk24;
    uint32_t hRef_iBits;
    uint32_t UpdateRefTimer_fStartTime;
    uint32_t UpdateRefTimer_fTargetTime;
    uint32_t unk34;
    uint32_t fHeight;
    uint32_t unk3c;
    uint32_t fAimHeading;
};

extern "C" CombatPathDestinationFollowActor* CombatPathDestinationFollowActor_ctor_CombatPathUtilities(CombatPathDestinationFollowActor* self, void* src)
{
    uint8_t* r8 = (src != nullptr) ? (static_cast<uint8_t*>(src) + 8) : nullptr;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8) = *reinterpret_cast<uint32_t*>(r8);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0xc) = *reinterpret_cast<uint32_t*>(r8 + 4);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = *reinterpret_cast<uint32_t*>(r8 + 8);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18) = *reinterpret_cast<uint64_t*>(r8 + 0x10);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x20) = *reinterpret_cast<uint32_t*>(r8 + 0x18);
    self->vtable = &CombatPathDestinationRef_vftable;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x28) = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(src) + 0x28);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x2c) = *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(src) + 0x2c);
    self->vtable = &CombatPathDestinationActor_vftable;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38) = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(src) + 0x38);
    self->vtable = &CombatPathDestinationFollowActor_vftable;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x40) = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(src) + 0x40);
    return self;
}
}   // namespace ns_CombatPathDestinationFollowActor_ctor_CombatPathUtilities

// @f4 0x14120dd90  game/ai/combat/CombatPath.h:634
namespace ns_CombatPathDestinationFollowActor_ctor_CombatPathUtilities_2 {
// addr: 0x14120dd90
// src: reasoned name (vtable ??_7CombatPathDestinationFollowActor@@6B@, symbol map)

extern void* CombatPathDestinationFollowActor_vftable;
extern float CombatPath_DEFAULT_RADIUS;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct CombatPathPoint
{
    CombatPathPoint()
    {
        unk00 = NiPoint3_ZERO;
        unk04 = NiPoint3_ZERO_y;
        unk08 = NiPoint3_ZERO_z;
        unk10 = 0;
        unk18 = CombatPath_DEFAULT_RADIUS;
    }

    float unk00;
    float unk04;
    float unk08;
    void* unk10;
    float unk18;
};

struct CombatPathDestinationData
{
    CombatPathDestinationData()
    {
        unk28 = 0;
        unk2C = -3.402823466e+38f;
        unk30 = -3.402823466e+38f;
    }

    CombatPathPoint unk08;
    uint32_t unk28;
    float unk2C;
    float unk30;
};

struct CombatPathDestinationVtbl
{
    void* vtable;
};

class CombatPathDestinationFollowActor : public CombatPathDestinationVtbl, public CombatPathDestinationData
{
public:
    CombatPathDestinationFollowActor();

    uint32_t fHeight;
    uint32_t pad3C;
    uint32_t fAimHeading;
};

CombatPathDestinationFollowActor::CombatPathDestinationFollowActor()
{
    vtable = &CombatPathDestinationFollowActor_vftable;
    fHeight = 0;
    fAimHeading = 0;
}
}   // namespace ns_CombatPathDestinationFollowActor_ctor_CombatPathUtilities_2

// @f4 0x14120ddf0
namespace ns_CombatPathDestinationLocations_ctor_CombatPathUtilities {
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* apThis);

void* CombatPathDestinationLocations_ctor_CombatPathUtilities(void* apThis)
{
	BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(apThis);
	return apThis;
}
}   // namespace ns_CombatPathDestinationLocations_ctor_CombatPathUtilities

// @f4 0x14120de10  game/ai/combat/CombatPath.h:551
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator(void* apThis);

void* CombatPathDestinationLocations_ctor_BSScrapArray(void* apThis)
{
	BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator(apThis);
	return apThis;
}

// @f4 0x14120de30  game/ai/combat/CombatPath.h:550
namespace ns_CombatPathDestinationLocations_ctor_CombatPathUtilities_2 {
class CombatPathDestinationLocations;
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// CombatPathDestinationLocations_ctor_CombatPathUtilities_2: construct the array allocator and base, then return it.
void* CombatPathDestinationLocations_ctor_CombatPathUtilities_2(CombatPathDestinationLocations* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_CombatPathDestinationLocations_ctor_CombatPathUtilities_2

// @f4 0x14120dec0  game/ai/combat/CombatPath.h:594
namespace ns_CombatPathDestinationRefs_ctor_BSScrapArray {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    BSTArray() throw() {}
    template <class U, class A>
    BSTArray(const BSTArray<U, A>& aCopy) throw();
    BSTArrayBase base;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <int A, int B> class BSUntypedPointerHandle {};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

typedef BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float> RefTuple;

class TESWorldSpace;

class CombatPathDestinationLocation
{
public:
    CombatPathDestinationLocation() throw() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z), pWorldSpace(0), fRadius(CombatPath_DEFAULT_RADIUS) {}
    float x, y, z;
    TESWorldSpace* pWorldSpace;
    float fRadius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation
{
public:
    CombatPathDestinationRef() throw() : hRef(0), UpdateRefTimer_fStartTime(-3.402823466e+38f), UpdateRefTimer_fTargetTime(-3.402823466e+38f) {}
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    uint32_t hRef;
    float UpdateRefTimer_fStartTime, UpdateRefTimer_fTargetTime;
};

class CombatPathDestinationRefs : public CombatPathDestinationRef
{
public:
    CombatPathDestinationRefs(const BSScrapArray<RefTuple>& arReferenceArray) throw();
    BSTArray<RefTuple, BSTArrayHeapAllocator> ReferenceArray;
};

// src: PC_PDB_2019 0x14120dec0
CombatPathDestinationRefs::CombatPathDestinationRefs(const BSScrapArray<RefTuple>& arReferenceArray) throw()
    : ReferenceArray(arReferenceArray)
{
}
}   // namespace ns_CombatPathDestinationRefs_ctor_BSScrapArray

// @f4 0x14120df40  game/ai/combat/CombatPath.h:593
namespace ns_CombatPathDestinationRefs_ctor_CombatPathUtilities_2 {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;
extern const void* const CombatPathDestinationRefs_vftable[];

void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct ArrayStorage : BSTArrayHeapAllocator
{
    BSTArrayBase base;

    ArrayStorage()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&base);
    }
};

struct CombatPathDestinationRefs
{
    const void* vftable;
    float Destination_Point_x;
    float Destination_Point_y;
    float Destination_Point_z;
    uint64_t Destination_pSpace;
    float fRadius;
    uint32_t unk24;
    uint32_t hRef;
    uint32_t UpdateRefTimer_fStartTime;
    uint32_t UpdateRefTimer_fTargetTime;
    uint32_t unk34;
    ArrayStorage ReferenceArray;
};

CombatPathDestinationRefs* CombatPathDestinationRefs_ctor_CombatPathUtilities_2(CombatPathDestinationRefs* object)
{
    object->Destination_Point_x = NiPoint3_ZERO;
    ArrayStorage* storage = &object->ReferenceArray;
    object->Destination_Point_y = NiPoint3_ZERO_y;
    object->Destination_Point_z = NiPoint3_ZERO_z;
    object->Destination_pSpace = 0;
    object->fRadius = CombatPath_DEFAULT_RADIUS;
    (&object->hRef)[0] = 0;
    object->UpdateRefTimer_fStartTime = 0xff7fffff;
    object->vftable = CombatPathDestinationRefs_vftable;
    object->UpdateRefTimer_fTargetTime = 0xff7fffff;
    storage->ArrayStorage::ArrayStorage();
    return object;
}
}   // namespace ns_CombatPathDestinationRefs_ctor_CombatPathUtilities_2

// @f4 0x14120dff0
extern "C" void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover(void* dest, void* src);

extern "C" void* CombatPathRequestHover_ctor_CombatPathUtilities(layout::CombatPathRequestHover* dest, layout::CombatPathRequestHover* src)
{
    layout::CombatPathRequestHover* d = dest;
    layout::CombatPathRequestHover* s = src;
    d->spRequest.pPtr = reinterpret_cast<CombatPathingRequest*>(reinterpret_cast<layout::CombatPathingRequest*>(s->spRequest.pPtr));
    layout::CombatPathingRequest* ref = reinterpret_cast<layout::CombatPathingRequest*>(s->spRequest.pPtr);
    if (ref != 0) {
        _InterlockedIncrement(reinterpret_cast<long*>(&ref->uiRefCount));
    }
    BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover(&dest->DestinationArray, &src->DestinationArray);
    return dest;
}

// @f4 0x14120e0d0
namespace ns_CombatPathRequestWeightedMultiGoal_ctor_CombatPathUtilities {
class CombatPathRequestWeightedMultiGoal;
extern "C" void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* dest, void* src);

extern "C" void* CombatPathRequestWeightedMultiGoal_ctor_CombatPathUtilities(CombatPathRequestWeightedMultiGoal* dest, void* src)
{
    uint64_t* d = reinterpret_cast<uint64_t*>(dest);
    uint64_t* s = reinterpret_cast<uint64_t*>(src);
    d[0] = s[0];
    uint64_t ref = s[0];
    if (ref != 0) {
        _InterlockedIncrement(reinterpret_cast<long*>(ref + 8));
    }
    BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(reinterpret_cast<uint8_t*>(dest) + 8, reinterpret_cast<uint8_t*>(src) + 8);
    return dest;
}
}   // namespace ns_CombatPathRequestWeightedMultiGoal_ctor_CombatPathUtilities

// @f4 0x14120e110
namespace ns_CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities {
struct BSTArray { char pad00[0x18]; };   // the members used here
struct CombatPathingSolution   // the members used here
{
    layout::BSTSmartPointer_BSPathingSolution spPath;   // 0x00
    float fPosition;   // 0x08
    char pad0c[0x4];
};
struct CombatPathingGoalPolicyFollow   // the members used here
{
    CombatNavmeshSearch* pSearch;   // 0x00
    layout::BSFastNavmeshTriLocation Goal;   // 0x08
    layout::BSPointerHandle_Actor hTarget;   // 0x28
    float fTargetAimHeading;   // 0x2c
    float fTargetRadius;   // 0x30
    float fDistance;   // 0x34
    BSTArray GoalLocationArray;   // 0x38
    unsigned int uiDesiredGoalIndex;   // 0x50
    unsigned int uiCurrentGoalIndex;   // 0x54
    CombatPathingSolution TargetPath;   // 0x58
};

void BSTArray_ctor_BSTTuple3_uint_float_CombatPathUtilities(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
CombatPathingGoalPolicyFollow* CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(CombatPathingGoalPolicyFollow* self, CombatPathingGoalPolicyFollow* arg1)
{
    self->pSearch = arg1->pSearch;
    self->Goal.pNavMesh = arg1->Goal.pNavMesh;
    self->Goal.usTriangle = arg1->Goal.usTriangle;
    *reinterpret_cast<uint32_t*>(&self->Goal.Location.x) = *reinterpret_cast<uint32_t*>(&arg1->Goal.Location.x);
    *reinterpret_cast<uint32_t*>(&self->Goal.Location.y) = *reinterpret_cast<uint32_t*>(&arg1->Goal.Location.y);
    *reinterpret_cast<uint32_t*>(&self->Goal.Location.z) = *reinterpret_cast<uint32_t*>(&arg1->Goal.Location.z);
    self->hTarget.iBits = arg1->hTarget.iBits;
    *reinterpret_cast<uint32_t*>(&self->fTargetAimHeading) = *reinterpret_cast<uint32_t*>(&arg1->fTargetAimHeading);
    *reinterpret_cast<uint32_t*>(&self->fTargetRadius) = *reinterpret_cast<uint32_t*>(&arg1->fTargetRadius);
    *reinterpret_cast<uint32_t*>(&self->fDistance) = *reinterpret_cast<uint32_t*>(&arg1->fDistance);
    BSTArray_ctor_BSTTuple3_uint_float_CombatPathUtilities((reinterpret_cast<char*>(&self->GoalLocationArray)), (reinterpret_cast<char*>(&arg1->GoalLocationArray)));
    self->uiDesiredGoalIndex = arg1->uiDesiredGoalIndex;
    self->uiCurrentGoalIndex = arg1->uiCurrentGoalIndex;
    self->TargetPath.spPath.pPtr = arg1->TargetPath.spPath.pPtr;
    if (arg1->TargetPath.spPath.pPtr != 0) {
        long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>(arg1->TargetPath.spPath.pPtr));
    }
    *reinterpret_cast<uint32_t*>(&self->TargetPath.fPosition) = *reinterpret_cast<uint32_t*>(&arg1->TargetPath.fPosition);
    return self;
}
}   // namespace ns_CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities

// @f4 0x14120e1b0  game/ai/combat/CombatPathUtilities.h:212
namespace ns_CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities_2 {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

struct Handle { int64_t value; Handle() : value(-1) {} };
class CombatPathingGoalPolicyFollow
{
public:
    CombatPathingGoalPolicyFollow();

    void* pSearch;                    // 0x00
    char pad08[0x28 - 0x08];
    void* second;                   // 0x28
    void* third;                    // 0x30
    LocalBSTArray<void*> GoalLocationArray; // 0x38
    Handle cursor;        // 0x50
    void* TargetPath_spPath;                     // 0x58
    float TargetPath_fPosition;                 // 0x60
};

CombatPathingGoalPolicyFollow::CombatPathingGoalPolicyFollow()
    : pSearch(0), second(0), third(0), TargetPath_spPath(0), TargetPath_fPosition(0)
{
}
}   // namespace ns_CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities_2

// @f4 0x14120f490  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTTuple3_NiPoint3 {
struct BSTTuple3UintFloatNiPoint3;  // BSTTuple3<uint,float,NiPoint3>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple3<uint,float,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTuple3UintFloatNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTTuple3_NiPoint3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTuple3UintFloatNiPoint3Array::BSTArray_dtor_BSTTuple3_NiPoint3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTTuple3_NiPoint3

// @f4 0x14120f4d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_dtor {
struct BSTTupleBGSWorldLocationFloat;  // BSTTuple<BGSWorldLocation,float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSTArrayHeapAllocator>
struct BSTTupleBGSWorldLocationFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSWorldLocationFloatArray::BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_dtor

// @f4 0x14120fa20
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

void CombatPathingGoalPolicyFollow_dtor(void*);
void CombatNavmeshSearch_dtor(void*);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    CombatPathingGoalPolicyFollow_dtor(adjustedPtr);
    CombatNavmeshSearch_dtor(apArg1);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel

// @f4 0x14120fa50
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

void CombatPathingGoalPolicyFollow_dtor(void*);
void CombatNavmeshSearch_dtor(void*);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    CombatPathingGoalPolicyFollow_dtor(adjustedPtr);
    CombatNavmeshSearch_dtor(apArg1);
}

// @f4 0x14120fa80
namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFollow {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

void CombatPathingGoalPolicyFollow_dtor(void*);
void CombatNavmeshSearch_dtor(void*);

void CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFollow(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    CombatPathingGoalPolicyFollow_dtor(adjustedPtr);
    CombatNavmeshSearch_dtor(apArg1);
}
}   // namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFollow

// @f4 0x14120fab0
namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyFollow {
struct CombatPathBuilderT
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
    uint8_t unknown081[0x3f];
    uint8_t unknown0c0[0x110];
};

void CombatRayCastPath_dtor(uint8_t* element);
void BSPathingLocation_dtor(uint8_t* field);
void CombatPathBuilder_dtor(CombatPathBuilderT* object);

void CombatPathBuilderT_dtor_CombatPathingGoalPolicyFollow(CombatPathBuilderT* object)
{
    uint8_t* element = &object->unknown0c0[0x110];
    for (int i = 1; i >= 0; --i)
    {
        element -= 0x88;
        CombatRayCastPath_dtor(element);
    }
    BSPathingLocation_dtor(&object->unknown080);
    CombatPathBuilder_dtor(object);
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyFollow

// @f4 0x14120fb50
namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFollow {
extern "C" void CombatPathingGoalPolicyFollow_dtor(void* self);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

extern "C" void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFollow(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    CombatPathingGoalPolicyFollow_dtor(p + 8);
    RefCounted* obj = *reinterpret_cast<RefCounted**>(p);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtable = obj->vtable;
            typedef void (*DeletingDtor)(RefCounted*, int);
            DeletingDtor fn = reinterpret_cast<DeletingDtor>(vtable[0]);
            fn(obj, 1);
        }
    }
}
}   // namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFollow

// @f4 0x14120fb90  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x40];
    CombatPathRefObject* spRequest;
    char GoalData_pSearch[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6B@
extern const void* const CombatPathT_vftable_92[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6BCombatPathDestinationFollowActor@@@ (offset 0xd0)
extern const void* const CombatPathT_vftable_93[];
void CombatPath_Fail(CombatPathT* path);
void CombatPathingGoalPolicyFollow_dtor(void* request);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; its scalar deleting destructor is slot 0)
void CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_92;
    path->destinationVtable = CombatPathT_vftable_93;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFollow_dtor(path->GoalData_pSearch);
    if (CombatPathRefObject* shared = path->spRequest) {
        if (_InterlockedDecrement(&shared->refCount) == 0)
            delete shared;
    }
    CombatSharedPathT_CombatCoveredPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14120fc00  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
template <class Path, class Request, class Destination> class CombatPathT;

// Intrusively refcounted object held by the path (count at +8, deleted through its virtual destructor).
struct CombatPathingRequest
{
    virtual ~CombatPathingRequest();
    volatile long refCount;   // 08
};

extern void CombatPath_Fail(void* path);   // cancels the pending path request
extern void CombatSharedPathT_CombatCoveredPath_dtor(void* path);   // base path destructor
extern void* CombatPathT_vftable_85;              // vtable of the secondary interface at +0xd0

template <>
class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>
{
public:
    virtual ~CombatPathT();

    uint32_t unk08;                     // 08
    uint32_t unk0c;                     // 0c
    uint32_t unk10;                     // 10
    uint32_t requestState;              // 14
    uint8_t unk18[0xd0 - 0x18];         // 18
    void* secondaryVtbl;                // d0
    uint8_t unkd8[0x110 - 0xd8];        // d8
    CombatPathingRequest* sharedData;    // 110
};

// src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6B@ is the vtable it stores)
CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::~CombatPathT()
{
    secondaryVtbl = &CombatPathT_vftable_85;
    if (requestState - 1 <= 3u) {
        CombatPath_Fail(this);
    }
    CombatPathingRequest* data = sharedData;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        delete data;
    }
    CombatSharedPathT_CombatCoveredPath_dtor(this);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14120fc60  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (pPtr) {
			pPtr->DecRefCount();
		}
	}

	T* pPtr;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation;

// A combat path (shared covered path, Flight request, Location destination): the shared-path base part (torn down by CombatSharedPathT_CombatCoveredPath_dtor)
// up to +0xd0, then the request's reference-counted pointer.
struct CombatPathT
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int hActor;     // 10
	unsigned int eState;   // 14
	uint64_t unk18, RetryTimer, WaitTimer, spPathController, unk38, unk40, spCoveredPath, spCoverLocation;  // 18-57
	uint64_t spCoverSearchResult, spAimController, spSuppressiveFireBehavior, CoverTimer, spPath, spMeetPartnerPath, spPartnerPath, spPartnerFollowPath;  // 58-97
	uint64_t spMovementRequest, PartnerArray_pBuffer, unkA8, unkB0, unkB8, UpdateTimer, unkC8;  // 98-CF
	NiPointer<CombatPathingRequest> m_request;  // D0

	void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatCoveredPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0xd0, then the base part's teardown.
void CombatPathT::CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation;
	if (eState - 1 <= 3) {
		CombatPath_Fail();
	}
	m_request.Release();
	CombatSharedPathT_CombatCoveredPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14120fcb0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x30];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_76[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0xd0)
extern const void* const CombatPathT_vftable_77[];
void CombatPath_Fail(CombatPathT* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_76;
    path->destinationVtable = CombatPathT_vftable_77;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14120fd10  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (pPtr) {
			pPtr->DecRefCount();
		}
	}

	T* pPtr;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack;

// A combat path (shared covered path, FlyingAttack request, None destination): the shared-path base part (torn down by CombatSharedPathT_CombatCoveredPath_dtor)
// up to +0xd0, then the request's reference-counted pointer.
struct CombatPathT
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int hActor;     // 10
	unsigned int eState;   // 14
	uint64_t unk18, RetryTimer, WaitTimer, spPathController, unk38, unk40, spCoveredPath, spCoverLocation;  // 18-57
	uint64_t spCoverSearchResult, spAimController, spSuppressiveFireBehavior, CoverTimer, spPath, spMeetPartnerPath, spPartnerPath, spPartnerFollowPath;  // 58-97
	uint64_t spMovementRequest, PartnerArray_pBuffer, unkA8, unkB0, unkB8, UpdateTimer, unkC8;  // 98-CF
	NiPointer<CombatPathingRequest> m_request;  // D0

	void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatCoveredPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0xd0, then the base part's teardown.
void CombatPathT::CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack;
	if (eState - 1 <= 3) {
		CombatPath_Fail();
	}
	m_request.Release();
	CombatSharedPathT_CombatCoveredPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x14120fd60  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (pPtr) {
			pPtr->DecRefCount();
		}
	}

	T* pPtr;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The Hover request's array (an array of 0x50-byte elements; the stand-in holds only its data pointer); its teardown is BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor.
struct HoverPointArray
{
	uint64_t unk00;  // 00

	void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover;

// A combat path (shared covered path, Hover request, None destination): the shared-path base part (torn down by CombatSharedPathT_CombatCoveredPath_dtor)
// up to +0xd0, then the request's reference-counted pointer and the member at +0xd8.
struct CombatPathT
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int hActor;     // 10
	unsigned int eState;   // 14
	uint64_t unk18, RetryTimer, WaitTimer, spPathController, unk38, unk40, spCoveredPath, spCoverLocation;  // 18-57
	uint64_t spCoverSearchResult, spAimController, spSuppressiveFireBehavior, CoverTimer, spPath, spMeetPartnerPath, spPartnerPath, spPartnerFollowPath;  // 58-97
	uint64_t spMovementRequest, PartnerArray_pBuffer, unkA8, unkB0, unkB8, UpdateTimer, unkC8;  // 98-CF
	NiPointer<CombatPathingRequest> m_request;  // D0
	HoverPointArray DestinationArray_pBuffer;  // D8

	void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatCoveredPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the member at +0xd8,
// releases the pointer at +0xd0, then the base part's teardown.
void CombatPathT::CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover;
	if (eState - 1 <= 3) {
		CombatPath_Fail();
	}
	DestinationArray_pBuffer.BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor();
	m_request.Release();
	CombatSharedPathT_CombatCoveredPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x14120fdc0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (pPtr) {
			pPtr->DecRefCount();
		}
	}

	T* pPtr;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding;

// A combat path (shared covered path, Landing request, Location destination): the shared-path base part (torn down by CombatSharedPathT_CombatCoveredPath_dtor)
// up to +0xd0, then the request's reference-counted pointer.
struct CombatPathT
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int hActor;     // 10
	unsigned int eState;   // 14
	uint64_t unk18, RetryTimer, WaitTimer, spPathController, unk38, unk40, spCoveredPath, spCoverLocation;  // 18-57
	uint64_t spCoverSearchResult, spAimController, spSuppressiveFireBehavior, CoverTimer, spPath, spMeetPartnerPath, spPartnerPath, spPartnerFollowPath;  // 58-97
	uint64_t spMovementRequest, PartnerArray_pBuffer, unkA8, unkB0, unkB8, UpdateTimer, unkC8;  // 98-CF
	NiPointer<CombatPathingRequest> m_request;  // D0

	void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatCoveredPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0xd0, then the base part's teardown.
void CombatPathT::CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding;
	if (eState - 1 <= 3) {
		CombatPath_Fail();
	}
	m_request.Release();
	CombatSharedPathT_CombatCoveredPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x14120fe10  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct CombatPathT;
class CombatPathingRequest;

#pragma pack(push, 1)
struct CombatPathT
{
	void** pVtable;
	char pad08[0xc];
	unsigned int eState;
	char pad18[0xb8];
	CombatPathingRequest* spRequest;
	BSTArrayHeapAllocator kd8;
	unsigned int DestinationArray_iSize;
};
#pragma pack(pop)

class CombatPathingRequest
{

public:
	virtual ~CombatPathingRequest();
	volatile long uiRefCount;
};

extern void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations[];
void CombatPath_Fail();
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT*);

void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(CombatPathT* apThis)
{
	apThis->pVtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
	if ((apThis->eState - 1) <= 3)
	{
	CombatPath_Fail();
	}
	if (apThis->kd8.data)
	{
	apThis->kd8.Deallocate();
	apThis->DestinationArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->DestinationArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->kd8);
	CombatPathingRequest* pd02 = apThis->spRequest;
	if (pd02)
	{
	if (!_InterlockedDecrement(&pd02->uiRefCount))
	{
	delete pd02;
	}
	}
	CombatSharedPathT_CombatCoveredPath_dtor(apThis);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14120fea0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct CombatPathT;
class CombatPathingRequest;

#pragma pack(push, 1)
struct CombatPathT
{
	void** pVtable;
	char pad08[0xc];
	unsigned int eState;
	char pad18[0xb8];
	void** pVtabled0;
	char padd8[0x30];
	BSTArrayHeapAllocator k108;
	unsigned int ReferenceArray_iSize;
	char pad11c[0x4];
	CombatPathingRequest* spRequest;
};
#pragma pack(pop)

class CombatPathingRequest
{

public:
	virtual ~CombatPathingRequest();
	volatile long uiRefCount;
};

extern void* CombatPathT_vftable_59[];
extern void* CombatPathT_vftable_60[];
void CombatPath_Fail();
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT*);

void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(CombatPathT* apThis)
{
	apThis->pVtable = CombatPathT_vftable_59;
	apThis->pVtabled0 = CombatPathT_vftable_60;
	if ((apThis->eState - 1) <= 3)
	{
	CombatPath_Fail();
	}
	if (apThis->k108.data)
	{
	apThis->k108.Deallocate();
	apThis->ReferenceArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->ReferenceArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k108);
	CombatPathingRequest* p1202 = apThis->spRequest;
	if (p1202)
	{
	if (!_InterlockedDecrement(&p1202->uiRefCount))
	{
	delete p1202;
	}
	}
	CombatSharedPathT_CombatCoveredPath_dtor(apThis);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14120ff40  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
// Intrusively counted object deleted through its first virtual (the deleting destructor).
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    volatile long refCount;  // 0x08
};

// Counted pointer released on destruction.
struct RefPointer
{
    ~RefPointer()
    {
        CombatPathingRequest* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }

    CombatPathingRequest* object;
};


// Shared combat path over path type T; its teardown runs out of line.  src: RTTI
template <class T>
class CombatSharedPathT
{
public:
    virtual void Update();

    uint8_t pad08[0xc];
    uint32_t state;  // 0x14
    uint8_t pad18[0xb8];
};

typedef CombatSharedPathT<CombatCoveredPath> SharedCoveredPath;

void CombatPath_Fail(SharedCoveredPath* path) throw();
void CombatSharedPathT_CombatCoveredPath_dtor(SharedCoveredPath* path) throw();


// Combat path specialised by request and destination type; cancels a running request on destruction.  src: RTTI
template <class Base, class Request, class Destination>
class CombatPathT : public Base
{
public:
    virtual ~CombatPathT()
    {
        if (this->state >= 1 && this->state <= 4)
            CombatPath_Fail(this);
    }

    RefPointer target;  // 0xd0
};

// Orbit path around a location.
class OrbitPath : public CombatPathT<SharedCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>
{
public:
    void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit();
};

// Destructor: cancels the request, drops the target and tears down the shared path.
void OrbitPath::CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit()
{
    this->CombatPathT<SharedCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::~CombatPathT();
    CombatSharedPathT_CombatCoveredPath_dtor(this);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x14120ff90  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (pPtr) {
			pPtr->DecRefCount();
		}
	}

	T* pPtr;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath;

// A combat path (shared covered path, RotatePath request, Location destination): the shared-path base part (torn down by CombatSharedPathT_CombatCoveredPath_dtor)
// up to +0xd0, then the request's reference-counted pointer.
struct CombatPathT
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int hActor;     // 10
	unsigned int eState;   // 14
	uint64_t unk18, RetryTimer, WaitTimer, spPathController, unk38, unk40, spCoveredPath, spCoverLocation;  // 18-57
	uint64_t spCoverSearchResult, spAimController, spSuppressiveFireBehavior, CoverTimer, spPath, spMeetPartnerPath, spPartnerPath, spPartnerFollowPath;  // 58-97
	uint64_t spMovementRequest, PartnerArray_pBuffer, unkA8, unkB0, unkB8, UpdateTimer, unkC8;  // 98-CF
	NiPointer<CombatPathingRequest> m_request;  // D0

	void CombatPathT_dtor_CombatSharedPathT_CombatPathRequestRotatePath_CombatPathDestinationLocation();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatCoveredPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0xd0, then the base part's teardown.
void CombatPathT::CombatPathT_dtor_CombatSharedPathT_CombatPathRequestRotatePath_CombatPathDestinationLocation()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath;
	if (eState - 1 <= 3) {
		CombatPath_Fail();
	}
	m_request.Release();
	CombatSharedPathT_CombatCoveredPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x14120ffe0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x38];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_51[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0xd0)
extern const void* const CombatPathT_vftable_52[];
void CombatPath_Fail(CombatPathT* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_51;
    path->destinationVtable = CombatPathT_vftable_52;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141210040  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (pPtr) {
			pPtr->DecRefCount();
		}
	}

	T* pPtr;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;

// A combat path (shared covered path, Standard request, Location destination): the shared-path base part (torn down by CombatSharedPathT_CombatCoveredPath_dtor)
// up to +0xd0, then the request's reference-counted pointer.
struct CombatPathT
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int hActor;     // 10
	unsigned int eState;   // 14
	uint64_t unk18, RetryTimer, WaitTimer, spPathController, unk38, unk40, spCoveredPath, spCoverLocation;  // 18-57
	uint64_t spCoverSearchResult, spAimController, spSuppressiveFireBehavior, CoverTimer, spPath, spMeetPartnerPath, spPartnerPath, spPartnerFollowPath;  // 58-97
	uint64_t spMovementRequest, PartnerArray_pBuffer, unkA8, unkB0, unkB8, UpdateTimer, unkC8;  // 98-CF
	NiPointer<CombatPathingRequest> m_request;  // D0

	void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatCoveredPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0xd0, then the base part's teardown.
void CombatPathT::CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;
	if (eState - 1 <= 3) {
		CombatPath_Fail();
	}
	m_request.Release();
	CombatSharedPathT_CombatCoveredPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141210090  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x30];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_43[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0xd0)
extern const void* const CombatPathT_vftable_44[];
void CombatPath_Fail(CombatPathT* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_43;
    path->destinationVtable = CombatPathT_vftable_44;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141210140  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
struct CombatPathT;
class CombatPathingRequest;

#pragma pack(push, 1)
struct CombatPathT
{
	void** pVtable;
	char pad08[0xc];
	unsigned int eState;
	char pad18[0xb8];
	CombatPathingRequest* spRequest;
	BSTArrayHeapAllocator kd8;
	unsigned int CostArray_iSize;
	char padec[0x4];
	BSTArrayHeapAllocator kf0;
	unsigned int DestinationArray_iSize;
};
#pragma pack(pop)

class CombatPathingRequest
{

public:
	virtual ~CombatPathingRequest();
	volatile long uiRefCount;
};

extern void* CombatPathT_vftable_61[];
void CombatPath_Fail();
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT*);

void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(CombatPathT* apThis)
{
	apThis->pVtable = CombatPathT_vftable_61;
	if ((apThis->eState - 1) <= 3)
	{
	CombatPath_Fail();
	}
	if (apThis->kf0.data)
	{
	apThis->kf0.Deallocate();
	apThis->DestinationArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->DestinationArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->kf0);
	if (apThis->kd8.data)
	{
	apThis->kd8.Deallocate();
	apThis->CostArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->CostArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->kd8);
	CombatPathingRequest* pd02 = apThis->spRequest;
	if (pd02)
	{
	if (!_InterlockedDecrement(&pd02->uiRefCount))
	{
	delete pd02;
	}
	}
	CombatSharedPathT_CombatCoveredPath_dtor(apThis);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x141210210  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct CombatPathT;
class CombatPathingRequest;

#pragma pack(push, 1)
struct CombatPathT
{
	void** pVtable;
	char pad08[0xc];
	unsigned int eState;
	char pad18[0xb8];
	void** pVtabled0;
	char padd8[0x30];
	BSTArrayHeapAllocator k108;
	unsigned int ReferenceArray_iSize;
	char pad11c[0x4];
	CombatPathingRequest* spRequest;
	BSTArrayHeapAllocator k128;
	unsigned int CostArray_iSize;
};
#pragma pack(pop)

class CombatPathingRequest
{

public:
	virtual ~CombatPathingRequest();
	volatile long uiRefCount;
};

extern void* CombatPathT_vftable_68[];
extern void* CombatPathT_vftable_69[];
void CombatPath_Fail();
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT*);

void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(CombatPathT* apThis)
{
	apThis->pVtable = CombatPathT_vftable_68;
	apThis->pVtabled0 = CombatPathT_vftable_69;
	if ((apThis->eState - 1) <= 3)
	{
	CombatPath_Fail();
	}
	if (apThis->k108.data)
	{
	apThis->k108.Deallocate();
	apThis->ReferenceArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->ReferenceArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k108);
	if (apThis->k128.data)
	{
	apThis->k128.Deallocate();
	apThis->CostArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->CostArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k128);
	CombatPathingRequest* p1202 = apThis->spRequest;
	if (p1202)
	{
	if (!_InterlockedDecrement(&p1202->uiRefCount))
	{
	delete p1202;
	}
	}
	CombatSharedPathT_CombatCoveredPath_dtor(apThis);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x1412102f0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x40];
    CombatPathRefObject* spRequest;
    char GoalData_pSearch[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6B@
extern const void* const CombatPathT_vftable_90[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6BCombatPathDestinationFollowActor@@@ (offset 0x98)
extern const void* const CombatPathT_vftable_91[];
void CombatPath_Fail(CombatPathT* path);
void CombatPathingGoalPolicyFollow_dtor(void* request);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; its scalar deleting destructor is slot 0)
void CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_90;
    path->destinationVtable = CombatPathT_vftable_91;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFollow_dtor(path->GoalData_pSearch);
    if (CombatPathRefObject* shared = path->spRequest) {
        if (_InterlockedDecrement(&shared->refCount) == 0)
            delete shared;
    }
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141210360  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_82[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const CombatPathT_vftable_83[];
void CombatPath_Fail(CombatPathT* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_82;
    path->destinationVtable = CombatPathT_vftable_83;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x1412103c0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (pPtr) {
			pPtr->DecRefCount();
		}
	}

	T* pPtr;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;

// A combat path (shared path, Flight request, Location destination): the shared-path base part (torn down by CombatSharedPathT_CombatPath_dtor_CombatPath)
// up to +0x98, then the request's reference-counted pointer.
struct CombatPathT
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int hActor;     // 10
	unsigned int eState;   // 14
	uint64_t unk18, RetryTimer, WaitTimer, spPathController, unk38, spPath, spMeetPartnerPath, spPartnerPath;  // 18-57
	uint64_t spPartnerFollowPath, spMovementRequest, PartnerArray_pBuffer, unk70, unk78, unk80, UpdateTimer, unk90;  // 58-97
	NiPointer<CombatPathingRequest> m_request;  // 98

	void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatPath_dtor_CombatPath();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0x98, then the base part's teardown.
void CombatPathT::CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;
	if (eState - 1 <= 3) {
		CombatPath_Fail();
	}
	m_request.Release();
	CombatSharedPathT_CombatPath_dtor_CombatPath();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141210410  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x30];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_74[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x98)
extern const void* const CombatPathT_vftable_75[];
void CombatPath_Fail(CombatPathT* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_74;
    path->destinationVtable = CombatPathT_vftable_75;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141210470  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (pPtr) {
			pPtr->DecRefCount();
		}
	}

	T* pPtr;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack;

// A combat path (shared path, FlyingAttack request, None destination): the shared-path base part (torn down by CombatSharedPathT_CombatPath_dtor_CombatPath)
// up to +0x98, then the request's reference-counted pointer.
struct CombatPathT
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int hActor;     // 10
	unsigned int eState;   // 14
	uint64_t unk18, RetryTimer, WaitTimer, spPathController, unk38, spPath, spMeetPartnerPath, spPartnerPath;  // 18-57
	uint64_t spPartnerFollowPath, spMovementRequest, PartnerArray_pBuffer, unk70, unk78, unk80, UpdateTimer, unk90;  // 58-97
	NiPointer<CombatPathingRequest> m_request;  // 98

	void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatPath_dtor_CombatPath();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0x98, then the base part's teardown.
void CombatPathT::CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack;
	if (eState - 1 <= 3) {
		CombatPath_Fail();
	}
	m_request.Release();
	CombatSharedPathT_CombatPath_dtor_CombatPath();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x1412104c0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (pPtr) {
			pPtr->DecRefCount();
		}
	}

	T* pPtr;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The Hover request's array (an array of 0x50-byte elements; the stand-in holds only its data pointer); its teardown is BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor.
struct HoverPointArray
{
	uint64_t unk00;  // 00

	void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;

// A combat path (shared path, Hover request, None destination): the shared-path base part (torn down by CombatSharedPathT_CombatPath_dtor_CombatPath)
// up to +0x98, then the request's reference-counted pointer and the member at +0xa0.
struct CombatPathT
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int hActor;     // 10
	unsigned int eState;   // 14
	uint64_t unk18, RetryTimer, WaitTimer, spPathController, unk38, spPath, spMeetPartnerPath, spPartnerPath;  // 18-57
	uint64_t spPartnerFollowPath, spMovementRequest, PartnerArray_pBuffer, unk70, unk78, unk80, UpdateTimer, unk90;  // 58-97
	NiPointer<CombatPathingRequest> m_request;  // 98
	HoverPointArray DestinationArray_pBuffer;  // A0

	void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatPath_dtor_CombatPath();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the member at +0xa0,
// releases the pointer at +0x98, then the base part's teardown.
void CombatPathT::CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;
	if (eState - 1 <= 3) {
		CombatPath_Fail();
	}
	DestinationArray_pBuffer.BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor();
	m_request.Release();
	CombatSharedPathT_CombatPath_dtor_CombatPath();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x141210520  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (pPtr) {
			pPtr->DecRefCount();
		}
	}

	T* pPtr;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestLanding, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestLanding;

// A combat path (shared path, Landing request, Location destination): the shared-path base part (torn down by CombatSharedPathT_CombatPath_dtor_CombatPath)
// up to +0x98, then the request's reference-counted pointer.
struct CombatPathT
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int hActor;     // 10
	unsigned int eState;   // 14
	uint64_t unk18, RetryTimer, WaitTimer, spPathController, unk38, spPath, spMeetPartnerPath, spPartnerPath;  // 18-57
	uint64_t spPartnerFollowPath, spMovementRequest, PartnerArray_pBuffer, unk70, unk78, unk80, UpdateTimer, unk90;  // 58-97
	NiPointer<CombatPathingRequest> m_request;  // 98

	void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatPath_dtor_CombatPath();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0x98, then the base part's teardown.
void CombatPathT::CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestLanding;
	if (eState - 1 <= 3) {
		CombatPath_Fail();
	}
	m_request.Release();
	CombatSharedPathT_CombatPath_dtor_CombatPath();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x141210570  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal {
struct CombatPathT;
class CombatPathingRequest;

struct CombatPathT
{
	void** pVtable;
	char pad08[0xc];
	unsigned int eState;
	char pad18[0x80];
	CombatPathingRequest* spRequest;
	BSTArrayHeapAllocator ka0;
	unsigned int DestinationArray_iSize;
};

class CombatPathingRequest
{

public:
	virtual ~CombatPathingRequest();
	volatile long uiRefCount;
};

extern void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations[];
void CombatPath_Fail();
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT*);

void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal(CombatPathT* apThis)
{
	apThis->pVtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
	if ((apThis->eState - 1) <= 3)
	{
	CombatPath_Fail();
	}
	if (apThis->ka0.data)
	{
	apThis->ka0.Deallocate();
	apThis->DestinationArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->DestinationArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->ka0);
	CombatPathingRequest* p982 = apThis->spRequest;
	if (p982)
	{
	if (!_InterlockedDecrement(&p982->uiRefCount))
	{
	delete p982;
	}
	}
	CombatSharedPathT_CombatPath_dtor_CombatPath(apThis);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal

// @f4 0x141210600  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern const unsigned char CombatPathT_vftable_57[];
extern const unsigned char CombatPathT_vftable_58[];

struct CombatPathT;

// CombatSharedPathT<CombatPath>::~CombatSharedPathT  // src: PDB 1.10.155
extern __int64 CombatSharedPathT_CombatPath_dtor_CombatPath(__int64);
// CombatPath::Fail  // src: PDB 1.10.155
extern void CombatPath_Fail(CombatPathT* self);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
extern void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PDB 1.10.155
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSIntrusiveRefCounted: intrusive count at +8  // src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    virtual ~BSIntrusiveRefCounted() {}
    long uiRefCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestMultiGoal,CombatPathDestinationRefs>  // src: PDB 1.10.155
struct CombatPathT
{
    const unsigned char* vftable_MultiGoal; // +0x00
    char pad08[0x14 - 0x08];
    unsigned int eState;                    // +0x14
    char pad18[0x98 - 0x18];
    const unsigned char* vftable_DestRefs;  // +0x98
    char padA0[0xd0 - 0xa0];
    BSTArrayHeapAllocator ReferenceArray_allocator; // +0xd0: data, capacity
    BSTArrayBase ReferenceArray_base;               // +0xe0: size
    char padE4[0xe8 - 0xe4];
    BSIntrusiveRefCounted* spRequest;               // +0xe8
};

// CombatPathT<...>::~CombatPathT  // src: PDB 1.10.155
void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(CombatPathT* this_)
{
    this_->vftable_MultiGoal = CombatPathT_vftable_57;
    this_->vftable_DestRefs = CombatPathT_vftable_58;

    if ((this_->eState - 1) <= 3)
        CombatPath_Fail(this_);

    if (this_->ReferenceArray_allocator.data != nullptr)
    {
        this_->ReferenceArray_allocator.Deallocate();
        this_->ReferenceArray_base.size = 0;
    }
    BSTArrayBase_dtor(&this_->ReferenceArray_base);
    BSTArrayHeapAllocator_dtor(&this_->ReferenceArray_allocator);

    BSIntrusiveRefCounted* request = this_->spRequest;
    if (request != nullptr && _InterlockedDecrement(&request->uiRefCount) == 0)
        delete request;

    CombatSharedPathT_CombatPath_dtor_CombatPath((__int64)this_);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x1412106a0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (pPtr) {
			pPtr->DecRefCount();
		}
	}

	T* pPtr;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestOrbit, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestOrbit;

// A combat path (shared path, Orbit request, Location destination): the shared-path base part (torn down by CombatSharedPathT_CombatPath_dtor_CombatPath)
// up to +0x98, then the request's reference-counted pointer.
struct CombatPathT
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int hActor;     // 10
	unsigned int eState;   // 14
	uint64_t unk18, RetryTimer, WaitTimer, spPathController, unk38, spPath, spMeetPartnerPath, spPartnerPath;  // 18-57
	uint64_t spPartnerFollowPath, spMovementRequest, PartnerArray_pBuffer, unk70, unk78, unk80, UpdateTimer, unk90;  // 58-97
	NiPointer<CombatPathingRequest> m_request;  // 98

	void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatPath_dtor_CombatPath();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0x98, then the base part's teardown.
void CombatPathT::CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestOrbit;
	if (eState - 1 <= 3) {
		CombatPath_Fail();
	}
	m_request.Release();
	CombatSharedPathT_CombatPath_dtor_CombatPath();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x1412106f0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
class SharedRotatePathToLocation;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();

    volatile long referenceCount;
};

extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath[];

void CombatPath_Fail(SharedRotatePathToLocation* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(SharedRotatePathToLocation* path);

// src: RTTI (the derived path dispatch table) and the release of its resource before base destruction.
void DestroySharedRotatePathToLocation(SharedRotatePathToLocation* path)
{
    unsigned char* storage = reinterpret_cast<unsigned char*>(path);
    *reinterpret_cast<const void* const**>(storage) = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath;

    const uint32_t state = *reinterpret_cast<const uint32_t*>(storage + 0x14);
    if (state - 1 <= 3) {
        CombatPath_Fail(path);
    }

    CombatPathingRequest* resource = *reinterpret_cast<CombatPathingRequest**>(storage + 0x98);
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        delete resource;
    }
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x141210740  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_49[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const CombatPathT_vftable_50[];
void CombatPath_Fail(CombatPathT* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_49;
    path->destinationVtable = CombatPathT_vftable_50;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x1412107a0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStandard {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (pPtr) {
			pPtr->DecRefCount();
		}
	}

	T* pPtr;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;

// A combat path (shared path, Standard request, Location destination): the shared-path base part (torn down by CombatSharedPathT_CombatPath_dtor_CombatPath)
// up to +0x98, then the request's reference-counted pointer.
struct CombatPathT
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int hActor;     // 10
	unsigned int eState;   // 14
	uint64_t unk18, RetryTimer, WaitTimer, spPathController, unk38, spPath, spMeetPartnerPath, spPartnerPath;  // 18-57
	uint64_t spPartnerFollowPath, spMovementRequest, PartnerArray_pBuffer, unk70, unk78, unk80, UpdateTimer, unk90;  // 58-97
	NiPointer<CombatPathingRequest> m_request;  // 98

	void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStandard();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatPath_dtor_CombatPath();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0x98, then the base part's teardown.
void CombatPathT::CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStandard()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;
	if (eState - 1 <= 3) {
		CombatPath_Fail();
	}
	m_request.Release();
	CombatSharedPathT_CombatPath_dtor_CombatPath();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStandard

// @f4 0x1412107f0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x30];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_41[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x98)
extern const void* const CombatPathT_vftable_42[];
void CombatPath_Fail(CombatPathT* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_41;
    path->destinationVtable = CombatPathT_vftable_42;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141210850  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (pPtr) {
			pPtr->DecRefCount();
		}
	}

	T* pPtr;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath;

// A combat path (shared path, StraightPath request, Location destination): the shared-path base part (torn down by CombatSharedPathT_CombatPath_dtor_CombatPath)
// up to +0x98, then the request's reference-counted pointer.
struct CombatPathT
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int hActor;     // 10
	unsigned int eState;   // 14
	uint64_t unk18, RetryTimer, WaitTimer, spPathController, unk38, spPath, spMeetPartnerPath, spPartnerPath;  // 18-57
	uint64_t spPartnerFollowPath, spMovementRequest, PartnerArray_pBuffer, unk70, unk78, unk80, UpdateTimer, unk90;  // 58-97
	NiPointer<CombatPathingRequest> m_request;  // 98

	void CombatPathT_dtor_CombatSharedPathT_CombatPathRequestStraightPath_CombatPathDestinationLocation();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatPath_dtor_CombatPath();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0x98, then the base part's teardown.
void CombatPathT::CombatPathT_dtor_CombatSharedPathT_CombatPathRequestStraightPath_CombatPathDestinationLocation()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath;
	if (eState - 1 <= 3) {
		CombatPath_Fail();
	}
	m_request.Release();
	CombatSharedPathT_CombatPath_dtor_CombatPath();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x1412108a0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
struct CombatPathT;
class CombatPathingRequest;

#pragma pack(push, 1)
struct CombatPathT
{
	void** pVtable;
	char pad08[0xc];
	unsigned int eState;
	char pad18[0x80];
	CombatPathingRequest* spRequest;
	BSTArrayHeapAllocator ka0;
	unsigned int CostArray_iSize;
	char padb4[0x4];
	BSTArrayHeapAllocator kb8;
	unsigned int DestinationArray_iSize;
};
#pragma pack(pop)

class CombatPathingRequest
{

public:
	virtual ~CombatPathingRequest();
	volatile long uiRefCount;
};

extern void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations[];
void CombatPath_Fail();
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT*);

void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(CombatPathT* apThis)
{
	apThis->pVtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations;
	if ((apThis->eState - 1) <= 3)
	{
	CombatPath_Fail();
	}
	if (apThis->kb8.data)
	{
	apThis->kb8.Deallocate();
	apThis->DestinationArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->DestinationArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->kb8);
	if (apThis->ka0.data)
	{
	apThis->ka0.Deallocate();
	apThis->CostArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->CostArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->ka0);
	CombatPathingRequest* p982 = apThis->spRequest;
	if (p982)
	{
	if (!_InterlockedDecrement(&p982->uiRefCount))
	{
	delete p982;
	}
	}
	CombatSharedPathT_CombatPath_dtor_CombatPath(apThis);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x141210970  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct CombatPathT;
class CombatPathingRequest;

struct CombatPathT
{
	void** pVtable;
	char pad08[0xc];
	unsigned int eState;
	char pad18[0x80];
	void** pVtable98;
	char pada0[0x30];
	BSTArrayHeapAllocator kd0;
	unsigned int ReferenceArray_iSize;
	char pade4[0x4];
	CombatPathingRequest* spRequest;
	BSTArrayHeapAllocator kf0;
	unsigned int CostArray_iSize;
};

class CombatPathingRequest
{

public:
	virtual ~CombatPathingRequest();
	volatile long uiRefCount;
};

extern void* CombatPathT_vftable_66[];
extern void* CombatPathT_vftable_67[];
void CombatPath_Fail();
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT*);

void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(CombatPathT* apThis)
{
	apThis->pVtable = CombatPathT_vftable_66;
	apThis->pVtable98 = CombatPathT_vftable_67;
	if ((apThis->eState - 1) <= 3)
	{
	CombatPath_Fail();
	}
	if (apThis->kd0.data)
	{
	apThis->kd0.Deallocate();
	apThis->ReferenceArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->ReferenceArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->kd0);
	if (apThis->kf0.data)
	{
	apThis->kf0.Deallocate();
	apThis->CostArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->CostArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->kf0);
	CombatPathingRequest* pe82 = apThis->spRequest;
	if (pe82)
	{
	if (!_InterlockedDecrement(&pe82->uiRefCount))
	{
	delete pe82;
	}
	}
	CombatSharedPathT_CombatPath_dtor_CombatPath(apThis);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141210a50  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x40];
    CombatPathRefObject* spRequest;
    char GoalData_pSearch[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6B@
extern const void* const CombatPathT_vftable_88[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6BCombatPathDestinationFollowActor@@@ (offset 0x78)
extern const void* const CombatPathT_vftable_89[];
void CombatPath_Fail(CombatPathT* path);
void CombatPathingGoalPolicyFollow_dtor(void* request);
void CombatCoveredPath_dtor(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_88;
    path->destinationVtable = CombatPathT_vftable_89;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFollow_dtor(path->GoalData_pSearch);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141210ac0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
// CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x38];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_80[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x78)
extern const void* const CombatPathT_vftable_81[];
void CombatPath_Fail(CombatPathT* path);
void CombatCoveredPath_dtor(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_CoveredPath_RequestFlight_DestinationActor_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_80;
    path->destinationVtable = CombatPathT_vftable_81;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141210b20  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatCoveredPath;
struct CombatPath;
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct CombatPathingRequest {
    virtual ~CombatPathingRequest();  // scalar deleting destructor
    volatile long uiRefCount;  // 08
};

struct CombatPathT {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t eState;              // 14
    char pad18[0x60];
    CombatPathingRequest* spRequest;   // 78

    void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation();
};
// Stop the path while it is pending or running.
void CombatPath_Fail(CombatPath* path);
// Base class destructor.
void CombatCoveredPath_dtor(CombatCoveredPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPathT::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation()
{
    vftable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation;
    if (eState >= 1 && eState <= 4)
    {
        CombatPath_Fail(reinterpret_cast<CombatPath*>(this));
    }
    CombatPathingRequest* object = spRequest;
    if (object != NULL && _InterlockedDecrement(&object->uiRefCount) == 0)
    {
        delete object;
    }
    CombatCoveredPath_dtor(reinterpret_cast<CombatCoveredPath*>(this));
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141210b70  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct CombatPathingRequest
{
    virtual ~CombatPathingRequest();
    long uiRefCount;
};

struct CombatPath
{
    const void* vtable;
    uint8_t pathStateData[12];
    uint32_t eState;
    uint8_t pathRequestData[0x60];
    const void* destinationVtable;
    uint8_t destinationData[0x30];
    CombatPathingRequest* spRequest;
};

extern const char CombatPathT_vftable_72;
extern const char CombatPathT_vftable_73;
void CombatPath_Fail(CombatPath* path);
void CombatCoveredPath_dtor(CombatPath* path);

void CombatPathT_dtor_CombatPathRequestFlight_CombatPathDestinationRef(CombatPath* path)
{
    path->vtable = &CombatPathT_vftable_72;
    path->destinationVtable = &CombatPathT_vftable_73;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);

    CombatPathingRequest* data = path->spRequest;
    if (data && !_InterlockedDecrement(&data->uiRefCount))
        delete data;

    return CombatCoveredPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141210bd0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatCoveredPath;
struct CombatPath;
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct CombatPathingRequest {
    virtual ~CombatPathingRequest();  // scalar deleting destructor
    volatile long uiRefCount;  // 08
};

struct CombatPathT {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t eState;              // 14
    char pad18[0x60];
    CombatPathingRequest* spRequest;   // 78

    void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone();
};
// Stop the path while it is pending or running.
void CombatPath_Fail(CombatPath* path);
// Base class destructor.
void CombatCoveredPath_dtor(CombatCoveredPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPathT::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone()
{
    vftable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
    if (eState >= 1 && eState <= 4)
    {
        CombatPath_Fail(reinterpret_cast<CombatPath*>(this));
    }
    CombatPathingRequest* object = spRequest;
    if (object != NULL && _InterlockedDecrement(&object->uiRefCount) == 0)
    {
        delete object;
    }
    CombatCoveredPath_dtor(reinterpret_cast<CombatCoveredPath*>(this));
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x141210c20  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (pPtr) {
			pPtr->DecRefCount();
		}
	}

	T* pPtr;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The base part's class: only its virtual destructor is used here.
class CombatCoveredPath
{
public:
	virtual ~CombatCoveredPath();
};

// The Hover request's array (an array of 0x50-byte elements; the stand-in holds only its data pointer); its teardown is BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor.
struct HoverPointArray
{
	uint64_t unk00;  // 00

	void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone;

// A combat path (covered path, Hover request, None destination): the CombatCoveredPath base part (destroyed by ~CombatCoveredPath)
// up to +0x78, then the request's reference-counted pointer and the member at +0x80.
struct CombatPathT
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int hActor;     // 10
	unsigned int eState;   // 14
	uint64_t unk18, RetryTimer, WaitTimer, spPathController, unk38, unk40, spCoveredPath, spCoverLocation;  // 18-57
	uint64_t spCoverSearchResult, spAimController, spSuppressiveFireBehavior, CoverTimer;  // 58-77
	NiPointer<CombatPathingRequest> m_request;  // 78
	HoverPointArray DestinationArray_pBuffer;  // 80

	void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone();
	void CombatPath_Fail();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the member at +0x80,
// releases the pointer at +0x78, then the base part's teardown.
void CombatPathT::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone()
{
	m_vtable = &CombatPathT_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone;
	if (eState - 1 <= 3) {
		CombatPath_Fail();
	}
	DestinationArray_pBuffer.BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor();
	m_request.Release();
	reinterpret_cast<CombatCoveredPath*>(this)->CombatCoveredPath::~CombatCoveredPath();
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x141210c80  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatCoveredPath;
struct CombatPath;
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct CombatPathingRequest {
    virtual ~CombatPathingRequest();  // scalar deleting destructor
    volatile long uiRefCount;  // 08
};

struct CombatPathT {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t eState;              // 14
    char pad18[0x60];
    CombatPathingRequest* spRequest;   // 78

    void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation();
};
// Stop the path while it is pending or running.
void CombatPath_Fail(CombatPath* path);
// Base class destructor.
void CombatCoveredPath_dtor(CombatCoveredPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPathT::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation()
{
    vftable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation;
    if (eState >= 1 && eState <= 4)
    {
        CombatPath_Fail(reinterpret_cast<CombatPath*>(this));
    }
    CombatPathingRequest* object = spRequest;
    if (object != NULL && _InterlockedDecrement(&object->uiRefCount) == 0)
    {
        delete object;
    }
    CombatCoveredPath_dtor(reinterpret_cast<CombatCoveredPath*>(this));
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x141210cd0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct CombatPathT;
struct CombatPathingRequest;

struct CombatPathT
{
    void* m0; // +0x0
    uint8_t pad8[0xc];
    int eState; // +0x14
    uint8_t pad18[0x60];
    CombatPathingRequest* spRequest; // +0x78
    void* DestinationArray_pBuffer; // +0x80
    uint8_t pad88[0x8];
    int DestinationArray_iSize; // +0x90
};

struct CombatPathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern unsigned char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations[];
void CombatCoveredPath_dtor(void*);
void* CombatPath_Fail(CombatPathT*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(CombatPathT* apArg1)
{
    apArg1->m0 = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
    if (((unsigned int)(apArg1->eState - 1)) <= 3)
    {
        CombatPath_Fail(apArg1);
    }
    if (apArg1->DestinationArray_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->DestinationArray_pBuffer);
        apArg1->DestinationArray_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->DestinationArray_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->DestinationArray_pBuffer);
    if (apArg1->spRequest != 0)
    {
        CombatPathingRequest* value5 = apArg1->spRequest;
        if (_InterlockedDecrement((long*)&apArg1->spRequest->uiRefCount) == 0)
        {
            value5->vf0(1);
        }
    }
    CombatCoveredPath_dtor(apArg1);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141210d60  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct CombatPathT;
struct CombatPathingRequest;

struct CombatPathT
{
    void* m0; // +0x0
    uint8_t pad8[0xc];
    int eState; // +0x14
    uint8_t pad18[0x60];
    void* m78; // +0x78
    uint8_t pad80[0x30];
    void* ReferenceArray_pBuffer; // +0xb0
    uint8_t padb8[0x8];
    int ReferenceArray_iSize; // +0xc0
    uint8_t padc4[0x4];
    CombatPathingRequest* spRequest; // +0xc8
};

struct CombatPathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern unsigned char CombatPathT_vftable_55[];
extern unsigned char CombatPathT_vftable_56[];
void CombatCoveredPath_dtor(void*);
void* CombatPath_Fail(CombatPathT*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(CombatPathT* apArg1)
{
    apArg1->m0 = CombatPathT_vftable_55;
    apArg1->m78 = CombatPathT_vftable_56;
    if (((unsigned int)(apArg1->eState - 1)) <= 3)
    {
        CombatPath_Fail(apArg1);
    }
    if (apArg1->ReferenceArray_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->ReferenceArray_pBuffer);
        apArg1->ReferenceArray_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->ReferenceArray_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->ReferenceArray_pBuffer);
    if (apArg1->spRequest != 0)
    {
        CombatPathingRequest* value5 = apArg1->spRequest;
        if (_InterlockedDecrement((long*)&apArg1->spRequest->uiRefCount) == 0)
        {
            value5->vf0(1);
        }
    }
    CombatCoveredPath_dtor(apArg1);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141210e00  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatCoveredPath;
struct CombatPath;
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct CombatPathingRequest {
    virtual ~CombatPathingRequest();  // scalar deleting destructor
    volatile long uiRefCount;  // 08
};

struct CombatPathT {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t eState;              // 14
    char pad18[0x60];
    CombatPathingRequest* spRequest;   // 78

    void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation();
};
// Stop the path while it is pending or running.
void CombatPath_Fail(CombatPath* path);
// Base class destructor.
void CombatCoveredPath_dtor(CombatCoveredPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPathT::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation()
{
    vftable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation;
    if (eState >= 1 && eState <= 4)
    {
        CombatPath_Fail(reinterpret_cast<CombatPath*>(this));
    }
    CombatPathingRequest* object = spRequest;
    if (object != NULL && _InterlockedDecrement(&object->uiRefCount) == 0)
    {
        delete object;
    }
    CombatCoveredPath_dtor(reinterpret_cast<CombatCoveredPath*>(this));
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x141210e50  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatCoveredPath;
struct CombatPath;
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct CombatPathingRequest {
    virtual ~CombatPathingRequest();  // scalar deleting destructor
    volatile long uiRefCount;  // 08
};

struct CombatPathT {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t eState;              // 14
    char pad18[0x60];
    CombatPathingRequest* spRequest;   // 78

    void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation();
};
// Stop the path while it is pending or running.
void CombatPath_Fail(CombatPath* path);
// Base class destructor.
void CombatCoveredPath_dtor(CombatCoveredPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPathT::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation()
{
    vftable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation;
    if (eState >= 1 && eState <= 4)
    {
        CombatPath_Fail(reinterpret_cast<CombatPath*>(this));
    }
    CombatPathingRequest* object = spRequest;
    if (object != NULL && _InterlockedDecrement(&object->uiRefCount) == 0)
    {
        delete object;
    }
    CombatCoveredPath_dtor(reinterpret_cast<CombatCoveredPath*>(this));
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x141210ea0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
// CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x38];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_47[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x78)
extern const void* const CombatPathT_vftable_48[];
void CombatPath_Fail(CombatPathT* path);
void CombatCoveredPath_dtor(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_CoveredPath_RequestStandard_DestinationActor_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_47;
    path->destinationVtable = CombatPathT_vftable_48;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141210f00  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatCoveredPath;
struct CombatPath;
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct CombatPathingRequest {
    virtual ~CombatPathingRequest();  // scalar deleting destructor
    volatile long uiRefCount;  // 08
};

struct CombatPathT {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t eState;              // 14
    char pad18[0x60];
    CombatPathingRequest* spRequest;   // 78

    void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation();
};
// Stop the path while it is pending or running.
void CombatPath_Fail(CombatPath* path);
// Base class destructor.
void CombatCoveredPath_dtor(CombatCoveredPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPathT::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation()
{
    vftable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;
    if (eState >= 1 && eState <= 4)
    {
        CombatPath_Fail(reinterpret_cast<CombatPath*>(this));
    }
    CombatPathingRequest* object = spRequest;
    if (object != NULL && _InterlockedDecrement(&object->uiRefCount) == 0)
    {
        delete object;
    }
    CombatCoveredPath_dtor(reinterpret_cast<CombatCoveredPath*>(this));
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141210f50  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern const void* const CombatPathT_vftable_39[];
extern const void* const CombatPathT_vftable_40[];

struct CombatPathingRequest
{
    virtual ~CombatPathingRequest();
    volatile long uiRefCount;
};

struct CombatCoveredPath
{
    const void* const* dispatch;
    uint64_t field08;
    uint32_t hActor_iBits;
    uint32_t eState;
    uint64_t field18;
    uint64_t RetryTimer;
    uint64_t WaitTimer;
    uint64_t spPathController_m_pObject;
    uint64_t field38;
    uint64_t field40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t CoverTimer;
    const void* const* requestDispatch;
    uint64_t field80;
    uint64_t field88;
    uint64_t Destination_pSpace;
    uint64_t field98;
    uint64_t fielda0;
    uint64_t fielda8;
    CombatPathingRequest* spRequest;
};

void CombatPath_Fail(CombatCoveredPath* path);
void CombatCoveredPath_dtor(CombatCoveredPath* path);

void CombatPathT_dtor_CombatPathRequestStandard_CombatPathDestinationRef(CombatCoveredPath* path)
{
    path->dispatch = CombatPathT_vftable_39;
    path->requestDispatch = CombatPathT_vftable_40;
    if (path->eState - 1u <= 3u)
        CombatPath_Fail(path);

    CombatPathingRequest* destination = path->spRequest;
    if (destination && !_InterlockedDecrement(&destination->uiRefCount))
        delete destination;

    CombatCoveredPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141210fb0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    long uiRefCount;  // 08
};

struct CombatPathT
{
    const void* const* vtable;   // 00
    uint32_t m_uiRefCount;           // 08
    uint32_t unk0C;              // 0C
    uint32_t hActor;              // 10
    int32_t eState;               // 14
    uint8_t unk18[0x60];         // 18
    CombatPathingRequest* spRequest;      // 78

    bool IsInProgress() const { return eState >= 1 && eState <= 4; }
    void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation();
};

extern const void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation[];

void CombatPath_Fail(CombatPathT* path);
void CombatCoveredPath_dtor(CombatPathT* path);

// Destroys the path: stops it while it is still in progress, releases the request, then runs the base teardown.
void CombatPathT::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation()
{
    vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation;
    if (IsInProgress())
        CombatPath_Fail(this);
    CombatPathingRequest* current = spRequest;
    if (current && _InterlockedDecrement(&current->uiRefCount) == 0)
        delete current;
    CombatCoveredPath_dtor(this);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x141211000  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
struct CombatPathT;
struct CombatPathingRequest;

struct CombatPathT
{
    void* m0; // +0x0
    uint8_t pad8[0xc];
    int eState; // +0x14
    uint8_t pad18[0x60];
    CombatPathingRequest* spRequest; // +0x78
    void* CostArray_pBuffer; // +0x80
    uint8_t pad88[0x8];
    int CostArray_iSize; // +0x90
    uint8_t pad94[0x4];
    void* DestinationArray_pBuffer; // +0x98
    uint8_t pada0[0x8];
    int DestinationArray_iSize; // +0xa8
};

struct CombatPathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern unsigned char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations[];
void CombatCoveredPath_dtor(void*);
void* CombatPath_Fail(CombatPathT*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(CombatPathT* apArg1)
{
    apArg1->m0 = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations;
    if (((unsigned int)(apArg1->eState - 1)) <= 3)
    {
        CombatPath_Fail(apArg1);
    }
    if (apArg1->DestinationArray_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->DestinationArray_pBuffer);
        apArg1->DestinationArray_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->DestinationArray_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->DestinationArray_pBuffer);
    if (apArg1->CostArray_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->CostArray_pBuffer);
        apArg1->CostArray_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->CostArray_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->CostArray_pBuffer);
    if (apArg1->spRequest != 0)
    {
        CombatPathingRequest* value8 = apArg1->spRequest;
        if (_InterlockedDecrement((long*)&apArg1->spRequest->uiRefCount) == 0)
        {
            value8->vf0(1);
        }
    }
    CombatCoveredPath_dtor(apArg1);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x1412110d0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct CombatPathT;
struct CombatPathingRequest;

struct CombatPathT
{
    void* m0; // +0x0
    uint8_t pad8[0xc];
    int eState; // +0x14
    uint8_t pad18[0x60];
    void* m78; // +0x78
    uint8_t pad80[0x30];
    void* ReferenceArray_pBuffer; // +0xb0
    uint8_t padb8[0x8];
    int ReferenceArray_iSize; // +0xc0
    uint8_t padc4[0x4];
    CombatPathingRequest* spRequest; // +0xc8
    void* CostArray_pBuffer; // +0xd0
    uint8_t padd8[0x8];
    int CostArray_iSize; // +0xe0
};

struct CombatPathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern unsigned char CombatPathT_vftable_64[];
extern unsigned char CombatPathT_vftable_65[];
void CombatCoveredPath_dtor(void*);
void* CombatPath_Fail(CombatPathT*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

// CombatPathT<CombatCoveredPath,CombatPathRequestWeightedMultiGoal,CombatPathDestinationRefs>::~CombatPathT<CombatCoveredPath,CombatPathRequestWeightedMultiGoal,C in the 2019 PC symbols; placeholder name kept (template: CombatPathT<CombatCoveredPath,CombatPathRequestWeightedMultiGoal,CombatPathDestinationRefs>::~CombatPathT<Comb)
void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(CombatPathT* apArg1)
{
    apArg1->m0 = CombatPathT_vftable_64;
    apArg1->m78 = CombatPathT_vftable_65;
    if (((unsigned int)(apArg1->eState - 1)) <= 3)
    {
        CombatPath_Fail(apArg1);
    }
    if (apArg1->ReferenceArray_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->ReferenceArray_pBuffer);
        apArg1->ReferenceArray_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->ReferenceArray_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->ReferenceArray_pBuffer);
    if (apArg1->CostArray_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->CostArray_pBuffer);
        apArg1->CostArray_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->CostArray_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->CostArray_pBuffer);
    if (apArg1->spRequest != 0)
    {
        CombatPathingRequest* value8 = apArg1->spRequest;
        if (_InterlockedDecrement((long*)&apArg1->spRequest->uiRefCount) == 0)
        {
            value8->vf0(1);
        }
    }
    CombatCoveredPath_dtor(apArg1);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x1412111a0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x40];
    CombatPathRefObject* spRequest;
    char GoalData_pSearch[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6B@
extern const void* const CombatPathT_vftable_86[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6BCombatPathDestinationFollowActor@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_87[];
void CombatPath_Fail(CombatPathT* path);
void CombatPathingGoalPolicyFollow_dtor(void* request);
void CombatPath_dtor(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_86;
    path->destinationVtable = CombatPathT_vftable_87;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFollow_dtor(path->GoalData_pSearch);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141211210  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
// CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x38];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_78[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_79[];
void CombatPath_Fail(CombatPathT* path);
void CombatPath_dtor(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_Path_RequestFlight_DestinationActor_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_78;
    path->destinationVtable = CombatPathT_vftable_79;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141211270  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern char CombatPathT_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;

void CombatPath_Fail(void* object);
void* CombatPath_dtor(void* object);

struct CombatPathingRequest {
    virtual ~CombatPathingRequest();
    long uiRefCount;
};

struct CombatPathT {
    void* vtable;
    uint64_t field_08;
    uint32_t hActor;
    int32_t eState;
    uint64_t field_18;
    uint64_t RetryTimer;
    uint64_t WaitTimer;
    uint64_t spPathController;
    uint64_t field_38;
    CombatPathingRequest* spRequest;
};

// Restores the vtable, releases the state owned by the path, then runs the base destructor.
void* CombatPathT_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(CombatPathT* object)
{
    object->vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;

    if (object->eState >= 1 && object->eState <= 4)
    {
        CombatPath_Fail(object);
    }

    CombatPathingRequest* shared = object->spRequest;
    if (shared)
    {
        if (_InterlockedDecrement(&shared->uiRefCount) == 0)
        {
            delete shared;
        }
    }

    return CombatPath_dtor(object);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x1412112c0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
// CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x30];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_70[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_71[];
void CombatPath_Fail(CombatPathT* path);
void CombatPath_dtor(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_Path_RequestFlight_DestinationRef_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_70;
    path->destinationVtable = CombatPathT_vftable_71;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141211370  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
class CombatPath;
void CombatPath_dtor(CombatPath* path) throw();
void CombatPath_Fail(CombatPath* path) throw();

// The base of the combat paths.  src: RTTI
// Its own destructor is out of line in the game; here it is the one call.
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath() throw() { CombatPath_dtor(this); }

    uint64_t unk08;
    uint32_t hActor_iBits;
    uint32_t state;
    uint64_t unk18;
    uint64_t RetryTimer;
    uint64_t WaitTimer;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
};

// A shared object: its reference count follows the vtable and its first virtual function destroys it.
class CombatPathingRequest {
public:
    virtual void Destroy(uint32_t flags) throw();

    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            Destroy(1);
        }
    }

    volatile long refCount;
};

// A counted reference to a shared object.
struct SharedPointer {
    ~SharedPointer() throw()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    CombatPathingRequest* object;
};

struct PathDestination;
void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(PathDestination* destination) throw();

// The destination data of a path, destroyed by BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor.
struct PathDestination {
    ~PathDestination() throw() { BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(this); }

    uint64_t pBuffer;
};

class CombatPathRequestHover;

// A combat path of one request and destination kind.  src: RTTI
template <class Path, class Request, class Destination>
class CombatPathT : public Path {
public:
    virtual ~CombatPathT() throw();

    SharedPointer spRequest;
    PathDestination DestinationArray_pBuffer;
};

// Stops a path that is still in one of its four active states before its members and base are destroyed.
// src: RTTI (the vtable this destructor installs)
template <class Path, class Request, class Destination>
CombatPathT<Path, Request, Destination>::~CombatPathT() throw()
{
    if (this->state >= 1 && this->state <= 4) {
        CombatPath_Fail(this);
    }
}

template CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::~CombatPathT();
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x1412113d0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
extern char CombatPathT_vftable_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation;

void CombatPath_Fail(void* object);
void* CombatPath_dtor(void* object);

struct CombatPathingRequest {
    virtual ~CombatPathingRequest();
    long uiRefCount;
};

struct CombatPathT {
    void* vtable;
    uint64_t field_08;
    uint32_t hActor;
    int32_t eState;
    uint64_t field_18;
    uint64_t RetryTimer;
    uint64_t WaitTimer;
    uint64_t spPathController;
    uint64_t field_38;
    CombatPathingRequest* spRequest;
};

// Restores the vtable, releases the state owned by the path, then runs the base destructor.
void* CombatPathT_dtor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation(CombatPathT* object)
{
    object->vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation;

    if (object->eState >= 1 && object->eState <= 4)
    {
        CombatPath_Fail(object);
    }

    CombatPathingRequest* shared = object->spRequest;
    if (shared)
    {
        if (_InterlockedDecrement(&shared->uiRefCount) == 0)
        {
            delete shared;
        }
    }

    return CombatPath_dtor(object);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x141211420  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct CombatPathT;
class CombatPathingRequest;

#pragma pack(push, 1)
struct CombatPathT
{
	void** pVtable;
	char pad08[0xc];
	unsigned int eState;
	char pad18[0x28];
	CombatPathingRequest* spRequest;
	BSTArrayHeapAllocator k48;
	unsigned int DestinationArray_iSize;
};
#pragma pack(pop)

class CombatPathingRequest
{

public:
	virtual ~CombatPathingRequest();
	volatile long uiRefCount;
};

extern void* CombatPathT_vftable_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations[];
void CombatPath_Fail();
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void CombatPath_dtor(CombatPathT*);

void CombatPathT_dtor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(CombatPathT* apThis)
{
	apThis->pVtable = CombatPathT_vftable_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
	if ((apThis->eState - 1) <= 3)
	{
	CombatPath_Fail();
	}
	if (apThis->k48.data)
	{
	apThis->k48.Deallocate();
	apThis->DestinationArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->DestinationArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k48);
	CombatPathingRequest* p402 = apThis->spRequest;
	if (p402)
	{
	if (!_InterlockedDecrement(&p402->uiRefCount))
	{
	delete p402;
	}
	}
	CombatPath_dtor(apThis);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x1412114a0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct CombatPathT;
class CombatPathingRequest;

#pragma pack(push, 1)
struct CombatPathT
{
	void** pVtable;
	char pad08[0xc];
	unsigned int eState;
	char pad18[0x28];
	void** pVtable40;
	char pad48[0x30];
	BSTArrayHeapAllocator k78;
	unsigned int ReferenceArray_iSize;
	char pad8c[0x4];
	CombatPathingRequest* spRequest;
};
#pragma pack(pop)

class CombatPathingRequest
{

public:
	virtual ~CombatPathingRequest();
	volatile long uiRefCount;
};

extern void* CombatPathT_vftable_53[];
extern void* CombatPathT_vftable_54[];
void CombatPath_Fail();
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void CombatPath_dtor(CombatPathT*);

void CombatPathT_dtor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(CombatPathT* apThis)
{
	apThis->pVtable = CombatPathT_vftable_53;
	apThis->pVtable40 = CombatPathT_vftable_54;
	if ((apThis->eState - 1) <= 3)
	{
	CombatPath_Fail();
	}
	if (apThis->k78.data)
	{
	apThis->k78.Deallocate();
	apThis->ReferenceArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->ReferenceArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k78);
	CombatPathingRequest* p902 = apThis->spRequest;
	if (p902)
	{
	if (!_InterlockedDecrement(&p902->uiRefCount))
	{
	delete p902;
	}
	}
	CombatPath_dtor(apThis);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141211530  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
extern char CombatPathT_vftable_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation;

void CombatPath_Fail(void* object);
void* CombatPath_dtor(void* object);

struct CombatPathingRequest {
    virtual ~CombatPathingRequest();
    long uiRefCount;
};

struct CombatPathT {
    void* vtable;
    uint64_t field_08;
    uint32_t hActor;
    int32_t eState;
    uint64_t field_18;
    uint64_t RetryTimer;
    uint64_t WaitTimer;
    uint64_t spPathController;
    uint64_t field_38;
    CombatPathingRequest* spRequest;
};

// Restores the vtable, releases the state owned by the path, then runs the base destructor.
void* CombatPathT_dtor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(CombatPathT* object)
{
    object->vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation;

    if (object->eState >= 1 && object->eState <= 4)
    {
        CombatPath_Fail(object);
    }

    CombatPathingRequest* sharedObject = object->spRequest;
    if (sharedObject)
    {
        if (_InterlockedDecrement(&sharedObject->uiRefCount) == 0)
        {
            delete sharedObject;
        }
    }

    return CombatPath_dtor(object);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x141211580  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
// CombatPathT_dtor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation: CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>
// destructor body: cancels a path that is still in flight, releases the destination reference and
// runs the CombatPath base teardown.

class CombatPath;

struct CombatPathingRequest
{
    virtual ~CombatPathingRequest();
    long uiRefCount;
};

template <class Base, class Request, class Destination>
class CombatPathT
{
public:
    virtual ~CombatPathT() {}

    void CombatPathT_dtor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation();
    void CombatPath_Fail();
    void CombatPath_dtor();

    unsigned char pad08[0xC];
    unsigned int eState;
    unsigned char pad18[0x28];
    CombatPathingRequest* spRequest;
};

typedef CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation> RotatePath;

template <>
void RotatePath::CombatPathT_dtor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation()
{
    this->RotatePath::~CombatPathT();
    if (eState - 1 <= 3) {
        CombatPath_Fail();
    }
    CombatPathingRequest* ref = spRequest;
    if (ref && _InterlockedDecrement(&ref->uiRefCount) == 0) {
        delete ref;
    }
    CombatPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x1412115d0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
// CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x38];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_45[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_46[];
void CombatPath_Fail(CombatPathT* path);
void CombatPath_dtor(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_Path_RequestStandard_DestinationActor_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_45;
    path->destinationVtable = CombatPathT_vftable_46;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141211630  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern char CombatPathT_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;

void CombatPath_Fail(void* object);
void* CombatPath_dtor(void* object);

struct CombatPathingRequest {
    virtual ~CombatPathingRequest();
    long uiRefCount;
};

struct CombatPathT {
    void* vtable;
    uint64_t field_08;
    uint32_t hActor;
    int32_t eState;
    uint64_t field_18;
    uint64_t RetryTimer;
    uint64_t WaitTimer;
    uint64_t spPathController;
    uint64_t field_38;
    CombatPathingRequest* spRequest;
};

// Restores the vtable, releases the state owned by the path, then runs the base destructor.
void* CombatPathT_dtor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(CombatPathT* object)
{
    object->vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;

    if (object->eState >= 1 && object->eState <= 4)
    {
        CombatPath_Fail(object);
    }

    CombatPathingRequest* shared = object->spRequest;
    if (shared)
    {
        if (_InterlockedDecrement(&shared->uiRefCount) == 0)
        {
            delete shared;
        }
    }

    return CombatPath_dtor(object);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141211680  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
// CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x30];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_37[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_38[];
void CombatPath_Fail(CombatPathT* path);
void CombatPath_dtor(CombatPathT* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_Path_RequestStandard_DestinationRef_Destructor(CombatPathT* path)
{
    path->vtable = CombatPathT_vftable_37;
    path->destinationVtable = CombatPathT_vftable_38;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x1412116e0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
extern char CombatPathT_vftable_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation;

void CombatPath_Fail(void* object);
void* CombatPath_dtor(void* object);

struct CombatPathingRequest {
    virtual ~CombatPathingRequest();
    long uiRefCount;
};

struct CombatPathT {
    void* vtable;
    uint64_t field_08;
    uint32_t hActor;
    int32_t eState;
    uint64_t field_18;
    uint64_t RetryTimer;
    uint64_t WaitTimer;
    uint64_t spPathController;
    uint64_t field_38;
    CombatPathingRequest* spRequest;
};

// Restores the vtable, releases the state owned by the path, then runs the base destructor.
void* CombatPathT_dtor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(CombatPathT* object)
{
    object->vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation;

    if (object->eState >= 1 && object->eState <= 4)
    {
        CombatPath_Fail(object);
    }

    CombatPathingRequest* shared = object->spRequest;
    if (shared)
    {
        if (_InterlockedDecrement(&shared->uiRefCount) == 0)
        {
            delete shared;
        }
    }

    return CombatPath_dtor(object);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x141211730  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
struct CombatPathT;
class CombatPathingRequest;

#pragma pack(push, 1)
struct CombatPathT
{
	void** pVtable;
	char pad08[0xc];
	unsigned int eState;
	char pad18[0x28];
	CombatPathingRequest* spRequest;
	BSTArrayHeapAllocator k48;
	unsigned int CostArray_iSize;
	char pad5c[0x4];
	BSTArrayHeapAllocator k60;
	unsigned int DestinationArray_iSize;
};
#pragma pack(pop)

class CombatPathingRequest
{

public:
	virtual ~CombatPathingRequest();
	volatile long uiRefCount;
};

extern void* CombatPathT_vftable_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations[];
void CombatPath_Fail();
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void CombatPath_dtor(CombatPathT*);

void CombatPathT_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(CombatPathT* apThis)
{
	apThis->pVtable = CombatPathT_vftable_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations;
	if ((apThis->eState - 1) <= 3)
	{
	CombatPath_Fail();
	}
	if (apThis->k60.data)
	{
	apThis->k60.Deallocate();
	apThis->DestinationArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->DestinationArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k60);
	if (apThis->k48.data)
	{
	apThis->k48.Deallocate();
	apThis->CostArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->CostArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k48);
	CombatPathingRequest* p402 = apThis->spRequest;
	if (p402)
	{
	if (!_InterlockedDecrement(&p402->uiRefCount))
	{
	delete p402;
	}
	}
	CombatPath_dtor(apThis);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x1412117e0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct CombatPathT;
class CombatPathingRequest;

#pragma pack(push, 1)
struct CombatPathT
{
	void** pVtable;
	char pad08[0xc];
	unsigned int eState;
	char pad18[0x28];
	void** pVtable40;
	char pad48[0x30];
	BSTArrayHeapAllocator k78;
	unsigned int ReferenceArray_iSize;
	char pad8c[0x4];
	CombatPathingRequest* spRequest;
	BSTArrayHeapAllocator k98;
	unsigned int CostArray_iSize;
};
#pragma pack(pop)

class CombatPathingRequest
{

public:
	virtual ~CombatPathingRequest();
	volatile long uiRefCount;
};

extern void* CombatPathT_vftable_62[];
extern void* CombatPathT_vftable_63[];
void CombatPath_Fail();
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void CombatPath_dtor(CombatPathT*);

void CombatPathT_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(CombatPathT* apThis)
{
	apThis->pVtable = CombatPathT_vftable_62;
	apThis->pVtable40 = CombatPathT_vftable_63;
	if ((apThis->eState - 1) <= 3)
	{
	CombatPath_Fail();
	}
	if (apThis->k78.data)
	{
	apThis->k78.Deallocate();
	apThis->ReferenceArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->ReferenceArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k78);
	if (apThis->k98.data)
	{
	apThis->k98.Deallocate();
	apThis->CostArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->CostArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k98);
	CombatPathingRequest* p902 = apThis->spRequest;
	if (p902)
	{
	if (!_InterlockedDecrement(&p902->uiRefCount))
	{
	delete p902;
	}
	}
	CombatPath_dtor(apThis);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x1412118b0
namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFollow {
// CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFollow: runs CombatPathingGoalPolicyFollow_dtor on its part at +0x168, then CombatPathingRequest_dtor on itself.
// src: PDB 1.10.155 (name); layout src: reasoned
struct CombatPathingGoalPolicyFollow {
    uint64_t pSearch;  // 00

    void CombatPathingGoalPolicyFollow_dtor();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t Start_Location_pNavMesh;  // 20
    uint64_t Start_Location_pNavMeshes;  // 28
    uint64_t Start_Location_spCell;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t Goal_Location_pNavMesh;  // 68
    uint64_t Goal_Location_pNavMeshes;  // 70
    uint64_t Goal_Location_spCell;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t Restrictions_spAvoidNodeArray;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t ActorAttributes_spLockData;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spDefaultParameters;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t OptionalStartArray_pBuffer;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t spSearchArea;  // 158
    uint64_t spUpdatingPath;  // 160
    CombatPathingGoalPolicyFollow part;  // 168

    void CombatPathingRequest_dtor();
    void CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFollow();
};

void Object::CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFollow()
{
    part.CombatPathingGoalPolicyFollow_dtor();
    CombatPathingRequest_dtor();
}
}   // namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFollow

// @f4 0x1412118e0
namespace ns_CombatFollowTargetPathController_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};
// The base part, torn down by CombatObjectBase_dtor.
struct ReleasePairBase118e0
{
	void* CombatObjectBase_dtor();
};

// Two reference-counted pointers at +0x10 and +0x28 over the base part; CombatFollowTargetPathController_dtor releases them, the later one
// first, then tears the base part down and returns what that teardown returns.
struct CombatFollowTargetPathController : ReleasePairBase118e0
{
	void*                  unk00;       // 00
	void*                  unk08;       // 08
	NiPointer<NiRefObject> spNextController;  // 10
	void*                  unk18;       // 18
	void*                  UpdateTimer;       // 20
	NiPointer<NiRefObject> spAimController;  // 28

	void* CombatFollowTargetPathController_dtor();
};

void* CombatFollowTargetPathController::CombatFollowTargetPathController_dtor()
{
	spAimController.Release();
	spNextController.Release();
	return CombatObjectBase_dtor();
}
}   // namespace ns_CombatFollowTargetPathController_dtor

// @f4 0x141211930
namespace ns_CombatPathDestinationLocations_dtor {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct CombatPathDestinationLocations : BSTArrayHeapAllocator, BSTArrayBase {
    void CombatPathDestinationLocations_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatPathDestinationLocations::CombatPathDestinationLocations_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_CombatPathDestinationLocations_dtor

// @f4 0x141211970
namespace ns_CombatPathDestinationRefs_dtor {
// Destroys the array base.  src: traced callee
extern "C" void BSTArrayBase_dtor(void* pBase);

// Destroys the allocator functor.  src: traced callee
extern "C" void BSTArrayHeapAllocator_dtor(void* pAllocator);

// The object holding the array allocator and base.  src: reasoned name
struct CombatPathDestinationRefs {
    uint8_t m_pad00[0x38];
    BSTArrayHeapAllocator m_allocator;   // +0x38
    BSTArrayBase m_base;                 // +0x48
};

// Releases the array's storage and destroys its base.  src: reasoned name
void CombatPathDestinationRefs_dtor(CombatPathDestinationRefs* self)
{
    BSTArrayHeapAllocator* pAllocator = &self->m_allocator;

    if (pAllocator->data) {
        pAllocator->Deallocate();
        *(uint32_t*)((char*)pAllocator + 0x10) = 0;
    }

    BSTArrayBase_dtor((char*)pAllocator + 0x10);
    BSTArrayHeapAllocator_dtor(pAllocator);
}
}   // namespace ns_CombatPathDestinationRefs_dtor

// @f4 0x1412119f0
namespace ns_CombatPathRequestHover_dtor {
extern "C" void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(void* self);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

extern "C" void CombatPathRequestHover_dtor(layout::CombatPathRequestHover* self)
{
    layout::CombatPathRequestHover* p = self;
    BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(&p->DestinationArray);
    RefCounted* obj = reinterpret_cast<RefCounted*>(p->spRequest.pPtr);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtable = obj->vtable;
            typedef void (*DeletingDtor)(RefCounted*, int);
            DeletingDtor fn = reinterpret_cast<DeletingDtor>(vtable[0]);
            fn(obj, 1);
        }
    }
}
}   // namespace ns_CombatPathRequestHover_dtor

// @f4 0x141211b30
namespace ns_CombatPathingGoalPolicyFollow_dtor {
struct CombatPathingGoalPolicyFollow;
struct BSPathingSolution;

#pragma pack(push, 1)
struct CombatPathingGoalPolicyFollow
{
	char pad00[0x38];
	BSTArrayHeapAllocator k38;
	unsigned int GoalLocationArray_iSize;
	char pad4c[0xc];
	BSPathingSolution* TargetPath_spPath;
};
#pragma pack(pop)

struct BSPathingSolution
{
	volatile long uiRefCount;
};

void BSPathingSolution_dtor(BSPathingSolution*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

void CombatPathingGoalPolicyFollow_dtor(CombatPathingGoalPolicyFollow* apThis)
{
	BSPathingSolution* p582 = apThis->TargetPath_spPath;
	if (p582)
	{
	if (!_InterlockedDecrement(&p582->uiRefCount))
	{
	BSPathingSolution_dtor(p582);
	MemoryManager::Instance().Deallocate(p582, false);
	}
	}
	if (apThis->k38.data)
	{
	apThis->k38.Deallocate();
	apThis->GoalLocationArray_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->GoalLocationArray_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k38);
}
}   // namespace ns_CombatPathingGoalPolicyFollow_dtor

// @f4 0x141211c00
void BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(void*, void*);

void* CombatPathingSolution_operator_assign(void* apArg1, void* apArg2)
{
    BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}

// @f4 0x141211fd0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit

// @f4 0x141212020
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_2 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_2

// @f4 0x141212070
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_3 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathRequestFlight;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_3

// @f4 0x1412120c0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_4 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_4

// @f4 0x141212110
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_5 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_5

// @f4 0x141212160
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_6 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathRequestFlyingAttack;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_6

// @f4 0x1412121b0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathRequestHover;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x141212200
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x141212250
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_7 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocations;

class CombatPathRequestMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_7

// @f4 0x1412122a0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_8 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRefs;

class CombatPathRequestMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_8

// @f4 0x1412122f0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestOrbit;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x141212340
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_9 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_9

// @f4 0x141212390
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_10 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_10

// @f4 0x1412123e0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_11 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_11

// @f4 0x141212430
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_12 {
struct CreatorDispatch;

struct CombatObjectCreator
{
    const CreatorDispatch* dispatch;
};

extern const CreatorDispatch IBSTCreator_CombatObjectBase_vftable;

CombatObjectCreator* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathRequestStandard(CombatObjectCreator* creator, uint32_t destructionFlags)
{
    creator->dispatch = &IBSTCreator_CombatObjectBase_vftable;
    if (destructionFlags & 1)
    {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_12

// @f4 0x141212480
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_13 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStraightPath;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_13

// @f4 0x1412124d0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_14 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocations;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_14

// @f4 0x141212520
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_15 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRefs;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilit_15

// @f4 0x141212570
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities

// @f4 0x1412125c0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2

// @f4 0x141212610
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_3 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestFlight;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_3

// @f4 0x141212660
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_4 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_4

// @f4 0x1412126b0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_5 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_5

// @f4 0x141212700
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestFlyingAttack;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x141212750
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestHover;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover

// @f4 0x1412127a0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x1412127f0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_6 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocations;

class CombatPathRequestMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_6

// @f4 0x141212840
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_7 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRefs;

class CombatPathRequestMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_7

// @f4 0x141212890
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestOrbit;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x1412128e0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x141212930
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_8 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_8

// @f4 0x141212980
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_9 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_9

// @f4 0x1412129d0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_10 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_10

// @f4 0x141212a20
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestStraightPath;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x141212a70
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_11 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocations;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_11

// @f4 0x141212ac0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_12 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRefs;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_12

// @f4 0x141212b10
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities

// @f4 0x141212b60
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_2 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_2

// @f4 0x141212bb0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_3 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathRequestFlight;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_3

// @f4 0x141212c00
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_4 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_4

// @f4 0x141212c50
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_5 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_5

// @f4 0x141212ca0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathRequestFlyingAttack;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x141212cf0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestHover {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathRequestHover;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x141212d40
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestLanding {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x141212d90
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_6 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocations;

class CombatPathRequestMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_6

// @f4 0x141212de0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_7 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRefs;

class CombatPathRequestMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_7

// @f4 0x141212e30
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestOrbit {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestOrbit;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x141212e80
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141212ed0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_8 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_8

// @f4 0x141212f20
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_9 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_9

// @f4 0x141212f70
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_10 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_10

// @f4 0x141212fc0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStraightPath;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141213010
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_11 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocations;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_11

// @f4 0x141213060
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_12 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRefs;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_12

// @f4 0x1412130b0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathUtilit {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathUtilit

// @f4 0x141213100
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathUtilit_2 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathUtilit_2

// @f4 0x141213150
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestFlight;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x1412131a0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathUtilities {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathUtilities

// @f4 0x1412131f0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141213240
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlyingAttack {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestFlyingAttack;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x141213290
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestHover {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestHover;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestHover

// @f4 0x1412132e0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestLanding {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestLanding

// @f4 0x141213330
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathUtil {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocations;

class CombatPathRequestMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathUtil

// @f4 0x141213380
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathUtil_2 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRefs;

class CombatPathRequestMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathUtil_2

// @f4 0x1412133d0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestOrbit {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestOrbit;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x141213420
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestRotatePath {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

struct CombatObjectCreator
{
    const void* const* dispatch;

    CombatObjectCreator* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathRequestRotatePath(uint32_t deleteFlags);
};

CombatObjectCreator* CombatObjectCreator::AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathRequestRotatePath(uint32_t deleteFlags)
{
    dispatch = IBSTCreator_CombatObjectBase_vftable;
    if (deleteFlags & 1)
    {
        MemoryManager::Instance().Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x141213470
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathUtili {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathUtili

// @f4 0x1412134c0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathUtili_2 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathUtili_2

// @f4 0x141213510
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141213560
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStraightPath {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestStraightPath;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x1412135b0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_13 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocations;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_13

// @f4 0x141213600
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_14 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRefs;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathUtilities_14

// @f4 0x141213650
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatApproachTargetPathController {
class CombatApproachTargetPathController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatApproachTargetPathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatApproachTargetPathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatApproachTargetPathController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatApproachTargetPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatApproachTargetPathController@@@@)
template <>
class AutoRegisterCombatObject<CombatApproachTargetPathController> : public AutoRegisterCreator<CombatApproachTargetPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatApproachTargetPathController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatApproachTargetPathController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatApproachTargetPathController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatApproachTargetPathController

// @f4 0x1412136a0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatFollowTargetPathController {
class CombatFollowTargetPathController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatFollowTargetPathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatFollowTargetPathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatFollowTargetPathController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatFollowTargetPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatFollowTargetPathController@@@@)
template <>
class AutoRegisterCombatObject<CombatFollowTargetPathController> : public AutoRegisterCreator<CombatFollowTargetPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatFollowTargetPathController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatFollowTargetPathController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatFollowTargetPathController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatFollowTargetPathController

// @f4 0x1412136f0
namespace ns_AutoRegisterCombatObject_CombatPathingTweener_scalar_deleting_dtor {
class CombatObjectBase;

class CombatPathingTweener;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatPathingTweener@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathingTweener, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatPathingTweener@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingTweener, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathingTweener, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatPathingTweener@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingTweener, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingTweener, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatPathingTweener@@@@)
template <>
class AutoRegisterCombatObject<CombatPathingTweener> : public AutoRegisterCreator<CombatPathingTweener, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathingTweener>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathingTweener>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathingTweener>::~AutoRegisterCombatObject();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatPathingTweener_scalar_deleting_dtor

// @f4 0x141213740
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestFlight_CombatPathDestinationActor {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestFlight; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestFlight(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x1412137a0
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestFlight_CombatPathDestinationLocation {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestFlight; REASONED destroys the object and conditionally releases its storage.
void* AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestFlight_CombatPathDestinationLocation(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141213800
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestFlight_CombatPathDestinationRef {
extern char IBSTCreator_CombatObjectBase_vftable;

struct MultiBaseObject {
    void* baseVtable0;
    void* baseVtable1;
    void* baseVtable2;
    void* baseVtable3;
};

// Resets the vtable pointers of the four bases to the base vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestFlight_CombatPathDestinationRef(MultiBaseObject* object, uint32_t flags)
{
    object->baseVtable3 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable2 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable1 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable0 = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        MemoryManager::Instance().Deallocate(object, false);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141213860
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestFlyingAttack {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestFlyingAttack; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestFlyingAttack(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestFlyingAttack

// @f4 0x1412138c0
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestHover {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestHover; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestHover(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestHover

// @f4 0x141213920
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestLanding {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestLanding; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestLanding(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestLanding

// @f4 0x141213980
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestMultiGoal {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestMultiGoal; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestMultiGoal(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestMultiGoal

// @f4 0x1412139e0
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestMultiGoal; REASONED destroys the object and conditionally releases its storage.
void* AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestMultiGoal(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141213a40
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestOrbit {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestOrbit; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestOrbit(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestOrbit

// @f4 0x141213aa0
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestRotatePath {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestRotatePath; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestRotatePath(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestRotatePath

// @f4 0x141213b00
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestStandard_CombatPathDestinationActor {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestStandard; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestStandard(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141213b60
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestStandard_CombatPathDestinationLocation {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestStandard; REASONED destroys the object and conditionally releases its storage.
void* AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestStandard_CombatPathDestinationLocation(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141213bc0
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestStandard_CombatPathDestinationRef {

// src: RTTI
template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator() {}
    virtual T* Create() const;
};

// Four combat-object creators kept side by side.
struct CombatCreatorSet {
    IBSTCreator<CombatObjectBase> first;
    IBSTCreator<CombatObjectBase> second;
    IBSTCreator<CombatObjectBase> third;
    IBSTCreator<CombatObjectBase> fourth;
};

// Deleting destructor: destroys the four creators and frees the set when asked to.
CombatCreatorSet* AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestStandard_CombatPathDestinationRef(CombatCreatorSet* set, uint32_t flags)
{
    set->~CombatCreatorSet();
    if (flags & 1)
        MemoryManager::Instance().Deallocate(set, false);
    return set;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141213c20
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestStraightPath {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestStraightPath; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestStraightPath(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestStraightPath

// @f4 0x141213c80
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestWeightedMultiGoal; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestWeightedMultiGoal(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x141213ce0
namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestWeightedMultiGoal; REASONED destroys the object and conditionally releases its storage.
void* AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestWeightedMultiGoal(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_scalar_deleting_dtor_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141213d40
namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFollow {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];
extern const void* const IPathBuilderFactoryBase_vftable[];
extern const void* const IBSTCreator_BSPathingRequest_vftable[];

// src: RTTI AutoRegisterCombatPathingRequestGenericOfCombatPathingGoalPolicyFollow; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathingRequestGenericOfCombatPathingGoalPolicyFollow(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[5] = IBSTCreator_CombatObjectBase_vftable;
    vtables[4] = IBSTCreator_CombatObjectBase_vftable;
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IPathBuilderFactoryBase_vftable;
    vtables[0] = IBSTCreator_BSPathingRequest_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFollow

// @f4 0x141213dc0
namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyRetreat {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];
extern const void* const IPathBuilderFactoryBase_vftable[];
extern const void* const IBSTCreator_BSPathingRequest_vftable[];

// src: RTTI AutoRegisterCombatPathingRequestGenericOfCombatPathingGoalPolicyRetreat; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathingRequestGenericOfCombatPathingGoalPolicyRetreat(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[5] = IBSTCreator_CombatObjectBase_vftable;
    vtables[4] = IBSTCreator_CombatObjectBase_vftable;
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IPathBuilderFactoryBase_vftable;
    vtables[0] = IBSTCreator_BSPathingRequest_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyRetreat

// @f4 0x141213e40
namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFollow {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathingRequestGenericPathOfCombatPathingGoalPolicyFollow; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathingRequestGenericPathOfCombatPathingGoalPolicyFollow(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFollow

// @f4 0x141213ea0
namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyRetreat {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI AutoRegisterCombatPathingRequestGenericPathOfCombatPathingGoalPolicyRetreat; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathingRequestGenericPathOfCombatPathingGoalPolicyRetreat(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyRetreat

// @f4 0x141213f00
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathMovementMessageEvent {
class CombatPathTeleportEvent;

class MovementMessage;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T> class CombatPathMovementMessageEvent;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathMovementMessageEvent@VCombatPathTeleportEvent@@@@VMovementMessage@@@@)
template <>
struct BSTDerivedCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent>, MovementMessage> : public IBSTCreator<MovementMessage> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathMovementMessageEvent@VCombatPathTeleportEvent@@@@VMovementMessage@@@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent>, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public BSTDerivedCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent>, MovementMessage> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathMovementMessageEvent@VCombatPathTeleportEvent@@@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent>, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathMovementMessageEvent

// @f4 0x141213f50
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities

// @f4 0x141213fa0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2

// @f4 0x141213ff0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3 {

inline void ReleaseMemory(void* memory)
{
    MemoryManager::Instance().Deallocate(memory, false);
}

// Creator base for combat object factories. The delete flag controls whether storage is released.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterCreator_scalar_deleting_dtor_CombatPathRequestFlight(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3

// @f4 0x141214040
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4

// @f4 0x141214090
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5

// @f4 0x1412140e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathRequestFlyingAttack;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x141214130
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathRequestHover;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x141214180
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x1412141d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocations;

class CombatPathRequestMultiGoal;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6

// @f4 0x141214220
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRefs;

class CombatPathRequestMultiGoal;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7

// @f4 0x141214270
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestOrbit;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x1412142c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141214310
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8

// @f4 0x141214360
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9

// @f4 0x1412143b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10

// @f4 0x141214400
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStraightPath;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141214450
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocations;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11

// @f4 0x1412144a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12 {
class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRefs;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12

// @f4 0x1412144f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities

// @f4 0x141214540
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2

// @f4 0x141214590
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_3 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestFlight;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_3

// @f4 0x1412145e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_4 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_4

// @f4 0x141214630
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_5 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_5

// @f4 0x141214680
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestFlyingAttack;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x1412146d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestHover;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover

// @f4 0x141214720
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x141214770
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_6 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocations;

class CombatPathRequestMultiGoal;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationLocations@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_6

// @f4 0x1412147c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_7 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRefs;

class CombatPathRequestMultiGoal;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestMultiGoal@@VCombatPathDestinationRefs@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_7

// @f4 0x141214810
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestOrbit;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x141214860
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x1412148b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_8 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_8

// @f4 0x141214900
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_9 {
class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_9

// @f4 0x141214950
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_10 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_10

// @f4 0x1412149a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
struct CombatObjectCreator
{
    const void* dispatchTable;
};

extern const void* const IBSTCreator_CombatObjectBase_vftable[];

CombatObjectCreator* AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(CombatObjectCreator* creator, uint32_t flags)
{
    creator->dispatchTable = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1)
    {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x1412149f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_11 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_11

// @f4 0x141214a40
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_12 {
struct CreatorDispatch;

extern const CreatorDispatch IBSTCreator_CombatObjectBase_vftable;

struct WeightedCombatPathCreator {
    const CreatorDispatch* dispatch;

    WeightedCombatPathCreator* AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2(uint32_t destructionFlags);
};

WeightedCombatPathCreator* WeightedCombatPathCreator::AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2(uint32_t destructionFlags)
{
    dispatch = &IBSTCreator_CombatObjectBase_vftable;
    if (destructionFlags & 1)
    {
        MemoryManager::Instance().Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_12

// @f4 0x141214a90
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard_CombatPathDestinationFollowActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities

// @f4 0x141214ae0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_2 {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_2

// @f4 0x141214b30
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_3 {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_3

// @f4 0x141214b80
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_4 {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_4

// @f4 0x141214bd0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141214c20
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x141214c70
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestHover {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x141214cc0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestLanding {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x141214d10
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_5 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_5

// @f4 0x141214d60
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_6 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_6

// @f4 0x141214db0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestOrbit {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x141214e00
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141214e50
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_7 {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_7

// @f4 0x141214ea0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_8 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_8

// @f4 0x141214ef0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_9 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatCoveredPath_CombatPathDestinationRef(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatCoveredPath_CombatPathDestinationRef(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_9

// @f4 0x141214f40
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141214f90
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_10 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_10

// @f4 0x141214fe0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_11 {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_11

// @f4 0x141215030
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard_CombatPathDestinationFollowActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141215080
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat

// @f4 0x1412150d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141215120
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141215170
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x1412151c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlyingAttack {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x141215210
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x141215260
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestLanding {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestLanding

// @f4 0x1412152b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathUtilities {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathUtilities

// @f4 0x141215300
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141215350

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(creator, false);
    }
    return creator;
}

// @f4 0x1412153a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestRotatePath {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathRequestRotatePath(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatPathRequestRotatePath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x1412153f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathRequestStandard_CombatPathDestinationActor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatPathRequestStandard_CombatPathDestinationActor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141215440
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathRequestStandard_CombatPathDestinationLocation(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatPathRequestStandard_CombatPathDestinationLocation(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141215490
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathRequestStandard_CombatPathDestinationRef(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatPathRequestStandard_CombatPathDestinationRef(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x1412154e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStraightPath {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStraightPath(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStraightPath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x141215530
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_12 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_12

// @f4 0x141215580
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_13 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_2(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathUtilities_13

// @f4 0x1412155d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow {
// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathingGoalPolicyFollow(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterCreator_scalar_deleting_dtor_CombatPathingGoalPolicyFollow(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141215620
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat {

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    MemoryManager::Instance().Deallocate(memory, false);
}


// Creates objects of a base type.  src: RTTI
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;
};

// Creator registered with a factory manager for one request class.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator : public IBSTCreator<BSPathingRequest>
{
public:
    ~AutoRegisterCreator() {}
    BSPathingRequest* Create();
};

template <class Goal, class Search>
class CombatPathingRequestGeneric;
template <class T, unsigned int Count>
class BSTSmartPointerPathingFactoryManager;

typedef AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>,
                            BSTSmartPointerPathingFactoryManager<BSPathingRequest, 0x40> >
    RetreatRequestCreator;

// Deleting destructor of the retreat path request creator.
RetreatRequestCreator* AutoRegisterCreator_scalar_deleting_dtor_CombatPathingGoalPolicyRetreat(RetreatRequestCreator* creator, uint32_t flags)
{
    creator->RetreatRequestCreator::~RetreatRequestCreator();
    if (flags & 1)
        GameHeapFree(creator);
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat

// @f4 0x141215670
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatApproachTargetPathController {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatApproachTargetPathController(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatApproachTargetPathController(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatApproachTargetPathController

// @f4 0x1412156c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatFollowTargetPathController {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatFollowTargetPathController(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatFollowTargetPathController(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatFollowTargetPathController

// @f4 0x141215710
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingTweener {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathingTweener(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatPathingTweener(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingTweener

// @f4 0x141215760
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathMovementMessageEvent {
// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathMovementMessageEvent(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathMovementMessageEvent(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathMovementMessageEvent

// @f4 0x1412157b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities

// @f4 0x141215800
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_2 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_2(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_2

// @f4 0x141215850
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_3 {

// src: RTTI
template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator() {}
    virtual T* Create() const;
};

// Deleting destructor of a combat-object creator: destroys it and frees it when asked to.
IBSTCreator<CombatObjectBase>* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_3(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1)
        MemoryManager::Instance().Deallocate(creator, false);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_3

// @f4 0x1412158a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_4 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_4(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_4(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_4

// @f4 0x1412158f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_5 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_5(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_5(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_5

// @f4 0x141215940
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_6 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_6(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_6(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_6

// @f4 0x141215990
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_7 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_7(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_7(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_7

// @f4 0x1412159e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_8 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_8(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_8(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_8

// @f4 0x141215a30
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_9 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_9(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_9(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_9

// @f4 0x141215a80
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_10 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_10(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_10(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_10

// @f4 0x141215ad0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_11 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_11(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_11(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_11

// @f4 0x141215b20
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_12 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_12(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_12(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_12

// @f4 0x141215b70
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_13 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_13(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_13(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_13

// @f4 0x141215bc0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_14 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_14(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_14(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_14

// @f4 0x141215c10
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_15 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_15(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_15(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_15

// @f4 0x141215c60
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_16 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_16(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_16(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_16

// @f4 0x141215cb0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_17 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_17(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_17(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_17

// @f4 0x141215d00
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_18 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_18(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_18(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_18

// @f4 0x141215d50
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_19 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_19(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_19(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_19

// @f4 0x141215da0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_20 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_20(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_20(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_20

// @f4 0x141215df0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_21 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_21(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_21(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_21

// @f4 0x141215e40
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_22 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_22(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_22(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_22

// @f4 0x141215e90
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_23 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_23(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_23(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_23

// @f4 0x141215ee0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_24 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_24(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_24(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_24

// @f4 0x141215f30
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_25 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_25(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_25(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_25

// @f4 0x141215f80
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_26 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_26(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_26(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_26

// @f4 0x141215fd0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_27 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_27(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_27(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_27

// @f4 0x141216020
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_28 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_28(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_28(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_28

// @f4 0x141216070
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_29 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_29(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_29(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_29

// @f4 0x1412160c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_30 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_30(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_30(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_30

// @f4 0x141216110
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_31 {
// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_31(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_31(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		MemoryManager::Instance().Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_31
