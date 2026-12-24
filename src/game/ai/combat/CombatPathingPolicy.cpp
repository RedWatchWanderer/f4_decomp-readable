// Functions of game/ai/combat/CombatPathingPolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x1411ec530
namespace ns_CombatPathingPolicy_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatPathingPolicy_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatPathingPolicy_lambda_3917b636_operator_call

// @f4 0x1411ec580
namespace ns_CombatPathingPolicy_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPathingPolicy_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatPathingPolicy_lambda_4b841932_operator_call

// @f4 0x1411ec610
namespace ns_CombatPathingPolicy_lambda_50e2a419_operator_call {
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

uint32_t CombatPathingPolicy_lambda_50e2a419_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_CombatPathingPolicy_lambda_50e2a419_operator_call

// @f4 0x1411ec680
namespace ns_CombatPathingPolicy_lambda_c5a75d2a_operator_call {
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

uint32_t CombatPathingPolicy_lambda_c5a75d2a_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_CombatPathingPolicy_lambda_c5a75d2a_operator_call

// @f4 0x1411ec6f0
namespace ns_CombatPathingPolicy_lambda_9decd87b_operator_call {
typedef bool (*CombatPathingPolicy_lambda_9decd87b_operator_call_Test)(unsigned char* item, unsigned char* other);

extern CombatPathingPolicy_lambda_9decd87b_operator_call_Test** CombatMathUtilities_pCheckIntersectionFunctionArray;

int CombatPathingPolicy_lambda_9decd87b_operator_call(unsigned char** owner, unsigned char* item)
{
    if (item[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[item[2]][other[2]](item, other);
        if (result != (unsigned char)(item[3] & 1))
            return 0;
    }
    return 1;
}
}   // namespace ns_CombatPathingPolicy_lambda_9decd87b_operator_call

// @f4 0x1411ec750
namespace ns_CombatPathingGoalPolicyLocation_SetupGoal {
extern float real_42800000;

extern "C" void FindTriangleForLocationTraversableFilter_ctor(void* filter, uint8_t flags, float height, float radius);
extern "C" bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(void* location, void* filter);
extern "C" bool BSPathingLocation_GetFastNavMeshTriLocation(const void* location, void* result);

struct BSFastNavmeshTriLocation {
    uint64_t tri;
    uint16_t flags;
    uint8_t pad0A[6];
    float position[3];
};

struct FindTriangleForLocationTraversableFilter {
    uint8_t data[0x20];
};

struct CombatPathingRequest {
    uint8_t data[0xdc];
    uint8_t flagsByte;
    uint8_t padDD[0x23];
};

struct CombatPathingGoalPolicy {
    uint8_t data[8];
};

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    void SetupGoal(CombatPathingRequest* apRequest);
    BSFastNavmeshTriLocation Goal;
};

// src: PC_PDB_2019 0x1411ec750
void CombatPathingGoalPolicyLocation::SetupGoal(CombatPathingRequest* apRequest)
{
    FindTriangleForLocationTraversableFilter filter;
    FindTriangleForLocationTraversableFilter_ctor(&filter, apRequest->flagsByte, 0.0f, real_42800000);

    void* location = reinterpret_cast<uint8_t*>(apRequest) + 0x58;
    if (!BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(location, &filter) || !BSPathingLocation_GetFastNavMeshTriLocation(location, &Goal)) {
        float x = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(location) + 0);
        float y = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(location) + 4);
        float z = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(location) + 8);
        Goal.tri = 0;
        Goal.flags = 0xffff;
        Goal.position[0] = x;
        Goal.position[1] = y;
        Goal.position[2] = z;
    }
}
}   // namespace ns_CombatPathingGoalPolicyLocation_SetupGoal

// @f4 0x1411ec7e0
namespace ns_CombatPathingGoalPolicyStandard_Setup {
struct CombatPathingGoalPolicyStandard_Setup_Part
{
    uint8_t data[8];
};

void BSPathingLocation_GetFastNavMeshTriLocation(CombatPathingGoalPolicyStandard_Setup_Part* source, void* destination);

struct CombatPathingGoalPolicyStandard_Setup_Shared
{
    uint8_t            unk00[0x80];
    CombatPathingGoalPolicyStandard_Setup_Part part; // 0x80
};

struct CombatPathingGoalPolicyStandard_Setup_Owner
{
    uint8_t               unk000[0x168];
    CombatPathingGoalPolicyStandard_Setup_Shared* shared; // 0x168
};

// Reasoned: a view bound to an owner; copies the owner's shared part into itself.
struct CombatPathingGoalPolicyStandard_Setup_View
{
    void CombatPathingGoalPolicyStandard_Setup(CombatPathingGoalPolicyStandard_Setup_Owner* owner);

    CombatPathingGoalPolicyStandard_Setup_Owner* owner; // 0x00
    uint8_t              data[8]; // 0x08
};

void CombatPathingGoalPolicyStandard_Setup_View::CombatPathingGoalPolicyStandard_Setup(CombatPathingGoalPolicyStandard_Setup_Owner* o)
{
    owner = o;
    BSPathingLocation_GetFastNavMeshTriLocation(&o->shared->part, data);
}
}   // namespace ns_CombatPathingGoalPolicyStandard_Setup

// @f4 0x1411ec800
namespace ns_CombatPathingSearchPolicyStandard_CanCrossEdge {
class BSNavmesh;
class BSPathingLockData;
class CombatPathingRequest;
class CombatNavmeshSearch;

// The kind of record an edge's extra information entry carries.
// 1 and 2 are the two directions of a one-way ledge edge: a backward search blocks the other direction.
enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_NONE = -1,
    EDGE_EXTRA_INFO_PORTAL = 0,
    EDGE_EXTRA_INFO_LEDGE_UP = 1,
    EDGE_EXTRA_INFO_LEDGE_DOWN = 2,
};

// The flags of a navmesh triangle (BSNavmeshTriangle::usTriangleFlags).
enum BSNavmeshTriangleFlags
{
    NAVMESH_TRIANGLE_NO_LARGE_ACTOR = 0x01,
    NAVMESH_TRIANGLE_SWIM_WATER = 0x04,
    NAVMESH_TRIANGLE_DOOR = 0x08,
    NAVMESH_TRIANGLE_FLOAT_WATER = 0x10,
};

struct BSNavmeshTriangle
{
    unsigned short usVertex[3];        // 0x00
    unsigned short usEdgeExtraInfo[3]; // 0x06
    unsigned int unk0C;                // 0x0c
    unsigned int uiDoorEdges;          // 0x10
    unsigned short usTriangleFlags;    // 0x14
    unsigned short unk16;              // 0x16
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;       // 0x00
    unsigned short usTriangle; // 0x08
    unsigned short unk0A;      // 0x0a
    unsigned int unk0C;        // 0x0c
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex; // 0x10
};

class BSNavmesh
{
public:
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge);

    void* unk00;                   // 0x00
    void* unk08;                   // 0x08
    void* unk10;                   // 0x10
    void* unk18;                   // 0x18
    void* unk20;                   // 0x20
    BSNavmeshTriangle* pTriangles; // 0x28
};

namespace BSPathingLockDataUtils
{
    bool CanActorOpenClosedDoorsOnNavmeshTriangle(BSNavmesh& arNavmesh, unsigned short ausTriangle,
                                                  const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>& arspLockData,
                                                  float& arfCost);
}

template<> class BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingLockData* pPtr; // 0x0
};

class CombatPathingRequest
{
public:
    void* unk00;     // 0x00
    void* unk08;     // 0x08
    void* unk10;     // 0x10
    void* unk18;     // 0x18
    void* unk20;     // 0x20
    void* unk28;     // 0x28
    void* unk30;     // 0x30
    void* unk38;     // 0x38
    void* unk40;     // 0x40
    void* unk48;     // 0x48
    void* unk50;     // 0x50
    void* unk58;     // 0x58
    void* unk60;     // 0x60
    void* unk68;     // 0x68
    void* unk70;     // 0x70
    void* unk78;     // 0x78
    void* unk80;     // 0x80
    void* unk88;     // 0x88
    void* unk90;     // 0x90
    void* unk98;     // 0x98
    void* unkA0;     // 0xa0
    void* unkA8;     // 0xa8
    void* unkB0;     // 0xb0
    void* unkB8;     // 0xb8
    void* unkC0;     // 0xc0
    void* unkC8;     // 0xc8
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData; // 0xd0
};

class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch; // 0x00
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    bool CanCrossEdge(const BSFastNavmeshEdgeHandle& arStartEdge, const BSFastNavmeshEdgeHandle& arEndEdge) const;

    CombatPathingRequest* pRequest; // 0x08
    bool bBackwardSearch;           // 0x10
    bool bLargeActor;               // 0x11
    bool bCanWalk;                  // 0x12
    bool bCanSwim;                  // 0x13
    bool bCanFloat;                 // 0x14
};

// Checks the destination triangle's traversal flags and, for a door triangle, whether the actor can open it.
// Q14: an inlined static helper with the four flag checks in a single `||` chain places the shared `return false`
// block after the walk check and lets the edge check jump forward to it.
static inline bool CanCrossTriangle(const CombatPathingSearchPolicyStandard& arPolicy, const BSFastNavmeshEdgeHandle& arEndEdge, float& arfIgnore)
{
    const BSNavmeshTriangle& rTriangle = arEndEdge.pNavMesh->pTriangles[arEndEdge.usTriangle];
    if ((arPolicy.bLargeActor && (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_NO_LARGE_ACTOR)) ||
        (!arPolicy.bCanSwim && !arPolicy.bCanFloat && (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_SWIM_WATER)) ||
        (!arPolicy.bCanFloat && (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_FLOAT_WATER)) ||
        (!arPolicy.bCanWalk && !(rTriangle.usTriangleFlags & (NAVMESH_TRIANGLE_SWIM_WATER | NAVMESH_TRIANGLE_FLOAT_WATER))))
        return false;
    if (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_DOOR)
    {
        if (!arPolicy.pRequest)
            return false;
        return BSPathingLockDataUtils::CanActorOpenClosedDoorsOnNavmeshTriangle(*arEndEdge.pNavMesh, arEndEdge.usTriangle, arPolicy.pRequest->spLockData, arfIgnore);
    }
    return true;
}

// src: PC_PDB_2019 0x1411ec800
bool CombatPathingSearchPolicyStandard::CanCrossEdge(const BSFastNavmeshEdgeHandle& arStartEdge, const BSFastNavmeshEdgeHandle& arEndEdge) const
{
    float fignore = 0.0f;
    // A one-way edge may only be crossed in the direction of the search.
    // Q14: widening GetEdgeType's return value through a 64-bit integer keeps the call result in edx
    // and allocates eax to the ternary expression (`mov edx, eax; xor eax, eax; ...; cmp edx, eax`).
    const long long iEdgeType = static_cast<long long>(BSNavmesh::GetEdgeType(arStartEdge));
    if (static_cast<EDGE_EXTRA_INFO_TYPE>(iEdgeType) == (bBackwardSearch ? EDGE_EXTRA_INFO_LEDGE_DOWN : EDGE_EXTRA_INFO_LEDGE_UP))
        return false;
    return CanCrossTriangle(*this, arEndEdge, fignore);
}
}   // namespace ns_CombatPathingSearchPolicyStandard_CanCrossEdge

// @f4 0x1411ecd60
namespace ns_CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch {
// src: reasoned (flags at 0xDC)
struct Data
{
    uint8_t unk000[0xDC];
    bool    flag0 : 1; // 0xDC
    bool    flag1 : 1;
    bool    flag2 : 1;
    bool    flag3 : 1;
};

// src: reasoned
struct Source
{
    uint8_t         unk000[0x170];
    Data* data; // 0x170
};

bool BSPathingRequest_GetLargeCreature(Data* data);

// src: reasoned
struct State
{
    void CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(Source* source);

    Source* source; // 0x00
    Data*   data;   // 0x08
    uint8_t           unk10;
    bool              valid;  // 0x11
    bool              flag0;  // 0x12
    bool              flag1;  // 0x13
    bool              flag3;  // 0x14
};

// Captures the source, its data and the data's flags.
void State::CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(Source* s)
{
    source = s;
    data = s->data;
    valid = BSPathingRequest_GetLargeCreature(data);
    flag0 = data->flag0;
    flag1 = data->flag1;
    flag3 = data->flag3;
}
}   // namespace ns_CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch

// @f4 0x1411ecdc0
namespace ns_CombatPathingSearchPolicyStandard_Setup_CombatPathingRequest {
uint64_t BSPathingRequest_GetLargeCreature(uint64_t);

void CombatPathingSearchPolicyStandard_Setup_CombatPathingRequest(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    const uint64_t callResult1 = BSPathingRequest_GetLargeCreature(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x11) = static_cast<uint8_t>(callResult1);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value3 + 0xdc);
    *reinterpret_cast<uint8_t*>(arg1 + 0x12) = (static_cast<uint8_t>(static_cast<uint32_t>(value5)) & 1);
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value3 + 0xdc);
    *reinterpret_cast<uint8_t*>(arg1 + 0x13) = ((static_cast<uint8_t>(static_cast<uint32_t>(value7)) >> 1) & 1);
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>(value3 + 0xdc);
    *reinterpret_cast<uint8_t*>(arg1 + 0x14) = ((static_cast<uint8_t>(static_cast<uint32_t>(value9)) >> 3) & 1);
}
}   // namespace ns_CombatPathingSearchPolicyStandard_Setup_CombatPathingRequest

// @f4 0x1411ece20
namespace ns_CombatPathingSearchPolicyStandard_Setup_Actor {
// Actor queried for its combat state; the ninety-first virtual function is one of the queries.
class Actor
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual bool IsInCombatState();
};

bool Actor_UsesLargeActorPathing(Actor* actor);
bool Actor_DoesWalk(Actor* actor);
bool Actor_FightsInWater(Actor* actor);

// Cached state flags of an actor.
struct ActorStateSnapshot
{
    uint8_t pad00[0x11];
    bool flag11;  // 0x11
    bool flag12;  // 0x12
    bool flag13;  // 0x13
    bool flag14;  // 0x14

    void CombatPathingSearchPolicyStandard_Setup_Actor(Actor* actor);
};

// Records the actor's state flags, if there is an actor.
void ActorStateSnapshot::CombatPathingSearchPolicyStandard_Setup_Actor(Actor* actor)
{
    if (actor)
    {
        flag11 = Actor_UsesLargeActorPathing(actor);
        flag12 = Actor_DoesWalk(actor);
        flag13 = Actor_FightsInWater(actor);
        flag14 = actor->IsInCombatState();
    }
}
}   // namespace ns_CombatPathingSearchPolicyStandard_Setup_Actor

// @f4 0x1411ecfc0
namespace ns_CombatPathingSearchPolicyStandard_LoadGame {
// Stand-in types for the objects this routine touches.  It takes a ref-counted
// resource from a local resolver object, records it on the owner and streams a
// fixed identifier from the owner to a sink.
struct ResultObj;

// vtable of the ref-counted value returned by the local resolver
struct ResultVtbl {
    void (*destroy)(ResultObj* self, int flag);
};

struct ResultObj {
    ResultVtbl* vtbl;
    volatile long refCount;
};

struct ResolverObj;

struct ResolverVtbl {
    void (*slot0)();
    void (*slot1)();
    void (*slot2)();
    void (*slot3)();
    void (*slot4)();
    void (*slot5)();
    void (*slot6)();
    void (*slot7)();
    void (*slot8)();
    void (*slot9)();
    void (*slot10)();
    void (*slot11)();
    void (*slot12)();
    void (*get)(ResolverObj* self, ResultObj** out);
};

struct ResolverObj {
    ResolverVtbl* vtbl;
    char reserved[8];
};

// owner object passed in rcx
struct OwnerObj {
    void* unused0;
    ResultObj* result;
    char identifier[5];
};

struct SinkObj;

void PathingStreamLoadGame_ctor(ResolverObj* resolver);
void PathingStreamLoadGame_dtor(ResolverObj* resolver);
void BGSLoadGameBuffer_LoadDataEndian(SinkObj* sink, const char* data, int length, int flags);

// CombatPathingSearchPolicyStandard_LoadGame
void CombatPathingSearchPolicyStandard_LoadGame(OwnerObj* owner, SinkObj* sink)
{
    ResolverObj resolver;
    PathingStreamLoadGame_ctor(&resolver);

    ResultObj* result = nullptr;
    resolver.vtbl->get(&resolver, &result);
    owner->result = result;

    BGSLoadGameBuffer_LoadDataEndian(sink, &owner->identifier[0], 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(sink, &owner->identifier[1], 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(sink, &owner->identifier[2], 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(sink, &owner->identifier[3], 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(sink, &owner->identifier[4], 1, 1);

    ResultObj* held = result;
    if (held != nullptr) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            held->vtbl->destroy(held, 1);
    }

    PathingStreamLoadGame_dtor(&resolver);
}
}   // namespace ns_CombatPathingSearchPolicyStandard_LoadGame

// @f4 0x1411ed0b0
namespace ns_CombatPathingPolicy_lambda_9da8b514_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatPathingPolicy_lambda_9da8b514_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatPathingPolicy_lambda_9da8b514_operator_call

// @f4 0x1411ed130
namespace ns_CombatPathingPolicy_lambda_38e1c352_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatPathingPolicy_lambda_38e1c352_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatPathingPolicy_lambda_38e1c352_operator_call

// @f4 0x1411ed1c0
namespace ns_CombatPathingPolicy_lambda_05016cf5_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatPathingPolicy_lambda_05016cf5_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CombatPathingPolicy_lambda_05016cf5_operator_call

// @f4 0x1411ed1e0
namespace ns_CombatPathingPolicy_lambda_05016cf5_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool CombatPathingPolicy_lambda_05016cf5_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_CombatPathingPolicy_lambda_05016cf5_helper_func_cdecl

// @f4 0x1411ed230
namespace ns_CombatPathingPolicy_lambda_3518bb8d_operator_call {
extern "C" char *BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void *table, void *form);

struct FormStub
{
    void *vtable;
    unsigned int unk08;
    volatile unsigned int flags;   // +0x0c: a volatile member of the type, not a volatile local
};

// src: reasoned name - tests a form's flag bits and, for two of them, records the form in the shared table
bool RecordFormInFlagRange(void *a1, FormStub **a2)
{
    FormStub *form = *a2;
    char *table = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    unsigned int bits = form->flags & 0x70000000;

    if (bits == 0x10000000 || bits == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(table + 0x100, form);
        (void)form->flags;
    }

    return true;
}
}   // namespace ns_CombatPathingPolicy_lambda_3518bb8d_operator_call

// @f4 0x1411ed280
namespace ns_CombatPathingPolicy_lambda_3518bb8d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPathingPolicy_lambda_3518bb8d_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatPathingPolicy_lambda_3518bb8d_helper_func_cdecl

// @f4 0x142ac0580
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathingPolicy {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathingPolicy();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathingPolicy() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathingPolicy);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathingPolicy

// @f4 0x142ac05b0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPathingPolicy {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPathingPolicy()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPathingPolicy

// @f4 0x142ac05c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingPolicy {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingPolicy();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingPolicy()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingPolicy);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingPolicy

// @f4 0x142ac05d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingPolicy {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingPolicy();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingPolicy()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingPolicy);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingPolicy

// @f4 0x142ac05e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingPolicy {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingPolicy();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingPolicy()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingPolicy);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingPolicy

// @f4 0x142ac05f0
namespace ns_init_DEG_15_CombatPathingPolicy {
extern float DEG_1_CombatPathingPolicy;
extern float real_41700000;
extern float DEG_15_CombatPathingPolicy;

void init_DEG_15_CombatPathingPolicy()
{
	DEG_15_CombatPathingPolicy = real_41700000 * DEG_1_CombatPathingPolicy;
}
}   // namespace ns_init_DEG_15_CombatPathingPolicy

// @f4 0x142ac0610
namespace ns_init_DEG_1_CombatPathingPolicy {
extern float DEG_TO_RAD_CombatPathingPolicy;
extern float DEG_1_CombatPathingPolicy;

void init_DEG_1_CombatPathingPolicy()
{
    DEG_1_CombatPathingPolicy = DEG_TO_RAD_CombatPathingPolicy;
}
}   // namespace ns_init_DEG_1_CombatPathingPolicy

// @f4 0x142ac0630
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatPathingPolicy {
extern unsigned char EmptyIdentifierSC_CombatPathingPolicy[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatPathingPolicy()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatPathingPolicy, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatPathingPolicy

// @f4 0x142ac0640
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPathingPolicy {
extern float fHk2BSScaleSC_CombatPathingPolicy;
extern float fBS2HkScaleSC_CombatPathingPolicy;

float init_bhkConvert_fBS2HkScaleSC_CombatPathingPolicy()
{
    fBS2HkScaleSC_CombatPathingPolicy = 1.0f / fHk2BSScaleSC_CombatPathingPolicy;
    return 1.0f / fHk2BSScaleSC_CombatPathingPolicy;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPathingPolicy

// @f4 0x142ac0660
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPathingPolicy {
extern float DEG_15_CombatPathingPolicy;
extern float fMaxAngleToConsiderForwardC_CombatPathingPolicy;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPathingPolicy()
{
    fMaxAngleToConsiderForwardC_CombatPathingPolicy = DEG_15_CombatPathingPolicy;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPathingPolicy

// @f4 0x142ac0680
namespace ns_init_Movement_Constants_fSmallAngleS_CombatPathingPolicy {
extern float DEG_1_CombatPathingPolicy;
extern float fSmallAngleS_CombatPathingPolicy;

void init_Movement_Constants_fSmallAngleS_CombatPathingPolicy()
{
    fSmallAngleS_CombatPathingPolicy = DEG_1_CombatPathingPolicy;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatPathingPolicy

// @f4 0x142ac06a0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatPathingPolicy {
extern float DEG_1_CombatPathingPolicy;
extern float fSmallAngleSpeedS_CombatPathingPolicy;

void init_Movement_Constants_fSmallAngleSpeedS_CombatPathingPolicy()
{
    fSmallAngleSpeedS_CombatPathingPolicy = DEG_1_CombatPathingPolicy;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatPathingPolicy

// @f4 0x142ac06c0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPathingPolicy {
extern float fBS2HkScaleSC_CombatPathingPolicy;
extern float vBS2HkScaleSC_CombatPathingPolicy;
extern float vBS2HkScaleSC_m128_f32_1_CombatPathingPolicy;
extern float vBS2HkScaleSC_m128_f32_2_CombatPathingPolicy;

void init_bhkConvert_vBS2HkScaleSC_CombatPathingPolicy()
{
	vBS2HkScaleSC_CombatPathingPolicy = fBS2HkScaleSC_CombatPathingPolicy;
	vBS2HkScaleSC_m128_f32_1_CombatPathingPolicy = fBS2HkScaleSC_CombatPathingPolicy;
	vBS2HkScaleSC_m128_f32_2_CombatPathingPolicy = fBS2HkScaleSC_CombatPathingPolicy;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPathingPolicy

// @f4 0x142ac06f0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatPathingPolicy {
extern float fHk2BSScaleSC_CombatPathingPolicy;
extern float vHk2BSScaleSC_CombatPathingPolicy;
extern float vHk2BSScaleSC_m128_f32_1_CombatPathingPolicy;
extern float vHk2BSScaleSC_m128_f32_2_CombatPathingPolicy;

void init_bhkConvert_vHk2BSScaleSC_CombatPathingPolicy()
{
	vHk2BSScaleSC_CombatPathingPolicy = fHk2BSScaleSC_CombatPathingPolicy;
	vHk2BSScaleSC_m128_f32_1_CombatPathingPolicy = fHk2BSScaleSC_CombatPathingPolicy;
	vHk2BSScaleSC_m128_f32_2_CombatPathingPolicy = fHk2BSScaleSC_CombatPathingPolicy;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatPathingPolicy

// @f4 0x142bed910
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathingPolicy {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathingPolicy

// @f4 0x142bed970
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingPolicy {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingPolicy()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingPolicy

// @f4 0x142bed980
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingPolicy {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingPolicy()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingPolicy

// @f4 0x142bed990
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingPolicy {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingPolicy()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingPolicy
