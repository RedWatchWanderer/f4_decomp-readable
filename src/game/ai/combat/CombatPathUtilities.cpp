// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include "BSPathingLocation.h"
#include <cstddef>
#include <stdint.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "NiPoint3A.h"
#include <type_traits>
#include <new>
#include "BSSpinLock.h"
#include "shared/BSTTuple3.h"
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
#include "shared/CombatPathRefOffset.h"
#include "shared/CombatPathRequestCovered.h"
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
#include "shared/ConstructedObject.h"
#include "shared/DispatchObject.h"
#include "shared/Factory.h"
#include "shared/FactoryManager.h"
#include "shared/FactoryRegistry.h"
#include "shared/FixedString.h"
#include "shared/HandleOwner.h"
#include "shared/LocationPoint.h"
#include "shared/ManagedObject.h"
#include "shared/ObjectRegistration.h"
#include "shared/Params.h"
#include "shared/PathSource.h"
#include "shared/RefCounted.h"
#include "shared/Registrant.h"

// @f4 0x1411f7700
namespace ns_CombatPathUtilities_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatPathUtilities_lambda_3917b636_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatPathUtilities_lambda_3917b636_operator_call

// @f4 0x1411f7750
namespace ns_CombatPathUtilities_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPathUtilities_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatPathUtilities_lambda_4b841932_operator_call

// @f4 0x1411f77e0
namespace ns_CombatPathUtilities_lambda_7bd23131_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatPathUtilities_lambda_7bd23131_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_CombatPathUtilities_lambda_7bd23131_operator_call

// @f4 0x1411f7850
namespace ns_CombatPathUtilities_lambda_32c8a2a2_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatPathUtilities_lambda_32c8a2a2_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_CombatPathUtilities_lambda_32c8a2a2_operator_call

// @f4 0x1411f78c0
namespace ns_CombatPathUtilities_lambda_8f076160_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int CombatPathUtilities_lambda_8f076160_operator_call(Node** a, Node* b) {
    if ((b->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatPathUtilities_lambda_8f076160_operator_call

// @f4 0x1411f7920
namespace ns_CombatPathUtilities_CreatePath_NiPoint3 {
class TESForm;
class CombatPath;

// src: PDB 1.10.155
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}

    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z)
    {
    }

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }
};

// src: PDB 1.10.155
template <class T>
struct CombatFlagsT
{
    T Flags;
};

// src: PDB 1.10.155
struct BGSWorldLocation
{
    NiPoint3 Point;
    TESForm* pSpace;
};

// src: PDB 1.10.155
struct CombatPathDestinationLocation
{
    BGSWorldLocation Destination;
    float fRadius;
};

// src: PDB 1.10.155
struct ActorState
{
    void* pVfTable;
    unsigned int uiMovementFlags;  // bit 14..16: nFlyState
};

// src: PDB 1.10.155
struct Actor
{
    char cBase[0x128];
    ActorState State;
};

// src: PDB 1.10.155
struct CombatPathUtilities
{
    static CombatPath* CreatePath(Actor* apActor, NiPoint3 const& arDestination, float afRadius,
                                  CombatFlagsT<__int64> aParameters);
};

TESForm* TESObjectREFR_GetSpace(Actor* apActor);
CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(Actor* apActor, CombatPathDestinationLocation const& arDestination,
                          CombatFlagsT<__int64> aParameters);
CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(Actor* apActor, CombatPathDestinationLocation const& arDestination,
                          CombatFlagsT<__int64> aParameters);

// src: PC_PDB_2019 0x1411f7920
CombatPath* CombatPathUtilities::CreatePath(Actor* apActor, NiPoint3 const& arDestination, float afRadius,
                                            CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation destination;
    destination.Destination.pSpace = TESObjectREFR_GetSpace(apActor);
    NiPoint3 point = arDestination;
    destination.Destination.Point = point;
    destination.fRadius = afRadius;

    unsigned int flyState = (apActor->State.uiMovementFlags >> 14) & 7;
    if (flyState == 0 || flyState == 5)
        return CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(apActor, destination, aParameters);
    return CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(apActor, destination, aParameters);
}
}   // namespace ns_CombatPathUtilities_CreatePath_NiPoint3

// @f4 0x1411f79d0
namespace ns_CombatPathUtilities_CreatePath_BGSWorldLocation {
struct PosBlock {
    float x;
    float y;
    float z;
    uint64_t extra;
    float w;
};

struct KindHolder {
    char pad[0x130];
    uint32_t flags;
    void CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(const PosBlock* v, void* p);
    void CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(const PosBlock* v, void* p);
    void CombatPathUtilities_CreatePath_BGSWorldLocation(const PosBlock* in, float w, void* p);
};

static inline bool KindIsSpecial(uint32_t f) {
    uint32_t k = (f >> 14) & 7;
    return k == 0 || k == 5;
}

void KindHolder::CombatPathUtilities_CreatePath_BGSWorldLocation(const PosBlock* in, float w, void* p)
{
    PosBlock v;
    v.x = in->x;
    v.y = in->y;
    v.z = in->z;
    v.extra = in->extra;
    v.w = w;
    if (KindIsSpecial(flags)) {
        CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(&v, p);
    } else {
        CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(&v, p);
    }
}
}   // namespace ns_CombatPathUtilities_CreatePath_BGSWorldLocation

// @f4 0x1411f7a40
namespace ns_CombatPathUtilities_CreatePath_BSPathingLocation {
// Builds a request from the resolved location of a_target and a_value, then passes it to the handler that fits the
// object's current state (states 0 and 5 take CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation, the others CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationLocation).

struct ResolvedLocation
{
	float x;         // 00
	float y;         // 04
	float z;         // 08
	uint32_t unk0C;  // 0C
	uint64_t unk10;  // 10
};

void BGSWorldLocation_ctor_BSPathingLocation(ResolvedLocation* a_out, void* a_target);

struct LocationRequest
{
	float x;         // 00
	float y;         // 04
	float z;         // 08
	uint32_t unk0C;  // 0C
	uint64_t unk10;  // 10
	float value;     // 18
};

struct RequestContext
{
	void* data;  // 00
};

struct StateOwner
{
	void CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(LocationRequest* a_request, RequestContext a_context);
	void CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(LocationRequest* a_request, RequestContext a_context);
	void CombatPathUtilities_CreatePath_BSPathingLocation(void* a_target, float a_value, RequestContext a_context);

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint32_t flags;   // 130
};

void StateOwner::CombatPathUtilities_CreatePath_BSPathingLocation(void* a_target, float a_value, RequestContext a_context)
{
	ResolvedLocation location;
	BGSWorldLocation_ctor_BSPathingLocation(&location, a_target);
	LocationRequest request;
	request.x = location.x;
	request.y = location.y;
	request.z = location.z;
	request.unk10 = location.unk10;
	request.value = a_value;

	uint32_t state = (flags >> 14) & 7;
	if (state == 0 || state == 5)
		CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(&request, a_context);
	else
		CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(&request, a_context);
}
}   // namespace ns_CombatPathUtilities_CreatePath_BSPathingLocation

// @f4 0x1411f7af0
namespace ns_CombatPathUtilities_CreatePath_TESObjectREFR {
struct MoveRequest {
    uint8_t unk00[0x40];
};

struct MoveTarget {
    void* object;
};

void CombatPathDestinationRef_ctor(MoveRequest* request, void* a, void* b, MoveTarget target);

struct MoveController {
    void CombatPathUtilities_CreatePath_TESObjectREFR(void* a, void* b, MoveTarget target);
    void CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationRef(MoveRequest* request, MoveTarget target);
    void CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationRef(MoveRequest* request, MoveTarget target);

    uint8_t unk000[0x130];
    uint32_t flags;
};

// Builds a request and starts it with the handler for the current state.
void MoveController::CombatPathUtilities_CreatePath_TESObjectREFR(void* a, void* b, MoveTarget target) {
    MoveRequest request;
    CombatPathDestinationRef_ctor(&request, a, b, target);
    uint32_t state = (flags >> 14) & 7;
    if (state == 0 || state == 5) {
        CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationRef(&request, target);
    } else {
        CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationRef(&request, target);
    }
}
}   // namespace ns_CombatPathUtilities_CreatePath_TESObjectREFR

// @f4 0x1411f7b60
namespace ns_CombatPathUtilities_CreatePath {
// src: PC_PDB_2019 0x1411f7b60
template <class T> class CombatFlagsT
{
public:
    T iFlags;
};

class ActorState
{
public:
    unsigned int GetFlyState() const { return (uFlags1 >> 14) & 7; }
    void* vtbl;
    unsigned int uFlags1; // 0x08
};

class Actor
{
public:
    bool IsFlying() const
    {
        unsigned int s = state.GetFlyState();
        return s != 0 && s != 5;
    }
    char pad[0x128];
    ActorState state; // 0x128
};

class CombatPath;

class CombatPathDestinationActor
{
public:
    CombatPathDestinationActor(Actor* apActor, float afRadius);
    char data[0x40];
};

class CombatPathRequestStandard;
class CombatPathRequestFlight;

class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, Actor* apTarget, float afRadius, CombatFlagsT<__int64> aParameters);
protected:
    template <class REQUEST, class DESTINATION>
    static CombatPath* CreateCombatPath(Actor* apActor, const DESTINATION& arDestination, CombatFlagsT<__int64> aParameters);
};

CombatPath* CombatPathUtilities::CreatePath(Actor* apActor, Actor* apTarget, float afRadius, CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationActor actorDestination(apTarget, afRadius);
    if (apActor->IsFlying())
        return CreateCombatPath<CombatPathRequestFlight>(apActor, actorDestination, aParameters);
    return CreateCombatPath<CombatPathRequestStandard>(apActor, actorDestination, aParameters);
}
}   // namespace ns_CombatPathUtilities_CreatePath

// @f4 0x1411f7e40
namespace ns_CombatPathUtilities_CreatePath_BSScrapArray_BSTTuple_BGSWorldLocation_2 {
class Actor;
class TESForm;
class CombatPath;

extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self) throw();

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
};

class BGSWorldLocation {
public:
  BGSWorldLocation() {}
  BGSWorldLocation(const BGSWorldLocation &aRhs) : pSpace(aRhs.pSpace) {
    Point.x = aRhs.Point.x;
    Point.y = aRhs.Point.y;
    Point.z = aRhs.Point.z;
  }
  NiPoint3 Point;
  TESForm *pSpace;
};

template <class T, class Allocator> class BSTArray;
extern void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator(void *self, const void *apRhs) throw();
template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator,
                                           public BSTArrayBase {
public:
  BSTArray(const BSTArray<T, BSScrapArrayAllocator> &aRhs) throw() {
    BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator(this, &aRhs);
  }
  ~BSTArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator,
                                           public BSTArrayBase {
public:
  const T &operator[](unsigned int i) const { return ((const T *)data)[i]; }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template <class T> class CombatFlagsT {
public:
  void SetFlag(T aFlag) { Flags |= aFlag; }
  T Flags;
};

class CombatPathDestinationLocation {
public:
  CombatPathDestinationLocation(const BGSWorldLocation &arLocation, float afRadius)
      : Location(arLocation), fRadius(afRadius) {}
  CombatPathDestinationLocation(const BSTTuple<BGSWorldLocation, float> &arEntry) {
    Location.Point.x = arEntry.first.Point.x;
    Location.Point.y = arEntry.first.Point.y;
    Location.Point.z = arEntry.first.Point.z;
    Location.pSpace = arEntry.first.pSpace;
    fRadius = arEntry.second;
  }
  BGSWorldLocation Location;
  float fRadius;
};
class CombatPathDestinationLocations {
public:
  CombatPathDestinationLocations(
      const BSScrapArray<BSTTuple<BGSWorldLocation, float> > &arLocationArray)
      : LocationArray(arLocationArray) {}
  BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>
      LocationArray;
};

class CombatPath {
public:
  virtual ~CombatPath() throw();
  long refCount;
};
class CombatPathRequestFlight;
class CombatPathRequestStandard;
class CombatPathRequestMultiGoal {
public:
  ~CombatPathRequestMultiGoal() throw() {
    CombatPath *p = pPath;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
  CombatPath *pPath;
};
class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal {
public:
  CombatPathRequestWeightedMultiGoal(const BSScrapArray<float> &arCostArray) throw();
  BSTArray<float, BSTArrayHeapAllocator> CostArray;
};

class CombatPathUtilities {
public:
  static CombatPath *
  CreatePath(Actor *apActor,
             const BSScrapArray<BSTTuple<BGSWorldLocation, float> > &arLocationArray,
             BSScrapArray<float> &arCostArray,
             CombatFlagsT<__int64> aParameters);

protected:
  static CombatPath *CreatePathToLocation(Actor *apActor, const BSTTuple<BGSWorldLocation, float> &arEntry, CombatFlagsT<__int64> aParameters);
  template <class Request, class Destination>
  static CombatPath *CreateCombatPath(Actor *apActor,
                                      const Destination &arDestination,
                                      CombatFlagsT<__int64> aParameters) throw();
  template <class Request, class Destination>
  static CombatPath *CreateCombatPath(Actor *apActor, const Request &arRequest,
                                      const Destination &arDestination,
                                      CombatFlagsT<__int64> aParameters) throw();
};

class Actor {
public:
  char refData[0x130];
  unsigned moveMode : 14;
  unsigned flyState : 3;
};

__forceinline CombatPath *CombatPathUtilities::CreatePathToLocation(
    Actor *apActor, const BSTTuple<BGSWorldLocation, float> &arEntry,
    CombatFlagsT<__int64> aParameters) {
  aParameters.SetFlag(0x800000);
  CombatPathDestinationLocation Destination(arEntry);
  unsigned eFlyState = apActor->flyState;
  CombatPath *pPath;
  if (eFlyState != 0 && eFlyState != 5)
    pPath = CreateCombatPath<CombatPathRequestFlight>(apActor, Destination,
                                                     aParameters);
  else
    pPath = CreateCombatPath<CombatPathRequestStandard>(apActor, Destination,
                                                       aParameters);
  return pPath;
}

// src: PC_PDB_2019 0x1411f7e40
CombatPath *CombatPathUtilities::CreatePath(
    Actor *apActor,
    const BSScrapArray<BSTTuple<BGSWorldLocation, float> > &arLocationArray,
    BSScrapArray<float> &arCostArray, CombatFlagsT<__int64> aParameters) {
  CombatPath *pPath;
  if (arLocationArray.size == 1) {
    pPath = CreatePathToLocation(apActor, arLocationArray[0], aParameters);
  } else {
    CombatPathDestinationLocations Destination(arLocationArray);
    pPath = CreateCombatPath(apActor,
                             CombatPathRequestWeightedMultiGoal(arCostArray),
                             Destination, aParameters);
  }
  return pPath;
}
}   // namespace ns_CombatPathUtilities_CreatePath_BSScrapArray_BSTTuple_BGSWorldLocation_2

// @f4 0x1411f7fb0
namespace ns_CombatPathUtilities_CreatePath_BSScrapArray_BSTTuple_BSPointerHandle_2 {
class Actor;
class TESObjectREFR;
class CombatPath;

extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self) throw();

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

class BSScrapArrayAllocator {
public:
  void *pAllocator;
  void *data;
  unsigned int capacity;
};

template <class T, class Allocator> class BSTArray;
extern void BSTArray_ctor_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator(void *self, const void *apRhs) throw();
template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator,
                                           public BSTArrayBase {
public:
  BSTArray(const BSTArray<T, BSScrapArrayAllocator> &aRhs) throw() {
    BSTArray_ctor_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator(this, &aRhs);
  }
  ~BSTArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator,
                                           public BSTArrayBase {
public:
  const T &operator[](unsigned int i) const { return ((const T *)data)[i]; }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template <class T> class CombatFlagsT {
public:
  void SetFlag(T aFlag) { Flags |= aFlag; }
  T Flags;
};

extern const NiPoint3 NiPoint3_ZERO;
extern const float CombatPath_DEFAULT_RADIUS;

struct AITimer {
  AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
  float fStartTime;
  float fTargetTime;
};

class CombatPathLocation {
public:
  CombatPathLocation() : Location(NiPoint3_ZERO), pCell(0), fRadius(CombatPath_DEFAULT_RADIUS) {}
  NiPoint3 Location;
  void *pCell;
  float fRadius;
};

class CombatPathDestinationRef {
public:
  CombatPathDestinationRef() : hRef(0) {}
  CombatPathDestinationRef(TESObjectREFR *apRef, float afRadius) throw();
  virtual void Update() throw();
  CombatPathLocation DestLocation;
  unsigned int hRef;
  AITimer UpdateRefTimer;
};
class CombatPathDestinationRefs : public CombatPathDestinationRef {
public:
  CombatPathDestinationRefs(
      const BSScrapArray<BSTTuple<ObjectRefHandle, float> > &arReferenceArray)
      : ReferenceArray(arReferenceArray) {}
  BSTArray<BSTTuple<ObjectRefHandle, float>, BSTArrayHeapAllocator>
      ReferenceArray;
};

class CombatPath {
public:
  virtual ~CombatPath() throw();
  long refCount;
};
class CombatPathRequestFlight;
class CombatPathRequestStandard;
class CombatPathRequestMultiGoal {
public:
  ~CombatPathRequestMultiGoal() throw() {
    CombatPath *p = pPath;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
  CombatPath *pPath;
};
class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal {
public:
  CombatPathRequestWeightedMultiGoal(const BSScrapArray<float> &arCostArray) throw();
  BSTArray<float, BSTArrayHeapAllocator> CostArray;
};

class CombatPathUtilities {
public:
  static CombatPath *
  CreatePath(Actor *apActor,
             const BSScrapArray<BSTTuple<ObjectRefHandle, float> > &arReferenceArray,
             BSScrapArray<float> &arCostArray,
             CombatFlagsT<__int64> aParameters);

protected:
  static CombatPath *CreatePathToRef(Actor *apActor, const BSTTuple<ObjectRefHandle, float> &arEntry, CombatFlagsT<__int64> aParameters);
  template <class Request, class Destination>
  static CombatPath *CreateCombatPath(Actor *apActor,
                                      const Destination &arDestination,
                                      CombatFlagsT<__int64> aParameters) throw();
  template <class Request, class Destination>
  static CombatPath *CreateCombatPath(Actor *apActor, const Request &arRequest,
                                      const Destination &arDestination,
                                      CombatFlagsT<__int64> aParameters) throw();
};

class Actor {
public:
  char refData[0x130];
  unsigned moveMode : 14;
  unsigned flyState : 3;
};

__forceinline CombatPath *
CombatPathUtilities::CreatePathToRef(Actor *apActor, const BSTTuple<ObjectRefHandle, float> &arEntry,
                CombatFlagsT<__int64> aParameters) {
  CombatFlagsT<__int64> &Parameters = aParameters;
  Parameters.SetFlag(0x800000);
  NiPointer<TESObjectREFR> spRef;
  RefManager::GetSmartPointer(arEntry.first, spRef);
  CombatPathDestinationRef Destination(spRef, arEntry.second);
  unsigned eFlyState = apActor->flyState;
  CombatPath *pPath;
  if (eFlyState != 0 && eFlyState != 5)
    pPath = CreateCombatPath<CombatPathRequestFlight>(apActor, Destination,
                                                     Parameters);
  else
    pPath = CreateCombatPath<CombatPathRequestStandard>(apActor, Destination,
                                                       Parameters);
  return pPath;
}

// src: PC_PDB_2019 0x1411f7fb0
CombatPath *CombatPathUtilities::CreatePath(
    Actor *apActor,
    const BSScrapArray<BSTTuple<ObjectRefHandle, float> > &arReferenceArray,
    BSScrapArray<float> &arCostArray, CombatFlagsT<__int64> aParameters) {
  CombatPath *pPath;
  if (arReferenceArray.size == 1) {
    pPath = CreatePathToRef(apActor, arReferenceArray[0], aParameters);
  } else {
    CombatPathDestinationRefs Destination(arReferenceArray);
    pPath = CreateCombatPath(apActor,
                             CombatPathRequestWeightedMultiGoal(arCostArray),
                             Destination, aParameters);
  }
  return pPath;
}
}   // namespace ns_CombatPathUtilities_CreatePath_BSScrapArray_BSTTuple_BSPointerHandle_2

// @f4 0x1411f84a0
namespace ns_CombatPathUtilities_CreateStraightPath {
struct Object
{
    float x;
    float y;
    float z;
};

struct Location
{
    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
    void* space; // +0x10
    float radius; // +0x18
};

struct CombatFlags
{
    uint64_t value;
    uint64_t operator|(uint64_t mask) const { return value | mask; }
};

void* TESObjectREFR_GetSpace(void*, void*, float, void*);
void* CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath(void*, void*, uint64_t, float);

void* CombatPathUtilities_CreateStraightPath(void* apActor, Object* apDestination, float afRadius, CombatFlags aParameters)
{
    Location location;
    void* space = TESObjectREFR_GetSpace(apActor, apDestination, afRadius, (void*)aParameters.value);
    location.x = apDestination->x;
    location.y = apDestination->y;
    location.z = apDestination->z;
    location.space = space;
    location.radius = afRadius;
    return CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath(apActor, &location, aParameters | 0x400400, apDestination->z);
}
}   // namespace ns_CombatPathUtilities_CreateStraightPath

// @f4 0x1411f8520
namespace ns_CombatPathUtilities_CreateRotatePath {
class TESForm;

// A world position and the cell or world it belongs to: NiPoint3 at 0, the form at 0x10, 0x18 bytes.
class BGSWorldLocation
{
public:
    BGSWorldLocation() {}

    NiPoint3 kLocation;
    TESForm* pCellOrWorld;
};

class TESObjectREFR
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

class Actor : public TESObjectREFR {};

template<class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T flags) : Flags(flags) {}

    T Flags;
};

class CombatPathRequestRotatePath;

// A path destination: the world location at 0, the radius at 0x18, 0x20 bytes.
class CombatPathDestinationLocation
{
public:
    CombatPathDestinationLocation() {}

    BGSWorldLocation Location;
    float fRadius;
};

class BSPathingGoal
{
public:
    void SetPointToFace(const NiPoint3&, float);

    NiPoint3 PointToFace;
    float fAngle;
    BSPathingLocation Location;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    long uiRefCount;
    BSPathingLocation Start;
    float fUnknown40;
    BSPathingGoal Goal;

    void SetGoalPointToFace(const NiPoint3& point, float angle)
    {
        Goal.SetPointToFace(point, angle);
    }
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

class CombatPath
{
public:
    enum SPEED;

    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer*) const;
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void* UnknownVirtual40(unsigned);
    virtual bool GetPathDestination(BSPathingLocation&) const;
    virtual bool GetPathDistance(float&) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float, NiPoint3&) const;
    virtual void UnknownVirtual68(float);
    virtual void SetSpeed(SPEED);
    virtual void SetAccelerationDecelerationMult(float, float);
    virtual void* UnknownVirtual80(unsigned);
    virtual BSPathingRequest* GetRequest();
};

extern const float CombatPath_DEFAULT_RADIUS;
extern const float fDefaultAngleTolerance_uValue_str;
extern const float DEG_1_CombatPathUtilities;

class CombatPathUtilities
{
public:
    static CombatPath* CreateRotatePath(
        Actor*, const NiPoint3&, CombatFlagsT<__int64>);

protected:
    template<class Request, class Destination>
    static CombatPath* CreateCombatPath(
        Actor*, const Destination&, CombatFlagsT<__int64>);
};

// src: PC_PDB_2019 0x1411f8520
CombatPath* CombatPathUtilities::CreateRotatePath(
    Actor* apActor, const NiPoint3& arRotatePoint,
    CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation location;
    // The radius is read before the first call and lives in a callee-saved XMM register across it.
    float fRadius = CombatPath_DEFAULT_RADIUS;
    // Q14: the copy is made through __restrict pointers in this function: the back end may then move the loads
    // ahead of the stores (load x, y; store x; load z into the first register again; store y; copy the cell; store z).
    const BGSWorldLocation* __restrict pWorldLocation = &apActor->GetWorldLocation();
    BGSWorldLocation* __restrict pLocation = &location.Location;
    location.fRadius = fRadius;
    pLocation->kLocation.x = pWorldLocation->kLocation.x;
    pLocation->kLocation.y = pWorldLocation->kLocation.y;
    pLocation->kLocation.z = pWorldLocation->kLocation.z;
    pLocation->pCellOrWorld = pWorldLocation->pCellOrWorld;
    CombatPath* path =
        CreateCombatPath<CombatPathRequestRotatePath>(apActor, location, aParameters.Flags | 0x400400);
    path->GetRequest()->Goal.SetPointToFace(arRotatePoint, DEG_1_CombatPathUtilities * fDefaultAngleTolerance_uValue_str);
    return path;
}
}   // namespace ns_CombatPathUtilities_CreateRotatePath

// @f4 0x1411f8800
namespace ns_CombatPathUtilities_CreateLandingPath_BGSWorldLocation {
// src: PDB 1.10.155
class TESObjectREFR;
class Actor;
class TESForm;

class BGSWorldLocation
{
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

class CombatPath;

class CombatPathDestination
{
};

// src: PDB 1.10.155
class CombatPathDestinationLocation : public CombatPathDestination
{
public:
    BGSWorldLocation Destination;
    float fRadius;
};

// src: PDB 1.10.155
enum LANDING_TYPE
{
    LANDING_TYPE_DEFAULT = 0,
    LANDING_TYPE_HASTY = 1,
    LANDING_TYPE_CRASH = 2
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

// src: PDB 1.10.155
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    unsigned int refCount;  // 8
};

// src: PDB 1.10.155
class CombatPathRequestLanding
{
public:
    CombatPathRequestLanding(TESObjectREFR* apLandingRef, float afHeading, LANDING_TYPE aeLandingType,
                             float afSearchRadius);

    CombatPathingRequest* spRequest;  // 0
    unsigned int hLandingRef;         // 8
    float fHeading;                   // C
    LANDING_TYPE eLandingType;        // 10
    float fSearchRadius;              // 14
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateLandingPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc,
                                        float afHeading, float afSearchRadius,
                                        LANDING_TYPE aeLandingType, CombatFlagsT<__int64> aParameters);

protected:
    template <class RequestType, class DestinationType>
    static CombatPath* CreateCombatPath(Actor* apActor, const RequestType& arRequest,
                                       const DestinationType& arDestination, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1411f8800
CombatPath* CombatPathUtilities::CreateLandingPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc,
                                                  float afHeading, float afSearchRadius,
                                                  LANDING_TYPE aeLandingType, CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation location;
    location.Destination.Point.x = arDestinationWorldLoc.Point.x;
    location.Destination.Point.y = arDestinationWorldLoc.Point.y;
    location.Destination.Point.z = arDestinationWorldLoc.Point.z;
    location.Destination.pSpace = arDestinationWorldLoc.pSpace;
    location.fRadius = -1.0f;

    CombatPathRequestLanding landRequest(nullptr, afHeading, aeLandingType, afSearchRadius);

    CombatFlagsT<__int64> flags = aParameters;
    CombatFlagsT<__int64>& rFlags = flags;
    rFlags.Flags |= 0x400;

    CombatPath* pPath = CreateCombatPath(apActor, landRequest, location, flags);

    CombatPathingRequest* pRequest = landRequest.spRequest;
    if (pRequest && _InterlockedDecrement((long*)&pRequest->refCount) == 0)
        delete pRequest;

    return pPath;
}
}   // namespace ns_CombatPathUtilities_CreateLandingPath_BGSWorldLocation

// @f4 0x1411f88b0
namespace ns_CombatPathUtilities_CreateHoverPath {
// src: PC_PDB_2019 0x1411f88b0


class Actor;
class CombatPath;

template<class TFlag>
class CombatFlagsT
{
public:
	__int64 Flags;
};

class BSPathingGoal
{
public:
	void* unk00;
};

class BSScrapArrayAllocator
{
public:
	void* vtbl;
};

template<class TItem, class TAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template<class TItem>
class BSScrapArray : public BSTArray<TItem, BSScrapArrayAllocator>
{
public:
	void* unk18;
};

class RefCounted
{
public:
	virtual void Release(int iSize);
	volatile long iRefCount;
};

class Array
{
public:
	void* data;
	unsigned int capacity;
	unsigned int size;
};

extern "C" void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(Array* pArray);

class CombatPathRequestHover
{
public:
	CombatPathRequestHover(const BSScrapArray<BSPathingGoal>& arDestinationArray);

	RefCounted* m_pRequest;
	Array m_goals;
};

extern "C" CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathRequestHover(Actor* apActor, const CombatPathRequestHover& arRequest, CombatFlagsT<__int64> aParameters);

class CombatPathUtilities
{
public:
	static CombatPath* CreateHoverPath(Actor* apActor, const BSScrapArray<BSPathingGoal>& arDestinationArray, CombatFlagsT<__int64> aParameters);
};

CombatPath* CombatPathUtilities::CreateHoverPath(Actor* apActor, const BSScrapArray<BSPathingGoal>& arDestinationArray, CombatFlagsT<__int64> aParameters)
{
	CombatPathRequestHover hoverRequest(arDestinationArray);
	CombatFlagsT<__int64> flags[1];
	flags[0].Flags = aParameters.Flags | (1 << 10);
	CombatPath* pPath = CombatPathUtilities_CreateCombatPath_CombatPathRequestHover(apActor, hoverRequest, flags[0]);
	BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(&hoverRequest.m_goals);
	RefCounted* pObject = hoverRequest.m_pRequest;
	if (pObject != NULL) {
		if (_InterlockedDecrement(&pObject->iRefCount) == 0) {
			pObject->Release(1);
		}
	}
	return pPath;
}
}   // namespace ns_CombatPathUtilities_CreateHoverPath

// @f4 0x1411f89a0
namespace ns_CombatPathUtilities_BuildStraightPath_Actor {
struct Localm68;

struct Member30_Localm68
{
	char data[0x8];
};

struct Localm68
{
	char pad00[0x30];
	Member30_Localm68 k30;
	char pad38[0x28];
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Pathing;
void Pathing_MakePathingLocation_Actor(unsigned __int64, void*, unsigned __int64);
void BSPathingLocation_ctor_NiPoint3(void*, unsigned __int64, void*);
unsigned __int64 CombatPathUtilities_BuildStraightPath_BSPathingLocation(void*, void*);
void BSPathingLocation_dtor(void*);

unsigned __int64 CombatPathUtilities_BuildStraightPath_Actor(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Localm68 kLocalm68;
	Pathing_MakePathingLocation_Actor(BSTSingletonSDMBase_pinstanceS_Pathing, &kLocalm68, auiArg0);
	BSPathingLocation_ctor_NiPoint3(&kLocalm68.k30, auiArg1, &kLocalm68);
	unsigned __int64 r2 = CombatPathUtilities_BuildStraightPath_BSPathingLocation(&kLocalm68, &kLocalm68.k30);
	BSPathingLocation_dtor(&kLocalm68.k30);
	BSPathingLocation_dtor(&kLocalm68);
	return r2;
}
}   // namespace ns_CombatPathUtilities_BuildStraightPath_Actor

// @f4 0x1411f8a10
namespace ns_CombatPathUtilities_BuildStraightPath_BSPathingLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x87];
    unsigned char m90; // +0x90
};

struct StackObj20
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTArray_Add_BSPathingNode(void*, void*, void*);
void* BSTArray_Add_BSVirtualPathingNode_112_uchar(void*, void*, unsigned char);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSPathingLocation_ctor_2(void*, void*);
Object* BSPathingSolution_ctor(void*);
void* BSPathingSolution_SetLoadedVirtualNodeIndices(Object*, int, int);

Object* CombatPathUtilities_BuildStraightPath_BSPathingLocation(void* apArg1, void* apArg2)
{
    unsigned char tmp[48];
    StackObj20 tmp2;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result2 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, 0);
    Object* value5;
    if (result2 != 0)
    {
        Object* result3 = (Object*)BSPathingSolution_ctor(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    void* result4 = BSPathingLocation_ctor_2(tmp, apArg1);
    BSTArray_Add_BSVirtualPathingNode_112_uchar(&value5->m8, result4, 3);
    void* result6 = BSPathingLocation_ctor_2(tmp, apArg2);
    BSTArray_Add_BSVirtualPathingNode_112_uchar(&value5->m8, result6, 3);
    BSPathingSolution_SetLoadedVirtualNodeIndices(value5, 0, 0 + 1);
    tmp2.m0 = NiPoint3_ZERO;
    tmp2.m4 = NiPoint3_ZERO_y;
    tmp2.m8 = NiPoint3_ZERO_z;
    void* result9 = BSPathingLocation_ctor_2(tmp, apArg1);
    BSTArray_Add_BSPathingNode(&value5->m90, result9, &tmp2);
    tmp2.m0 = NiPoint3_ZERO;
    tmp2.m4 = NiPoint3_ZERO_y;
    tmp2.m8 = NiPoint3_ZERO_z;
    void* result11 = BSPathingLocation_ctor_2(tmp, apArg2);
    BSTArray_Add_BSPathingNode(&value5->m90, result11, &tmp2);
    return value5;
}
}   // namespace ns_CombatPathUtilities_BuildStraightPath_BSPathingLocation

// @f4 0x1411f8b70
namespace ns_CombatPathUtilities_CalculateAlternatePathStartLocations {
void BSPathingLocation_ctor(uint64_t);
uint64_t CombatCoverActorUtilities_CalculateMantleLocation(uint64_t, uint64_t);
uint64_t BSPathingLocation_ctor_2(uint64_t, uint64_t);
void BSTArray_BSPathingStart_BSScrapArrayAllocator_Add_BSPathingLocation(uint64_t, uint64_t);
void BSPathingLocation_dtor(uint64_t);

bool CombatPathUtilities_CalculateAlternatePathStartLocations(uint64_t argument1,int64_t argument2)

{
  int value1;
  uint64_t value2;
  char value3;
  uint8_t value4 [48];
  uint8_t value5 [48];

  BSPathingLocation_ctor((uint64_t)(value4));
  value3 = (char)(CombatCoverActorUtilities_CalculateMantleLocation((uint64_t)(argument1),(uint64_t)(value4)));
  if (value3 != '\0') {
    value2 = BSPathingLocation_ctor_2((uint64_t)(value5),(uint64_t)(value4));
    BSTArray_BSPathingStart_BSScrapArrayAllocator_Add_BSPathingLocation((uint64_t)(argument2),(uint64_t)(value2));
  }
  value1 = *(int *)(argument2 + 0x18);
  BSPathingLocation_dtor((uint64_t)(value4));
  return value1 != 0;
}
}   // namespace ns_CombatPathUtilities_CalculateAlternatePathStartLocations

// @f4 0x1411f8bf0
namespace ns_CombatPathUtilities_StartFollowingPath {
// src: PC_PDB_2019 0x1411f8bf0

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t unk29;
    uint8_t unk2a;
    uint8_t flags;
    uint32_t unk2c;
    uint64_t unk30;
};

struct MatchList {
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
    Element* elements;
    uint64_t unk128;
    uint32_t count;
};

struct RefObject {
    virtual void unk00();
    virtual void Release();
    long refCount;
};

struct ResultHolder {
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
    virtual MatchList* findMatches();
};

void* CombatPathUtilities_GetChildPath(void* holder);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void* MemoryManager_Allocate(void* allocator, uint32_t size, uint32_t flags, uint32_t extra);
RefObject* CombatCoverActorUtilities_GetCoverLocation(void* context);
bool CombatCoverActorUtilities_StartMantleAnimation(void* context, RefObject* object);
void* CombatMantlePathController_ctor(void* memory, RefObject* object);
void CombatPath_AddPathController(void* holder, void* created);
void CombatPath_Fail(void* holder);

void CombatPathUtilities_StartFollowingPath(void* context, ResultHolder* holder)
{
    if (CombatPathUtilities_GetChildPath(holder) != 0)
        return;

    MatchList* list = holder->findMatches();
    if (list == 0)
        return;

    uint32_t count = list->count;
    if (count == 0)
        return;

    void* created = 0;
    for (uint32_t index = 0; index < count; ++index)
    {
        if ((list->elements[index].flags & 4) == 0)
            continue;

        if (index + 1 == 0)
            return;

        RefObject* object = CombatCoverActorUtilities_GetCoverLocation(context);
        if (object != 0)
            _InterlockedIncrement(&object->refCount);

        bool bCanMantle = CombatCoverActorUtilities_StartMantleAnimation(context, object);
        if (bCanMantle)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, 0);
            created = memory ? CombatMantlePathController_ctor(memory, object) : 0;
            CombatPath_AddPathController(holder, created);
        }
        else
        {
            CombatPath_Fail(holder);
        }

        if (object != 0) {
            long newRefCount = _InterlockedDecrement(&object->refCount);
            if (newRefCount == 0) object->Release();
        }
        return;
    }
}
}   // namespace ns_CombatPathUtilities_StartFollowingPath

// @f4 0x1411f8d30
namespace ns_CombatPathUtilities_GetStartIndex {
struct StandInPathPoint { char pad[0x2b]; uint8_t flags; char pad2[0x38 - 0x2c]; };   // src: reasoned
struct StandInPathSource {
    char pad[0x120];
    StandInPathPoint* points;
    char pad2[8];
    uint32_t numPoints;
};
struct StandInCombatPath {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16();
    virtual StandInPathSource* GetPathSource();   // vtable +0x88
};

// src: PC_PDB_2019 0x1411f8d30
uint32_t CombatPathUtilities_GetStartIndex(StandInCombatPath* apPath) {
    StandInPathSource* src = apPath->GetPathSource();
    if (!src) return 0;
    uint32_t n = src->numPoints;
    uint32_t i = 0;
    if (n == 0) return i;
    for (; i < n; i++) {
        if (src->points[i].flags & 4) return i + 1;
    }
    return 0;
}
}   // namespace ns_CombatPathUtilities_GetStartIndex

// @f4 0x1411f8d90
namespace ns_CombatPathUtilities_GetGoalIndex {
extern "C" void BSCRC32_GenerateCRC_char_ForceCaseMode(void* a, const char* name, int b, int c);
extern "C" uint32_t CombatPathingRequestMultiGoal_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathingRequestMultiGoal_GetClassType_uiclassType;

struct Cls {
    uint8_t unk00[0x198];
    uint32_t unk198;
};

extern "C" uint32_t CombatPathUtilities_GetGoalIndex(Cls* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rbx = reinterpret_cast<void*(*)(void*)>(vtbl[0x11])(self);
    if (rbx != nullptr) {
        uint32_t eax = CombatPathingRequestMultiGoal_GetClassType_local_static_guard;
        uint32_t edi;
        if ((eax & 1) == 0) {
            eax |= 1;
            uint32_t local = 0;
            CombatPathingRequestMultiGoal_GetClassType_local_static_guard = eax;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&local, "CombatPathingRequestMultiGoal", 0, 0);
            edi = local;
            CombatPathingRequestMultiGoal_GetClassType_uiclassType = edi;
        } else {
            edi = CombatPathingRequestMultiGoal_GetClassType_uiclassType;
        }
        void** vtbl2 = *reinterpret_cast<void***>(rbx);
        uint32_t r = reinterpret_cast<uint32_t(*)(void*)>(vtbl2[1])(rbx);
        if (r == edi) {
            return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rbx) + 0x198);
        }
    }
    return 0;
}
}   // namespace ns_CombatPathUtilities_GetGoalIndex

// @f4 0x1411f8f00
namespace ns_CombatPathUtilities_GetCurrentSpeed {
struct Source
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual float GetValue();
    virtual void v08();
    virtual void v09();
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
    virtual bool IsMax();
};

struct Owner
{
    char pad[0x128];
    Source source;

    int CombatPathUtilities_GetCurrentSpeed();
};

float IMovementState_NormalizeSpeed(Source* source, float value);
float CombatPath_GetNormalizedSpeed(int level);

int Owner::CombatPathUtilities_GetCurrentSpeed()
{
    if (source.IsMax())
        return 7;

    float value = IMovementState_NormalizeSpeed(&source, source.GetValue());
    int result = 0;
    for (int level = 5; level >= 1; --level)
    {
        if (value >= CombatPath_GetNormalizedSpeed(level))
        {
            result = level;
            break;
        }
    }
    return result;
}
}   // namespace ns_CombatPathUtilities_GetCurrentSpeed

// @f4 0x1411f8f90
namespace ns_CombatPathUtilities_GetDesiredSpeed {
extern "C" bool Actor_GetWantSprinting(void* self);
extern "C" bool Actor_IsPathing(void* self);
extern "C" bool Actor_GetCurrentPathingRequest(void* self, void** out);
extern "C" int CombatPathUtilities_GetSpeed();

extern "C" int CombatPathUtilities_GetDesiredSpeed(void* self)
{
    int result = 0;
    if (Actor_GetWantSprinting(self)) {
        return 7;
    }
    void* ptr = nullptr;
    if (Actor_IsPathing(self)) {
        if (Actor_GetCurrentPathingRequest(self, &ptr)) {
            void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0x100);
            void** vtbl = *reinterpret_cast<void***>(inner);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(inner);
            result = CombatPathUtilities_GetSpeed();
        }
    }
    if (ptr != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(ptr);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    return result;
}
}   // namespace ns_CombatPathUtilities_GetDesiredSpeed

// @f4 0x1411f9020
namespace ns_CombatPathUtilities_GetSpeed {
extern "C" float CombatPath_GetNormalizedSpeed(int a);

int CombatPathUtilities_GetSpeed(float a) {
    for (int i = 5; i >= 1; --i) {
        if (a >= CombatPath_GetNormalizedSpeed(i))
            return i;
    }
    return 0;
}
}   // namespace ns_CombatPathUtilities_GetSpeed

// @f4 0x1411f9070
namespace ns_CombatPathUtilities_CreateActorAvoidNode {
extern float fAvoidNodeCostSC_uValue_str;
extern float fAvoidNodeRadiusAddSC_uValue_str;

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class ActorState {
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
    virtual float GetBoundRadius() const;
    uint8_t pad[16];
};

class Actor {
public:
    bool IsQuadruped() const;

    uint8_t pad0[0xd0];
    NiPoint3 location;
    uint8_t pad1[0x128 - 0xdc];
    ActorState actorState;
    uint8_t pad2[1168 - 0x128 - sizeof(ActorState)];
};

namespace ActorUtils {
    float GetActorBoundLocation(const Actor& arActor, NiPoint3& arOut);
}

class BSPathingAvoidNode {
public:
    enum AVOID_NODE_TYPE {
        TYPE_2 = 2
    };

    BSPathingAvoidNode(const NiPoint3& p1, float radius, float cost, AVOID_NODE_TYPE type)
        : Point1(p1), fRadius(radius), fCost(cost), eType(type) {}

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

class CombatPathUtilities {
public:
    static BSPathingAvoidNode CreateActorAvoidNode(const Actor& arActor, float afAvoidNodeCost);
};

// src: PC_PDB_2019 0x1411f9070
BSPathingAvoidNode CombatPathUtilities::CreateActorAvoidNode(const Actor& arActor, float afAvoidNodeCost) {
    NiPoint3 actorLocation = arActor.location;
    float fRadius = arActor.IsQuadruped()
        ? ActorUtils::GetActorBoundLocation(arActor, actorLocation)
        : arActor.actorState.GetBoundRadius();

    float cost = (afAvoidNodeCost >= 0.0f) ? afAvoidNodeCost : fAvoidNodeCostSC_uValue_str;
    return BSPathingAvoidNode(actorLocation, fAvoidNodeRadiusAddSC_uValue_str + fRadius, cost, BSPathingAvoidNode::TYPE_2);
}
}   // namespace ns_CombatPathUtilities_CreateActorAvoidNode

// @f4 0x1411f9150
namespace ns_CombatPathUtilities_CalculateFollowDistance {
float Actor_GetRadius(void* object);

float CombatPathUtilities_CalculateFollowDistance(void* first, void* second, float offset)
{
    float firstValue = Actor_GetRadius(first);
    float total = firstValue + offset;
    float secondValue = Actor_GetRadius(second);
    return secondValue + total;
}
}   // namespace ns_CombatPathUtilities_CalculateFollowDistance

// @f4 0x1411f91a0
namespace ns_CombatPathUtilities_GetCurrentPath {
struct MemoryManager;

extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint8_t IMovementQueryPathFollowing_TypeString;

struct Request {
    long refCount;
};

extern "C" void BSPathingSolution_dtor(Request* request);
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
extern "C" void MemoryManager_Deallocate(uint64_t* heap, Request* object, int mode);

static inline void ReleaseRequest(Request* request)
{
    if (request && _InterlockedDecrement(reinterpret_cast<long*>(&request->refCount)) == 0) {
        BSPathingSolution_dtor(request);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<MemoryManager*>(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer)), reinterpret_cast<int32_t*>(&MemoryManager_Instance_uiinitFence));
        MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer), request, 0);
    }
}

struct Item {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual float unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual bool unk38(Request** out) = 0;
};

struct Inner {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual Item* unk18(void* key) = 0;
};

struct Wrapper {
    Inner* inner;
};

struct Dest {
    void* unk00;
    float value;
};

struct StoredValue {
    Request* request;
    float value;
};

extern "C" Wrapper* Actor_QMovementControllerNPC(void* provider, Dest* dest);
extern "C" void BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(Dest* dest, const StoredValue* value);

bool CombatPathUtilities_GetCurrentPath(void* provider, Dest* dest)
{
    bool changed = false;
    Request* request = 0;
    Wrapper* wrapper = Actor_QMovementControllerNPC(provider, dest);
    Item* item = wrapper->inner->unk18(&IMovementQueryPathFollowing_TypeString);
    if (item != 0 && item->unk38(&request))
    {
        float value = item->unk18();
        StoredValue stored;
        stored.request = request;
        if (stored.request)
            _InterlockedIncrement(reinterpret_cast<long*>(&stored.request->refCount));
        Request* held = stored.request;
        stored.value = value;
        BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(dest, &stored);
        dest->value = value;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            Request* toRelease = stored.request;
            BSPathingSolution_dtor(toRelease);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<MemoryManager*>(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer)), reinterpret_cast<int32_t*>(&MemoryManager_Instance_uiinitFence));
            MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer), toRelease, 0);
        }
        changed = true;
    }
    ReleaseRequest(request);
    return changed;
}
}   // namespace ns_CombatPathUtilities_GetCurrentPath

// @f4 0x1411f9300
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatPathUtilities_CheckLocationNearPath_NiPoint3 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


class MovementMessage;
class BSPathingSolution;

// src: PDB 1.10.155 (node and action types); location is the node's first member
class BSPathingNode
{
public:
    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
    NiPoint3 Tangent;
};

// src: PC_PDB_2019 (solution pointer type and pointer layout)
template <>
class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingSolution* pPtr;
};

// src: PDB 1.10.155 (base, node array and methods)
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    bool ComputeLocationFromParameter(float parameter, NiPoint3A& location) const;

    BSPathingNode* GetLastNode()
    {
        if (CurrentPathingNodes.size == 0)
            return nullptr;
        return &static_cast<BSPathingNode*>(CurrentPathingNodes.QBuffer())[CurrentPathingNodes.size - 1];
    }

    // src: inferred boundary of the unmodeled state before CurrentPathingNodes
    std::aligned_storage<0x8c, 4>::type pathState;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
};

// src: PDB 1.10.155 (tuple type and member names)
template <class T, class U>
struct BSTTuple
{
    T First;
    U Second;
};

// src: PDB 1.10.155 (scrap array and allocator)
void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    void Release()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    bool InitialReserve(unsigned int count)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(T));
    }

    T& operator[](unsigned int index)
    {
        return static_cast<T*>(this->QBuffer())[index];
    }
};

// src: PC_PDB_2019 (solution fields)
class CombatPathingSolution
{
public:
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    float fPosition;
};

// src: reasoned name for the path segment visitor; members are its reference captures
struct NearPathSegmentVisitor
{
    NearPathSegmentVisitor(BSPathingLocation& location, const CombatPathingSolution& path,
                           float& maxDistanceSquared, BSScrapArray<BSTTuple<NiPoint3, float>>& closestLocations)
        : location(location), path(path), maxDistanceSquared(maxDistanceSquared), closestLocations(closestLocations)
    {
    }

    BSPathingLocation& location;
    const CombatPathingSolution& path;
    float& maxDistanceSquared;
    BSScrapArray<BSTTuple<NiPoint3, float>>& closestLocations;
};

void CombatPathingSolution_ForEachPathSegment_lambda_3d75c1ac(const CombatPathingSolution& path, const NearPathSegmentVisitor& visitor);

// src: PC_PDB_2019 0x1410b4720
class CombatUtilities
{
public:
    static bool CheckNavmeshLineOfSight(BSPathingLocation& location, const NiPoint3& point);
};

class CombatPathUtilities
{
public:
    static bool CheckLocationNearPath(const CombatPathingSolution& arPath, BSPathingLocation& arLocation,
                                      float afDistance, NiPoint3& arClosestLocation);
};

// src: PC_PDB_2019 0x1411f9300
bool CombatPathUtilities::CheckLocationNearPath(const CombatPathingSolution& arPath, BSPathingLocation& arLocation,
                                              float afDistance, NiPoint3& arClosestLocation)
{
    bool found = false;
    __declspec(align(16)) NiPoint3A currentPathLocation;
    if (arPath.spPath.pPtr && arPath.spPath.pPtr->CurrentPathingNodes.size >= 2 &&
        arPath.spPath.pPtr->ComputeLocationFromParameter(arPath.fPosition, currentPathLocation))
    {
        const NiPoint3 lastLocation = arPath.spPath.pPtr->GetLastNode()->Location.Location;
        NiPoint3 direction = lastLocation;
        direction.z -= currentPathLocation.z;
        direction.x -= currentPathLocation.x;
        direction.y -= currentPathLocation.y;
        const float lengthSquared = direction.Dot(direction);
        // Q14: Keep the component products separate before summing the projection.
        NiPoint3 offset;
        offset.x = arLocation.Location.x - currentPathLocation.x;
        offset.z = arLocation.Location.z - currentPathLocation.z;
        offset.y = arLocation.Location.y - currentPathLocation.y;
        direction.x *= offset.x;
        direction.y *= offset.y;
        direction.z *= offset.z;
        const float projection = (direction.y + direction.x + direction.z) / lengthSquared;
        if (projection >= 0.0f && !(projection > 1.0f))
        {
            float fmaxDistanceSquared = afDistance * afDistance;
            BSScrapArray<BSTTuple<NiPoint3, float>> closestLocationArray;
            BSTArrayBase_ctor(&closestLocationArray);
            closestLocationArray.InitialReserve(16);
            CombatPathingSolution_ForEachPathSegment_lambda_3d75c1ac(arPath, NearPathSegmentVisitor(arLocation, arPath, fmaxDistanceSquared, closestLocationArray));

            for (unsigned int index = 0; index < closestLocationArray.size; ++index)
            {
                if (found)
                    break;

                found = CombatUtilities::CheckNavmeshLineOfSight(arLocation, closestLocationArray[index].First);
                arClosestLocation = found ? closestLocationArray[index].First : arClosestLocation;
            }
            closestLocationArray.Release();
        }
    }
    return found;
}
}   // namespace ns_CombatPathUtilities_CheckLocationNearPath_NiPoint3
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1411f96f0
namespace ns_CombatPathUtilities_CheckUseSharedPath {
// Counter block reached through the owner's data.
struct CountBlock
{
    uint8_t pad00[0x30];
    uint32_t count;  // 0x30
};

// Data with a counter block at 0x40.
struct OwnerData
{
    uint8_t pad00[0x40];
    CountBlock* counts;  // 0x40
};

// Packed flag word handed to the query.
struct QueryFlags
{
    uint64_t bits;

    bool IsRequested() const { return (bits >> 15) & 1; }
    bool IsForced() const { return (bits >> 34) & 1; }
};

struct QueryOwner
{
    uint8_t pad000[0x328];
    OwnerData* data;  // 0x328

    bool CombatPathUtilities_CheckUseSharedPath(QueryFlags flags);
};

bool TESObjectREFR_IsCellAttached(QueryOwner* owner);

// True when requested and either forced or the owner has more than one entry and passes its own check.
bool QueryOwner::CombatPathUtilities_CheckUseSharedPath(QueryFlags flags)
{
    if (flags.IsRequested() && (flags.IsForced() || (data && data->counts->count > 1 && TESObjectREFR_IsCellAttached(this))))
        return true;
    return false;
}
}   // namespace ns_CombatPathUtilities_CheckUseSharedPath

// @f4 0x1411f9740
namespace ns_CombatPathingSolution_CalculateLocation {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0xa0];
	unsigned int ua0;
};

unsigned char BSPathingSolution_ComputeLocationFromParameter(Type1_0*);

unsigned char CombatPathingSolution_CalculateLocation(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (v0)
	{
	if (v0->ua0 >= 2)
	{
	unsigned char r0 = BSPathingSolution_ComputeLocationFromParameter(v0);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_CombatPathingSolution_CalculateLocation

// @f4 0x1411f9be0
namespace ns_CombatPathingSolution_SaveGame {
extern "C" void PathingStreamSaveGame_ctor(void* self);
extern "C" void PathingStreamSaveGame_dtor(void* self);

struct VTable {
    void* unk00;
    void (*unk08)(void* self, float value);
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
    void (*unk68)(void* self, void* arg);
};

struct Obj {
    uint32_t unk00;
    uint32_t unk04;
    float unk08;
};

extern "C" void CombatPathingSolution_SaveGame(Obj* self)
{
    uint64_t local[2];
    PathingStreamSaveGame_ctor(local);
    VTable* vt = *reinterpret_cast<VTable**>(local);
    vt->unk68(local, self);
    vt = *reinterpret_cast<VTable**>(local);
    vt->unk08(local, self->unk08);
    PathingStreamSaveGame_dtor(local);
}
}   // namespace ns_CombatPathingSolution_SaveGame

// @f4 0x1411f9c30
namespace ns_CombatPathingSolution_LoadGame {
extern "C" void PathingStreamLoadGame_ctor(void* self);
extern "C" void PathingStreamLoadGame_dtor(void* self);

struct CombatPathingSolution_LoadGame_Struct {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void CombatPathingSolution_LoadGame(CombatPathingSolution_LoadGame_Struct* self)
{
    uint64_t obj[2];
    PathingStreamLoadGame_ctor(&obj);
    void** vtable = *reinterpret_cast<void***>(&obj);
    reinterpret_cast<void(*)(void*, CombatPathingSolution_LoadGame_Struct*)>(vtable[0x70 / 8])(&obj, self);
    vtable = *reinterpret_cast<void***>(&obj);
    reinterpret_cast<void(*)(void*, uint64_t*)>(vtable[1])(&obj, &self->unk08);
    PathingStreamLoadGame_dtor(&obj);
}
}   // namespace ns_CombatPathingSolution_LoadGame

// @f4 0x1411fa240
namespace ns_CombatApproachTargetPathController_LoadGame {
void CombatPathController_LoadGame(void* self, void* stream) throw();
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(void* stream, void* p) throw();
void* BGSLoadGameBuffer_LoadDataEndian(void* stream, void* buf, uint32_t size, uint32_t align) throw();
void CombatFlagsT_int_LoadGame(void* p, void* stream) throw();
void AITimer_LoadGame(void* p, void* stream) throw();

struct CombatApproachTargetPathController
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void LoadGame(void* stream);

    char pad8[0x10];
    char f18[4];
    char f1c[4];
    char f20[4];
    char f24[4];
    char f28[4];
    char f2c[4];
    char pad30[4];
    char f34[4];
};

void CombatApproachTargetPathController::LoadGame(void* stream)
{
    CombatPathController_LoadGame(this, stream);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(stream, f18);
    BGSLoadGameBuffer_LoadDataEndian(stream, f1c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, f20, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, f24, 4, 4);
    CombatFlagsT_int_LoadGame(f34, stream);
    BGSLoadGameBuffer_LoadDataEndian(stream, f28, 4, 4);
    AITimer_LoadGame(f2c, stream);
}
}   // namespace ns_CombatApproachTargetPathController_LoadGame

// @f4 0x1411fa2e0
namespace ns_CombatApproachTargetPathController_GetObjectType {
extern uint32_t CombatApproachTargetPathController_GetClassType_local_static_guard, CombatApproachTargetPathController_GetClassType_uiclassType;
extern const char str_CombatApproachTargetPathController[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatApproachTargetPathController; caches the registered type ID.
uint32_t CombatApproachTargetPathController_GetObjectType() {
    if (!(CombatApproachTargetPathController_GetClassType_local_static_guard & 1)) {
        CombatApproachTargetPathController_GetClassType_local_static_guard |= 1;
        return CombatApproachTargetPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatApproachTargetPathController);
    }
    return CombatApproachTargetPathController_GetClassType_uiclassType;
}
}   // namespace ns_CombatApproachTargetPathController_GetObjectType

// @f4 0x1411fa370
namespace ns_CombatFollowTargetPathController_ctor {
extern long NiRefObject_ms_uiObjects;

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;   // 0x08
};

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : handle(0) {}
    uint32_t handle;
};

class Actor;

template <class T, class U>
class BSPointerHandle : public U
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& other) throw() : U(other) {}
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class CombatPathController : public NiRefObject
{
public:
    CombatPathController() : pad10(0) {}
    virtual ~CombatPathController() throw();

    void* pad10;            // 0x10
};

class CombatAimController;

struct NiPointer_CombatAimController
{
    NiPointer_CombatAimController() throw() : p(0) {}
    CombatAimController* p;
};

struct AITimer
{
    AITimer() throw() : a(-FLT_MAX), b(-FLT_MAX) {}
    float a;
    float b;
};

class CombatFollowTargetPathController : public CombatPathController
{
public:
    CombatFollowTargetPathController(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget, float afDistance, CombatFlagsT<int> aFlags);
    virtual ~CombatFollowTargetPathController() throw();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x18
    float fDistance;                                                  // 0x1c
    AITimer UpdateTimer;                                              // 0x20
    NiPointer_CombatAimController spAimController;                             // 0x28
    CombatFlagsT<int> Flags;                                          // 0x30
};

// src: PC_PDB_2019 0x1411fa370
CombatFollowTargetPathController::CombatFollowTargetPathController(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget, float afDistance, CombatFlagsT<int> aFlags)
    : hTarget(ahTarget), fDistance(afDistance), Flags(aFlags)
{
}
}   // namespace ns_CombatFollowTargetPathController_ctor

// @f4 0x1411fa9b0
namespace ns_CombatFollowTargetPathController_Shutdown {
extern void CombatPath_ResetSpeed(void* value);

void CombatFollowTargetPathController_Shutdown(void*, void* value)
{
    CombatPath_ResetSpeed(value);
}
}   // namespace ns_CombatFollowTargetPathController_Shutdown

// @f4 0x1411faaa0
namespace ns_CombatFollowTargetPathController_LoadGame {
// Reference-counted base object.  src: reasoned (lock inc/dec at +8, DeleteThis via vtable slot 1)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
};

// Reference-counting smart pointer.  src: reasoned
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = _ptr;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

struct SaveGameBuffer;

// A record that is read back from a save buffer.  src: reasoned
struct LoadedRecordData {
    void CombatFollowTargetPathController_LoadGame(SaveGameBuffer* buffer);

    char base[0x18];
    uint32_t id;
    uint32_t flags;
    char block20[8];
    NiPointer<NiRefObject> object;
    char block30[8];
};

void CombatPathController_LoadGame(LoadedRecordData* record, SaveGameBuffer* buffer);
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(SaveGameBuffer* buffer, uint32_t* value);
void BGSLoadGameBuffer_LoadDataEndian(SaveGameBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);
void AITimer_LoadGame(void* block, SaveGameBuffer* buffer);
NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(SaveGameBuffer* buffer);
void CombatFlagsT_int_LoadGame(void* block, SaveGameBuffer* buffer);

// Reads the record's fields back from the save buffer.
void LoadedRecordData::CombatFollowTargetPathController_LoadGame(SaveGameBuffer* buffer)
{
    CombatPathController_LoadGame(this, buffer);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(buffer, &id);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &flags, 4, 4);
    AITimer_LoadGame(block20, buffer);
    object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(buffer);
    CombatFlagsT_int_LoadGame(block30, buffer);
}
}   // namespace ns_CombatFollowTargetPathController_LoadGame

// @f4 0x1411fab30
namespace ns_CombatFollowTargetPathController_GetObjectType {
extern int32_t CombatFollowTargetPathController_GetClassType_local_static_guard;
extern int32_t CombatFollowTargetPathController_GetClassType_uiclassType;

int32_t CombatObjectBase_GenerateClassType(const char* name);

int32_t CombatFollowTargetPathController_GetObjectType()
{
    int32_t flag = CombatFollowTargetPathController_GetClassType_local_static_guard;
    if ((flag & 1) == 0) {
        flag |= 1;
        const char* name = "CombatFollowTargetPathController";
        CombatFollowTargetPathController_GetClassType_local_static_guard = flag;
        int32_t result = CombatObjectBase_GenerateClassType(name);
        CombatFollowTargetPathController_GetClassType_uiclassType = result;
        return result;
    }
    return CombatFollowTargetPathController_GetClassType_uiclassType;
}
}   // namespace ns_CombatFollowTargetPathController_GetObjectType

// @f4 0x1411fab70
namespace ns_CombatPathingGoalPolicyRetreat_IsGoal {
__forceinline void accumulate(float& innerSum, float& sqB, float& sqC, float& total, float& sqA, float& thresholdBase, __int64& a0, float& thresholdSq)
{
    innerSum = (float)(sqB + sqC);
    total = (float)(innerSum + sqA);
    thresholdBase = (float)(*(float*)((char*)((__int64)(a0)) + 20));
    thresholdSq = (float)(thresholdBase * thresholdBase);
}

unsigned char CombatPathingGoalPolicyRetreat_IsGoal(__int64 a0, __int64 a1)
{
    float baseC;
    float baseA;
    float diffB;
    float diffA;
    float diffC;
    float sqA;
    float sqB;
    float sqC;
    float innerSum;
    float total;
    float thresholdBase;
    float thresholdSq;
    unsigned char result;

    baseC = (float)(*(float*)((char*)((__int64)(a0)) + 12));
    baseA = (float)(*(float*)((char*)((__int64)(a0)) + 16));
    {
        float baseB;
        baseB = (float)(*(float*)((char*)((__int64)(a0)) + 8));
        diffB = (float)(baseB - (float)*(float*)((char*)((__int64)(a1)) + 0x10));
    }
    diffA = (float)(baseA - (float)*(float*)((char*)((__int64)(a1)) + 24));
    sqA = (float)(diffA * diffA);
    diffC = (float)(baseC - (float)*(float*)((char*)((__int64)(a1)) + 0x14));
    sqB = (float)(diffB * diffB);
    sqC = (float)(diffC * diffC);
    {
        float& innerSumRef = innerSum;
        float& sqBRef = sqB;
        float& sqCRef = sqC;
        float& totalRef = total;
        float& sqARef = sqA;
        float& thresholdBaseRef = thresholdBase;
        __int64& a0Ref = a0;
        float& thresholdSqRef = thresholdSq;
        innerSumRef = (float)(sqBRef + sqCRef);
        totalRef = (float)(innerSumRef + sqARef);
        thresholdBaseRef = (float)(*(float*)((char*)((__int64)(a0Ref)) + 20));
        thresholdSqRef = (float)(thresholdBaseRef * thresholdBaseRef);
    }
    result = (bool)(total >= thresholdSq);
    return (unsigned char)(result);
}
}   // namespace ns_CombatPathingGoalPolicyRetreat_IsGoal

// @f4 0x1411fac20
namespace ns_CombatPathingGoalPolicyRetreat_SaveGame {
// Growable byte stream: data pointer, capacity and write position.
struct ByteStream
{
    void*    vtable;    // 00
    char*    data;      // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(ByteStream* stream, uint32_t required);

struct Point3
{
    float x, y, z;

    Point3(const Point3& other) : x(other.x), y(other.y), z(other.z) {}
};

// A point and a radius, written to a byte stream as four floats.
struct PointRadius
{
    void*  vtable;    // 00
    Point3 position;  // 08
    float  radius;    // 14

    void CombatPathingGoalPolicyRetreat_SaveGame(ByteStream* stream) const;
};

void PointRadius::CombatPathingGoalPolicyRetreat_SaveGame(ByteStream* stream) const
{
    Point3 pos = position;
    uint32_t end = stream->size + sizeof(Point3);
    if (end > stream->capacity)
        BGSSaveGameBuffer_ExpandBuffer(stream, end);
    Point3* dst = (Point3*)(stream->data + stream->size);
    dst->x = pos.x;
    dst->y = pos.y;
    dst->z = pos.z;
    stream->size = end;

    float r = radius;
    end = stream->size + sizeof(float);
    if (end > stream->capacity)
        BGSSaveGameBuffer_ExpandBuffer(stream, end);
    *(float*)(stream->data + stream->size) = r;
    stream->size = end;
}
}   // namespace ns_CombatPathingGoalPolicyRetreat_SaveGame

// @f4 0x1411facd0
namespace ns_CombatPathingGoalPolicyRetreat_LoadGame {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* out, uint32_t size, uint32_t count);

extern "C" void CombatPathingGoalPolicyRetreat_LoadGame(void* self, void* reader)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BGSLoadGameBuffer_LoadDataEndian(reader, p + 8, 0xC, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, p + 0x14, 4, 4);
}
}   // namespace ns_CombatPathingGoalPolicyRetreat_LoadGame

// @f4 0x1411fad20
namespace ns_CombatPathingGoalPolicyFollow_ctor_Actor {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    unsigned char m28;
    uint8_t pad29[0x3];
    int m2c;
    float m30;
    float m34;
    unsigned char m38;
    uint8_t pad39[0xf];
    unsigned char m48;
    uint8_t pad49[0x7];
    __int64 m50;
    void* m58;
    int m60;
};

float Actor_GetPathingRadius(void*);
void Actor_GetActorHandle(void*, void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

Object* CombatPathingGoalPolicyFollow_ctor_Actor(Object* apArg1, void* apArg2, float apArg3)
{
    apArg1->m0 = 0;
    Actor_GetActorHandle(apArg2, &apArg1->m28);
    apArg1->m2c = 0;
    float result2 = Actor_GetPathingRadius(apArg2);
    apArg1->m34 = apArg3;
    apArg1->m30 = result2;
    BSTArrayHeapAllocator_ctor(&apArg1->m38);
    BSTArrayBase_ctor(&apArg1->m48);
    (&apArg1->m50)[0] = -1;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    return apArg1;
}
}   // namespace ns_CombatPathingGoalPolicyFollow_ctor_Actor

// @f4 0x1411fadb0
namespace ns_CombatPathingGoalPolicyFollow_operator_assign {
extern "C" void BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(void* dst, void* src);

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12[6];
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint8_t unk24[4];
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint8_t unk38[0x20];
    uint64_t unk58;
    uint32_t unk60;
};

extern "C" void CombatPathingGoalPolicyFollow_operator_assign(Cls* self, Cls* other)
{
    uint64_t* src58 = &other->unk58;
    uint64_t* dst58 = &self->unk58;
    self->unk00 = other->unk00;
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    self->unk18 = other->unk18;
    self->unk1c = other->unk1c;
    self->unk20 = other->unk20;
    self->unk28 = other->unk28;
    self->unk30 = other->unk30;
    self->unk2c = other->unk2c;
    self->unk34 = other->unk34;
    BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(dst58, src58);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(dst58) + 8) =
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src58) + 8);
}
}   // namespace ns_CombatPathingGoalPolicyFollow_operator_assign

// @f4 0x1411fae30
namespace ns_CombatPathingGoalPolicyFollow_Update {
// Resolves the form id to its object and swaps the object into the intrusive-pointer
// slot at `object`.  src: reasoned name
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* key, void** object);

// Reads the object's measured value.  src: reasoned name
extern "C" float Actor_GetAimHeading(void* object);

// Copies the object's current state into the slot; false when there is none.  src: reasoned name
extern "C" bool CombatPathUtilities_GetCurrentPath(void* object, void* slot);

// Drops whatever the slot holds.  src: reasoned name
extern "C" void CombatPathingSolution_Clear(void* slot);

// The value used when the object is missing.  src: reasoned name
extern "C" const float real_7f7fffff;

struct RefObject;

// The virtual table of the ref-counted payload.  src: reasoned name
struct RefObjectVtbl {
    void (*unknown0)(RefObject*);  // +0x00
    void (*release)(RefObject*);   // +0x08
};

// The ref-counted payload embedded in the object at +0x20.  src: reasoned name
struct RefObject {
    RefObjectVtbl* vtbl;     // +0x00
    volatile long refCount;  // +0x08
};

// The intrusive-pointer slot the form lookup fills; the resolved object is in the
// first word, the lookup's outgoing pointer in the second.  src: reasoned name
struct ObjectSlot {
    void* object;    // +0x00
    void* previous;  // +0x08
};

// The holder: the current form id, a cached value and a managed slot.  src: reasoned name
struct ValueHolder {
    char pad28[0x28];
    uint32_t formId;      // +0x28
    float value;          // +0x2c
    char pad30[0x58 - 0x30];
    void* slot;           // +0x58
};

// Refreshes the cached value from the object the form id resolves to.
void CombatPathingGoalPolicyFollow_Update(ValueHolder* self)
{
    uint32_t key = self->formId;
    ObjectSlot found;
    found.object = NULL;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&key, &found.object);
    void* object = found.object;

    self->value = object != NULL ? Actor_GetAimHeading(object) : real_7f7fffff;

    if (object == NULL || !CombatPathUtilities_GetCurrentPath(object, &self->slot))
        CombatPathingSolution_Clear(&self->slot);

    if (object != NULL) {
        RefObject* ref = reinterpret_cast<RefObject*>(static_cast<char*>(object) + 0x20);
        long count = _InterlockedDecrement(&ref->refCount);
        if ((count & 0x3ff) == 0)
            ref->vtbl->release(ref);
    }
}
}   // namespace ns_CombatPathingGoalPolicyFollow_Update

// @f4 0x1411fbad0
namespace ns_CombatPathingGoalPolicyFollow_IsGoal {
class CombatUtilities {
public:
    template <class A, class B, class C>
    static bool CheckDistanceCloser(const A& a, const B& b, const C& c);
};

struct BSFastNavmeshTriLocationOwner {
    virtual void unused0();
    virtual unsigned int GetNavmeshID();
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriLocationOwner* pNavmesh;
    unsigned int uiPad08;
    unsigned int uiPad0C;
};

class CombatPathingGoalPolicy {
public:
    enum RESULT {
        RESULT_None = 0,
        RESULT_Unchanged = 1,
        RESULT_Changed = 2,
    };
};

class CombatNavmeshSearchNode {
public:
    BSFastNavmeshTriLocationOwner* pNavmesh;
    unsigned short usTriangle;
};

struct GoalLocation {
    unsigned int uiKey;
    float fValue;
    NiPoint3 kPoint;
};

struct GoalLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    GoalLocation& operator[](unsigned int i) { return static_cast<GoalLocation*>(data)[i]; }
};

class CombatPathingGoalPolicyFollow {
public:
    char unused00[40];
    unsigned int hTarget;
    float fTargetAimHeading;
    float fTargetRadius;
    float fDistance;
    GoalLocationArray kGoalLocations;
    unsigned int uiDesiredGoalIndex;
    unsigned int uiCurrentGoalIndex;

    static int CompareKeys(unsigned int a, unsigned int b) {
        return a > b ? 1 : (a < b ? -1 : 0);
    }
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode);
};

CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyFollow::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    int result = 0;
    unsigned int key = (arNode.pNavmesh->GetNavmeshID() << 16) | arNode.usTriangle;
    int found = -1;
    bool hit = false;
    if (kGoalLocations.size == 0) {
        found = 0;
    } else {
        int hi = kGoalLocations.size - 1;
        int lo = 0;
        while (lo <= hi && found == -1) {
            unsigned int k = kGoalLocations[lo + ((hi - lo) >> 1)].uiKey;
            int mid = lo + ((hi - lo) >> 1);
            int compare = CompareKeys(key, k);
            if (compare > 0) {
                lo = mid + 1;
            } else if (compare < 0) {
                hi = mid - 1;
            } else {
                found = mid;
                hit = true;
            }
        }
        if (found == -1)
            found = lo;
    }
    unsigned int index = hit ? found : 0xFFFFFFFFu;
    if (index != 0xFFFFFFFFu) {
        unsigned int desired = uiDesiredGoalIndex;
        if (index == desired
            || uiCurrentGoalIndex == 0xFFFFFFFF
            || CombatUtilities::CheckDistanceCloser(kGoalLocations[index].kPoint, kGoalLocations[uiCurrentGoalIndex].kPoint, kGoalLocations[desired].kPoint)) {
            uiCurrentGoalIndex = index;
            result = (index != desired) + 1;
        }
    }
    return (CombatPathingGoalPolicy::RESULT)result;
}
}   // namespace ns_CombatPathingGoalPolicyFollow_IsGoal

// @f4 0x1411fbdf0
namespace ns_CombatPathingTweener_ctor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    float m20; // +0x20
    float m24; // +0x24
    float m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
};

struct StackObj48
{
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char CombatPathingTweener_vftable[];
Object3* Actor_GetActorHandle(void*, void*, Object2*);

void* CombatPathingTweener_ctor(Object* apArg1, void* apArg2, Object2* apArg3, float apArg4, float apArg5, float apArg6)
{
    StackObj48 tmp;
    apArg1->m0 = NiRefObject_vftable;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = CombatPathingTweener_vftable;
    (&apArg1->m10)[0] = 0;
    apArg1->m14 = apArg3->m0;
    apArg1->m18 = apArg3->m4;
    (&apArg1->m1c)[0] = apArg3->m8;
    apArg1->m2c = 0;
    apArg1->m20 = apArg4;
    apArg1->m24 = apArg5;
    apArg1->m28 = apArg6;
    apArg1->m10 = (Actor_GetActorHandle(apArg2, &tmp, apArg3))->m0;
    return apArg1;
}
}   // namespace ns_CombatPathingTweener_ctor

// @f4 0x1411fc050
namespace ns_CombatPathingTweener_SaveGame {
// src: PC_PDB_2019 0x1411fc050

class Actor;
class TESForm;
class HandleManager;
class CombatObject;
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(unsigned int h) : m_handle(h) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    NiPointer& operator=(const NiPointer& o) { m_pObject = o.m_pObject; return *this; }
    operator T*() const { return m_pObject; }
};

struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
struct ActorLayout { char m_pad00[0x20]; BSHandleRefObject m_refObject; };
static inline void releaseRefr(Actor* p) throw() {
    BSHandleRefObject* rc = &((ActorLayout*)p)->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3() : x(0), y(0), z(0) {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char* Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

    void SaveFormID(const TESForm* apForm, unsigned int auiUnk) throw();
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiAlignment, unsigned int auiUnk) throw();

    template <class T>
    void SaveData(const T* apData, unsigned int auiSize, unsigned int auiUnk = 1) {
        if (auiSize == sizeof(T)) {
            T val = *apData;
            unsigned int newPos = iBufferPosition + auiSize;
            if (newPos > iBufferSize)
                ExpandBuffer(newPos);
            *(T*)(Buffer + iBufferPosition) = val;
            iBufferPosition = newPos;
        } else {
            SaveDataEndian(apData, auiSize, sizeof(T), auiUnk);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);
    friend class CombatPathingTweener;
};

template <class T1, class T2, class T3, class T4>
class CombatObjectT {
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class CombatPathingTweener : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    char m_pad00[8];
    ActorPtrHandle hActor;
    NiPoint3 TargetLocation;
    float fTargetAngle;
    float fStartTime;
    float fEndTime;
    float fCurrentTime;

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1411fc050
void CombatPathingTweener::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);

    {
        ActorPtrHandle hc = hActor;
        NiPointer<Actor> sp;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hc, sp);
        struct ActorRef { Actor* p; };
        ActorRef ar = { sp };
        apSaveGameBuffer->SaveFormID((const TESForm*)ar.p, 0);
        if (ar.p)
            releaseRefr(ar.p);
    }

    apSaveGameBuffer->SaveData(&TargetLocation, 12);
    apSaveGameBuffer->SaveData(&fTargetAngle, 4);
    apSaveGameBuffer->SaveData(&fStartTime, 4);
    apSaveGameBuffer->SaveData(&fEndTime, 4);
    apSaveGameBuffer->SaveData(&fCurrentTime, 4);
}
}   // namespace ns_CombatPathingTweener_SaveGame

// @f4 0x1411fc1d0
namespace ns_CombatPathingTweener_LoadGame {
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::LoadGame
void CombatObjectT_LoadGame_CombatObject(void* apThis, void* apLoadGameBuffer);

// BGSLoadGameBuffer::LoadFormID<Actor,BSUntypedPointerHandle<21,5>>
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(void* apLoadGameBuffer, unsigned int* apHandle);

// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(void* apLoadGameBuffer, void* apData, unsigned int auiDataSize, unsigned int auiElementSize);

struct CombatPathingTweener  // src: PDB 1.10.155
{
    unsigned char base[0x10];
    unsigned int hActor;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >  // src: PDB 1.10.155
    struct
    {
        float x;
        float y;
        float z;
    } TargetLocation;  // src: PDB 1.10.155
    float fTargetAngle;   // src: PDB 1.10.155
    float fStartTime;     // src: PDB 1.10.155
    float fEndTime;       // src: PDB 1.10.155
    float fCurrentTime;   // src: PDB 1.10.155
};

// CombatPathingTweener::LoadGame  // src: PDB 1.10.155
// Restores the tweener's state from a save-game buffer.
void CombatPathingTweener_LoadGame(CombatPathingTweener* apThis, void* apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatObject(apThis, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &apThis->hActor);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->TargetLocation, sizeof(apThis->TargetLocation), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fTargetAngle, sizeof(apThis->fTargetAngle), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fStartTime, sizeof(apThis->fStartTime), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fEndTime, sizeof(apThis->fEndTime), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fCurrentTime, sizeof(apThis->fCurrentTime), sizeof(float));
}
}   // namespace ns_CombatPathingTweener_LoadGame

// @f4 0x1411fc270
namespace ns_CombatPathingTweener_GetObjectType {
extern uint32_t CombatPathingTweener_GetClassType_local_static_guard, CombatPathingTweener_GetClassType_uiclassType;
extern const char str_CombatPathingTweener[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathingTweener; caches the registered type ID.
uint32_t CombatPathingTweener_GetObjectType() {
    if (!(CombatPathingTweener_GetClassType_local_static_guard & 1)) {
        CombatPathingTweener_GetClassType_local_static_guard |= 1;
        return CombatPathingTweener_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathingTweener);
    }
    return CombatPathingTweener_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingTweener_GetObjectType

// @f4 0x1411fc2b0
namespace ns_CombatPathMovementMessage_Write {
class CombatPathMovementMessage;

void CombatPathMovementMessage_Write(CombatPathMovementMessage*)
{
}
}   // namespace ns_CombatPathMovementMessage_Write

// @f4 0x1411fc2c0
namespace ns_CombatPathMovementMessage_Read {
class CombatPathMovementMessage;

void CombatPathMovementMessage_Read(CombatPathMovementMessage*)
{
}
}   // namespace ns_CombatPathMovementMessage_Read

// @f4 0x1411fc2d0
namespace ns_CombatPathMovementMessage_GetMessageType {
extern uint32_t CombatPathMovementMessage_GetClassType_local_static_guard, CombatPathMovementMessage_GetClassType_uiclassType;
extern const char str_CombatPathMovementMessage[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathMovementMessage; caches the registered type ID.
uint32_t CombatPathMovementMessage_GetMessageType() {
    if (!(CombatPathMovementMessage_GetClassType_local_static_guard & 1)) {
        CombatPathMovementMessage_GetClassType_local_static_guard |= 1;
        return CombatPathMovementMessage_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathMovementMessage);
    }
    return CombatPathMovementMessage_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathMovementMessage_GetMessageType

// @f4 0x1411fc310
namespace ns_CombatPathMovementMessage_GetType {
extern uint32_t CombatPathMovementMessage_GetClassType_local_static_guard, CombatPathMovementMessage_GetClassType_uiclassType;
extern const char str_CombatPathMovementMessage[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathMovementMessage; caches the registered type ID.
uint32_t CombatPathMovementMessage_GetType() {
    if (!(CombatPathMovementMessage_GetClassType_local_static_guard & 1)) {
        CombatPathMovementMessage_GetClassType_local_static_guard |= 1;
        return CombatPathMovementMessage_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathMovementMessage);
    }
    return CombatPathMovementMessage_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathMovementMessage_GetType

// @f4 0x1411fc620
namespace ns_CalculateRelativeSpeed {
// src: PDB parameter type of Actor::GetLinearVelocity
class NiPoint3
{
public:
    __m128 xyz;
};

// src: PC_PDB_2019, owner of GetLinearVelocity
class Actor
{
public:
    virtual void GetLinearVelocity(NiPoint3& velocity) const;

    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknownA0;
    uintptr_t unknownA8;
    uintptr_t unknownB0;
    uintptr_t unknownB8;
    uintptr_t unknownC0;
    uintptr_t unknownC8;
    NiPoint3 position; // src: reasoned from the displacement calculation
};

extern const __m128 DirectX_g_XMInfinity;

// src: reasoned from the order of the three components
static inline __m128 SumXYZ(__m128 value)
{
    __m128 shuffled = _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 1, 2, 1));
    value = _mm_add_ss(value, shuffled);
    shuffled = _mm_shuffle_ps(shuffled, shuffled, _MM_SHUFFLE(1, 1, 1, 1));
    value = _mm_add_ss(value, shuffled);
    return _mm_shuffle_ps(value, value, 0);
}

static inline __m128 SumXZY(__m128 value)
{
    __m128 shuffled = _mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 2, 1, 2));
    value = _mm_add_ss(value, shuffled);
    shuffled = _mm_shuffle_ps(shuffled, shuffled, _MM_SHUFFLE(1, 1, 1, 1));
    value = _mm_add_ss(value, shuffled);
    return _mm_shuffle_ps(value, value, 0);
}

// src: reasoned from the square root and comparison mask
static inline __m128 MaskedSqrt(__m128 squaredLength)
{
    const __m128 length = _mm_sqrt_ps(squaredLength);
    return _mm_and_ps(_mm_cmpneq_ps(_mm_load_ps(DirectX_g_XMInfinity.m128_f32), length), length);
}

// src: PC_PDB_2019 0x1411fc620
float CalculateRelativeSpeed(const Actor& arActor, const Actor& arTarget)
{
    NiPoint3 velocity;
    arTarget.Actor::GetLinearVelocity(velocity);

    const __m128 targetPosition = arTarget.position.xyz;
    const __m128 nextPosition = _mm_add_ps(velocity.xyz, targetPosition);
    const __m128 displacement = _mm_sub_ps(nextPosition, arActor.position.xyz);
    const __m128 targetDisplacement = _mm_sub_ps(nextPosition, targetPosition);
    __m128 dotProduct = _mm_mul_ps(targetDisplacement, displacement);
    __m128 lengthSquared = _mm_mul_ps(displacement, displacement);

    dotProduct = SumXYZ(dotProduct);
    lengthSquared = SumXZY(lengthSquared);
    return _mm_cvtss_f32(dotProduct) / _mm_cvtss_f32(MaskedSqrt(lengthSquared));
}
}   // namespace ns_CalculateRelativeSpeed

// @f4 0x1411fc810
namespace ns_CombatPathUtilities_lambda_f43ef186_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatPathUtilities_lambda_f43ef186_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatPathUtilities_lambda_f43ef186_operator_call

// @f4 0x1411fc890
namespace ns_CombatPathUtilities_lambda_07067bb6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatPathUtilities_lambda_07067bb6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatPathUtilities_lambda_07067bb6_operator_call

// @f4 0x1411fc920
namespace ns_CombatPathUtilities_lambda_f46a5593_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatPathUtilities_lambda_f46a5593_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CombatPathUtilities_lambda_f46a5593_operator_call

// @f4 0x1411fc940
namespace ns_CombatPathUtilities_lambda_f46a5593_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatPathUtilities_lambda_f46a5593_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatPathUtilities_lambda_f46a5593_helper_func_cdecl

// @f4 0x1411fc990
namespace ns_CombatPathUtilities_lambda_ac34f989_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPathUtilities_lambda_ac34f989_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatPathUtilities_lambda_ac34f989_operator_call

// @f4 0x1411fc9e0
namespace ns_CombatPathUtilities_lambda_ac34f989_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPathUtilities_lambda_ac34f989_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatPathUtilities_lambda_ac34f989_helper_func_cdecl

// @f4 0x1411fca50
namespace ns_CombatPathUtilities_lambda_2d288505_operator_call {
struct Object {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct LocalReference {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object handleRef;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    LocalReference* pointer;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* handle, LocalReference** reference);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(LocalReference* reference, const void* points);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, LocalReference* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411fca50
int CombatPathUtilities_lambda_2d288505_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, &sppartner.pointer);

    LocalReference* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace ns_CombatPathUtilities_lambda_2d288505_operator_call

// @f4 0x1411fcb20
namespace ns_CombatPathUtilities_lambda_b995c300_operator_call {
struct LocalReference;
struct Reference;

struct Object {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct ReferenceCopy {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object handleRef;
};

struct Params {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    ReferenceCopy* pointer;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,LocalReference**);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(LocalReference*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, ReferenceCopy* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3((LocalReference*)((Reference*)reference), PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411fcb20
int CombatPathUtilities_lambda_b995c300_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (LocalReference**)((Reference**)&sppartner.pointer));

    ReferenceCopy* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace ns_CombatPathUtilities_lambda_b995c300_operator_call

// @f4 0x1411fcc70
namespace ns_BSTArray_ctor_BSTTuple_BSPointerHandle_TESObjectREFR_CombatPathUtilities {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSPointerHandle<TESObjectREFR>.  src: PC_PDB_2019 0x1411fcc70 (element type)
struct Unknown_Handle {
    Unknown_Handle(const Unknown_Handle& other) : uiHandle(other.uiHandle) {}

    uint32_t uiHandle;
};

// A BSTTuple<BSPointerHandle<TESObjectREFR>, float>.  src: PC_PDB_2019 0x1411fcc70 (element type)
struct Unknown_Tuple {
    Unknown_Tuple(const Unknown_Tuple& other) : first(other.first), second(other.second) {}

    Unknown_Handle first;
    float second;
};

// A BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR>, float>, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x1411fcc70
class Unknown_Source : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    const Unknown_Tuple* begin() const
    {
        const Unknown_Tuple* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown_Tuple*>(pBuffer);
        }
        return first;
    }
    const Unknown_Tuple* end() const
    {
        const Unknown_Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_Tuple*>(pBuffer) + size;
        }
        return last;
    }
};

// A BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR>, float>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x1411fcc70
class Unknown {
public:
    // Builds the array as a copy of a scrap-heap array.  src: PC_PDB_2019 0x1411fcc70 (converting constructor)
    Unknown* BSTArray_ctor_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator(const Unknown_Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(Unknown_Tuple));
    }

    void Add(const Unknown_Tuple& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Tuple));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Tuple*>(allocator.data) + index) Unknown_Tuple(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown* Unknown::BSTArray_ctor_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator(const Unknown_Source& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.size);
    const Unknown_Tuple* item = aCopy.begin();
    const Unknown_Tuple* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_ctor_BSTTuple_BSPointerHandle_TESObjectREFR_CombatPathUtilities

// @f4 0x1411fcd60
namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase,
// BSTArrayBase::InitialReserve)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

class TESWorldSpace;

// src: PC_PDB_2019 NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// A position in a world space.  src: PC_PDB_2019 BGSWorldLocation
struct BGSWorldLocation {
    BGSWorldLocation(const BGSWorldLocation& arLocation) : kLocation(arLocation.kLocation), pWorldSpace(arLocation.pWorldSpace) {}

    NiPoint3 kLocation;
    TESWorldSpace* pWorldSpace;
};

// src: PC_PDB_2019 BSTTuple<BGSWorldLocation,float>
struct Unknown_Tuple {
    Unknown_Tuple(const Unknown_Tuple& arTuple) : first(arTuple.first), second(arTuple.second) {}

    BGSWorldLocation first;
    float second;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const Unknown_Tuple* item) : item(item) {}
    const Unknown_Tuple& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const Unknown_Tuple* item;
};

// A BSScrapArray<BSTTuple<BGSWorldLocation,float> >.
class Unknown_ScrapArray {
public:
    Unknown_Iterator begin() const
    {
        const Unknown_Tuple* first = nullptr;
        if (base.size) {
            first = static_cast<const Unknown_Tuple*>(allocator.data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const Unknown_Tuple* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_Tuple*>(allocator.data) + base.size;
        }
        return Unknown_Iterator(last);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray<BSTTuple<BGSWorldLocation,float> > on the heap allocator.
class Unknown_Array {
public:

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(Unknown_Tuple));
    }

    void Add(const Unknown_Tuple& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Tuple));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Tuple*>(allocator.data) + index) Unknown_Tuple(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x1411fcd60
    Unknown_Array* BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator(const Unknown_ScrapArray& aCopy);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown_Array* Unknown_Array::BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator(const Unknown_ScrapArray& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator

// @f4 0x1411fcec0
namespace ns_BSTArray_Add_BSTTuple3_NiPoint3 {
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    float x, y, z;
};

template <class T1, class T2, class T3>
struct BSTTuple3
{
    BSTTuple3(T1 a, T2 b, T3 c) : first(a), second(b), third(c) {}

    T1 first;       // 0x00
    T2 second;      // 0x04
    T3 third;       // 0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    // src: PC_PDB_2019 0x1411fcec0
    template <class A, class B, class C>
    uint32_t Add(A aP0, B aP1, C aP2)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xffffffff)
        {
            T value(aP0, aP1, aP2);
            new ((T*)this->data + index) T(value);
        }
        return index;
    }

    BSTArrayBase base;      // 0x10
};

template uint32_t BSTArray<BSTTuple3<uint32_t, float, NiPoint3>, BSTArrayHeapAllocator>::Add<uint32_t, float, NiPoint3>(uint32_t, float, NiPoint3);
}   // namespace ns_BSTArray_Add_BSTTuple3_NiPoint3

// @f4 0x1411fcf60
namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_Add_BSPathingLocation {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object2
{
    uint8_t pad0[0x2b];
    unsigned char m2b;
    uint8_t pad2c[0x4];
    int m30;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable;
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void* BSPathingLocation_ctor_2(void*, void*);
void BSPathingLocation_dtor(void*);

unsigned int BSTArray_BSPathingStart_BSScrapArrayAllocator_Add_BSPathingLocation(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    unsigned char tmp2[40];
    unsigned int value = apArg1->m10;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    unsigned int result = BSTArrayBase_AddUninitialized(&apArg1->m18, &tmp, value, 0x38);
    tmp.m0 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (result != -1)
    {
        void* result2 = BSPathingLocation_ctor_2(tmp2, apArg2);
        void* value6 = (uint8_t*)apArg1->m8 + ((__int64)result * 0x38);
        if (value6 != 0)
        {
            Object2* value4 = (Object2*)value6;
            BSPathingLocation_ctor_2(value6, result2);
            value4->m30 = 0x7f7fffff;
            (&value4->m2b)[0] &= -4;
        }
        BSPathingLocation_dtor(result2);
    }
    BSPathingLocation_dtor(apArg2);
    return result;
}
}   // namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_Add_BSPathingLocation

// @f4 0x1411fd1a0
namespace ns_BSTArray_ConditionalRemove_lambda_2d288505 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_2d288505(HandleList &list, const ProximityVisitor<0x40> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_2d288505

// @f4 0x1411fd3b0
namespace ns_BSTArray_ConditionalRemove_lambda_b995c300 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_b995c300(HandleList &list, const ProximityVisitor<0x78> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_b995c300

// @f4 0x1411fd5c0
namespace ns_BSTArray_ConstructItems_BSTTuple3_float_NiPoint3_CombatPathUtilities {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

template<class A, class B, class C>
struct BSTTuple3 {
    A first;
    B second;
    C third;
};
typedef BSTTuple3<unsigned, float, NiPoint3> PathTuple;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1411fd5c0
void BSTArray<PathTuple, BSTArrayHeapAllocator>::ConstructItems<const PathTuple&>(
    unsigned aiStartIndex, unsigned aiCount, const PathTuple& aP0)
{
    PathTuple* next = static_cast<PathTuple*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) PathTuple(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSTTuple3_float_NiPoint3_CombatPathUtilities

// @f4 0x1411fd700
namespace ns_BSTArray_ConstructItems_BSTTuple_BSPointerHandle_CombatPathUtilities {
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
};
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSTTuple<RefHandle, float> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1411fd700
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSTTuple_BSPointerHandle_CombatPathUtilities

// @f4 0x1411fd7c0
namespace ns_BSTArray_ConstructItems_BSTTuple_BGSWorldLocation {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class TESForm;
class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

template<class A, class B>
struct BSTTuple {
    A first;
    B second;
};
typedef BSTTuple<BGSWorldLocation, float> LocationTuple;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1411fd7c0
void BSTArray<LocationTuple, BSTArrayHeapAllocator>::ConstructItems<const LocationTuple&>(
    unsigned aiStartIndex, unsigned aiCount, const LocationTuple& aP0)
{
    LocationTuple* next = static_cast<LocationTuple*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) LocationTuple(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSTTuple_BGSWorldLocation

// @f4 0x1411fd900
namespace ns_BSTArray_ConstructItems_BSTTuple_NiPoint3_CombatPathUtilities {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

template<class A, class B>
struct BSTTuple {
    A first;
    B second;
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pData;
    unsigned int uiCapacity;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1411fd900
void BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::ConstructItems<const BSTTuple<NiPoint3, float>&>(
    unsigned int aiStartIndex, unsigned int aiCount, const BSTTuple<NiPoint3, float>& aP0)
{
    typedef BSTTuple<NiPoint3, float> Item;
    Item* next = static_cast<Item*>(pData) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++next)
        new (next) Item(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSTTuple_NiPoint3_CombatPathUtilities

// @f4 0x1411fda10
namespace ns_BSTArray_ConstructItems_BSTTuple3_float_NiPoint3_CombatPathUtilities_2 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

template<class A, class B, class C>
struct BSTTuple3 {
    A first;
    B second;
    C third;
    BSTTuple3(const A& a, const B& b, const C& c) : first(a), second(b), third(c) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B, class C>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1, C aP2);
};

template<class T, class Allocator>
template<class A, class B, class C>
// src: PC_PDB_2019 0x1411fda10
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1, C aP2)
{
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0, aP1, aP2);
}

template void BSTArray<BSTTuple3<unsigned, float, NiPoint3>, BSTArrayHeapAllocator>::ConstructItems(
    unsigned, unsigned, unsigned, float, NiPoint3);
}   // namespace ns_BSTArray_ConstructItems_BSTTuple3_float_NiPoint3_CombatPathUtilities_2

// @f4 0x1411fdb30
namespace ns_BSTArray_ConstructItems_BSPathingStart_BSPathingLocation {
class BSNavmeshInfo;
class BSPathingCell;

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& rhs) throw();
    ~BSPathingLocation() throw();

    NiPoint3 Location;                 // 0x00
    const BSNavmeshInfo* pNavMesh;     // 0x10
    const void* pNavMeshes;            // 0x18
    BSPathingCell* spCell;             // 0x20
    unsigned short usTriangle;         // 0x28
    unsigned char uiFlags;             // 0x2a
    unsigned char uiClientData;        // 0x2b
};

class BSPathingStart : public BSPathingLocation
{
public:
    BSPathingStart(const BSPathingLocation& rLocation) : BSPathingLocation(rLocation)
    {
        uiClientData &= ~3;
    }

    // Path cost to this start; starts out unreached (FLT_MAX).
    struct Cost
    {
        Cost() : fValue(3.402823466e+38f) {}
        float fValue;
    };
    Cost kCost;                        // 0x30
};

class BSScrapArrayAllocator
{
public:
    void* pAllocator;                  // 0x00
    void* pBuffer;                     // 0x08
    uint32_t uiBufferSize;             // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    template <class U>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, U aP0);
};

// src: PC_PDB_2019 0x1411fdb30
template <>
template <>
void BSTArray<BSPathingStart, BSScrapArrayAllocator>::ConstructItems<BSPathingLocation>(unsigned int aiStartIndex, unsigned int aiCount, BSPathingLocation aP0)
{
    BSPathingStart* pItem = (BSPathingStart*)pBuffer + aiStartIndex;
    if (aiCount)
    {
        uint64_t i = aiCount;
        do
        {
            new (pItem) BSPathingStart(aP0);
            ++pItem;
        } while (--i);
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSPathingStart_BSPathingLocation

// @f4 0x1411fdb90
namespace ns_BSTArray_ConstructItems_BSVirtualPathingNode_uchar {
// One element; the array stores them 0x38 bytes apart.  src: reasoned name
struct RangeElement
{
    char pad0[0x38];
};

// An array whose block is inline while the high bit of the first dword is set.
// src: reasoned name
struct RangeArray
{
    unsigned int m_uiFlags;   // +0x00
    char pad04[4];            // +0x04
    void* m_pData;            // +0x08
};

// Destroys one element.  src: reasoned name
void BSVirtualPathingNode_ctor_uchar(RangeElement* aElement, void* aContext, unsigned char aFlag);

// Finishes the operation on the context.  src: reasoned name
void BSPathingLocation_dtor(void* aContext);

// Destroys a run of elements starting at the index.  src: reasoned name
void BSTArray_ConstructItems_BSVirtualPathingNode_uchar(RangeArray* self, unsigned int aIndex, unsigned int aCount, void* aContext, unsigned char aFlag)
{
    RangeElement* data;
    if (self->m_uiFlags & 0x80000000)
        data = (RangeElement*)((char*)self + 8);
    else
        data = (RangeElement*)self->m_pData;
    RangeElement* element = data + aIndex;

    if (aCount)
    {
        uint64_t remaining = aCount;
        do
        {
            if (element)
                BSVirtualPathingNode_ctor_uchar(element, aContext, aFlag);
            element = (RangeElement*)((char*)element + 0x38);
        } while (--remaining);
    }
    BSPathingLocation_dtor(aContext);
}
}   // namespace ns_BSTArray_ConstructItems_BSVirtualPathingNode_uchar

// @f4 0x1411fdd10
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow
{
	void* slots[21];
	void (*Setup)(Made_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow flags); // 0xA8
};

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* vtbl;
};

struct Counted_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow
{
	uint8_t pad00[0x40];
	Counted_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* counted; // 0x40
};

struct Source_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow
{
	uint8_t pad00[0x328];
	Holder_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow flags);
bool TESObjectREFR_IsCellAttached(Source_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* source);
Made_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* CombatPathT_ctor_CombatPathUtilities(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* CombatPathT_ctor_CombatPathUtilities_14(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* CombatPathT_ctor_CombatPathUtilities_10(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* CombatPathT_ctor_CombatPathUtilities_16(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

Made_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow(Source_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow flags)
{
	Made_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x1A0);
			made = memory ? CombatPathT_ctor_CombatPathUtilities(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x148);
			made = memory ? CombatPathT_ctor_CombatPathUtilities_14(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x168);
			made = memory ? CombatPathT_ctor_CombatPathUtilities_10(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x110);
			made = memory ? CombatPathT_ctor_CombatPathUtilities_16(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow

// @f4 0x1411fdf50
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
// CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationActor: picks one of four object kinds from the owner and flags,
// allocates and constructs it, then passes the flags to its virtual setup call.

struct CreateFlags;
class CreatedObject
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
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Setup(CreateFlags flags); // A8
};

struct OwnerCountHolder
{
    uint8_t pad00[0x30];
    uint32_t count;     // 30
};

struct OwnerExtra
{
    uint8_t pad00[0x40];
    OwnerCountHolder* holder; // 40
};

struct Owner
{
    uint8_t pad000[0x328];
    OwnerExtra* extra;  // 328
};

struct CreateFlags
{
    uint64_t bits;
};

extern void* MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
bool CombatPathUtilities_CheckUseCoveredPath(Owner* owner, CreateFlags flags);
bool TESObjectREFR_IsCellAttached(Owner* owner);
CreatedObject* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor(void* memory, Owner* owner, void* source, CreateFlags flags);
CreatedObject* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor(void* memory, Owner* owner, void* source, CreateFlags flags);
CreatedObject* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor(void* memory, Owner* owner, void* source, CreateFlags flags);
CreatedObject* CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor(void* memory, Owner* owner, void* source, CreateFlags flags);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

inline bool UseLargeKind(Owner* owner, CreateFlags flags)
{
    if (!(bool)((flags.bits >> 15) & 1))
        return false;
    if ((bool)((flags.bits >> 34) & 1))
        return true;
    OwnerExtra* extra = owner->extra;
    return extra && extra->holder->count > 1 && TESObjectREFR_IsCellAttached(owner);
}

CreatedObject* CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationActor(Owner* owner, void* source, CreateFlags flags)
{
    CreatedObject* result;
    if (CombatPathUtilities_CheckUseCoveredPath(owner, flags))
    {
        if (UseLargeKind(owner, flags))
        {
            void* memory = Allocate(0x118);
            result = memory ? CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor(memory, owner, source, flags) : 0;
        }
        else
        {
            void* memory = Allocate(0xc0);
            result = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor(memory, owner, source, flags) : 0;
        }
    }
    else
    {
        if (UseLargeKind(owner, flags))
        {
            void* memory = Allocate(0xe0);
            result = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor(memory, owner, source, flags) : 0;
        }
        else
        {
            void* memory = Allocate(0x88);
            result = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor(memory, owner, source, flags) : 0;
        }
    }
    result->Setup(flags);
    return result;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x1411fe160
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The creation flags handed to every node type.
struct NodeFlags
{
    uint64_t bits;

    bool IsSet(uint32_t bit) const { return ((bits >> bit) & 1) != 0; }
};

// A node built by the factory.
struct FactoryNode
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Initialize(NodeFlags flags);  // 0xa8
};

struct OwnerCounts
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t count;  // 0x30
};

struct OwnerData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    OwnerCounts* counts;  // 0x40
};

// The object the nodes are created for.
struct NodeOwner
{
    uint64_t unk000;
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
    uint64_t unk0d0;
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
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    OwnerData* data;  // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(NodeOwner* owner, NodeFlags flags);
bool TESObjectREFR_IsCellAttached(NodeOwner* owner);
FactoryNode* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor(void* memory, NodeOwner* owner, void* source, NodeFlags flags);
FactoryNode* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor(void* memory, NodeOwner* owner, void* source, NodeFlags flags);
FactoryNode* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor(void* memory, NodeOwner* owner, void* source, NodeFlags flags);
FactoryNode* CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor(void* memory, NodeOwner* owner, void* source, NodeFlags flags);

static inline bool UsesSharedNode(NodeOwner* owner, NodeFlags flags)
{
    if (!flags.IsSet(15))
        return false;
    if (flags.IsSet(34))
        return true;
    return owner->data && owner->data->counts->count > 1 && TESObjectREFR_IsCellAttached(owner);
}

static inline void* AllocateNode(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Creates the node type the owner and flags call for, and initialises it with the flags.
FactoryNode* CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(NodeOwner* owner, void* source, NodeFlags flags)
{
    FactoryNode* node;
    if (CombatPathUtilities_CheckUseCoveredPath(owner, flags))
    {
        if (UsesSharedNode(owner, flags))
        {
            void* memory = AllocateNode(0xf8);
            node = memory ? CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor(memory, owner, source, flags) : 0;
        }
        else
        {
            void* memory = AllocateNode(0xa0);
            node = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor(memory, owner, source, flags) : 0;
        }
    }
    else
    {
        if (UsesSharedNode(owner, flags))
        {
            void* memory = AllocateNode(0xc0);
            node = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor(memory, owner, source, flags) : 0;
        }
        else
        {
            void* memory = AllocateNode(0x68);
            node = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor(memory, owner, source, flags) : 0;
        }
    }
    node->Initialize(flags);
    return node;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x1411fe370
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct CreatedObject;

struct CreateFlags
{
	uint64_t bits;
};

struct CreatedObjectVtbl
{
	char unk000[0xA8];
	void (*Init)(CreatedObject* self, CreateFlags flags);
};

struct CreatedObject
{
	CreatedObjectVtbl* vtbl;
};

struct ModelCounts
{
	char unk00[0x30];
	uint32_t count;
};

struct ModelData
{
	char unk00[0x40];
	ModelCounts* counts;
};

struct CreatorOwner
{
	char unk000[0x328];
	ModelData* model;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
bool CombatPathUtilities_CheckUseCoveredPath(CreatorOwner* owner, CreateFlags flags);
bool TESObjectREFR_IsCellAttached(CreatorOwner* owner);
CreatedObject* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor(void* memory, CreatorOwner* owner, void* source, CreateFlags flags);
CreatedObject* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor(void* memory, CreatorOwner* owner, void* source, CreateFlags flags);
CreatedObject* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor(void* memory, CreatorOwner* owner, void* source, CreateFlags flags);
CreatedObject* CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor(void* memory, CreatorOwner* owner, void* source, CreateFlags flags);

static void* AllocateObject(size_t size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

CreatedObject* CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationRef(CreatorOwner* owner, void* source, CreateFlags flags)
{
	CreatedObject* object;
	if (CombatPathUtilities_CheckUseCoveredPath(owner, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (owner->model && owner->model->counts->count > 1 && TESObjectREFR_IsCellAttached(owner))))
		{
			void* memory = AllocateObject(0x110);
			object = memory ? CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor(memory, owner, source, flags) : 0;
		}
		else
		{
			void* memory = AllocateObject(0xB8);
			object = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor(memory, owner, source, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (owner->model && owner->model->counts->count > 1 && TESObjectREFR_IsCellAttached(owner))))
		{
			void* memory = AllocateObject(0xD8);
			object = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor(memory, owner, source, flags) : 0;
		}
		else
		{
			void* memory = AllocateObject(0x80);
			object = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor(memory, owner, source, flags) : 0;
		}
	}
	object->vtbl->Init(object, flags);
	return object;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x1411fe580
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack
{
	void* slots[21];
	void (*Setup)(Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack flags); // 0xA8
};

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* vtbl;
};

struct Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack
{
	uint8_t pad00[0x40];
	Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* counted; // 0x40
};

struct Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack
{
	uint8_t pad00[0x328];
	Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* holder; // 0x328
};

// vtable of CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>
extern char CombatPathT_vftable_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;

struct Ref_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack
{
	void* vtbl;
	long refCount; // 0x08
};

struct Target_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack
{
	Ref_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* ref; // 0x00
	uint32_t value;         // 0x08
};

struct Path_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack
{
	void* vtbl;
	uint8_t pad08[0x38];
	Ref_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* ref; // 0x40
	uint32_t value;         // 0x48
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack flags);
bool TESObjectREFR_IsCellAttached(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* source);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* source, Target_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* source, Target_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* source, Target_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack flags);
void CombatPath_ctor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

static Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* ConstructPath(Path_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* path, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* source, Target_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack flags)
{
	CombatPath_ctor(path, source, flags);
	path->ref = target->ref;
	if (target->ref)
		_InterlockedIncrement(&target->ref->refCount);
	path->value = target->value;
	path->vtbl = &CombatPathT_vftable_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
	return (Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack*)path;
}

Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* source, Target_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack flags)
{
	Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xE0);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x88);
			made = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xA8);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor(memory, source, target, flags) : 0;
		}
		else
		{
			Path_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack* path = (Path_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack*)HeapAllocate(0x50);
			made = path ? ConstructPath(path, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestFlyingAttack

// @f4 0x1411fe7c0
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover
{
	void* slots[21];
	void (*Setup)(Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover flags); // 0xA8
};

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* vtbl;
};

struct Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover
{
	uint8_t pad00[0x40];
	Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* counted; // 0x40
};

struct Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover
{
	uint8_t pad00[0x328];
	Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover flags);
bool TESObjectREFR_IsCellAttached(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* source);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* CombatPathT_ctor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* CombatPathUtilities_CreateCombatPath_CombatPathRequestHover(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover flags)
{
	Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xF0);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone_Actor(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x98);
			made = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone_Actor(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xB8);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone_Actor(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x60);
			made = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone_Actor(memory, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestHover

// @f4 0x1411fe9d0
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding
{
	void* slots[21];
	void (*Setup)(Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding flags); // 0xA8
};

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* vtbl;
};

struct Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding
{
	uint8_t pad00[0x40];
	Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* counted; // 0x40
};

struct Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding
{
	uint8_t pad00[0x328];
	Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding flags);
bool TESObjectREFR_IsCellAttached(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* source);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* CombatPathT_ctor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding flags)
{
	Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x78);
			made = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestLanding

// @f4 0x1411fec10
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
// Factory for the multi-goal combat paths with location destinations: picks one of
// four path kinds from a type test and two flag bits, allocates it on the default
// heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// CombatPathT<..., CombatPathRequestMultiGoal, CombatPathDestinationLocations> vtables
extern char CombatPathT_vftable_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations; // CombatPath
extern char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations; // CombatCoveredPath
extern char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations; // CombatSharedPathT<CombatPath>
extern char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations; // CombatSharedPathT<CombatCoveredPath>

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations
{
	uint64_t bits;
};

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations
{
	void* slots[21];
	void (*Setup)(Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations flags); // 0xA8
};

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations* vtbl;
};

struct Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations
{
	uint8_t pad00[0x40];
	Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations* counted; // 0x40
};

struct Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations
{
	uint8_t pad00[0x328];
	Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations* holder; // 0x328
};

// Destination part: a cleared pointer followed by the copied location list.
struct Destination_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations
{
	void* current;
	uint8_t locations[0x18];
};

template <unsigned int DestOffset>
struct Path_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations
{
	void* vtbl;
	uint8_t pad08[DestOffset - 8];
	Destination_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations destination;
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations flags);
bool TESObjectREFR_IsCellAttached(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations* source);
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations flags);
void CombatCoveredPath_ctor_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations flags);
void CombatSharedPathT_CombatPath_ctor_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations flags);
void CombatPath_ctor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations flags);
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* locations, const void* source);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

template <unsigned int DestOffset>
static Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations* FinishPath(Path_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations<DestOffset>* path, const void* target, void* vtbl)
{
	path->destination.current = 0;
	BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(path->destination.locations, target);
	path->vtbl = vtbl;
	return (Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations*)path;
}

Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations* CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations* source, const void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations flags)
{
	Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			Path_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations<0xD0>* path = (Path_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations<0xD0>*)HeapAllocate(0xF0);
			if (path)
			{
				CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, source, flags);
				made = FinishPath(path, target, &CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations);
			}
			else
				made = 0;
		}
		else
		{
			Path_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations<0x78>* path = (Path_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations<0x78>*)HeapAllocate(0x98);
			if (path)
			{
				CombatCoveredPath_ctor_Actor(path, source, flags);
				made = FinishPath(path, target, &CombatPathT_vftable_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations);
			}
			else
				made = 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			Path_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations<0x98>* path = (Path_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations<0x98>*)HeapAllocate(0xB8);
			if (path)
			{
				CombatSharedPathT_CombatPath_ctor_Actor(path, source, flags);
				made = FinishPath(path, target, &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations);
			}
			else
				made = 0;
		}
		else
		{
			Path_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations<0x40>* path = (Path_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations<0x40>*)HeapAllocate(0x60);
			if (path)
			{
				CombatPath_ctor(path, source, flags);
				made = FinishPath(path, target, &CombatPathT_vftable_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations);
			}
			else
				made = 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x1411feec0
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs
{
	void* slots[21];
	void (*Setup)(Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs flags); // 0xA8
};

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* vtbl;
};

struct Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs
{
	uint8_t pad00[0x40];
	Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* counted; // 0x40
};

struct Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs
{
	uint8_t pad00[0x328];
	Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs flags);
bool TESObjectREFR_IsCellAttached(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* source);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs flags)
{
	Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x128);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_Actor(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_Actor(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xF0);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_Actor(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x98);
			made = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_Actor(memory, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x1411ff0d0
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit
{
	void* slots[21];
	void (*Setup)(Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit flags); // 0xA8
};

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* vtbl;
};

struct Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit
{
	uint8_t pad00[0x40];
	Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* counted; // 0x40
};

struct Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit
{
	uint8_t pad00[0x328];
	Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit flags);
bool TESObjectREFR_IsCellAttached(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* source);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* CombatPathT_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit flags)
{
	Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x100);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA8);
			made = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xC8);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x70);
			made = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestOrbit

// @f4 0x1411ff310
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestRotatePath {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

struct CombatFlags {
    unsigned __int64 Flags;
};

struct CombatGroup {
    char _pad0[0x30];
    unsigned int iSize;
};

struct CombatController {
    char _pad0[0x40];
    CombatGroup* pCombatGroup;
};

struct Actor {
    char _pad0[0x328];
    CombatController* pCombatController;
};

struct CombatPathDestinationLocation {
};

struct CombatPathVTable {
    char _pad0[0xa8];
    void (*BuildRequest)(void*, unsigned __int64);
};

struct CombatPath {
    CombatPathVTable* vtbl;
};

char TESObjectREFR_IsCellAttached(Actor*);
char CombatPathUtilities_CheckUseCoveredPath(Actor*, unsigned __int64);
void* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor(void*, Actor*, const CombatPathDestinationLocation*, unsigned __int64);
void* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor(void*, Actor*, const CombatPathDestinationLocation*, unsigned __int64);
void* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor(void*, Actor*, const CombatPathDestinationLocation*, unsigned __int64);
void* CombatPathT_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor(void*, Actor*, const CombatPathDestinationLocation*, unsigned __int64);
void* MemoryManager_Allocate(void*, unsigned __int64, int, int);
void MemoryManager_UpdateInitState(unsigned char*, unsigned*);

// CreateCombatPath<CombatPathRequestRotatePath, CombatPathDestinationLocation>  // src: PDB 1.10.155
CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathRequestRotatePath(Actor* apActor, const CombatPathDestinationLocation* arDestination, CombatFlags aParameters)
{
    CombatPath* path;

    if (CombatPathUtilities_CheckUseCoveredPath(apActor, aParameters.Flags) != 0)
    {
        if (((unsigned char)(aParameters.Flags >> 15) & 1) &&
            (((unsigned char)(aParameters.Flags >> 34) & 1) ||
             (apActor->pCombatController != nullptr &&
              apActor->pCombatController->pCombatGroup->iSize > 1 &&
              TESObjectREFR_IsCellAttached(apActor) != 0)))
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xf8, 0, 0);
            if (mem)
            {
                path = (CombatPath*)CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor(mem, apActor, arDestination, aParameters.Flags);
                goto done;
            }
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xa0, 0, 0);
            if (mem)
            {
                path = (CombatPath*)CombatPathT_ctor_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor(mem, apActor, arDestination, aParameters.Flags);
                goto done;
            }
        }
    }
    else
    {
        if (((unsigned char)(aParameters.Flags >> 15) & 1) &&
            (((unsigned char)(aParameters.Flags >> 34) & 1) ||
             (apActor->pCombatController != nullptr &&
              apActor->pCombatController->pCombatGroup->iSize > 1 &&
              TESObjectREFR_IsCellAttached(apActor) != 0)))
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xc0, 0, 0);
            if (mem)
            {
                path = (CombatPath*)CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor(mem, apActor, arDestination, aParameters.Flags);
                goto done;
            }
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x68, 0, 0);
            if (mem)
            {
                path = (CombatPath*)CombatPathT_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_Actor(mem, apActor, arDestination, aParameters.Flags);
                goto done;
            }
        }
    }

    path = nullptr;

done:
    path->vtbl->BuildRequest(path, aParameters.Flags);
    return path;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestRotatePath

// @f4 0x1411ff520
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor
{
	void* slots[21];
	void (*Setup)(Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor flags); // 0xA8
};

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* vtbl;
};

struct Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor
{
	uint8_t pad00[0x40];
	Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* counted; // 0x40
};

struct Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor
{
	uint8_t pad00[0x328];
	Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor flags);
bool TESObjectREFR_IsCellAttached(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* source);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor flags)
{
	Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x118);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xC0);
			made = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xE0);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x88);
			made = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_Actor(memory, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x1411ff730
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation
{
	void* slots[21];
	void (*Setup)(Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation flags); // 0xA8
};

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* vtbl;
};

struct Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation
{
	uint8_t pad00[0x40];
	Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* counted; // 0x40
};

struct Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation
{
	uint8_t pad00[0x328];
	Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation flags);
bool TESObjectREFR_IsCellAttached(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* source);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation flags)
{
	Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xF8);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA0);
			made = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xC0);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x68);
			made = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation_Actor(memory, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x1411ff940
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
// Picks one of four handler types from two checks, allocates and builds it,
// then hands the flags to the new handler.

struct HandlerFlags
{
    uint64_t bits;
};

struct HandlerCount
{
    uint64_t unk00[6];
    uint32_t count;              // +0x30
};

struct HandlerInfo
{
    uint64_t      unk00[8];
    HandlerCount* counts;        // +0x40
};

class Handler
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20();
    virtual void SetFlags(HandlerFlags flags);   // +0xa8
};

class HandlerOwner
{
public:
    Handler* CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationRef(void* data, HandlerFlags flags);
    bool UseFullHandler(HandlerFlags flags);

    uint64_t     unk00[101];
    HandlerInfo* info;           // +0x328
};

bool     CombatPathUtilities_CheckUseCoveredPath(HandlerOwner* owner, HandlerFlags flags);
bool     TESObjectREFR_IsCellAttached(HandlerOwner* owner);
void     MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void*    MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, bool aligned);
Handler* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor(void* mem, HandlerOwner* owner, void* data, HandlerFlags flags);
Handler* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor(void* mem, HandlerOwner* owner, void* data, HandlerFlags flags);
Handler* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor(void* mem, HandlerOwner* owner, void* data, HandlerFlags flags);
Handler* CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor(void* mem, HandlerOwner* owner, void* data, HandlerFlags flags);
extern uint8_t  MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* HandlerAlloc(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

inline bool HandlerOwner::UseFullHandler(HandlerFlags flags)
{
    if ((bool)((flags.bits >> 15) & 1)) {
        if ((bool)((flags.bits >> 34) & 1))
            return true;
        if (info && info->counts->count > 1 && TESObjectREFR_IsCellAttached(this))
            return true;
    }
    return false;
}

Handler* HandlerOwner::CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationRef(void* data, HandlerFlags flags)
{
    Handler* handler;
    if (CombatPathUtilities_CheckUseCoveredPath(this, flags)) {
        if (UseFullHandler(flags)) {
            void* mem = HandlerAlloc(0x110);
            handler = mem ? CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor(mem, this, data, flags) : 0;
        } else {
            void* mem = HandlerAlloc(0xb8);
            handler = mem ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor(mem, this, data, flags) : 0;
        }
    } else {
        if (UseFullHandler(flags)) {
            void* mem = HandlerAlloc(0xd8);
            handler = mem ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor(mem, this, data, flags) : 0;
        } else {
            void* mem = HandlerAlloc(0x80);
            handler = mem ? CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_Actor(mem, this, data, flags) : 0;
        }
    }
    handler->SetFlags(flags);
    return handler;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x1411ffb50
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath
{
	void* slots[21];
	void (*Setup)(Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath flags); // 0xA8
};

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* vtbl;
};

struct Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath
{
	uint8_t pad00[0x40];
	Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* counted; // 0x40
};

struct Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath
{
	uint8_t pad00[0x328];
	Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath flags);
bool TESObjectREFR_IsCellAttached(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* source);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* CombatPathT_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* source, void* target, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath flags)
{
	Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xF8);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA0);
			made = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xC0);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x68);
			made = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_Actor(memory, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestStraightPath

// @f4 0x1411ffd60
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal
{
	void* slots[21];
	void (*Setup)(Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal flags); // 0xA8
};

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* vtbl;
};

struct Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal
{
	uint8_t pad00[0x40];
	Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* counted; // 0x40
};

struct Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal
{
	uint8_t pad00[0x328];
	Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal flags);
bool TESObjectREFR_IsCellAttached(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* source);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* CombatPathT_ctor_CombatSharedPathT_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal flags)
{
	Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x78);
			made = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_Actor(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal

// @f4 0x1411fffa0
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs
{
	void* slots[21];
	void (*Setup)(Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs flags); // 0xA8
};

struct Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* vtbl;
};

struct Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs
{
	uint8_t pad00[0x40];
	Counted_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* counted; // 0x40
};

struct Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs
{
	uint8_t pad00[0x328];
	Holder_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs flags);
bool TESObjectREFR_IsCellAttached(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* source);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs flags);
Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Source_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs flags)
{
	Made_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x140);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xE8);
			made = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_Actor(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x1412001e0
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFollow {
// A reference-counted object (count at +8).  src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;
};

// A counted pointer that starts empty.  src: reasoned name
struct RefPtr {
    RefCounted* object;
    RefPtr() : object(0) {}
    ~RefPtr()
    {
        RefCounted* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->DeleteThis(1);
    }
};

// Three words passed by value.  src: reasoned name
struct Triple {
    void* a;
    void* b;
    void* c;
};

struct Request;
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(Request* request) throw();
void CombatPathingGoalPolicyFollow_dtor(Request* request) throw();

// A request object built around the caller's triple.  src: reasoned name
struct Request {
    char unknown00[0x68];
    Triple triple;

    Request(const Triple& t) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this); triple.a = t.a; triple.b = t.b; triple.c = t.c; }
    ~Request() { CombatPathingGoalPolicyFollow_dtor(this); }
};

// The result pointer and the request it is filled from.  src: reasoned name
struct PendingCall {
    RefPtr result;
    Request request;
    PendingCall(const Triple& t) : request(t) {}
};

// src: reasoned name
struct Owner;
void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow(Owner* owner, RefPtr* out, void* arg, void* extra) throw();

// src: reasoned name
struct Owner {
    void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFollow(void* unused, const Triple* triple, void* arg, void* extra);
};

// Runs the request with a fresh result pointer.
void* Owner::CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFollow(void* unused, const Triple* triple, void* arg, void* extra)
{
    PendingCall call(*triple);
    return CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFollow(this, &call.result, arg, extra);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFollow

// @f4 0x141200290
namespace ns_Find_lambda_1b298e75 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_1b298e75

// @f4 0x1412002e0
namespace ns_Find_lambda_a0445993 {
struct KeyedEntry
{
    void* object;
    uint16_t key;
    uint16_t state;
    uint32_t flags;
    void* context;
};

struct EntryArray
{
    KeyedEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

uint32_t Find_lambda_a0445993(const EntryArray* array, const uint16_t& key, uint32_t start)
{
    const uint32_t missing = uint32_t(-1);
    const uint32_t count = array->count;
    uint32_t result = missing;
    uint32_t index = start;
    if (index < count)
    {
        do
        {
            if (result != missing)
                break;
            if (array->entries[index].key == key)
                result = index;
            ++index;
        } while (index < count);
    }
    return result;
}
}   // namespace ns_Find_lambda_a0445993

// @f4 0x141200330
namespace ns_Find_lambda_cff40a0c {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_cff40a0c

// @f4 0x141200380
namespace ns_FindFirstGreaterEqualSorted_BSTTuple3_CombatPathUtilities {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) {
            return iFound;
        }
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x141200380
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor)
{
    bool arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class NiPoint3 { public: float x, y, z; };
template<class A, class B, class C>
struct BSTTuple3 { A First; B Second; C Third; };
typedef BSTTuple3<unsigned, float, NiPoint3> SearchKey;
struct ComparePathSamplesByIndex_0e6d9710 {
    int operator()(const SearchKey& lhs, const SearchKey& rhs) const {
        if (lhs.First > rhs.First) return 1;
        return lhs.First < rhs.First ? -1 : 0;
    }
};
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, ComparePathSamplesByIndex_0e6d9710, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const SearchKey& key, const ComparePathSamplesByIndex_0e6d9710& cmp) {
    bool found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple3_CombatPathUtilities

// @f4 0x141200410
namespace ns_FindFirstGreaterEqualSorted_BSTTuple3_uint_float_NiPoint3_lambda_0e6d9710_bool {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x141200410
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class NiPoint3 { public: float x, y, z; };
template<class A, class B, class C>
struct BSTTuple3 { A First; B Second; C Third; };
typedef BSTTuple3<unsigned, float, NiPoint3> SearchKey;
struct ComparePathSamplesByIndex {
    int operator()(const SearchKey& lhs, const SearchKey& rhs) const {
        if (lhs.First > rhs.First) return 1;
        return lhs.First < rhs.First ? -1 : 0;
    }
};
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, ComparePathSamplesByIndex, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const SearchKey& key, const ComparePathSamplesByIndex& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple3_uint_float_NiPoint3_lambda_0e6d9710_bool

// @f4 0x1412004b0
namespace ns_FindFirstGreaterEqualSorted_lambda_46dea275 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1412004b0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class NiPoint3 { public: float x, y, z; };
template<class A, class B, class C>
struct BSTTuple3 { A First; B Second; C Third; };
typedef BSTTuple3<unsigned, float, NiPoint3> SearchKey;
struct CompareIndexToPathSample {
    int operator()(const unsigned& lhs, const SearchKey& rhs) const {
        if (lhs > rhs.First) return 1;
        return lhs < rhs.First ? -1 : 0;
    }
};
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareIndexToPathSample, BSTArrayHeapAllocator, unsigned>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const unsigned& key, const CompareIndexToPathSample& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace ns_FindFirstGreaterEqualSorted_lambda_46dea275

// @f4 0x141200550
namespace ns_FindFirstGreaterEqualSorted_lambda_a795d787 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x141200550
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class NiPoint3 { public: float x, y, z; };
template<class A, class B, class C>
struct BSTTuple3 { A First; B Second; C Third; };
typedef BSTTuple3<unsigned, float, NiPoint3> SearchKey;
struct CompareIndexToPathSample_a795d787 {
    int operator()(const unsigned& lhs, const SearchKey& rhs) const {
        if (lhs > rhs.First) return 1;
        return lhs < rhs.First ? -1 : 0;
    }
};
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareIndexToPathSample_a795d787, BSTArrayHeapAllocator, unsigned>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const unsigned& key, const CompareIndexToPathSample_a795d787& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace ns_FindFirstGreaterEqualSorted_lambda_a795d787

// @f4 0x1412005f0
namespace ns_FindFirstGreaterEqualSorted_lambda_ca754c72 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1412005f0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class NiPoint3 { public: float x, y, z; };
template<class A, class B, class C>
struct BSTTuple3 { A First; B Second; C Third; };
typedef BSTTuple3<unsigned, float, NiPoint3> SearchKey;
struct CompareIndexToPathSample_ca754c72 {
    int operator()(const unsigned& lhs, const SearchKey& rhs) const {
        if (lhs > rhs.First) return 1;
        return lhs < rhs.First ? -1 : 0;
    }
};
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareIndexToPathSample_ca754c72, BSTArrayHeapAllocator, unsigned>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const unsigned& key, const CompareIndexToPathSample_ca754c72& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace ns_FindFirstGreaterEqualSorted_lambda_ca754c72

// @f4 0x141200700
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_NiPoint3_float_TupleUtils_SecondObjectSortingFunctor_BSScrapArrayAllocator_bool {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    // Field names inferred from the allocator layout.
    ScrapHeap* pScrapHeap;
    void* pData;
    unsigned int uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->pData)[index];
    }
};

class NiPoint3 {
public:
    float x, y, z;
};

template <class T, class U>
struct BSTTuple {
    T First;
    U Second;
};

namespace TupleUtils {
template <class T, class U>
struct SecondObjectSortingFunctor {
    int operator()(const BSTTuple<T, U>& left, const BSTTuple<T, U>& right) const {
        if (left.Second > right.Second)
            return 1;
        if (right.Second > left.Second)
            return -1;
        return 0;
    }
};
}

// src: PC_PDB_2019 0x141200700
template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue,
                                         const Functor& arFunctor, bool& arbFoundExact)
{
    unsigned int found = 0xffffffffu;
    arbFoundExact = false;
    if (!arArray.size) {
        found = 0;
    } else {
        int low = 0;
        int high = arArray.size - 1;
        while (low <= high && found == 0xffffffffu) {
            int mid = low + ((high - low) >> 1);
            int comparison = arFunctor(arValue, arArray[mid]);
            if (comparison < 0)
                high = mid - 1;
            else if (comparison > 0)
                low = mid + 1;
            else {
                found = mid;
                arbFoundExact = true;
            }
        }
        if (found == 0xffffffffu)
            found = low;
    }
    return found;
}

typedef BSTTuple<NiPoint3, float> PointValue;
typedef TupleUtils::SecondObjectSortingFunctor<NiPoint3, float> PointComparator;

template unsigned int FindFirstGreaterEqualSorted<PointValue, PointComparator, BSScrapArrayAllocator, PointValue>(
    const BSTArray<PointValue, BSScrapArrayAllocator>&, const PointValue&, const PointComparator&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_NiPoint3_float_TupleUtils_SecondObjectSortingFunctor_BSScrapArrayAllocator_bool

// @f4 0x141200790
namespace ns_BSTArray_ForEach_lambda_32c8a2a2 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_32c8a2a219b1fdc69cd024a29cf67a37_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest32c8a2a219b1fdc69cd024a29cf67a37 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_32c8a2a219b1fdc69cd024a29cf67a37_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_32c8a2a2(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_32c8a2a2<ShapeTest32c8a2a219b1fdc69cd024a29cf67a37>(ShapeTest32c8a2a219b1fdc69cd024a29cf67a37& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_32c8a2a2

// @f4 0x141200860
namespace ns_BSTArray_ForEach_lambda_8f076160 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_8f07616015e2699c64109663fa452f38_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest8f07616015e2699c64109663fa452f38 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_8f07616015e2699c64109663fa452f38_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_8f076160(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_8f076160<ShapeTest8f07616015e2699c64109663fa452f38>(ShapeTest8f07616015e2699c64109663fa452f38& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_8f076160

// @f4 0x141200930
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatPathingSolution_ForEachPathSegment_lambda_3d75c1ac {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern float real_3f800000; // the pooled 1.0f the floor adjustment subtracts

// src: PDB 1.10.155 (class, base, member, method, parameter, local and enumerator names, layouts)

class BSPathingSolution;
class BSPathingLocation;
template <class TMapValue> class BSScrapArray;
template <class FirstType, class SecondType> struct BSTTuple;

namespace BSContainer
{
    // src: PDB 1.10.155 (enumerator names and values)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class CombatPathingSolution;

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the destructor, operator[] and Clear with
// their parameters); a private stand-in until include/ has the template
template <class ElementType, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    ElementType& operator[](unsigned int aiIndex) { return static_cast<ElementType*>(this->QBuffer())[aiIndex]; }
    const ElementType& operator[](unsigned int aiIndex) const { return static_cast<const ElementType*>(this->QBuffer())[aiIndex]; }

    void Clear(bool abFreeMemory)
    {
        ElementType* item = static_cast<ElementType*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~ElementType();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

class BSPathingNode
{
public:
    NiPoint3 Location;
    uint8_t unknown00C[0x3C];
};

template <class TMapValue>
struct BSTSmartPointerIntrusiveRefCount;

template <class TMapValue, template <class> class TMapPolicy>
class BSTSmartPointer;

// src: PDB 1.10.155 (member); a private stand-in until include/ has it
template <>
class BSTSmartPointer<class BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
{
public:
    operator BSPathingSolution*() const { return pPtr; }
    BSPathingSolution* operator->() const { return pPtr; }

    BSPathingSolution* pPtr;
};

// src: PDB 1.10.155 (base, members, the method and its parameters); a private stand-in until include/ has it
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    bool ComputeLocationFromParameter(float afParameter, NiPoint3A& arLocation) const;
    uint8_t unknown004[0x8C];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    uint8_t unknown0A8[0x8];
};

class LocationNearPathFunctor;

// src: PDB 1.10.155 (base, members, the walk and its parameter); the segment's layout is a private stand-in
// until include/ has it: its members are read at their offsets by the walk's caller and by the closest-point
// helper, and are marked unproven in the note
class CombatPathingSolution
{
public:
    struct Segment
    {
        Segment(const NiPoint3& arStartLocation, const NiPoint3& arEndLocation, unsigned int aiNodeIndex, float afStartFraction)
        {
            startLocation = arStartLocation;
            endLocation = arEndLocation;
            nodeIndex = aiNodeIndex;
            startFraction = afStartFraction;
        }

        NiPoint3 startLocation;
        NiPoint3 endLocation;
        unsigned int nodeIndex;
        float startFraction;
    };

    // ForEachPathSegment: the walk over the path segments with the given functor
    BSContainer::ForEachResult ForEachPathSegment(const LocationNearPathFunctor& arFunctor) const;

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    float fPosition;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its
// call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the captures' referents and the call operator's parameter, from the closure's own copy
// 0x1411fc370); a private stand-in until include/ has it
class LocationNearPathFunctor
{
public:
    // CombatPathUtilities_lambda_3d75c1ac_operator_call (src: PDB 1.10.155 <lambda>::operator())
    BSContainer::ForEachResult CombatPathUtilities_lambda_3d75c1ac_operator_call(const CombatPathingSolution::Segment& arSegment) const;

    BSPathingLocation& targetLocation;
    const CombatPathingSolution& path;
    float& fMaxDistanceSquared;
    BSScrapArray<BSTTuple<NiPoint3, float> >& closestLocationArray;
};

// src: PDB 1.10.155 0x141200930 (function name, parameter name)
BSContainer::ForEachResult CombatPathingSolution::ForEachPathSegment(const LocationNearPathFunctor& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    NiPoint3A currentPathLocation;

    if (spPath && spPath->CurrentPathingNodes.size >= 2 && spPath->ComputeLocationFromParameter(fPosition, currentPathLocation))
    {
        float flooredPosition = static_cast<float>(static_cast<int>(fPosition)); // the floored path parameter, adjusted below before the start index is taken (the PDB lists no such local)
        if (!(fPosition - flooredPosition >= 0.0f))
            flooredPosition -= real_3f800000;
        unsigned int startIndex = static_cast<unsigned int>(static_cast<int>(flooredPosition));
        for (unsigned int i = startIndex; i < spPath->CurrentPathingNodes.size - 1 && result == BSContainer::Continue; ++i)
        {
            float startFraction = (i == startIndex) ? fPosition - static_cast<float>(startIndex) : 0.0f; // Q14: the first segment's fraction, kept for the bytes (420 B with it, 426 B without; the PDB lists no such local)
            const NiPoint3* startLocation = (i == startIndex) ? static_cast<const NiPoint3*>(&currentPathLocation) : &spPath->CurrentPathingNodes[i].Location; // Q14: the segment's start point, kept for the bytes (420 B with it, 419 B without; the PDB lists no such local)
            const NiPoint3* endLocation = &spPath->CurrentPathingNodes[i + 1].Location; // Q14: the segment's end point, kept for the bytes (420 B either way, but without it the instruction scheduling differs; the PDB lists no such local)
            result = arFunctor.CombatPathUtilities_lambda_3d75c1ac_operator_call(Segment(
                *startLocation,
                *endLocation,
                i,
                startFraction));
        }
    }
    return result;
}
}   // namespace ns_CombatPathingSolution_ForEachPathSegment_lambda_3d75c1ac
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141200b00
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow {
class CombatPathingGoalPolicyFollow;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

namespace BSCRC32 {
enum ForceCaseMode { kPreserveCase };
unsigned int GenerateCRC(unsigned int& crc, const char* __restrict text, ForceCaseMode mode, unsigned int seed);
}

extern unsigned int CombatPathBuilderStandard_GetClassType_uiclassType;
extern unsigned int CombatPathBuilderStandard_GetClassType_local_static_guard;

class CombatPathBuilderStandard {
public:
    static unsigned int GetClassType() {
        if (!(CombatPathBuilderStandard_GetClassType_local_static_guard & 1)) {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            unsigned int crc;
            BSCRC32::GenerateCRC(crc, "CombatPathBuilderStandard", BSCRC32::kPreserveCase, 0);
            return CombatPathBuilderStandard_GetClassType_uiclassType = crc;
        }
        return CombatPathBuilderStandard_GetClassType_uiclassType;
    }
};

namespace CombatPathBuilderUtilities {
template <class Request> unsigned int GetBuilderType(Request* request);

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard> FollowRequest;

// src: PC_PDB_2019 0x141200b00
template <>
unsigned int GetBuilderType<const FollowRequest>(const FollowRequest* request) {
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(request) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderStandard::GetClassType();
    return CombatPathBuilderStandard::GetClassType();
}
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141200b60
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFollow {
extern int CombatPathBuilderStandard_GetClassType_local_static_guard;
extern int CombatPathBuilderStandard_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFollow()
{
    if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathBuilderStandard_GetClassType_local_static_guard = CombatPathBuilderStandard_GetClassType_local_static_guard | 1;
        int result;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&result, "CombatPathBuilderStandard", 0, 0);
        CombatPathBuilderStandard_GetClassType_uiclassType = result;
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFollow

// @f4 0x141200bb0
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFollow {
class CombatPathingTypeSink
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyFollow": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyFollowType(CombatPathingTypeSink* sink)
{
    uint32_t typeID;
    if (!(CombatPathingGoalPolicyFollow_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFollow_GetClassType_local_static_guard |= 1;
        typeID = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&typeID, "CombatPathingGoalPolicyFollow", nullptr, nullptr);
        CombatPathingGoalPolicyFollow_GetClassType_uiclassType = typeID;
    }
    sink->WriteTypeID(CombatPathingGoalPolicyFollow_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFollow

// @f4 0x141200c20
namespace ns_SortedFind_lambda_46dea275 {
typedef BSTTuple3<unsigned int, float, NiPoint3> Tuple;

template <class T> struct LocalBSTArray
{
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    const T& operator[](unsigned int auiIndex) const { return pData[auiIndex]; }
};

struct Lambda
{
    int operator()(const unsigned int& arValue, const Tuple& arItem) const
    {
        if (arValue > arItem.first)
            return 1;
        return (arValue < arItem.first) ? -1 : 0;
    }
};

unsigned int SortedFind_lambda_46dea275(const LocalBSTArray<Tuple>& arArray, const unsigned int& arValue, const Lambda& arFunctor)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    bool bFound = false;
    int iLow = 0;
    if (arArray.uiSize == 0)
    {
        uiIndex = 0;
    }
    else
    {
        int iHigh = arArray.uiSize - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0)
                iLow = iMid + 1;
            else if (iResult < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
                bFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return bFound ? uiIndex : 0xFFFFFFFF;
}
}   // namespace ns_SortedFind_lambda_46dea275

// @f4 0x141200cc0
namespace ns_SortedFind_lambda_a795d787 {
typedef BSTTuple3<unsigned int, float, NiPoint3> Tuple;

template <class T> struct LocalBSTArray
{
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    const T& operator[](unsigned int auiIndex) const { return pData[auiIndex]; }
};

struct Lambda
{
    int operator()(const unsigned int& arValue, const Tuple& arItem) const
    {
        if (arValue > arItem.first)
            return 1;
        return (arValue < arItem.first) ? -1 : 0;
    }
};

unsigned int SortedFind_lambda_a795d787(const LocalBSTArray<Tuple>& arArray, const unsigned int& arValue, const Lambda& arFunctor)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    bool bFound = false;
    int iLow = 0;
    if (arArray.uiSize == 0)
    {
        uiIndex = 0;
    }
    else
    {
        int iHigh = arArray.uiSize - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0)
                iLow = iMid + 1;
            else if (iResult < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
                bFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return bFound ? uiIndex : 0xFFFFFFFF;
}
}   // namespace ns_SortedFind_lambda_a795d787

// @f4 0x141200d60
namespace ns_SortedFind_lambda_ca754c72 {
struct Tuple3Item
{
    uint32_t key;
    float weight;
    float x;
    float y;
    float z;
};

struct Tuple3Array
{
    Tuple3Item* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
    uint32_t pad14;
};

struct CompareFunctor
{
    int32_t operator()(const uint32_t& a, const Tuple3Item& b) const
    {
        return (a > b.key) ? 1 : ((a < b.key) ? -1 : 0);
    }
};

uint32_t SortedFind_lambda_ca754c72(const Tuple3Array& arArray, const uint32_t& arValue, const CompareFunctor& arFunctor)
{
    bool found = false;
    uint32_t index = 0xFFFFFFFF;
    int32_t low = 0;

    if (arArray.size == 0)
    {
        index = 0;
    }
    else
    {
        int32_t high = static_cast<int32_t>(arArray.size) - 1;
        while (low <= high && index == 0xFFFFFFFF)
        {
            int32_t mid = low + ((high - low) >> 1);
            int32_t cmp = arFunctor(arValue, arArray.data[static_cast<uint32_t>(mid)]);
            if (cmp > 0)
            {
                low = mid + 1;
            }
            else if (cmp < 0)
            {
                high = mid - 1;
            }
            else
            {
                index = static_cast<uint32_t>(mid);
                found = true;
            }
        }
        if (index == 0xFFFFFFFF)
        {
            index = static_cast<uint32_t>(low);
        }
    }

    return found ? index : 0xFFFFFFFF;
}
}   // namespace ns_SortedFind_lambda_ca754c72

// @f4 0x141200e00
namespace ns_SortedInsert_BSTTuple3 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_BSTTuple3(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert_BSTTuple3(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_BSTTuple3(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_BSTTuple3(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert_BSTTuple3(entries, index, entry);
    return index;
}
}   // namespace ns_SortedInsert_BSTTuple3

// @f4 0x141200e40
namespace ns_SortedInsert_NiPoint3_SecondObjectSortingFunctor {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_NiPoint3_SecondObjectSortingFunctor(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_NiPoint3_SecondObjectSortingFunctor(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_NiPoint3_SecondObjectSortingFunctor(entries, entry, compare);
    if (index != -1)
        BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_Insert(entries, index, entry);
    return index;
}
}   // namespace ns_SortedInsert_NiPoint3_SecondObjectSortingFunctor

// @f4 0x141200e90
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_59;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_28;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_59;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_28;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities

// @f4 0x141200f50
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_57;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_27;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_57;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_27;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2

// @f4 0x141201010
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3 {
// AutoRegisterCombatObject<CombatPathT<...> > registers a combat object creator
// under its class type.  src: PDB 1.10.155

extern const unsigned char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_54[];   // registration base vtable  src: PDB 1.10.155
extern const unsigned char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_26[];   // registered creator vtable  src: PDB 1.10.155

unsigned int CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor();  // CombatPathT<...>::GetClassType  src: PDB 1.10.155
void* BSTSingletonImplicit_QInstance_CombatObjectBase();         // factory manager singleton  src: PDB 1.10.155
void BSCRC32_GenerateCRC_2(unsigned int* crc, unsigned int key, unsigned int seed);  // CRC32  src: PDB 1.10.155

// One entry of the factory's scatter table.  src: PDB 1.10.155
struct FactoryScatterEntry
{
    unsigned int key;
    const void* value;
    FactoryScatterEntry* next;
};

// Hash table of the factory manager.  src: PDB 1.10.155
struct FactoryScatterTable
{
    unsigned int gap0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    unsigned char gap10[0x3008];
    FactoryScatterEntry* entries;
};

// The factory manager: its scatter table follows the header.  src: PDB 1.10.155
struct FactoryManager
{
    void* header;
    FactoryScatterTable factories;
};

// Insert policy that discards the previous bucket value.  src: PDB 1.10.155
struct NoOpPreviousValueFunctor
{
};

bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryScatterTable* table, FactoryScatterEntry* entries, unsigned int crc,
                   const unsigned int* key, const void* const* value,
                   NoOpPreviousValueFunctor* keepPreviousValue);  // SetAt
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryScatterTable* table);  // Rehash

void* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3(void* self)
{
    NoOpPreviousValueFunctor keepPreviousValue;
    unsigned int key;
    unsigned int crc;
    const void* value;
    unsigned int classType;
    unsigned int crcInput;
    unsigned int hash;
    FactoryManager* manager;
    FactoryScatterTable* table;
    FactoryScatterEntry* entries;

    classType = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor();
    value = self;
    crcInput = classType;
    key = classType;
    *(void**)self = (void*)AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_54;

    manager = (FactoryManager*)BSTSingletonImplicit_QInstance_CombatObjectBase();
    table = &manager->factories;
    BSCRC32_GenerateCRC_2(&crc, crcInput, 0);
    hash = crc;
    entries = table->entries;

    // Insert the pair, growing the table until a free bucket takes it.
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, entries, hash, &key, &value, &keepPreviousValue))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(table);
        entries = table->entries;
    }

    *(void**)self = (void*)AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_26;
    return self;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3

// @f4 0x1412010d0
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_50;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_24;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_50;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_24;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4

// @f4 0x141201190
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_52;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_25;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_52;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_25;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5

// @f4 0x141201250
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_55;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_55;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x141201310
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x1412013d0
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x141201490
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_40;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_20;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_40;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_20;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6

// @f4 0x141201550
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_42;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_21;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_42;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_21;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7

// @f4 0x141201610
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x1412016d0
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_48;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_48;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141201790
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_38;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_19;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_38;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_19;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8

// @f4 0x141201850
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_34;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_17;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_34;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_17;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9

// @f4 0x141201910
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_36;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_18;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_36;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_18;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10

// @f4 0x1412019d0
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_47;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_47;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141201a90
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_44;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_22;

uint32_t CombatPathT_GetClassType_CombatPathUtilities();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPathUtilities();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_44;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_22;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11

// @f4 0x141201b50
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_46;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_23;

uint32_t CombatPathT_GetClassType_CombatPathUtilities_2();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPathUtilities_2();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_46;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_23;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12

// @f4 0x141201c10
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_58;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_28;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_58;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_28;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities

// @f4 0x141201cd0
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_56;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_27;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_56;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_27;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2

// @f4 0x141201d90
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_3 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_53;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_26;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_3(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_53;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_26;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_3

// @f4 0x141201e50
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_4 {
// AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>,
// CombatPathRequestFlight,CombatPathDestinationLocation> > registers a combat
// object creator under its class type.  src: PDB 1.10.155

extern const unsigned char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_49[];   // registration base vtable  src: PDB 1.10.155
extern const unsigned char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_24[];   // registered creator vtable  src: PDB 1.10.155

unsigned int CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation();  // GetClassType  src: PDB 1.10.155
void* BSTSingletonImplicit_QInstance_CombatObjectBase();         // factory manager singleton  src: PDB 1.10.155
void BSCRC32_GenerateCRC_2(unsigned int* crc, unsigned int key, unsigned int seed);  // CRC32  src: PDB 1.10.155

// One entry of the factory's scatter table.  src: PDB 1.10.155
struct FactoryScatterEntry
{
    unsigned int key;
    const void* value;
    FactoryScatterEntry* next;
};

// Hash table of the factory manager.  src: PDB 1.10.155
struct FactoryScatterTable
{
    unsigned int gap0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    unsigned char gap10[0x3008];
    FactoryScatterEntry* entries;
};

// The factory manager: its scatter table follows the header.  src: PDB 1.10.155
struct FactoryManager
{
    void* header;
    FactoryScatterTable factories;
};

// Insert policy that discards the previous bucket value.  src: PDB 1.10.155
struct NoOpPreviousValueFunctor
{
};

bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryScatterTable* table, FactoryScatterEntry* entries, unsigned int crc,
                   const unsigned int* key, const void* const* value,
                   NoOpPreviousValueFunctor* keepPreviousValue);  // SetAt
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryScatterTable* table);  // Rehash

void* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_4(void* self)
{
    NoOpPreviousValueFunctor keepPreviousValue;
    unsigned int key;
    unsigned int crc;
    const void* value;
    unsigned int classType;
    unsigned int crcInput;
    unsigned int hash;
    FactoryManager* manager;
    FactoryScatterTable* table;
    FactoryScatterEntry* entries;

    classType = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation();
    value = self;
    crcInput = classType;
    key = classType;
    *(void**)self = (void*)AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_49;

    manager = (FactoryManager*)BSTSingletonImplicit_QInstance_CombatObjectBase();
    table = &manager->factories;
    BSCRC32_GenerateCRC_2(&crc, crcInput, 0);
    hash = crc;
    entries = table->entries;

    // Insert the pair, growing the table until a free bucket takes it.
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, entries, hash, &key, &value, &keepPreviousValue))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(table);
        entries = table->entries;
    }

    *(void**)self = (void*)AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_24;
    return self;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_4

// @f4 0x141201f10
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_51;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_25;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_51;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_25;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141201fd0
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x141202090
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover {
struct CombatFactoryRegistration
{
    const void* vtable;
};
struct FactoryEntry
{
    uint32_t key;
    CombatFactoryRegistration* creator;
    FactoryEntry* next;
};

struct FactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct FactoryManager
{
    const void* vtable;
    FactoryTable table;
};

struct FactoryKeyPolicy {};

extern const char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover;
extern const char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestHover();
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* key, CombatFactoryRegistration* const* creator, const FactoryKeyPolicy* policy);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryTable* table);

__forceinline void RegisterCreator(CombatFactoryRegistration* registration, const uint32_t& key,
                            CombatFactoryRegistration* registrationCreator)
{
    uint32_t keyEntry = key;
    uint32_t hash;
    CombatFactoryRegistration* creator = registrationCreator;
    registration->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover;
    FactoryTable* table = &BSTSingletonImplicit_QInstance_CombatObjectBase()->table;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    const uint32_t creatorHash = hash;
    FactoryKeyPolicy policy;
    if (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, table->entries, creatorHash, &keyEntry, &creator, &policy))
    {
        do
        {
            BSTScatterTableBase_Rehash_CombatObjectBase_512(table);
        } while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, table->entries, creatorHash, &keyEntry, &creator, &policy));
    }
}

CombatFactoryRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover(CombatFactoryRegistration* registration)
{
    uint32_t key = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestHover();
    RegisterCreator(registration, key, registration);
    registration->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover;
    return registration;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover

// @f4 0x141202150
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestLanding();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestLanding();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x141202210
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_5 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_39;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_20;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_5(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_39;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_20;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_5

// @f4 0x1412022d0
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_6 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_41;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_21;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_6(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_41;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_21;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_6

// @f4 0x141202390
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x141202450
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x141202510
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_7 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_37;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_19;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_7(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_37;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_19;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_7

// @f4 0x1412025d0
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_8 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_33;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_17;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_8(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_33;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_17;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_8

// @f4 0x141202690
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_9 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_35;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_18;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_9(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_35;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_18;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_9

// @f4 0x141202750
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x141202810
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_10 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_43;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_22;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_10(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_43;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_22;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_10

// @f4 0x1412028d0
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_11 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_45;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_23;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_11(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_45;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_23;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_11

// @f4 0x141202990
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_19;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_19;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141202a50
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_18;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_18;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat

// @f4 0x141202b10
namespace ns_AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern char AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141202bd0
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestFlight {
extern char AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestFlight(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestFlight

// @f4 0x141202c90
namespace ns_AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern char AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef;
extern char AutoRegisterCombatObject_vftable_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141202d50
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x141202e10
namespace ns_AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
extern char AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone;
extern char AutoRegisterCombatObject_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x141202ed0
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestLanding {
extern char AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestLanding;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestLanding(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestLanding;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x141202f90
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal {
struct CoveredPathCreator
{
    const void* dispatch;
};

struct FactoryEntry
{
    uint32_t typeId;
    CoveredPathCreator* creator;
    FactoryEntry* next;
};

struct CoveredPathFactoryTable
{
    uint32_t lastFreeIndex;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t state;
    FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct CombatFactoryManager
{
    void* registryState;
    CoveredPathFactoryTable table;
};

struct FactoryKeyPolicy
{
};

extern const void* AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal[];
extern const void* AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations[];

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();
CombatFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(CoveredPathFactoryTable* table, FactoryEntry* entries,
                   uint32_t hash, const uint32_t& typeId,
                   CoveredPathCreator* const& creator, const FactoryKeyPolicy* policy);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(CoveredPathFactoryTable* table);

CoveredPathCreator* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal(CoveredPathCreator* creator)
{
    const uint32_t typeId = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();
    CoveredPathCreator* registeredCreator = creator;
    uint32_t typeKey = typeId;
    creator->dispatch = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal;
    CoveredPathFactoryTable& table = BSTSingletonImplicit_QInstance_CombatObjectBase()->table;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, typeId, 0);
    const uint32_t typeHash = hash;
    FactoryKeyPolicy policy;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(&table, table.entries, typeHash, typeKey, registeredCreator, &policy))
        BSTScatterTableBase_Rehash_CombatObjectBase_512(&table);
    creator->dispatch = AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
    return creator;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal

// @f4 0x141203050
namespace ns_AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern char AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141203110
namespace ns_AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
extern char AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestOrbit;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestOrbit;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x1412031d0
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141203290
namespace ns_AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct CoveredPathCreator
{
    const void* dispatch;
};

struct FactoryEntry
{
    uint32_t typeId;
    CoveredPathCreator* creator;
    FactoryEntry* next;
};

struct CoveredPathFactoryTable
{
    uint32_t lastFreeIndex;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t state;
    FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct CombatFactoryManager
{
    void* registryState;
    CoveredPathFactoryTable table;
};

struct FactoryKeyPolicy
{
};

extern const void* AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor[];
extern const void* AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor[];

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor();
CombatFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(CoveredPathFactoryTable* table, FactoryEntry* entries,
                   uint32_t hash, const uint32_t& typeId,
                   CoveredPathCreator* const& creator, const FactoryKeyPolicy* policy);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(CoveredPathFactoryTable* table);

CoveredPathCreator* AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(CoveredPathCreator* creator)
{
    const uint32_t typeId = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor();
    CoveredPathCreator* registeredCreator = creator;
    uint32_t typeKey = typeId;
    creator->dispatch = AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor;
    CoveredPathFactoryTable& table = BSTSingletonImplicit_QInstance_CombatObjectBase()->table;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, typeId, 0);
    const uint32_t typeHash = hash;
    FactoryKeyPolicy policy;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(&table, table.entries, typeHash, typeKey, registeredCreator, &policy))
        BSTScatterTableBase_Rehash_CombatObjectBase_512(&table);
    creator->dispatch = AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor;
    return creator;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141203350
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStandard {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStandard;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStandard(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStandard;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStandard

// @f4 0x141203410
namespace ns_AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern char AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x1412034d0
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStraightPath();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStraightPath();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141203590
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathUtilities {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_16;
extern char AutoRegisterCombatObject_vftable_10;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathUtilities(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_16;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_10;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathUtilities

// @f4 0x141203650
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_17;
extern char AutoRegisterCombatObject_vftable_11;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_17;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_11;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141203710
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_12;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_12;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x1412037d0
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat {
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat();
void* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* out, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(void* table, void* nodes, unsigned int hash, unsigned int* key, void** value, void* slot);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(void* table);

// One node of the combat object factory's class map.
struct CombatObjectFactoryNode {
    unsigned int key;
    void* value;
    CombatObjectFactoryNode* next;
};

// The factory's class map, with 512 nodes stored inline.
class CombatObjectFactoryTable {
public:
    unsigned int unk00;
    unsigned int capacity;
    unsigned int unk08;
    unsigned int unk0C;
    CombatObjectFactoryNode* freeList;
    CombatObjectFactoryNode nodes[512];
    CombatObjectFactoryNode* nodesPtr;
};

class CombatObjectFactoryManager {
public:
    BSSpinLock lock;
    CombatObjectFactoryTable table;
};

// Vtables of AutoRegisterFactory<...> and AutoRegisterCombatObject<...>.
// src: RTTI
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat;

// Inserts a class id and its object into the factory map, growing the map
// until the insert succeeds.
__forceinline bool InsertWithGrow(CombatObjectFactoryTable* table, unsigned int hash, unsigned int* key, void** value)
{
    bool wasInserted;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, table->nodesPtr, hash, key, value, &wasInserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(table);
    }
    return true;
}

// Registers a combat path class with the combat object factory: installs the
// factory vtable, inserts the class id with this object, then installs the
// combat object vtable.  src: RTTI (AutoRegisterFactory, AutoRegisterCombatObject)
void* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat(void* object)
{
    unsigned int key = CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat();
    unsigned int hashKey = key;
    void* self = object;
    *(void**)object = &AutoRegisterFactory_vftable_CombatPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone;
    CombatObjectFactoryManager* manager = (CombatObjectFactoryManager*)BSTSingletonImplicit_QInstance_CombatObjectBase();
    CombatObjectFactoryTable* table = &manager->table;
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, hashKey, 0);
    InsertWithGrow(table, hash, &key, &self);
    *(void**)object = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat

// @f4 0x141203890
namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor;
extern char AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141203950
namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;
extern char AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141203a10
namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef;
extern char AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141203ad0
namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
extern char AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x141203b90
namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;
extern char AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x141203c50
namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation;
extern char AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x141203d10
namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestMultiGoal;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestMultiGoal;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141203dd0
namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;
extern char AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141203e90
namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
struct FactoryInsertHint
{
};

struct FactoryEntry
{
    uint32_t key;
    const void* value;
    FactoryEntry* next;
};

struct FactoryMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    FactoryEntry* sentinel;
    FactoryEntry storage[512];
    FactoryEntry* entries;

    bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryEntry* table, uint32_t hash, const uint32_t& key, const void* const& value,
                       FactoryInsertHint& hint);
    void BSTScatterTableBase_Rehash_CombatObjectBase_512();
};

struct FactoryManager
{
    const void* const* vtable;
    FactoryMap creators;
};

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation();
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t value, uint32_t seed);

extern const void* AutoRegisterFactory_vftable_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation[];
extern const void* AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation[];

// Registers the creator for CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation> with the
// combat object factory manager.
const void** AutoRegisterCombatObject_CombatPathT_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(const void** self)  // src: RTTI
{
    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation();
    uint32_t key = id;
    const void* value = self;
    *self = AutoRegisterFactory_vftable_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation;
    FactoryMap& map = BSTSingletonImplicit_QInstance_CombatObjectBase()->creators;
    uint32_t crc;
    BSCRC32_GenerateCRC_2(crc, id, 0);
    uint32_t hash = crc;
    FactoryInsertHint hint;
    while (!map.BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(map.entries, hash, key, value, hint))
        map.BSTScatterTableBase_Rehash_CombatObjectBase_512();
    *self = AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation;
    return self;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x141203f50
namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestRotatePath;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestRotatePath;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x141204010
namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor;
extern char AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x1412040d0
namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;
extern char AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141204190
namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct PathFactory
{
    const void* const* dispatch;
};

struct FactoryEntry
{
    uint32_t key;
    PathFactory* factory;
    FactoryEntry* next;
};
struct FactoryTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct FactoryManager
{
    uint64_t managerState;
    FactoryTable table;
};

struct FactoryKeyPolicy {};

extern const void* const AutoRegisterFactory_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef[];
extern const void* const AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef[];

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef();
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryTable* table, FactoryEntry* entries,
    uint32_t hash, const uint32_t* key, PathFactory* const* factory,
    const FactoryKeyPolicy* policy);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryTable* table);

PathFactory* AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(PathFactory* factory)
{
    FactoryKeyPolicy policy;
    const uint32_t type = CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef();
    PathFactory* creator = factory;
    const uint32_t key = type;
    factory->dispatch = AutoRegisterFactory_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef;
    FactoryTable* table = &BSTSingletonImplicit_QInstance_CombatObjectBase()->table;
    uint32_t hashOutput;
    BSCRC32_GenerateCRC_2(&hashOutput, type, 0);
    const uint32_t hash = hashOutput;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, table->entries, hash, &key, &creator, &policy))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(table);
    }
    factory->dispatch = AutoRegisterCombatObject_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef;
    return factory;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141204250
namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestStraightPath;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestStraightPath;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x141204310
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
struct PathFactory
{
    const void* const* dispatch;
};

struct FactoryEntry
{
    uint32_t key;
    PathFactory* factory;
    FactoryEntry* next;
};
struct FactoryTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct FactoryManager
{
    uint64_t managerState;
    FactoryTable table;
};

struct FactoryKeyPolicy {};

extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal[];
extern const void* const AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal[];

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestWeightedMultiGoal();
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryTable* table, FactoryEntry* entries,
    uint32_t hash, const uint32_t* key, PathFactory* const* factory,
    const FactoryKeyPolicy* policy);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryTable* table);

PathFactory* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(PathFactory* factory)
{
    FactoryKeyPolicy policy;
    const uint32_t type = CombatPathT_GetClassType_CombatPath_CombatPathRequestWeightedMultiGoal();
    PathFactory* creator = factory;
    const uint32_t key = type;
    factory->dispatch = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal;
    FactoryTable* table = &BSTSingletonImplicit_QInstance_CombatObjectBase()->table;
    uint32_t hashOutput;
    BSCRC32_GenerateCRC_2(&hashOutput, type, 0);
    const uint32_t hash = hashOutput;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, table->entries, hash, &key, &creator, &policy))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(table);
    }
    factory->dispatch = AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal;
    return factory;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x1412043d0
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141204490
namespace ns_AutoRegisterCombatObject_CombatApproachTargetPathController_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatApproachTargetPathController;
extern char AutoRegisterCombatObject_CombatApproachTargetPathController_vftable;
extern unsigned int CombatApproachTargetPathController_GetClassType_uiclassType;
extern unsigned int CombatApproachTargetPathController_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatApproachTargetPathController_ctor(Registrant* object)
{
    if ((CombatApproachTargetPathController_GetClassType_local_static_guard & 1) == 0) {
        CombatApproachTargetPathController_GetClassType_local_static_guard |= 1;
        CombatApproachTargetPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatApproachTargetPathController");
    }
    unsigned int handle;
    unsigned int id = CombatApproachTargetPathController_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatApproachTargetPathController;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatApproachTargetPathController_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatApproachTargetPathController_ctor

// @f4 0x141204580
namespace ns_AutoRegisterCombatObject_CombatFollowTargetPathController_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatFollowTargetPathController;
extern char AutoRegisterCombatObject_CombatFollowTargetPathController_vftable;
extern unsigned int CombatFollowTargetPathController_GetClassType_uiclassType;
extern unsigned int CombatFollowTargetPathController_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatFollowTargetPathController_ctor(Registrant* object)
{
    if ((CombatFollowTargetPathController_GetClassType_local_static_guard & 1) == 0) {
        CombatFollowTargetPathController_GetClassType_local_static_guard |= 1;
        CombatFollowTargetPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatFollowTargetPathController");
    }
    unsigned int handle;
    unsigned int id = CombatFollowTargetPathController_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatFollowTargetPathController;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatFollowTargetPathController_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatFollowTargetPathController_ctor

// @f4 0x141204670
namespace ns_AutoRegisterCombatObject_CombatPathingTweener_ctor {
// vtables of AutoRegisterFactory<BSTDerivedCreator<CombatPathingTweener, CombatObjectBase>, ...> and
// AutoRegisterCombatObject<CombatPathingTweener>
extern const void* const AutoRegisterFactory_vftable_CombatPathingTweener;
extern const void* const AutoRegisterCombatObject_CombatPathingTweener_vftable;

// Cached combat object type id for "CombatPathingTweener" and its init guard.
extern unsigned int CombatPathingTweener_GetClassType_local_static_guard;
extern unsigned int CombatPathingTweener_GetClassType_uiclassType;

// Combat object factory table: a fixed-size hash map of creators keyed by type id.
struct CombatObjectCreatorMap {
    uint8_t buckets[0x3018];
    void* sentinel;
};

unsigned int CombatObjectBase_GenerateClassType(const char* name);
void* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(CombatObjectCreatorMap* map, void* sentinel, unsigned int hash, const unsigned int* key,
                   const void* const* creator, void* inserted);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(CombatObjectCreatorMap* map);

// src: RTTI AutoRegisterCombatObject<CombatPathingTweener> (constructor): registers the creator under its type id
// with the combat object factory manager, growing the table until the insert succeeds.
const void** AutoRegisterCombatObject_CombatPathingTweener(const void** creator)
{
    if (!(CombatPathingTweener_GetClassType_local_static_guard & 1)) {
        CombatPathingTweener_GetClassType_local_static_guard |= 1;
        CombatPathingTweener_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathingTweener");
    }
    unsigned int typeId = CombatPathingTweener_GetClassType_uiclassType;
    unsigned int key = typeId;
    *creator = &AutoRegisterFactory_vftable_CombatPathingTweener;
    const void* self = creator;
    CombatObjectCreatorMap* map =
        reinterpret_cast<CombatObjectCreatorMap*>(static_cast<char*>(BSTSingletonImplicit_QInstance_CombatObjectBase()) + 8);
    unsigned int hashed;
    BSCRC32_GenerateCRC_2(&hashed, typeId, 0);
    unsigned int hash = hashed;
    char inserted;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(map, map->sentinel, hash, &key, &self, &inserted)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(map);
    }
    *creator = &AutoRegisterCombatObject_CombatPathingTweener_vftable;
    return creator;
}
}   // namespace ns_AutoRegisterCombatObject_CombatPathingTweener_ctor

// @f4 0x141204760
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestFlight_CombatPathDestinationActor {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatSharedPathT_CombatCoveredPath;

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(Part* part);
void AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_3(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_CombatPathRequestFlight_CombatPathDestinationActor(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_3(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatPath;
    object->part_08.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatCoveredPath;
    object->part_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatSharedPathT_CombatPath;
    object->part_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatSharedPathT_CombatCoveredPath;
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x1412047e0
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestFlight_CombatPathDestinationLocation {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatSharedPathT_CombatCoveredPath;

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestFlight(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_4(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_CombatPathRequestFlight_CombatPathDestinationLocation(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestFlight(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_4(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatPath;
    object->part_08.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatCoveredPath;
    object->part_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
    object->part_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatSharedPathT_CombatCoveredPath;
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141204860
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestFlight_CombatPathDestinationRef {
struct FlightReferenceRegistration;
void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(FlightReferenceRegistration* registration);

struct FlightReferenceRegistration
{
    const void* dispatch;
    FlightReferenceRegistration() { AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(this); }
};

struct FlightPathRegistration;
void AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(FlightPathRegistration* registration);

struct FlightPathRegistration
{
    const void* dispatch;
    FlightPathRegistration() { AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(this); }
};

struct FlightDestinationRegistration;
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(FlightDestinationRegistration* registration);

struct FlightDestinationRegistration
{
    const void* dispatch;
    FlightDestinationRegistration() { AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(this); }
};

struct FlightRequestRegistration;
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5(FlightRequestRegistration* registration);

struct FlightRequestRegistration
{
    const void* dispatch;
    FlightRequestRegistration() { AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5(this); }
};

extern const void* AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatPath[];
extern const void* AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatCoveredPath[];
extern const void* AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatSharedPathT_CombatPath[];
extern const void* AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatSharedPathT_CombatCoveredPath[];

struct CombatFlightRegistration : FlightReferenceRegistration, FlightPathRegistration, FlightDestinationRegistration, FlightRequestRegistration
{
    CombatFlightRegistration();
    CombatFlightRegistration* AutoRegisterCombatPath_ctor_CombatPathRequestFlight_CombatPathDestinationRef();
};

__forceinline CombatFlightRegistration::CombatFlightRegistration()
{
    FlightReferenceRegistration::dispatch = AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatPath;
    FlightPathRegistration::dispatch = AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatCoveredPath;
    FlightDestinationRegistration::dispatch = AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatSharedPathT_CombatPath;
    FlightRequestRegistration::dispatch = AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatSharedPathT_CombatCoveredPath;
}

CombatFlightRegistration* CombatFlightRegistration::AutoRegisterCombatPath_ctor_CombatPathRequestFlight_CombatPathDestinationRef()
{
    this->CombatFlightRegistration::CombatFlightRegistration();
    return this;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x1412048e0
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestFlyingAttack {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack_CombatPathDestinationNone_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack_CombatPathDestinationNone_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack_CombatPathDestinationNone_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack;

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_CombatPathRequestFlyingAttack(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack_CombatPathDestinationNone_CombatPath;
    object->part_08.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack_CombatPathDestinationNone_CombatCoveredPath;
    object->part_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack_CombatPathDestinationNone_CombatSharedPathT_CombatPath;
    object->part_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack;
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestFlyingAttack

// @f4 0x141204960
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestHover {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatSharedPathT_CombatCoveredPath;

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(Part* part);
void AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_CombatPathRequestHover(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatPath;
    object->part_08.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatCoveredPath;
    object->part_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatSharedPathT_CombatPath;
    object->part_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatSharedPathT_CombatCoveredPath;
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestHover

// @f4 0x1412049e0
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestLanding {
extern "C" void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation(void* object);
extern "C" void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestLanding(void* object);
extern "C" void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding(void* object);
extern "C" void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(void* object);

extern "C" uint8_t AutoRegisterCombatPath_vftable_CombatPathRequestLanding_CombatPathDestinationLocation_CombatPath[];
extern "C" uint8_t AutoRegisterCombatPath_vftable_CombatPathRequestLanding_CombatPathDestinationLocation_CombatCoveredPath[];
extern "C" uint8_t AutoRegisterCombatPath_vftable_CombatPathRequestLanding_CombatPathDestinationLocation_CombatSharedPathT_CombatPath[];
extern "C" uint8_t AutoRegisterCombatPath_vftable_CombatPathRequestLanding[];

// One base subobject: only its vtable pointer is modelled.
// src: RTTI (class keys ??_7?$AutoRegisterCombatPath@VCombatPathRequestLanding@@
// VCombatPathDestinationLocation@@@?A0x080ae965@@6B@ and its secondary bases)
struct BaseSlot
{
    void* m_pVtable;
};

// The landing-path object: four polymorphic bases laid out at 0, 8, 0x10, 0x18.
// src: RTTI (class keys above)
struct CombatPathLanding
{
    BaseSlot m_kBase0;  // 0x00
    BaseSlot m_kBase1;  // 0x08
    BaseSlot m_kBase2;  // 0x10
    BaseSlot m_kBase3;  // 0x18
};

// src: reasoned name — constructs the four bases and installs their vtables.
CombatPathLanding* CombatPathLanding_Ctor(CombatPathLanding* self)
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation(&self->m_kBase0);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestLanding(&self->m_kBase1);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding(&self->m_kBase2);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(&self->m_kBase3);

    self->m_kBase0.m_pVtable = AutoRegisterCombatPath_vftable_CombatPathRequestLanding_CombatPathDestinationLocation_CombatPath;
    self->m_kBase1.m_pVtable = AutoRegisterCombatPath_vftable_CombatPathRequestLanding_CombatPathDestinationLocation_CombatCoveredPath;
    self->m_kBase2.m_pVtable = AutoRegisterCombatPath_vftable_CombatPathRequestLanding_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
    self->m_kBase3.m_pVtable = AutoRegisterCombatPath_vftable_CombatPathRequestLanding;

    return self;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestLanding

// @f4 0x141204a60
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationLocations_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationLocations_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationLocations_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal;

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_5(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_CombatPathRequestMultiGoal_CombatPathDestinationLocations(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_5(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationLocations_CombatPath;
    object->part_08.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationLocations_CombatCoveredPath;
    object->part_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationLocations_CombatSharedPathT_CombatPath;
    object->part_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal;
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141204ae0
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatSharedPathT_CombatCoveredPath;

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Part* part);
void AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_6(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_6(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatPath;
    object->part_08.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatCoveredPath;
    object->part_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatSharedPathT_CombatPath;
    object->part_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatSharedPathT_CombatCoveredPath;
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141204b60
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestOrbit {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatSharedPathT_CombatCoveredPath;

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(Part* part);
void AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_CombatPathRequestOrbit(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatPath;
    object->part_08.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatCoveredPath;
    object->part_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
    object->part_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatSharedPathT_CombatCoveredPath;
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestOrbit

// @f4 0x141204be0
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestRotatePath {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath_CombatPathDestinationLocation_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath_CombatPathDestinationLocation_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath;

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_CombatPathRequestRotatePath(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath_CombatPathDestinationLocation_CombatPath;
    object->part_08.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath_CombatPathDestinationLocation_CombatCoveredPath;
    object->part_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
    object->part_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath;
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestRotatePath

// @f4 0x141204c60
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestStandard_CombatPathDestinationActor {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatSharedPathT_CombatCoveredPath;

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(Part* part);
void AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_7(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_CombatPathRequestStandard_CombatPathDestinationActor(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_7(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatPath;
    object->part_08.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatCoveredPath;
    object->part_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatSharedPathT_CombatPath;
    object->part_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatSharedPathT_CombatCoveredPath;
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141204ce0
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestStandard_CombatPathDestinationLocation {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationLocation_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationLocation_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard;

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStandard(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_8(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_CombatPathRequestStandard_CombatPathDestinationLocation(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStandard(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_8(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationLocation_CombatPath;
    object->part_08.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationLocation_CombatCoveredPath;
    object->part_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
    object->part_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard;
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141204d60
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestStandard_CombatPathDestinationRef {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatSharedPathT_CombatCoveredPath;

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(Part* part);
void AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_9(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_CombatPathRequestStandard_CombatPathDestinationRef(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_9(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatPath;
    object->part_08.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatCoveredPath;
    object->part_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatSharedPathT_CombatPath;
    object->part_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatSharedPathT_CombatCoveredPath;
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141204de0
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestStraightPath {
struct PathFactoryRegistration
{
    const void* dispatch;
};

struct StraightPathRegistration
{
    PathFactoryRegistration location;
    PathFactoryRegistration target;
    PathFactoryRegistration cover;
    PathFactoryRegistration fallback;

    StraightPathRegistration* AutoRegisterCombatPath_ctor_CombatPathRequestStraightPath();
};

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(PathFactoryRegistration* registration) throw();
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath(PathFactoryRegistration* registration) throw();
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(PathFactoryRegistration* registration) throw();
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(PathFactoryRegistration* registration) throw();

extern const void* const AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath_CombatPathDestinationLocation_CombatPath[];
extern const void* const AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath_CombatPathDestinationLocation_CombatCoveredPath[];
extern const void* const AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath_CombatPathDestinationLocation_CombatSharedPathT_CombatPath[];
extern const void* const AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath[];

StraightPathRegistration* StraightPathRegistration::AutoRegisterCombatPath_ctor_CombatPathRequestStraightPath()
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(&location);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath(&target);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(&cover);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(&fallback);
    location.dispatch = AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath_CombatPathDestinationLocation_CombatPath;
    target.dispatch = AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath_CombatPathDestinationLocation_CombatCoveredPath;
    cover.dispatch = AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
    fallback.dispatch = AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath;
    return this;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestStraightPath

// @f4 0x141204e60
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11(char*);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_10(char*);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathUtilities(char*);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(char*);
extern char AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_CombatPath[];
extern char AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_CombatCoveredPath[];
extern char AutoRegisterCombatPath_vftable[];
extern char AutoRegisterCombatPath_vftable_2[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* AutoRegisterCombatPath_ctor_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(char* p0)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(p0);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathUtilities((p0 + 0x8));
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_10((p0 + 0x10));
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11((p0 + 0x18));
    *reinterpret_cast<char**>(p0) = AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_CombatPath;
    *reinterpret_cast<char**>((p0 + 0x8)) = AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_CombatCoveredPath;
    *reinterpret_cast<char**>((p0 + 0x10)) = AutoRegisterCombatPath_vftable;
    *reinterpret_cast<char**>((p0 + 0x18)) = AutoRegisterCombatPath_vftable_2;
    return p0;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x141204ee0
namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_11(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_11(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_CombatPath;
    object->part_08.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_CombatCoveredPath;
    object->part_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_CombatSharedPathT_CombatPath;
    object->part_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;
    return object;
}
}   // namespace ns_AutoRegisterCombatPath_ctor_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141204f60
namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFollow {
extern int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();
extern void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFollow(void* subobject, int value);
extern void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFollow(void* subobject, int value);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFollow(void* subobject);

extern char AutoRegisterCombatPathingRequestGeneric_vftable_90;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_91;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_92;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_93;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_94;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_95;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFollow(MultiBaseObject* object)
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFollow(&object->vtable0, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFollow(&object->vtable1, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFollow(&object->vtable2);
    object->vtable0 = &AutoRegisterCombatPathingRequestGeneric_vftable_90;
    object->vtable1 = &AutoRegisterCombatPathingRequestGeneric_vftable_91;
    object->vtable2 = &AutoRegisterCombatPathingRequestGeneric_vftable_92;
    object->vtable3 = &AutoRegisterCombatPathingRequestGeneric_vftable_93;
    object->vtable4 = &AutoRegisterCombatPathingRequestGeneric_vftable_94;
    object->vtable5 = &AutoRegisterCombatPathingRequestGeneric_vftable_95;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFollow

// @f4 0x141204ff0
namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyRetreat {
extern int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyRetreat();
extern void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyRetreat(void* subobject, int value);
extern void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyRetreat(void* subobject, int value);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyRetreat(void* subobject);

extern char AutoRegisterCombatPathingRequestGeneric_vftable_86;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_87;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyRetreat_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyRetreat_CombatCoveredPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_88;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_89;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyRetreat(MultiBaseObject* object)
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyRetreat(&object->vtable0, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyRetreat());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyRetreat(&object->vtable1, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyRetreat());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyRetreat(&object->vtable2);
    object->vtable0 = &AutoRegisterCombatPathingRequestGeneric_vftable_86;
    object->vtable1 = &AutoRegisterCombatPathingRequestGeneric_vftable_87;
    object->vtable2 = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyRetreat_CombatPath;
    object->vtable3 = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyRetreat_CombatCoveredPath;
    object->vtable4 = &AutoRegisterCombatPathingRequestGeneric_vftable_88;
    object->vtable5 = &AutoRegisterCombatPathingRequestGeneric_vftable_89;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyRetreat

// @f4 0x141205080
namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFollow {

struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPathingRequestGenericPath_vftable_69;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_70;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_71;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_72;

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFollow(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_69;
    object->part_08.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_70;
    object->part_10.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_71;
    object->part_18.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_72;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFollow

// @f4 0x141205100
namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyRetreat {

struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPathingRequestGenericPath_vftable_65;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_66;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_67;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_68;

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyRetreat(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_65;
    object->part_08.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_66;
    object->part_10.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_67;
    object->part_18.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_68;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyRetreat

// @f4 0x141205180
namespace ns_AutoRegisterCreator_ctor_CombatPathMovementMessageEvent {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
template <class T0>
class CombatPathMovementMessageEvent;
class CombatPathTeleportEvent;
class MovementMessage;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementMessage();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent >, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent >, MovementMessage > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<MovementMessage>* creator = this;
        BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent >, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent >, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathMovementMessageEvent

// @f4 0x1412051d0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationFollowActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFollow;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >, CombatPathDestinationFollowActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >, CombatPathDestinationFollowActor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >, CombatPathDestinationFollowActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >, CombatPathDestinationFollowActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >, CombatPathDestinationFollowActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >, CombatPathDestinationFollowActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities

// @f4 0x141205220
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyRetreat;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2

// @f4 0x141205270
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlight, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlight, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3

// @f4 0x1412052c0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4 {
extern const void* AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_50[];
extern const void* AutoRegisterCreator_vftable_CombatPathRequestFlight[];

struct SharedCoveredFlightPathFactory
{
    const void* vtable;
};

struct CombatFactoryManagerStorage
{
    void* vtable;
    void* registry;
};

extern CombatFactoryManagerStorage* BSTSingletonImplicit_QInstance_CombatObjectBase();
extern void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* registry, void* key, SharedCoveredFlightPathFactory** factory);

// src: RTTI AutoRegisterCreator for shared CombatCoveredPath flight requests to a location.
SharedCoveredFlightPathFactory* RegisterSharedCoveredFlightPathFactory(
    SharedCoveredFlightPathFactory* factory, void* key)
{
    factory->vtable = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_50;
    SharedCoveredFlightPathFactory* registeredFactory = factory;
    CombatFactoryManagerStorage* manager = BSTSingletonImplicit_QInstance_CombatObjectBase();
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&manager->registry, key, &registeredFactory);
    factory->vtable = AutoRegisterCreator_vftable_CombatPathRequestFlight;
    return factory;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4

// @f4 0x141205310
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationRef;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlight, CombatPathDestinationRef >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlight, CombatPathDestinationRef >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5

// @f4 0x141205360
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
class CombatPathRequestFlyingAttack;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x1412053b0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
class CombatPathRequestHover;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestHover, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestHover, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x141205400
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestLanding;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestLanding, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestLanding, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x141205450
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6 {
// AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal,
// CombatPathDestinationLocations>, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512>> constructor: registers
// this creator under a_key in the factory manager singleton's map.  src: RTTI (vtable names)

class CombatObjectBase;
class CombatCoveredPath;
class CombatPathRequestMultiGoal;
class CombatPathDestinationLocations;
template <class Path> class CombatSharedPathT;
template <class Path, class Request, class Destination> class CombatPathT;

template <class Key, class Base, int Size>
class BSTCreateFactoryManager
{
public:
	struct CreatorMap
	{
		void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(const Key& a_key, void* const& a_creator);
	};

	static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

	uint64_t unk00;     // 00
	CreatorMap creators;  // 08
};

template <class Base>
struct __declspec(novtable) IBSTCreator
{
	virtual Base* Create() = 0;
};

template <class Product, class Base>
struct BSTDerivedCreator : public IBSTCreator<Base>
{
	virtual Base* Create();
};

template <class Creator, class Manager>
class AutoRegisterFactory : public Creator
{
public:
	AutoRegisterFactory(const uint32_t& a_key)
	{
		void* self = this;
		Manager::BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(a_key, self);
	}

	virtual CombatObjectBase* Create();
};

template <class Product, class Manager>
class AutoRegisterCreator :
	public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>
{
public:
	AutoRegisterCreator(const uint32_t& a_key);

	virtual CombatObjectBase* Create();
};

typedef CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>
	CoveredMultiGoalPath;
typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> CombatObjectFactoryManager;

template <>
AutoRegisterCreator<CoveredMultiGoalPath, CombatObjectFactoryManager>::AutoRegisterCreator(const uint32_t& a_key) :
	AutoRegisterFactory<BSTDerivedCreator<CoveredMultiGoalPath, CombatObjectBase>, CombatObjectFactoryManager>(a_key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6

// @f4 0x1412054a0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationRefs;
class CombatPathRequestMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7

// @f4 0x1412054f0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestOrbit;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestOrbit, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestOrbit, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x141205540
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestRotatePath;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestRotatePath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestRotatePath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141205590
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStandard, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStandard, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8

// @f4 0x1412055e0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStandard, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStandard, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9

// @f4 0x141205630
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_36[];
extern const void* const AutoRegisterCreator_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_36;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10

// @f4 0x141205680
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestStraightPath;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStraightPath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStraightPath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x1412056d0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocations;
class CombatPathRequestWeightedMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11

// @f4 0x141205720
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationRefs;
class CombatPathRequestWeightedMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12

// @f4 0x141205770
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
class CombatObjectBase;
class CombatPath;
class CombatPathingGoalPolicyFollow;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationFollowActor;
template <class T> class CombatSharedPathT;
template <class G, class S> class CombatPathRequestGeneric;
template <class P, class R, class D> class CombatPathT;
template <class K, class B, int N> class BSTCreateFactoryManager;
template <class T, class B> struct BSTDerivedCreator;

typedef CombatPathT<CombatSharedPathT<CombatPath>,
    CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>,
    CombatPathDestinationFollowActor> FollowPath;
typedef BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512> PathFactoryManager;

template <class T, class M>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(uint64_t id);
    virtual ~AutoRegisterFactory();
};

template <class T, class M>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, CombatObjectBase>, M> {
public:
    AutoRegisterCreator(uint64_t id);
    virtual ~AutoRegisterCreator();
};

struct FactoryTable {
    char field_00[8];
    char registry[1];
};

FactoryTable* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* registry, uint64_t id, void* factory);

template <class T, class M>
AutoRegisterFactory<T, M>::AutoRegisterFactory(uint64_t id)
{
    AutoRegisterFactory* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->registry, id, &self);
}

// Registers the creator with the factory manager under the given id.  src: RTTI (class names from the vtables)
template <class T, class M>
AutoRegisterCreator<T, M>::AutoRegisterCreator(uint64_t id)
    : AutoRegisterFactory<BSTDerivedCreator<T, CombatObjectBase>, M>(id)
{
}

template AutoRegisterCreator<FollowPath, PathFactoryManager>::AutoRegisterCreator(uint64_t id);
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x1412057c0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathUtilities {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyRetreat;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathUtilities

// @f4 0x141205810
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141205860
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x1412058b0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationRef;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationRef >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationRef >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141205900
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
class CombatPathRequestFlyingAttack;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x141205950
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
class CombatPathRequestHover;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestHover, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestHover, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover

// @f4 0x1412059a0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestLanding;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestLanding, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestLanding, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x1412059f0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathUtilities {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocations;
class CombatPathRequestMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathUtilities

// @f4 0x141205a40
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationRefs;
class CombatPathRequestMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141205a90
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestOrbit;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestOrbit, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestOrbit, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x141205ae0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestRotatePath;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestRotatePath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestRotatePath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x141205b30
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStandard, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStandard, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141205b80
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathUtilities {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStandard, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStandard, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathUtilities

// @f4 0x141205bd0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_35[];
extern const void* const AutoRegisterCreator_vftable_CombatPathT_CombatSharedPathT_CombatPath[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_35;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_CombatPathT_CombatSharedPathT_CombatPath;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141205c20
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestStraightPath;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStraightPath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStraightPath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x141205c70
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocations;
class CombatPathRequestWeightedMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities

// @f4 0x141205cc0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationRefs;
class CombatPathRequestWeightedMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2

// @f4 0x141205d10
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct PathCreator
{
    const void* vtable;
};

struct CreatorRegistry;

struct FactoryManager
{
    const void* vtable;
    uint8_t registryStorage;

    CreatorRegistry* GetRegistry()
    {
        return reinterpret_cast<CreatorRegistry*>(&registryStorage);
    }
};

extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_19[];
extern const void* const AutoRegisterCreator_vftable_CombatPathT_CombatCoveredPath[];

FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(CreatorRegistry* registry, const uint32_t& type, PathCreator* const& creator);

PathCreator* AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath(PathCreator* creator, const uint32_t& type)
{
    creator->vtable = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_19;
    PathCreator* registeredCreator = creator;
    FactoryManager* manager = BSTSingletonImplicit_QInstance_CombatObjectBase();
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(manager->GetRegistry(), type, registeredCreator);
    creator->vtable = AutoRegisterCreator_vftable_CombatPathT_CombatCoveredPath;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141205d60
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyRetreat;
class CombatPathingSearchPolicyStandard;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone

// @f4 0x141205db0
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141205e00
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141205e50
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationRef;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141205ea0
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
class CombatPathRequestFlyingAttack;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x141205ef0
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
class CombatPathRequestHover;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x141205f40
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestLanding;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x141205f90
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocations;
class CombatPathRequestMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141205fe0
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationRefs;
class CombatPathRequestMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141206030
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestOrbit;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x141206080
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestRotatePath;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x1412060d0
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141206120
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141206170
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationRef;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x1412061c0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestStraightPath;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141206210
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocations;
class CombatPathRequestWeightedMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x141206260
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
class CombatObjectBase;
class CombatCoveredPath;
class CombatPathRequestWeightedMultiGoal;
class CombatPathDestinationRefs;

template <class Path, class Request, class Destinations>
class CombatPathT;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

    void* vtable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        void* factory = this;
        Manager::BSTSingletonImplicit_QInstance_CombatObjectBase()->factories.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, factory);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>
{
public:
    AutoRegisterCreator(const uint32_t& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor_CombatPathRequestWeightedMultiGoal(const uint32_t& key);
};

typedef AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>,
    BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> > CoveredPathCreator;

template <>
CoveredPathCreator* CoveredPathCreator::AutoRegisterCreator_ctor_CombatPathRequestWeightedMultiGoal(const uint32_t& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x1412062b0
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicyFollow_CombatPathDestinationFollowActor {
struct PathCreator {
    const void* dispatch;
};

struct CreatorRegistry;

struct FactoryManager {
    const void* dispatch;

    CreatorRegistry* GetRegistry()
    {
        return reinterpret_cast<CreatorRegistry*>(this + 1);
    }
};

extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_12[];
extern const void* const AutoRegisterCreator_vftable_CombatPathT_CombatPath[];

FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(CreatorRegistry*, const uint32_t& type, PathCreator* const& creator);

PathCreator* AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicyFollow_CombatPathDestinationFollowActor(PathCreator* creator, const uint32_t& type)
{
    creator->dispatch = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_12;
    PathCreator* registeredCreator = creator;
    FactoryManager* manager = BSTSingletonImplicit_QInstance_CombatObjectBase();
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(manager->GetRegistry(), type, registeredCreator);
    creator->dispatch = AutoRegisterCreator_vftable_CombatPathT_CombatPath;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicyFollow_CombatPathDestinationFollowActor

// @f4 0x141206300
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyRetreat;
class CombatPathingSearchPolicyStandard;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone

// @f4 0x141206350
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x1412063a0
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x1412063f0
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationRef;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141206440
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
// RTTI vtables installed by this constructor (src: RTTI symbols in the executable):
// ??_7?$AutoRegisterFactory@...@6B@ at 0x142d7d350
// ??_7?$AutoRegisterCreator@...@6B@ at 0x142d7d370
extern "C" char AutoRegisterFactory_vftable_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone[];
extern "C" char AutoRegisterCreator_vftable_CombatPathRequestFlyingAttack[];

extern "C" void* BSTSingletonImplicit_QInstance_CombatObjectBase(void* self);
extern "C" void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* creator, void* arg, void** storage);

// Constructor of the auto-register factory for CombatPathT<CombatPath,
// CombatPathRequestFlyingAttack, CombatPathDestinationNone>.  src: RTTI.
// The inlined AutoRegisterFactory base stamps the factory vtable, builds the
// creator in a local slot and registers it; the derived constructor then stamps
// its own vtable.
void* RegisterFlyingAttackPathFactory(void* self, void* arg)
{
    *(void**)self = &AutoRegisterFactory_vftable_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
    void* local = self;
    void* creator = BSTSingletonImplicit_QInstance_CombatObjectBase(self);
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512((void*)((uintptr_t)creator + 8), arg, &local);
    *(void**)self = &AutoRegisterCreator_vftable_CombatPathRequestFlyingAttack;
    return self;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x141206490
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
class CombatPathRequestHover;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x1412064e0
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestLanding;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x141206530
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocations;
class CombatPathRequestMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141206580
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationRefs;
class CombatPathRequestMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x1412065d0
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestOrbit;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x141206620
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestRotatePath;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x141206670
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x1412066c0
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141206710
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationRef;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141206760
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestStraightPath;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x1412067b0
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocations;
class CombatPathRequestWeightedMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal

// @f4 0x141206800
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationRefs;
class CombatPathRequestWeightedMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141206850
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFollow;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyStandard;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x1412068a0
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat {
class CombatPathingGoalPolicyRetreat;
class CombatPathingSearchPolicyStandard;
class BSPathingRequest;

template<class Goal, class Search> class CombatPathingRequestGeneric;
template<class Derived, class Base> struct BSTDerivedCreator;

struct CreatorTable {};
struct PathingFactoryManager
{
    uintptr_t unknown00;
    CreatorTable creators;
};

template<class Request, unsigned Capacity> class BSTSmartPointerPathingFactoryManager;

PathingFactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual BSPathingRequest* Create();

    explicit AutoRegisterFactory(const uint32_t& type)
    {
        AutoRegisterFactory* factory = this;
        BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(&BSTSingletonImplicit_QInstance_BSPathingRequest()->creators, &type, &factory);
    }

private:
    friend void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(CreatorTable*, const uint32_t*, AutoRegisterFactory**);
};

template<class Request, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Request, BSPathingRequest>, Manager>
{
    typedef AutoRegisterFactory<BSTDerivedCreator<Request, BSPathingRequest>, Manager> Base;
public:
    virtual BSPathingRequest* Create();
    explicit AutoRegisterCreator(const uint32_t& type) : Base(type) {}
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> RetreatRequest;
typedef BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64> PathingManager;
typedef AutoRegisterCreator<RetreatRequest, PathingManager> RetreatCreator;

RetreatCreator* AutoRegisterCreator_ctor_CombatPathingGoalPolicyRetreat(RetreatCreator* creator, const uint32_t& type)
{
    creator->RetreatCreator::AutoRegisterCreator(type);
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat

// @f4 0x1412068f0
namespace ns_AutoRegisterCreator_ctor_CombatApproachTargetPathController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatApproachTargetPathController;
class CombatObjectBase;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatApproachTargetPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatApproachTargetPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatApproachTargetPathController

// @f4 0x141206940
namespace ns_AutoRegisterCreator_ctor_CombatFollowTargetPathController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatFollowTargetPathController;
class CombatObjectBase;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatFollowTargetPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatFollowTargetPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatFollowTargetPathController

// @f4 0x141206990
namespace ns_AutoRegisterCreator_ctor_CombatPathingTweener {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPathingTweener;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingTweener, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathingTweener, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingTweener, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingTweener, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingTweener, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingTweener, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingTweener

// @f4 0x1412069e0
namespace ns_AutoRegisterFactory_ctor_CombatPathMovementMessageEvent {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
template <class T0>
class CombatPathMovementMessageEvent;
class CombatPathTeleportEvent;
class MovementMessage;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementMessage();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent >, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathMovementMessageEvent

// @f4 0x141206a30
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationFollowActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFollow;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >, CombatPathDestinationFollowActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities

// @f4 0x141206a80
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_2 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyRetreat;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_2

// @f4 0x141206ad0
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_3 {
// Exact-name template chain so the vptr store binds to
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
class CombatObjectBase;
class CombatCoveredPath;
class CombatPathRequestFlight;
class CombatPathDestinationActor;
template <class A, class B, class C> class CombatPathT;
template <class A> class CombatSharedPathT;
template <class A, class B> struct BSTDerivedCreator;
template <class X, class T, unsigned int N> class BSTCreateFactoryManager;
template <class C, class M> class AutoRegisterFactory;

struct Sub {
    void* f00;
    void* f08;
};

extern Sub* BSTSingletonImplicit_QInstance_CombatObjectBase(void*);
extern void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void*, void*, void**);

template <class C, class M>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(void* a2) throw() {
        __assume(this != 0);
        void* tmp = this;
        Sub* p = BSTSingletonImplicit_QInstance_CombatObjectBase(this);
        BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&p->f08, a2, &tmp);
    }
    virtual void Undefined();
};

typedef AutoRegisterFactory<
    BSTDerivedCreator<
        CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>,
        CombatObjectBase>,
    BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> Factory;

Factory* AutoRegisterFactory_ctor_CombatPathRequestFlight_CombatPathDestinationActor(Factory* self, void* a2)
{
    __assume(self != 0);
    return new (self) Factory(a2);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_3

// @f4 0x141206b20
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_4 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestFlight, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_4

// @f4 0x141206b70
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_5 {
// The creator map of BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>, at +0x08 of the manager.
struct CombatObjectCreatorMap {
    void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(const uint32_t& key, const void* const& creator);
};

struct CombatObjectFactoryManager {
    const void* const* vtable;
    CombatObjectCreatorMap creators;
};

CombatObjectFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight,
// CombatPathDestinationRef>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> vtable.
extern const void* AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_52[];

// Constructor: sets the vtable and registers this creator with the combat object factory manager under key.
const void** AutoRegisterFactory_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(  // src: RTTI
    const void** self, const uint32_t& key)
{
    *self = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_52;
    const void* creator = self;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_5

// @f4 0x141206bc0
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
// Forward declarations for callees // src: PDB 1.10.155
struct BSTFactoryManager { // src: PDB 1.10.155
    char pad_0[8];
    void* Factories; // offset 8
};

extern "C" BSTFactoryManager* __fastcall BSTSingletonImplicit_QInstance_CombatObjectBase(void); // QInstance // src: PDB 1.10.155
extern "C" void __fastcall BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, unsigned int* identifier, void** creator); // SetAtImpl // src: PDB 1.10.155

extern const unsigned char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_55[]; // vftable

// AutoRegisterFactory template instantiation // src: PDB 1.10.155
struct LocalAutoRegisterFactory {
    const void* __vftable;
};

LocalAutoRegisterFactory* __fastcall AutoRegisterFactory_ctor_CombatPathRequestFlyingAttack(
    LocalAutoRegisterFactory* pThis,
    unsigned int* aIdentifier) // src: PDB 1.10.155
{
    pThis->__vftable = (const void*)AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_55;
    LocalAutoRegisterFactory* thisa = pThis;
    BSTFactoryManager* pManager = BSTSingletonImplicit_QInstance_CombatObjectBase();
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&pManager->Factories, aIdentifier, (void**)&thisa);
    return pThis;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x141206c10
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
class CombatPathRequestHover;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x141206c60
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestLanding;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x141206cb0
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_6 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocations;
class CombatPathRequestMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_6

// @f4 0x141206d00
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_7 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationRefs;
class CombatPathRequestMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_7

// @f4 0x141206d50
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestOrbit;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x141206da0
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestRotatePath;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141206df0
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_8 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_8

// @f4 0x141206e40
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_9 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_9

// @f4 0x141206e90
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_10 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_36[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(const Key& key)
{
    vftable = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_36;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, key, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_10

// @f4 0x141206ee0
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestStraightPath;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141206f30
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_11 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocations;
class CombatPathRequestWeightedMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_11

// @f4 0x141206f80
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_12 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationRefs;
class CombatPathRequestWeightedMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_12

// @f4 0x141206fd0
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_13 {
extern const unsigned char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_58[];

extern char* BSTSingletonImplicit_QInstance_CombatObjectBase();
extern void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* table, unsigned int* identifier, void** value);

void* AutoRegisterFactory_ctor_CombatPathDestinationFollowActor(void* pThis, unsigned int* aIdentifier) // src: PDB 1.10.155
{
    *(const void**)pThis = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_58;
    void* thisa = pThis;
    char* instance = BSTSingletonImplicit_QInstance_CombatObjectBase();
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(instance + 8, aIdentifier, &thisa);
    return pThis;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_13

// @f4 0x141207020
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_14 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,
// CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>,
// CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_56;

void* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<
// CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, ...> (constructor):
// registers the factory under its key with the combat object factory manager.
const void** AutoRegisterFactory_CombatSharedPathRetreatDestinationNone(const void** factory, const unsigned int& key)
{
    *factory = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_56;
    const void* self = factory;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(static_cast<char*>(BSTSingletonImplicit_QInstance_CombatObjectBase()) + 8, key, &self);
    return factory;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_14

// @f4 0x141207070
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_15 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_15

// @f4 0x1412070c0
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_16 {
struct CreatorDispatch;
extern const CreatorDispatch AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_49;

struct Creator
{
    const CreatorDispatch* dispatch;
};

struct CreatorTable;
struct FactoryManager
{
    const void* dispatch;
    CreatorTable* Table()
    {
        return reinterpret_cast<CreatorTable*>(this + 1);
    }
};

FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(CreatorTable* table, const uint32_t& type, Creator* const& creator);

Creator* AutoRegisterFactory_ctor_CombatPathRequestFlight_CombatPathDestinationLocation(Creator* factory, const uint32_t& type)
{
    factory->dispatch = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_49;
    Creator* creator = factory;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->Table(), type, creator);
    return factory;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_16

// @f4 0x141207110
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_17 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationRef;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_17

// @f4 0x141207160
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
class CombatObjectBase;
class CombatPath;
class CombatPathRequestFlyingAttack;
class CombatPathDestinationNone;

// src: RTTI
template <class Path>
class CombatSharedPathT;

// src: RTTI
template <class Path, class Request, class Destination>
class CombatPathT;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The id-to-creator map; its layout is not known yet.
struct CreatorMap
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t             unk00;
    CreatorMap creators; // 0x08
};

BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512>* BSTSingletonImplicit_QInstance_CombatObjectBase();

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const uint32_t& id);
    virtual ~AutoRegisterFactory();
};

typedef AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>,
                            BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> > FlyingAttackPathCreator;

void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(CreatorMap* creators, const uint32_t& id, FlyingAttackPathCreator** creator);

// Registers this creator with the combat object factory under the given id.
template <>
FlyingAttackPathCreator::AutoRegisterFactory(const uint32_t& id)
{
    AutoRegisterFactory* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&BSTSingletonImplicit_QInstance_CombatObjectBase()->creators, id, &self);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x1412071b0
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
class CombatPathRequestHover;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover

// @f4 0x141207200
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestLanding;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x141207250
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_18 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocations;
class CombatPathRequestMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_18

// @f4 0x1412072a0
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_19 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationRefs;
class CombatPathRequestMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_19

// @f4 0x1412072f0
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestOrbit;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestOrbit, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x141207340
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
class CombatPath;
class CombatPathRequestRotatePath;
class CombatPathDestinationLocation;
class CombatObjectBase;

template<class Path> class CombatSharedPathT;
template<class SharedPath, class Request, class Destination> class CombatPathT;
template<class Derived, class Base> struct BSTDerivedCreator;
template<class Key, class Base, unsigned Capacity> class BSTCreateFactoryManager;

typedef CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath,
                    CombatPathDestinationLocation> RotatePath;
typedef BSTDerivedCreator<RotatePath, CombatObjectBase> RotateCreator;
typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> CombatPathFactory;

struct FactoryRegistry
{
    void* state;
    void* entries;
};

FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* entries, const uint32_t& key, void* const& creator);

template<class Creator, class Factory>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory() {}
    virtual ~AutoRegisterFactory();

    AutoRegisterFactory* AutoRegisterFactory_ctor_CombatPathRequestRotatePath(const uint32_t& key);
};

template<>
AutoRegisterFactory<RotateCreator, CombatPathFactory>*
AutoRegisterFactory<RotateCreator, CombatPathFactory>::AutoRegisterFactory_ctor_CombatPathRequestRotatePath(const uint32_t& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory();
    void* creator = this;
    FactoryRegistry* registry = BSTSingletonImplicit_QInstance_CombatObjectBase();
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&registry->entries, key, creator);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x141207390
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_20 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_20

// @f4 0x1412073e0
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_21 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_21

// @f4 0x141207430
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_22 {
// Forward declarations for callees // src: PDB 1.10.155
struct BSTFactoryManager { // src: PDB 1.10.155
    char pad_0[8];
    void* Factories; // offset 8
};

extern "C" BSTFactoryManager* __fastcall BSTSingletonImplicit_QInstance_CombatObjectBase(void); // QInstance // src: PDB 1.10.155
extern "C" void __fastcall BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, unsigned int* identifier, void** creator); // SetAtImpl // src: PDB 1.10.155

extern const unsigned char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_35[]; // vftable // src: PDB 1.10.155

// AutoRegisterFactory template instantiation // src: PDB 1.10.155
struct LocalAutoRegisterFactory {
    const void* __vftable;
};

LocalAutoRegisterFactory* __fastcall AutoRegisterFactory_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(
    LocalAutoRegisterFactory* pThis,
    unsigned int* aIdentifier) // src: PDB 1.10.155
{
    pThis->__vftable = (const void*)AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_35;
    LocalAutoRegisterFactory* thisa = pThis;
    BSTFactoryManager* pManager = BSTSingletonImplicit_QInstance_CombatObjectBase();
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&pManager->Factories, aIdentifier, (void**)&thisa);
    return pThis;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_22

// @f4 0x141207480
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestStraightPath;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x1412074d0
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_23 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocations;
class CombatPathRequestWeightedMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_23

// @f4 0x141207520
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_24 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationRefs;
class CombatPathRequestWeightedMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_24

// @f4 0x141207570
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathUtilities {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationFollowActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFollow;
class CombatPathingSearchPolicyStandard;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >, CombatPathDestinationFollowActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathUtilities

// @f4 0x1412075c0
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone {
// Combat path/creator types from the factory registration's RTTI. src: RTTI
class CombatCoveredPath {};
class CombatPathingGoalPolicyRetreat {};
class CombatPathingSearchPolicyStandard {};
class CombatPathDestinationNone {};
template <class Goal, class Search> class CombatPathRequestGeneric {};
template <class Path, class Request, class Destination> class CombatPathT {};
class CombatObjectBase {};
template <class T, class Base> struct BSTDerivedCreator {};
template <class Key, class T, unsigned int Capacity> class BSTCreateFactoryManager {};

void* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* manager, unsigned int* key, void** value);

typedef CombatPathT<CombatCoveredPath,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> RetreatCoveredPath;
typedef BSTDerivedCreator<RetreatCoveredPath, CombatObjectBase> RetreatCoveredPathCreator;
typedef BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512> CombatObjectFactoryManager;

// Registers an auto-created combat path with the object factory on construction.
// src: RTTI (AutoRegisterFactory, BSTDerivedCreator)
template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(unsigned int* key)
    {
        void* self = this;
        BSTScatterTableBase_SetAtImpl_CombatObjectBase_512((char*)BSTSingletonImplicit_QInstance_CombatObjectBase() + 8, key, &self);
    }

    virtual void Unregister() {}
};

template class AutoRegisterFactory<RetreatCoveredPathCreator, CombatObjectFactoryManager>;
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone

// @f4 0x141207610
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141207660
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x1412076b0
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationRef;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141207700
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
class CombatPathRequestFlyingAttack;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x141207750
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
class CombatPathRequestHover;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x1412077a0
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestLanding;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x1412077f0
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct FactoryRegistration
{
    const void* const* dispatchTable;
};

struct FactoryRegistry
{
    unsigned char state;
};

struct FactoryManager
{
    void* vtable;
    FactoryRegistry registry;
};

extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal[];
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(FactoryRegistry* registry, const uint32_t& key, FactoryRegistration* const& factory);

FactoryRegistration* AutoRegisterFactory_ctor_CombatPathRequestMultiGoal(FactoryRegistration* factory, const uint32_t& key)
{
    factory->dispatchTable = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal;
    FactoryRegistration* registration = factory;
    FactoryManager* manager = BSTSingletonImplicit_QInstance_CombatObjectBase();
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&manager->registry, key, registration);
    return factory;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141207840
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationRefs;
class CombatPathRequestMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141207890
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(const Key& key)
{
    vftable = AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, key, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x1412078e0
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestRotatePath;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x141207930
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
class CombatCoveredPath;
class CombatPathRequestStandard;
class CombatPathDestinationActor;
class CombatObjectBase;

template<class SharedPath, class Request, class Destination> class CombatPathT;
template<class Derived, class Base> struct BSTDerivedCreator;
template<class Key, class Base, unsigned Capacity> class BSTCreateFactoryManager;

typedef CombatPathT<CombatCoveredPath, CombatPathRequestStandard,
                    CombatPathDestinationActor> CoveredPath;
typedef BSTDerivedCreator<CoveredPath, CombatObjectBase> CoveredCreator;
typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> CombatPathFactory;

struct FactoryRegistry
{
    void* state;
    void* entries;
};

FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* entries, const uint32_t& key, void* const& creator);

template<class Creator, class Factory>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory() {}
    virtual ~AutoRegisterFactory();

    AutoRegisterFactory* AutoRegisterFactory_ctor_CombatPathRequestStandard_CombatPathDestinationActor(const uint32_t& key);
};

template<>
AutoRegisterFactory<CoveredCreator, CombatPathFactory>*
AutoRegisterFactory<CoveredCreator, CombatPathFactory>::AutoRegisterFactory_ctor_CombatPathRequestStandard_CombatPathDestinationActor(const uint32_t& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory();
    void* creator = this;
    FactoryRegistry* registry = BSTSingletonImplicit_QInstance_CombatObjectBase();
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&registry->entries, key, creator);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141207980
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x1412079d0
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationRef;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141207a20
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
class CombatPathRequestStraightPath;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141207a70
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities {
// vtable of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal,
// CombatPathDestinationLocations>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_16;

void* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, ...>, CombatObjectBase>, ...>
// (constructor): registers the creator under its key with the combat object factory manager.
const void** AutoRegisterFactory_CombatCoveredPathWeightedMultiGoal(const void** creator, const unsigned int& key)
{
    *creator = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_16;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(static_cast<char*>(BSTSingletonImplicit_QInstance_CombatObjectBase()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities

// @f4 0x141207ac0
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_2 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_17[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_CombatPathRequestWeightedMultiGoal(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_CombatPathRequestWeightedMultiGoal(const Key& key)
{
    vftable = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_17;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, key, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_2

// @f4 0x141207b10
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicyFollow_CombatPathDestinationFollowActor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationFollowActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFollow;
class CombatPathingSearchPolicyStandard;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >, CombatPathDestinationFollowActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicyFollow_CombatPathDestinationFollowActor

// @f4 0x141207b60
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyRetreat;
class CombatPathingSearchPolicyStandard;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone

// @f4 0x141207bb0
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141207c00
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141207c50
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationRef;
class CombatPathRequestFlight;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141207ca0
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
class CombatPathRequestFlyingAttack;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x141207cf0
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
class CombatPathRequestHover;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x141207d40
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestLanding;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x141207d90
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocations;
class CombatPathRequestMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141207de0
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationRefs;
class CombatPathRequestMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141207e30
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(const Key& key)
{
    vftable = AutoRegisterFactory_vftable_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, key, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x141207e80
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestRotatePath;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x141207ed0
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141207f20
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141207f70
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationRef;
class CombatPathRequestStandard;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141207fc0
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestStraightPath;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x141208010
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocations;
class CombatPathRequestWeightedMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal

// @f4 0x141208060
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationRefs;
class CombatPathRequestWeightedMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x1412080b0
namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow(const Key& key)
{
    vftable = AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(BSTSingletonImplicit_QInstance_BSPathingRequest()->factories, key, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141208100
namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat {
// Forward declarations for callees // src: PDB 1.10.155
struct BSTFactoryManager { // src: PDB 1.10.155
    char pad_0[8];
    void* Factories; // offset 8
};

extern "C" BSTFactoryManager* __fastcall BSTSingletonImplicit_QInstance_BSPathingRequest(void); // QInstance // src: PDB 1.10.155
extern "C" void __fastcall BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(void* factories, unsigned int* identifier, void** creator); // SetAtImpl // src: PDB 1.10.155

extern const unsigned char AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat[]; // vftable // src: PDB 1.10.155

// AutoRegisterFactory template instantiation // src: PDB 1.10.155
struct LocalAutoRegisterFactory {
    const void* __vftable;
};

LocalAutoRegisterFactory* __fastcall AutoRegisterFactory_ctor_CombatPathingGoalPolicyRetreat(
    LocalAutoRegisterFactory* pThis,
    unsigned int* aIdentifier) // src: PDB 1.10.155
{
    pThis->__vftable = (const void*)AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat;
    LocalAutoRegisterFactory* thisa = pThis;
    BSTFactoryManager* pManager = BSTSingletonImplicit_QInstance_BSPathingRequest();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(&pManager->Factories, aIdentifier, (void**)&thisa);
    return pThis;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat

// @f4 0x141208150
namespace ns_AutoRegisterFactory_ctor_CombatApproachTargetPathController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatApproachTargetPathController;
class CombatObjectBase;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatApproachTargetPathController

// @f4 0x1412081a0
namespace ns_AutoRegisterFactory_ctor_CombatFollowTargetPathController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatFollowTargetPathController;
class CombatObjectBase;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatFollowTargetPathController

// @f4 0x1412081f0
namespace ns_AutoRegisterFactory_ctor_CombatPathingTweener {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPathingTweener;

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
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingTweener, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingTweener

// @f4 0x141208240
namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFollow {
class CombatPathingGoalPolicyFollow;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFollow

// @f4 0x141208300
namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyRetreat {
class CombatPathingGoalPolicyRetreat;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyRetreat

// @f4 0x1412083c0
namespace ns_AutoRegisterPathing_ctor_CombatPathMovementMessageEvent {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathMovementMessageEvent;
extern const uint8_t AutoRegisterPathing_vftable_CombatPathMovementMessageEvent;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_MovementMessage();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_MovementMessage(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterPathing_ctor_CombatPathMovementMessageEvent(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathMovementMessageEvent;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_MovementMessage()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_MovementMessage(manager);
    }
    factory->vtable = &AutoRegisterPathing_vftable_CombatPathMovementMessageEvent;
    return factory;
}
}   // namespace ns_AutoRegisterPathing_ctor_CombatPathMovementMessageEvent

// @f4 0x141208480
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFollow {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyFollow;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFollow(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyFollow;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFollow

// @f4 0x141208540
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyRetreat {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyRetreat;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyRetreat(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyRetreat;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyRetreat

// @f4 0x141208600
namespace ns_BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown;

void BSTArrayHeapAllocator_ctor(Unknown* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown {
public:
    Unknown(const Unknown& other);

    Unknown_Iterator<const uint32_t> begin() const
    {
        const uint32_t* first = nullptr;
        if (base.size) {
            first = static_cast<const uint32_t*>(allocator.data);
        }
        return Unknown_Iterator<const uint32_t>(first);
    }
    Unknown_Iterator<const uint32_t> end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint32_t*>(allocator.data) + base.size;
        }
        return Unknown_Iterator<const uint32_t>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, 4);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }

    void Push(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies another array: reserves its count, then adds its items one by one.
Unknown::Unknown(const Unknown& other)
{
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&base);
    Reserve(other.base.size);
    for (auto& item : other) {
        Push(item);
    }
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities

// @f4 0x1412086f0
namespace ns_BSTArray_ctor_BSTTuple3_uint_float_CombatPathUtilities {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase,
// BSTArrayBase::InitialReserve)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A point in space.  src: PC_PDB_2019 (NiPoint3)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& aPt) : x(aPt.x), y(aPt.y), z(aPt.z) {}

    float x;
    float y;
    float z;
};

// Three values.  src: PC_PDB_2019 (BSTTuple3<unsigned int,float,NiPoint3>)
template <class T1, class T2, class T3>
struct BSTTuple3 {
    BSTTuple3(const BSTTuple3& aRhs) : first(aRhs.first), second(aRhs.second), third(aRhs.third) {}

    T1 first;
    T2 second;
    T3 third;
};
// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 0x1412086f0
template <class T, class Allocator>
class BSTArray {
public:
    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (base.size) {
            first = static_cast<const T*>(allocator.data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(allocator.data) + base.size;
        }
        return Unknown_Iterator<const T>(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.data) + index) T(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x1412086f0
    BSTArray* BSTArray_ctor_BSTTuple3_uint_float_CombatPathUtilities(const BSTArray& aCopy);

    Allocator allocator;
    BSTArrayBase base;
};

template <class T, class Allocator>
BSTArray<T, Allocator>* BSTArray<T, Allocator>::BSTArray_ctor_BSTTuple3_uint_float_CombatPathUtilities(const BSTArray& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}

template class BSTArray<BSTTuple3<uint32_t, float, NiPoint3>, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_ctor_BSTTuple3_uint_float_CombatPathUtilities

// @f4 0x141208800
namespace ns_BSTArray_ctor_BSTTuple3_uint_float_CombatPathUtilities_2 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_BSTTuple3_uint_float_CombatPathUtilities_2(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTTuple3_uint_float_CombatPathUtilities_2

// @f4 0x141208820
namespace ns_BSTArray_ctor_BSTTuple_BSPointerHandle_TESObjectREFR_CombatPathUtilities_2 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSPointerHandle<TESObjectREFR>.  src: PC_PDB_2019 0x141208820 (element type)
struct Unknown_Handle {
    Unknown_Handle(const Unknown_Handle& other) : uiHandle(other.uiHandle) {}

    uint32_t uiHandle;
};

// A BSTTuple<BSPointerHandle<TESObjectREFR>, float>.  src: PC_PDB_2019 0x141208820 (element type)
struct Unknown_Tuple {
    Unknown_Tuple(const Unknown_Tuple& other) : first(other.first), second(other.second) {}

    Unknown_Handle first;
    float second;
};

// A BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR>, float>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x141208820
class Unknown {
public:
    // The copy constructor.  src: PC_PDB_2019 0x141208820
    Unknown* BSTArray_ctor_BSTTuple_CombatPathUtilities(const Unknown& aCopy);

    const Unknown_Tuple* begin() const
    {
        const Unknown_Tuple* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown_Tuple*>(allocator.data);
        }
        return first;
    }
    const Unknown_Tuple* end() const
    {
        const Unknown_Tuple* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_Tuple*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(Unknown_Tuple));
    }

    void Add(const Unknown_Tuple& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Tuple));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Tuple*>(allocator.data) + index) Unknown_Tuple(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown* Unknown::BSTArray_ctor_BSTTuple_CombatPathUtilities(const Unknown& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    const Unknown_Tuple* item = aCopy.begin();
    const Unknown_Tuple* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_ctor_BSTTuple_BSPointerHandle_TESObjectREFR_CombatPathUtilities_2

// @f4 0x141208910
namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase,
// BSTArrayBase::InitialReserve)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

class TESWorldSpace;

// src: PC_PDB_2019 NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// A position in a world space.  src: PC_PDB_2019 BGSWorldLocation
struct BGSWorldLocation {
    BGSWorldLocation(const BGSWorldLocation& arLocation) : kLocation(arLocation.kLocation), pWorldSpace(arLocation.pWorldSpace) {}

    NiPoint3 kLocation;
    TESWorldSpace* pWorldSpace;
};

// src: PC_PDB_2019 BSTTuple<BGSWorldLocation,float>
struct Unknown_Tuple {
    Unknown_Tuple(const Unknown_Tuple& arTuple) : first(arTuple.first), second(arTuple.second) {}

    BGSWorldLocation first;
    float second;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const Unknown_Tuple* item) : item(item) {}
    const Unknown_Tuple& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const Unknown_Tuple* item;
};

// A BSTArray<BSTTuple<BGSWorldLocation,float> > on the heap allocator.
class Unknown_Array {
public:
    Unknown_Iterator begin() const
    {
        const Unknown_Tuple* first = nullptr;
        if (base.size) {
            first = static_cast<const Unknown_Tuple*>(allocator.data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const Unknown_Tuple* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_Tuple*>(allocator.data) + base.size;
        }
        return Unknown_Iterator(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(Unknown_Tuple));
    }

    void Add(const Unknown_Tuple& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Tuple));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Tuple*>(allocator.data) + index) Unknown_Tuple(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x141208910
    Unknown_Array* BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(const Unknown_Array& aCopy);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown_Array* Unknown_Array::BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(const Unknown_Array& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities

// @f4 0x141208a10
namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities_2 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities_2: construct the array allocator and base, then return it.
void* BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities_2

// @f4 0x1412090d0
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard {
class CombatPathBuilder;
class CombatPathingRequest;
class CombatNavmeshSearch;

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

struct NavmeshSearchCheck {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual bool Check(CombatNavmeshSearch* search);
};

class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest);

    void* vftable;
    uint8_t pad08[0x168];
    NavmeshSearchCheck* pCheck; // 0x170
    uint8_t pad178[0x50];
    uint32_t uiErrorState; // 0x1c8
    uint32_t pad1cc;
};

struct GoalArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    GoalArray();
};

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);

inline GoalArray::GoalArray() {
    BSTArrayHeapAllocator_ctor(&alloc);
    BSTArrayBase_ctor(&base);
}

class CombatPathingGoalPolicyFollow {
public:
    CombatPathingGoalPolicyFollow() : f0(0), f28(0), f30(0), f50(-1), f58(0), f60(0) {}
    void Setup(CombatNavmeshSearch* search);

    void* f0;
    uint8_t pad08[0x20];
    void* f28;
    void* f30;
    GoalArray arr;
    int64_t f50;
    void* f58;
    uint32_t f60;
    uint32_t pad64;
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard() : f0(0), f8(0), f10(0), f12(1), f14(0) {}
    void Setup(CombatNavmeshSearch* search);

    void* f0;
    void* f8;
    uint16_t f10;
    uint16_t f12;
    uint8_t f14;
    uint8_t pad15[3];
};

extern "C" void CombatNavmeshSearch_ctor(CombatNavmeshSearch*, CombatPathBuilder*, BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const&);
extern "C" void CombatPathingGoalPolicyFollow_Setup(CombatPathingGoalPolicyFollow*, CombatNavmeshSearch*);
extern "C" void CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(CombatPathingSearchPolicyStandard*, CombatNavmeshSearch*);
extern "C" void* CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyFollow[];

inline CombatNavmeshSearch::CombatNavmeshSearch(CombatPathBuilder* apBuilder, BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest) {
    CombatNavmeshSearch_ctor(this, apBuilder, arspRequest);
}

inline void CombatPathingGoalPolicyFollow::Setup(CombatNavmeshSearch* search) {
    CombatPathingGoalPolicyFollow_Setup(this, search);
}

inline void CombatPathingSearchPolicyStandard::Setup(CombatNavmeshSearch* search) {
    CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(this, search);
}

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest);
};

// src: PC_PDB_2019 0x1412090d0
template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(
    CombatPathBuilder* apBuilder,
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    vftable = CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyFollow;
    if (!pCheck->Check(this)) {
        uiErrorState = 2;
    }
    CombatPathingGoalPolicyFollow::Setup(this);
    CombatPathingSearchPolicyStandard::Setup(this);
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard

// @f4 0x141209190
namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFollow {
// Base constructor of the object.
void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(ConstructedObject* object);

extern const char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFollow;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFollow(ConstructedObject* object)
{
    CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(object);
    object->vtable = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFollow;
    return object;
}
}   // namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFollow

// @f4 0x1412091c0
namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicyFollow {
extern const char CombatPathBuilderT_vftable_CombatPathingGoalPolicyFollow[];
void CombatPathBuilderStandard_ctor(DispatchObject* self);

DispatchObject* CombatPathBuilderT_ctor_CombatPathingGoalPolicyFollow(DispatchObject* self)
{
    CombatPathBuilderStandard_ctor(self);
    self->dispatch = CombatPathBuilderT_vftable_CombatPathingGoalPolicyFollow;
    return self;
}
}   // namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicyFollow

// @f4 0x1412092f0
namespace ns_CombatPathRequestGeneric_ctor_CombatPathUtilities {
// Reference-counted object header: a vtable pointer, then the reference count at offset 8.
struct RefCountedObject {
    void* vtable;
    uint32_t refCount;
};

// Embedded sub-record that is copied by CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities, 0x68 bytes at offset 8 of the shared record.
struct SharedSubRecord {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
};

// Record holding a reference-counted pointer, an embedded sub-record and three trailing qwords.
struct SharedRecord {
    RefCountedObject* object;
    SharedSubRecord sub;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
};

void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(SharedSubRecord* target, SharedSubRecord* source);

// Copy-constructs the record: the target takes the source's object and adds a reference to it when it is set,
// copies the embedded sub-record, then copies the three trailing qwords. Returns the target.
SharedRecord* CombatPathRequestGeneric_ctor_CombatPathUtilities(SharedRecord* target, SharedRecord* source) {
    target->object = source->object;
    if (source->object) {
        _InterlockedIncrement(reinterpret_cast<long*>(&source->object->refCount));
    }
    CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(&target->sub, &source->sub);
    target->field70 = source->field70;
    target->field78 = source->field78;
    target->field80 = source->field80;
    return target;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatPathUtilities

// @f4 0x141209350
namespace ns_CombatPathRequestGeneric_ctor_CombatPathUtilities_2 {
extern "C" void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* self);

struct CombatPathRequestGeneric_ctor_CombatPathUtilities_2_Struct {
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
};

extern "C" CombatPathRequestGeneric_ctor_CombatPathUtilities_2_Struct* CombatPathRequestGeneric_ctor_CombatPathUtilities_2(CombatPathRequestGeneric_ctor_CombatPathUtilities_2_Struct* self, uint64_t* unused, uint64_t* src)
{
    self->unk00 = 0;
    CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(reinterpret_cast<uint8_t*>(self) + 8);
    self->unk70 = src[0];
    self->unk78 = src[1];
    self->unk80 = src[2];
    return self;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatPathUtilities_2

// @f4 0x1412093a0
namespace ns_CombatPathRequestGeneric_ctor_CombatPathUtilities_3 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// The head of the set.  src: reasoned
struct SetHeader {
    SetHeader() : first(0), second(0), third(0), fourth(0) {}

    void* first;
    void* second;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    void* third;
    void* fourth;
};

// A BSTArray of pointers.  src: reasoned
struct PointerArray {
    PointerArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An owner id that starts unset.  src: reasoned
struct OwnerId {
    OwnerId() : value(-1) {}
    int64_t value;
};

// src: reasoned
struct TrackedSet {
    TrackedSet();

    SetHeader header;
    PointerArray items;
    OwnerId owner;
    void* current;
    uint32_t count;
    void* head;
    void* tail;
    uint32_t flags;
    bool active;
};

// src: reasoned
TrackedSet::TrackedSet() : current(0), count(0), head(0), tail(0), flags(0x10000), active(false)
{
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatPathUtilities_3

// @f4 0x141209470
namespace ns_CombatPathT_ctor_CombatPathUtilities {
// vftables (src: RTTI): CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<
// CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor> and its
// second vftable at +0xd0.
extern const void* const CombatPathT_vftable_92[];
extern const void* const CombatPathT_vftable_93[];

struct Counted {
    char pad00[8];
    long refCount;  // 08
};

// The path request being copied.
struct Request {
    Counted* owner;  // 00
    char goal[0x68];          // 08
    uint64_t search[3];       // 70
};

struct CombatPath {
    const void* const* vftable;        // 000
    char pad008[0xc8];
    const void* const* secondVftable;  // 0D0
    char pad0d8[0x40];
    Counted* owner;           // 118
    char goal[0x68];                   // 120
    uint64_t search[3];                // 188

    CombatPath* CombatPathT_ctor_CombatPathUtilities(void* actor, const Request& request, void* destination, void* parent);
};
// CombatSharedPathT base constructor.
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(CombatPath* path, void* actor, void* parent);
// Copy of the goal policy.
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* goal, const void* source);
// CombatPathDestinationFollowActor constructor.
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(const void* const** destinationPart, void* destination);

// src: RTTI - CombatPathT<CombatSharedPathT<CombatCoveredPath>, ...Follow..., CombatPathDestinationFollowActor> constructor.
CombatPath* CombatPath::CombatPathT_ctor_CombatPathUtilities(void* actor, const Request& request, void* destination, void* parent)
{
    CombatSharedPathT_CombatCoveredPath_ctor_Actor(this, actor, parent);
    owner = request.owner;
    if (request.owner != NULL)
    {
        _InterlockedIncrement(&request.owner->refCount);
    }
    CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(goal, request.goal);
    search[0] = request.search[0];
    search[1] = request.search[1];
    search[2] = request.search[2];
    CombatPathDestinationFollowActor_ctor_CombatPathUtilities(&secondVftable, destination);
    vftable = CombatPathT_vftable_92;
    secondVftable = CombatPathT_vftable_93;
    return this;
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities

// @f4 0x1412095d0
namespace ns_CombatPathT_ctor_CombatPathUtilities_3 {
// src: RTTI (CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>). Constructor: the path base, then the request
// part's fields (no target, position from the global default point, flags 0/1), then the final vtable.

struct NiPoint3
{
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;   // default point

class CombatCoveredPath;

template <class T> class __declspec(novtable) CombatSharedPathT;
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(CombatSharedPathT<CombatCoveredPath>* path) throw();   // CombatSharedPathT<CombatCoveredPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(this); }
    virtual ~CombatSharedPathT();

    char unk08[0xd0 - 0x08];
};

class CombatPathingGoalPolicyRetreat;
class CombatPathingSearchPolicyStandard;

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

template CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                     CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>,
                     CombatPathDestinationNone>::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_3

// @f4 0x141209660
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor {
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

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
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
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT(void*, const CombatPathDestinationActor*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor_Actor

// @f4 0x1412097d0
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor {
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

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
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
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation_Actor

// @f4 0x141209840
namespace ns_CombatPathT_ctor_CombatPathUtilities_5 {
// vftable of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>.  src: RTTI
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation[];

struct Point {
    float x, y, z;
};
extern Point NiPoint3_ZERO;  // NiPoint3::ZERO
extern float CombatPath_DEFAULT_RADIUS;           // default search radius

// CombatPathDestinationLocation: the location, a reference, and the acceptance radius.
struct Destination {
    void Init()
    {
        location.x = NiPoint3_ZERO.x;
        location.y = NiPoint3_ZERO.y;
        location.z = NiPoint3_ZERO.z;
        reference = NULL;
        radius = CombatPath_DEFAULT_RADIUS;
    }

    Point location;  // 00
    char pad0c[4];
    void* reference;          // 10
    float radius;             // 18
};

struct CombatPath {
    const void* const* vftable;    // 000
    char pad008[0xc8];
    char request[0x8];            // 0d0
    Destination target;   // 0d8

    CombatPath* CombatPathT_ctor_CombatPathUtilities_5();
};
// CombatSharedPathT<CombatCoveredPath> constructor.
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(CombatPath* path);
// CombatPathRequestFlight constructor.
void CombatPathRequestFlight_ctor(void* request);

// src: RTTI - CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation> constructor.
CombatPath* CombatPath::CombatPathT_ctor_CombatPathUtilities_5()
{
    CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(this);
    CombatPathRequestFlight_ctor(request);
    target.Init();
    vftable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation;
    return this;
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_5

// @f4 0x1412098c0
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor {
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

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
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
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT(void*, const CombatPathDestinationRef*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef_Actor

// @f4 0x141209a10
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor {
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(char*, void*, void*);
extern char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor(char* arg0, char* arg1, char* arg2, char* arg3)
{
    CombatSharedPathT_CombatCoveredPath_ctor_Actor(arg0, arg1, arg3);
    char* value2 = *reinterpret_cast<char**>(arg2);
    *reinterpret_cast<char**>((arg0 + 0xD0)) = value2;
    char* value3 = *reinterpret_cast<char**>(arg2);
    if (value3 != 0) {
        long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
    }
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg2 + 0x8));
    *reinterpret_cast<uint32_t*>((arg0 + 0xD8)) = value5;
    *reinterpret_cast<char**>(arg0) = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack;
    return arg0;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_Actor

// @f4 0x141209a60
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathUtilities {
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(void* object);
void CombatPathRequestFlyingAttack_ctor(void* member);
extern char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack[];

// src: reasoned name (a constructor body written out: base constructor CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement, member at offset 0xD0 built by
// CombatPathRequestFlyingAttack_ctor, then its own vtable CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack).
void** CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathUtilities(void** object)
{
    CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(object);
    CombatPathRequestFlyingAttack_ctor(reinterpret_cast<char*>(object) + 0xD0);
    object[0] = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack;
    return object;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathUtilities

// @f4 0x141209a90
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone_Actor {
class CombatCoveredPath;
class CombatPathRequestHover;
class CombatPathDestinationNone;

// src: modding community (NiRefObject: reference count at 0x08)
struct LocalNiRefObject
{
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount; // 0x08
};

// The request data copied into the path.
struct RequestData
{
    void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover(const RequestData& other); // copy constructor

    uint8_t unk00[0x10];
};

// The request the path is built from.
struct LocalRequest
{
    LocalNiRefObject* target; // 0x00
    RequestData  data;   // 0x08
};

// src: RTTI
template <class Path>
class CombatSharedPathT
{
public:
    CombatSharedPathT() {}
    virtual ~CombatSharedPathT() {}

    uint8_t unk08[0xC8];
};

// src: RTTI
template <class Path, class Request, class Destination>
class CombatPathT : public Path
{
public:
    CombatPathT() {}
    virtual ~CombatPathT() {}

    CombatPathT* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone_Actor(void* owner, const LocalRequest& request, void* unk);

    LocalNiRefObject* target; // 0xD0
    RequestData  data;   // 0xD8
};

typedef CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone> HoverPath;

void CombatSharedPathT_CombatCoveredPath_ctor_Actor(HoverPath* path, void* owner, void* unk); // base class constructor

// Constructor: builds the shared path, then copies the request.
template <>
HoverPath* HoverPath::CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone_Actor(void* owner, const LocalRequest& request, void* unk)
{
    CombatSharedPathT_CombatCoveredPath_ctor_Actor(this, owner, unk);
    target = request.target;
    if (request.target)
    {
        _InterlockedIncrement(&request.target->refCount);
    }
    data.BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover(request.data);
    this->HoverPath::CombatPathT();
    return this;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone_Actor

// @f4 0x141209af0
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover_CombatPathUtilities {
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(void* object);
void CombatPathRequestHover_ctor(void* member);
extern char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover[];

// src: reasoned name (a constructor body written out: base constructor CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement, member at offset 0xD0 built by
// CombatPathRequestHover_ctor, then its own vtable CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover).
void** CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover_CombatPathUtilities(void** object)
{
    CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(object);
    CombatPathRequestHover_ctor(reinterpret_cast<char*>(object) + 0xD0);
    object[0] = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover;
    return object;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover_CombatPathUtilities

// @f4 0x141209b20
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor {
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
class CombatPathRequestFlight {
public:
    void* request;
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
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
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
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestLanding*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation_Actor

// @f4 0x141209bd0
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding_CombatPathUtilities {
// vftable of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>.  src: RTTI
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding[];

struct Point {
    float x, y, z;
};
extern Point NiPoint3_ZERO;  // NiPoint3::ZERO
extern float CombatPath_DEFAULT_RADIUS;           // default search radius

// CombatPathDestinationLocation: the location, a reference, and the acceptance radius.
struct Destination {
    void Init()
    {
        location.x = NiPoint3_ZERO.x;
        location.y = NiPoint3_ZERO.y;
        location.z = NiPoint3_ZERO.z;
        reference = NULL;
        radius = CombatPath_DEFAULT_RADIUS;
    }

    Point location;  // 00
    char pad0c[4];
    void* reference;          // 10
    float radius;             // 18
};

struct CombatPath {
    const void* const* vftable;    // 000
    char pad008[0xc8];
    char request[0x18];            // 0d0
    Destination target;   // 0e8

    CombatPath* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding_CombatPathUtilities();
};
// CombatSharedPathT<CombatCoveredPath> constructor.
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(CombatPath* path);
// CombatPathRequestLanding constructor.
void CombatPathRequestLanding_ctor(void* request);

// src: RTTI - CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation> constructor.
CombatPath* CombatPath::CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding_CombatPathUtilities()
{
    CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(this);
    CombatPathRequestLanding_ctor(request);
    target.Init();
    vftable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding;
    return this;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding_CombatPathUtilities

// @f4 0x141209c50
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations_Actor {
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(char*, void*, void*);
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(char*, void*);
extern char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatSharedPathT_CombatPathRequestMultiGoal_CombatPathDestinationLocations(char* p0, void* p1, void* p2, void* p3)
{
    CombatSharedPathT_CombatCoveredPath_ctor_Actor(p0, p1, p3);
    *reinterpret_cast<char**>((p0 + 0xD0)) = 0;
    BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities((p0 + 0xD8), p2);
    *reinterpret_cast<char**>(p0) = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
    return p0;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations_Actor

// @f4 0x141209ca0
namespace ns_CombatPathT_ctor_CombatPathUtilities_7 {
// src: RTTI (CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal,
// CombatPathDestinationLocations>). Constructor: shared covered-path base, an empty goal pointer and an empty
// location array, then the final vtable.

class CombatCoveredPath;

template <class T> class __declspec(novtable) CombatSharedPathT;
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(CombatSharedPathT<CombatCoveredPath>* path) throw();   // CombatSharedPathT<CombatCoveredPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(this); }
    virtual ~CombatSharedPathT();

    char unk08[0xd0 - 0x08];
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

struct NiPoint3;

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

template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal,
                     CombatPathDestinationLocations>::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_7

// @f4 0x141209cf0
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_Actor {
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(char*, void*, void*);
void CombatPathDestinationRefs_ctor_CombatPathUtilities(char*, void*);
extern char CombatPathT_vftable_59[];
extern char CombatPathT_vftable_60[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_Actor(char* p0, void* p1, void* p2, void* p3)
{
    CombatSharedPathT_CombatCoveredPath_ctor_Actor(p0, p1, p3);
    *reinterpret_cast<char**>((p0 + 0x120)) = 0;
    CombatPathDestinationRefs_ctor_CombatPathUtilities((p0 + 0xD0), p2);
    *reinterpret_cast<char**>(p0) = CombatPathT_vftable_59;
    *reinterpret_cast<char**>((p0 + 0xD0)) = CombatPathT_vftable_60;
    return p0;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_Actor

// @f4 0x141209d60
namespace ns_CombatPathT_ctor_CombatPathUtilities_8 {
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(void* object);
void CombatPathDestinationRefs_ctor_CombatPathUtilities_2(char*);
extern char CombatPathT_vftable_59[];
extern char CombatPathT_vftable_60[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathUtilities(char* p0)
{
    CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(p0);
    *reinterpret_cast<char**>((p0 + 0x120)) = 0;
    CombatPathDestinationRefs_ctor_CombatPathUtilities_2((p0 + 0xD0));
    *reinterpret_cast<char**>(p0) = CombatPathT_vftable_59;
    *reinterpret_cast<char**>((p0 + 0xD0)) = CombatPathT_vftable_60;
    return p0;
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_8

// @f4 0x141209db0
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor {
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
class CombatPathRequestFlight {
public:
    void* request;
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
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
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
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestOrbit*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation_Actor

// @f4 0x141209e40
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit_CombatPathUtilities {
// vftable of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit[];

struct Point {
    float x, y, z;
};
extern Point NiPoint3_ZERO;  // NiPoint3::ZERO
extern float CombatPath_DEFAULT_RADIUS;           // default search radius

// CombatPathDestinationLocation: the location, a reference, and the acceptance radius.
struct Destination {
    void Init()
    {
        location.x = NiPoint3_ZERO.x;
        location.y = NiPoint3_ZERO.y;
        location.z = NiPoint3_ZERO.z;
        reference = NULL;
        radius = CombatPath_DEFAULT_RADIUS;
    }

    Point location;  // 00
    char pad0c[4];
    void* reference;          // 10
    float radius;             // 18
};

struct CombatPath {
    const void* const* vftable;    // 000
    char pad008[0xc8];
    char request[0x10];            // 0d0
    Destination target;   // 0e0

    CombatPath* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit_CombatPathUtilities();
};
// CombatSharedPathT<CombatCoveredPath> constructor.
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(CombatPath* path);
// CombatPathRequestOrbit constructor.
void CombatPathRequestOrbit_ctor(void* request);

// src: RTTI - CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation> constructor.
CombatPath* CombatPath::CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit_CombatPathUtilities()
{
    CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(this);
    CombatPathRequestOrbit_ctor(request);
    target.Init();
    vftable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit;
    return this;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit_CombatPathUtilities
