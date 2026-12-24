// Functions of bspathfinding/BSPathingNodeGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <math.h>
#include <float.h>
#include <locale>

// @f4 0x142557b50
namespace ns_GroundPathRayValidator_ctor {
struct Object
{
	void** pVtable;
	unsigned int u8;
};

struct Source
{
	char pad00[0x88];
	unsigned int u88;
};

extern void* GroundPathRayValidator_vftable[];

Object* GroundPathRayValidator_ctor(Object* apThis, Source* apOther)
{
	apThis->pVtable = GroundPathRayValidator_vftable;
	apThis->u8 = apOther->u88;
	return apThis;
}
}   // namespace ns_GroundPathRayValidator_ctor

// @f4 0x142557b70
namespace ns_GroundPathRayValidator_ValidateZDelta {
extern float fSmoothingStepHeight_uValue_str;  // default maximum Z step

struct BSPathSmootherPOV
{
	uint32_t eType;  // 00
	float x;         // 04
	float y;         // 08
	float z;         // 0C
};

class GroundPathRayValidator
{
public:
	virtual bool ValidateZDelta(const BSPathSmootherPOV& arParentPOV, const BSPathSmootherPOV& arThisPOV);

	float fMaxZStep;  // 08
};

// src: PC_PDB_2019 0x142557b70
bool GroundPathRayValidator::ValidateZDelta(const BSPathSmootherPOV& arParentPOV, const BSPathSmootherPOV& arThisPOV)
{
	const float dx = arThisPOV.x - arParentPOV.x;
	const float dy = arThisPOV.y - arParentPOV.y;
	const float dz = arThisPOV.z - arParentPOV.z;
	const float horiz = dy * dy + dx * dx;
	const float dzSq = dz * dz;
	const float step = (arThisPOV.eType == 3) ? fMaxZStep : fSmoothingStepHeight_uValue_str;
	const float slope = horiz * 2.0f * 2.0f;
	const float stepSq = step * step;
	const float allowed = (stepSq > slope) ? stepSq : slope;
	return allowed >= dzSq;
}
}   // namespace ns_GroundPathRayValidator_ValidateZDelta

// @f4 0x142557c10
namespace ns_WaterPathRayValidator_ctor {
struct DispatchObject { const void* dispatch; };
extern const char WaterPathRayValidator_vftable[];

DispatchObject* WaterPathRayValidator_ctor(DispatchObject* self)
{
    self->dispatch = WaterPathRayValidator_vftable;
    return self;
}
}   // namespace ns_WaterPathRayValidator_ctor

// @f4 0x142557c30
namespace ns_WaterPathRayValidator_ValidateZDelta {
class WaterPathRayValidator;

bool WaterPathRayValidator_ValidateZDelta(const WaterPathRayValidator*)
{
    return true;
}
}   // namespace ns_WaterPathRayValidator_ValidateZDelta

// @f4 0x142557c40
namespace ns_WaterPathRayValidator_ValidateCastResult {
class WaterPathRayValidator;

bool WaterPathRayValidator_ValidateCastResult(const WaterPathRayValidator*)
{
    return true;
}
}   // namespace ns_WaterPathRayValidator_ValidateCastResult

// @f4 0x142557c50
namespace ns_PathSmootherAddNodeForLargeZDeltaFunctor_ctor {
// Allocator half of the object's array: the heap it draws from, then its block and capacity.
struct ScrapAllocator
{
    ScrapAllocator() : heap(0), data(0), capacity(0) {}

    void* heap;
    void* data;
    uint32_t capacity;
};

extern float fMaxDistanceFromNavmeshMultSC_uValue_str;   // scale applied to the stored rate

extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];   // vtable of the allocator functor for this allocator type

// The array's allocator functor: the functor vtable for this allocator type and the allocator it serves.
struct ScrapFunctor
{
    ScrapFunctor(ScrapAllocator* allocator) : vtbl(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), allocator(allocator) {}

    const void* const* vtbl;
    ScrapAllocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* array);
uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* array, ScrapFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// An array of 0x28-byte entries reserved for 0x20 of them, followed by the construction arguments.
struct Object
{
    Object(void* owner, void* first, void* second, void* third, float value, float rate, uint8_t flag);

    ScrapAllocator allocator;   // +0x00
    BSTArrayBase array;                  // +0x18
    void* unk20;
    void* unk28;
    void* unk30;
    float unk38;
    uint8_t unk3c;
    float unk40;
    void* unk48;
};

// src: reasoned name unknown; kept as the placeholder.
// Builds the array, reserves room for 0x20 entries, then stores the arguments (the rate scaled by a constant).
Object::Object(void* owner, void* first, void* second, void* third, float value, float rate, uint8_t flag)
{
    BSTArrayBase_ctor(&array);
    ScrapFunctor functor(&allocator);
    BSTArrayBase_InitialReserve(&array, functor, 0x20, 0x28);
    unk20 = first;
    unk28 = second;
    unk30 = third;
    unk38 = value;
    unk3c = flag;
    unk40 = fMaxDistanceFromNavmeshMultSC_uValue_str * rate;
    unk48 = owner;
}
}   // namespace ns_PathSmootherAddNodeForLargeZDeltaFunctor_ctor

// @f4 0x142557d20
namespace ns_PathSmootherAddNodeForLargeZDeltaFunctor_operator_call {
struct Position
{
    float x, y, z;
};

struct Element
{
    Element(void* t, uint16_t i, uint32_t c, float x, float y, float z) : target(t), id(i), count(c) { pos.x = x; pos.y = y; pos.z = z; }
    Element(const Element& o)
        : target(o.target), id(o.id), count(o.count)
    {
        pos.x = o.pos.x;
        pos.y = o.pos.y;
        pos.z = o.pos.z;
    }

    void* target;               // 0x00
    uint16_t id;                // 0x08
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t count;             // 0x10
    uint32_t pad14;
    Position pos;     // 0x18
};

typedef Element Request;

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Element* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18

    bool PathSmootherAddNodeForLargeZDeltaFunctor_operator_call(const Request* request);
};

void BSNavmesh_ComputeTriangleZForLocation(void* target, uint16_t id, const Position* pos, float* z);

bool ScrapArray::PathSmootherAddNodeForLargeZDeltaFunctor_operator_call(const Request* request)
{
    const Position* pp = &request->pos;
    Element element(request->target, request->id, request->count, pp->x, pp->y, pp->z);
    BSNavmesh_ComputeTriangleZForLocation(element.target, element.id, pp, &element.pos.z);
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Element));
    if (index != 0xffffffff)
        new (data + index) Element(element);
    return true;
}
}   // namespace ns_PathSmootherAddNodeForLargeZDeltaFunctor_operator_call

// @f4 0x142557e00
namespace ns_PathSmootherAddNodeForLargeZDeltaFunctor_GenerateLocationsAndTangents {
class ScrapHeap;
class NiPoint3;
class BSPathingNode;
struct BSFastNavmeshEdgeLocation;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool Insert(uint32_t index, const T& value);
    uint32_t Add(const T& value);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

typedef BSScrapArray<BSFastNavmeshEdgeLocation> EdgeLocations;
typedef BSScrapArray<BSPathingNode> PathNodes;

// Both callees append nodes with scaled tangents. Only the first also
// consults the heights of the triangles between the endpoints.
extern "C" bool GenerateFloatingLocationsAndTangents_BSPathingNodeGenerator(const EdgeLocations&, PathNodes&, const NiPoint3&, float, float);
extern "C" bool GenerateLocationsAndTangents_BSPathingNodeGenerator(const EdgeLocations&, PathNodes&, const NiPoint3&, float, float);

class PathSmootherAddNodeForLargeZDeltaFunctor {
public:
    bool GenerateLocationsAndTangents();

    EdgeLocations locations;
    const BSFastNavmeshEdgeLocation& start;
    const BSFastNavmeshEdgeLocation& end;
    const NiPoint3& tangent;
    float tangentScale;
    bool checkTriangleHeights;
    float maxDeviation;
    PathNodes& nodes;
};

// src: PC_PDB_2019 0x142557e00
bool PathSmootherAddNodeForLargeZDeltaFunctor::GenerateLocationsAndTangents()
{
    bool generated = locations.size != 0;
    if (generated) {
        locations.Insert(0, start);
        locations.Add(end);
        if (checkTriangleHeights)
            generated = GenerateFloatingLocationsAndTangents_BSPathingNodeGenerator(locations, nodes, tangent, maxDeviation, tangentScale);
        else
            generated = GenerateLocationsAndTangents_BSPathingNodeGenerator(locations, nodes, tangent, maxDeviation, tangentScale);
    }
    return generated;
}
}   // namespace ns_PathSmootherAddNodeForLargeZDeltaFunctor_GenerateLocationsAndTangents

// @f4 0x142557e70
namespace ns_PathSmootherAddNodeForWaterPath_ctor {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

// Stand-in for the array base; its default constructor is BSTArrayBase_ctor.
class ArrayBase_BSTArrayBase_ctor
{
public:
    ArrayBase_BSTArrayBase_ctor();

    uint32_t size;
};

bool BSTArrayBase_InitialReserve(ArrayBase_BSTArrayBase_ctor* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    explicit BSScrapArray(uint32_t aiInitialReserve)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(&base, functor, aiInitialReserve, sizeof(T));
    }

    ArrayBase_BSTArrayBase_ctor base;   // 0x18
};

class BSPathingNode
{
public:
    char data[0x28];
};

struct BSFastNavmeshEdgeLocation
{
    uint64_t handle[3];
    NiPoint3 Location;      // 0x18
};

extern const float fMaxDistanceFromNavmeshMultSC_uValue_str;

class PathSmootherAddNodeForWaterPath
{
public:
    PathSmootherAddNodeForWaterPath(const NiPoint3& arPointOnPlane, const NiPoint3& arPlaneNormal, BSScrapArray<BSPathingNode>& arOutNodes, const BSFastNavmeshEdgeLocation& arStart, const BSFastNavmeshEdgeLocation& arEnd, const NiPoint3& arUnitDelta, float afActorRadius, float afActorHeight);

    BSScrapArray<BSFastNavmeshEdgeLocation> Intersections;  // 0x00
    const BSFastNavmeshEdgeLocation& rStart;                // 0x20
    const BSFastNavmeshEdgeLocation& rEnd;                  // 0x28
    const NiPoint3& rUnitDelta;                             // 0x30
    float fActorRadius;                                     // 0x38
    float fMaxDistanceFromNavmesh;                          // 0x3c
    const NiPoint3& rPointOnPlane;                          // 0x40
    const NiPoint3& rPlaneNormal;                           // 0x48
    BSScrapArray<BSPathingNode>& rOutNodes;                 // 0x50
};

// src: PC_PDB_2019 0x142557e70
PathSmootherAddNodeForWaterPath::PathSmootherAddNodeForWaterPath(const NiPoint3& arPointOnPlane, const NiPoint3& arPlaneNormal, BSScrapArray<BSPathingNode>& arOutNodes, const BSFastNavmeshEdgeLocation& arStart, const BSFastNavmeshEdgeLocation& arEnd, const NiPoint3& arUnitDelta, float afActorRadius, float afActorHeight)
    : Intersections(32)
    , rStart(arStart)
    , rEnd(arEnd)
    , rUnitDelta(arUnitDelta)
    , fActorRadius(afActorRadius)
    , fMaxDistanceFromNavmesh(fMaxDistanceFromNavmeshMultSC_uValue_str * afActorHeight)
    , rPointOnPlane(arPointOnPlane)
    , rPlaneNormal(arPlaneNormal)
    , rOutNodes(arOutNodes)
{
}
}   // namespace ns_PathSmootherAddNodeForWaterPath_ctor

// @f4 0x142558010
namespace ns_PathSmootherAddNodeForWaterPath_GenerateLocationsAndTangents {
struct BSFastNavmeshEdgeLocation;
struct NiPoint3;
struct BSPathingNode;

struct PathSmootherAddNodeForWaterPath {
    void* pIntersections;                              // +0x00
    uint32_t nIntersections;                           // +0x08
    uint32_t nIntersectionsCapacity;                   // +0x0c
    void* pAllocator;                                  // +0x10
    uint32_t nCount;                                   // +0x18
    uint32_t nUnk1c;                                   // +0x1c
    const BSFastNavmeshEdgeLocation* rStart;           // +0x20
    const BSFastNavmeshEdgeLocation* rEnd;             // +0x28
    const NiPoint3* rUnitDelta;                        // +0x30
    float fActorRadius;                                // +0x38
    float fMaxDistanceFromNavmesh;                     // +0x3c
    const NiPoint3* rPointOnPlane;                     // +0x40
    const NiPoint3* rPlaneNormal;                      // +0x48
    void* rOutNodes;                                   // +0x50

    bool GenerateLocationsAndTangents();
};

bool BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Insert(void* array, unsigned int index, const BSFastNavmeshEdgeLocation& element);
unsigned int BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(void* array, const BSFastNavmeshEdgeLocation& element);
bool GenerateLocationsAndTangents_BSPathingNodeGenerator(PathSmootherAddNodeForWaterPath* owner, void* outNodes, const NiPoint3* unitDelta, float maxDist, float actorRadius);

// src: PC_PDB_2019 0x142558010
bool PathSmootherAddNodeForWaterPath::GenerateLocationsAndTangents()
{
    bool bResult = (nCount != 0);
    if (bResult) {
        BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Insert(this, 0, *rStart);
        BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(this, *rEnd);
        bResult = GenerateLocationsAndTangents_BSPathingNodeGenerator(this, rOutNodes, rUnitDelta, fMaxDistanceFromNavmesh, fActorRadius);
    }
    return bResult;
}
}   // namespace ns_PathSmootherAddNodeForWaterPath_GenerateLocationsAndTangents

// @f4 0x142558090
namespace ns_IPathingNodeGenerator_AddPathingNode {
// AddPathingNode: IPathingNodeGenerator, virtual function slot 1: adds a node for the given
// position to the generator's output; always succeeds.

struct PathPoint
{
    float x;
    float y;
    float z;
};

struct PathNodeData
{
    PathNodeData* BSPathingLocation_ctor_BSFastNavmeshEdgeLocation();

    unsigned char data[0x30];
};

struct PathNodeSink
{
    void BSTArray_Add_BSPathingNodeGenerator(PathNodeData* a_node, PathPoint* a_position);
};

class IPathingNodeGenerator
{
public:
    virtual void Unk_00();
    virtual bool AddPathingNode(void* a_unused, const PathPoint* a_position);

    PathNodeSink* sink;
};

bool IPathingNodeGenerator::AddPathingNode(void* a_unused, const PathPoint* a_position)
{
    PathPoint position;
    position.x = a_position->x;
    position.y = a_position->y;
    position.z = a_position->z;
    PathNodeData node;
    sink->BSTArray_Add_BSPathingNodeGenerator(node.BSPathingLocation_ctor_BSFastNavmeshEdgeLocation(), &position);
    return true;
}
}   // namespace ns_IPathingNodeGenerator_AddPathingNode

// @f4 0x142558110
namespace ns_GenerateNodeForArcParameters_ctor {
struct Object;

struct Object
{
	float f0;
	unsigned int u4;
	float f8;
	float fc;
};

extern float fminThresholdAngleC;
extern float fmaxThresholdAngleC;
extern float fstepAngleC;

Object* GenerateNodeForArcParameters_ctor(Object* apThis)
{
	float v0 = fminThresholdAngleC;
	float v1 = fmaxThresholdAngleC;
	apThis->u4 = 0x42480000;
	apThis->f0 = v0;
	float v2 = fstepAngleC;
	apThis->f8 = v1;
	apThis->fc = v2;
	return apThis;
}
}   // namespace ns_GenerateNodeForArcParameters_ctor

// @f4 0x142558150
namespace ns_GroundPathPathingNodeGenerator_ctor {
extern "C" void* GroundPathPathingNodeGenerator_vftable;

struct GroundPathPathingNodeGenerator {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
};

struct Source {
    uint8_t unk00[0xc0];
    uint32_t unkC0;
    uint32_t unkC4;
    uint8_t unkC8[0x14];
    uint8_t unkDC;
};

extern "C" GroundPathPathingNodeGenerator* GroundPathPathingNodeGenerator_ctor(GroundPathPathingNodeGenerator* self, Source* src, void* a3, void* a4)
{
    self->unk08 = a4;
    self->unk10 = a3;
    self->vtable = &GroundPathPathingNodeGenerator_vftable;
    self->unk18 = src->unkC0;
    self->unk1c = src->unkC4;
    self->unk20 = static_cast<uint8_t>((src->unkDC >> 3) & 1);
    return self;
}
}   // namespace ns_GroundPathPathingNodeGenerator_ctor

// @f4 0x142558190
namespace ns_GroundPathPathingNodeGenerator_GenerateNodesForArc {
struct A;
struct B;
struct C;
struct D;
struct Inner;
struct Extra;

// src: reasoned name
struct Tag {};

// src: reasoned name
struct Context {
    void* unknown000;
    Inner* inner;
    Extra* extra;
};

// Captured by reference.  src: reasoned name
struct Pack {
    Inner* inner;
    Tag* tag;
};

void GenerateNodesForArc_BSPathingNodeGenerator(A* a, B* b, C* c, D* d, Extra* extra, Pack* pack);

// Runs the worker with the context's parts captured.
void GroundPathPathingNodeGenerator_GenerateNodesForArc(Context* context, A* a, B* b, C* c, D* d)
{
    Tag tag;
    Pack pack = { context->inner, &tag };
    GenerateNodesForArc_BSPathingNodeGenerator(a, b, c, d, context->extra, &pack);
}
}   // namespace ns_GroundPathPathingNodeGenerator_GenerateNodesForArc

// @f4 0x1425583f0
namespace ns_WaterPathPathingNodeGenerator_ctor {
struct Object;
struct Arg1;
struct Arg3;
struct Arg4;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
};

struct Arg1
{
	char pad00[0xc0];
	unsigned int uc0;
	unsigned int uc4;
};

struct Arg3
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Arg4
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

extern void* WaterPathPathingNodeGenerator_vftable[];

Object* WaterPathPathingNodeGenerator_ctor(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4, unsigned __int64 auiArg5)
{
	apThis->u10 = auiArg2;
	apThis->u8 = auiArg5;
	apThis->pVtable = WaterPathPathingNodeGenerator_vftable;
	apThis->u18 = apArg1->uc0;
	apThis->u1c = apArg1->uc4;
	apThis->u20 = apArg3->u0;
	apThis->u24 = apArg3->u4;
	apThis->u28 = apArg3->u8;
	apThis->u2c = apArg4->u0;
	apThis->u30 = apArg4->u4;
	apThis->u34 = apArg4->u8;
	return apThis;
}
}   // namespace ns_WaterPathPathingNodeGenerator_ctor

// @f4 0x142558460
namespace ns_WaterPathPathingNodeGenerator_AddPathingNode {
struct BSFastNavmeshEdgeLocation;
struct GenerateNodeForArcParameters;
class BSNavmeshInfo;

// src: PC_PDB_2019 0x142488f30
class BSPathingLocation {
public:
    explicit BSPathingLocation(const BSFastNavmeshEdgeLocation& arLocation);
    BSPathingLocation(const BSPathingLocation& location);
    ~BSPathingLocation();

private:
    // src: reasoned from the location and navmesh queries
    NiPoint3 position;
    unsigned short triangleIndex;
    unsigned short locationFlags;
    const BSNavmeshInfo* navmeshInfo;
    uint64_t unresolved18;
    uint64_t unresolved20;
    uint64_t unresolved28;
};

// src: PC_PDB_2019 0x1424cace0
class BSPathingNode {
public:
    ~BSPathingNode();

private:
    // src: reasoned from the constructor arguments and element stride
    BSPathingLocation location;
    NiPoint3 tangent;
    uint32_t unresolved3C;
    uint64_t unresolved40;
};

// src: PC_PDB_2019 0x142558de0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(Allocator::QBuffer())[index];
    }

    void RemoveLast()
    {
        (*this)[size - 1].~T();
        --size;
    }
};

// src: PC_PDB_2019 0x142558de0
// Q14: The by-value tangent uses an indirect argument with a separate copy.
uint32_t BSTArray_Add_BSPathingNodeGenerator(BSTArray<BSPathingNode, BSScrapArrayAllocator>* nodes,
                       BSPathingLocation location, const NiPoint3& tangent);

// src: RTTI
struct IPathingNodeGenerator {
    virtual ~IPathingNodeGenerator();
    virtual bool AddPathingNode(const BSFastNavmeshEdgeLocation& arLocation, const NiPoint3& arTangent) = 0;

    // src: reasoned from the array used to append generated nodes
    BSTArray<BSPathingNode, BSScrapArrayAllocator>* pNodes;
};

struct WaterPathPathingNodeGenerator : IPathingNodeGenerator {
    bool AddPathingNode(const BSFastNavmeshEdgeLocation& arLocation, const NiPoint3& arTangent) override;

    const GenerateNodeForArcParameters& rArcParameters;
    float fActorRadius;
    float fActorHeight;
    NiPoint3 PlaneOrigin;
    NiPoint3 PlaneNormal;
};

namespace {

// src: PC_PDB_2019 0x14255a6a0
struct WaterNodeAndTangentModifyFunctor {
    WaterNodeAndTangentModifyFunctor(const NiPoint3& origin, const NiPoint3& normal)
        : planeOrigin(origin), planeNormal(normal)
    {
    }

    const NiPoint3& planeOrigin;
    const NiPoint3& planeNormal;

    bool operator()(BSPathingNode& node) const;

    bool ModifyLast(const IPathingNodeGenerator& generator) const
    {
        auto& nodes = *generator.pNodes;
        const uint32_t nodeCount = nodes.size;
        BSPathingNode* const nodeData = static_cast<BSPathingNode*>(nodes.QBuffer());
        return (*this)(nodeData[nodeCount - 1]);
    }
};

}  // namespace

// src: PC_PDB_2019 0x142558460
bool WaterPathPathingNodeGenerator::AddPathingNode(const BSFastNavmeshEdgeLocation& arLocation, const NiPoint3& arTangent)
{
    {
        NiPoint3 tangent = { arTangent.x, arTangent.y, arTangent.z };
        BSTArray_Add_BSPathingNodeGenerator(pNodes, BSPathingLocation(arLocation), tangent);
    }

    // Q14: Apply the modifier to the last node after both plane references are set.
    const bool modified = WaterNodeAndTangentModifyFunctor(PlaneOrigin, PlaneNormal).ModifyLast(*this);
    if (!modified) {
        pNodes->RemoveLast();
    }
    return modified;
}
}   // namespace ns_WaterPathPathingNodeGenerator_AddPathingNode

// @f4 0x142558520
namespace ns_WaterPathPathingNodeGenerator_GenerateNodesForArc {
uint64_t GenerateNodesForArc_BSPathingNodeGenerator_2(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void WaterPathPathingNodeGenerator_GenerateNodesForArc(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    localState1.value1 = arg1 + 0x20;
    localState1.value2 = arg1 + 0x2c;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState2.value1 = value3;
    localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    GenerateNodesForArc_BSPathingNodeGenerator_2(arg2, arg3, arg4, arg5, value6, reinterpret_cast<uintptr_t>(&localState2));
    return;
}
}   // namespace ns_WaterPathPathingNodeGenerator_GenerateNodesForArc

// @f4 0x142558790
namespace ns_FindArcMidPoint {
enum ANGLE_DIRECTION
{
    AD_NONE = -1,
    AD_CCW = 0,
    AD_CW = 1,
    AD_COUNT = 2
};

class BSNavmesh;
struct BSFastNavmeshEdgeLocation;

struct AngleSinCos
{
    AngleSinCos(const AngleSinCos& arSinCos) : fCos(arSinCos.fCos), fSin(arSinCos.fSin) {}
    AngleSinCos(float afCos, float afSin) : fCos(afCos), fSin(afSin) {}
    AngleSinCos(float afAngle) : fCos(cosf(afAngle)), fSin(sinf(afAngle)) {}
    AngleSinCos() : fCos(0.0f), fSin(0.0f) {}

    AngleSinCos& operator=(const AngleSinCos& arSinCos)
    {
        fCos = arSinCos.fCos;
        fSin = arSinCos.fSin;
        return *this;
    }

    AngleSinCos operator+(const AngleSinCos& arOther) const
    {
        return AngleSinCos(fCos * arOther.fCos - fSin * arOther.fSin, fCos * arOther.fSin + fSin * arOther.fCos);
    }

    float fCos;
    float fSin;
};

struct AngleSinCosArc
{
    AngleSinCosArc(const AngleSinCosArc& arRange) : Start(arRange.Start), End(arRange.End), Dir(arRange.Dir) {}
    AngleSinCosArc(const AngleSinCos& arStart, const AngleSinCos& arEnd, ANGLE_DIRECTION aeDir) : Start(arStart), End(arEnd), Dir(aeDir) {}
    AngleSinCosArc() : Start(), End(), Dir(AD_NONE) {}

    float GetAngleLength() const;

    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;
};

struct Sphere
{
    NiPoint3 Center;
    float fRadius;
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

struct BSPathSmootherPOV
{
    enum POV_TYPE
    {
        POV_TYPE_INVALID = -1,
        POV_TYPE_LEFT_VERTEX = 0,
        POV_TYPE_RIGHT_VERTEX = 1,
        POV_TYPE_START = 2,
        POV_TYPE_GOAL = 3,
        POV_TYPE_AVOIDNODE = 4,
        POV_TYPE_AVOIDNODE_ACTOR = 5,
        POV_TYPE_NAVMESH_START_EDGE_HELPER = 6,
        POV_TYPE_NAVMESH_GOAL_EDGE_HELPER = 7,
        POV_TYPE_AVOIDNODE_START_HELPER = 8,
        POV_TYPE_AVOIDNODE_GOAL_HELPER = 9
    };

    POV_TYPE eType;
    Sphere SphereData;
    BSFastNavmeshEdgeHandle EdgeHandle;
    float fCostFactor;
    BSPathSmootherPOV* pAvoidNode;
};

namespace BSPathSmootherRayCast
{
    bool SimpleCheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation& arArcStartLocation, const Sphere& arSphere,
                                       const AngleSinCosArc& arArc, BSFastNavmeshEdgeLocation& arOutLocation);
}

namespace
{
    // src: PC_PDB_2019 0x142558790
    bool FindArcMidPoint(const BSPathSmootherPOV& arPOV, const AngleSinCosArc& arArc,
                         const BSFastNavmeshEdgeLocation& arArcStartLocation, AngleSinCos& arOutMidPointAngle,
                         BSFastNavmeshEdgeLocation& arOutMidPointLocation)
    {
        float fAngleLength = arArc.GetAngleLength();
        arOutMidPointAngle = arArc.Start + (arArc.Dir == AD_CCW ? AngleSinCos(fAngleLength * 0.5f) : AngleSinCos(fAngleLength * -0.5f));
        AngleSinCosArc midPointArc(arArc.Start, arOutMidPointAngle, arArc.Dir);
        return BSPathSmootherRayCast::SimpleCheckArcAgainstNavMesh(arArcStartLocation, arPOV.SphereData, midPointArc, arOutMidPointLocation);
    }
}
}   // namespace ns_FindArcMidPoint

// @f4 0x142558890
namespace ns_GenerateLocationsAndTangents {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
};
struct __declspec(align(16)) AlignedPoint {
  float x, y, z;
  AlignedPoint(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct BSNavmesh;
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned i) const {
    const T *entry = static_cast<T *>(data);
    return entry[i];
  }
};
struct NavLocation {
  BSNavmesh *mesh;
  unsigned short triangle;
  __declspec(align(8)) int edge;
  __declspec(align(8)) NiPoint3 position;
};
struct PathSequence {
  void *owner;
  PathArray<NavLocation> steps;
};
struct PathingLocation {
  NiPoint3 position;
  void *meshInfo, *meshes, *cell;
  unsigned short triangle, flags;
};
struct Waypoints;
extern float BSNavmeshMath_DistanceFromLine(const AlignedPoint &, const AlignedPoint &,
                           const AlignedPoint &);
extern PathingLocation *BSPathingLocation_ctor_BSFastNavmeshEdgeLocation(PathingLocation *, const NavLocation &);
extern void BSTArray_Add_BSPathingNodeGenerator(Waypoints *, PathingLocation *, const NiPoint3 &);

bool GenerateLocationsAndTangents_BSPathingNodeGenerator(const PathSequence &path, Waypoints *out,
                   const NiPoint3 &direction, float tolerance, float scale) {
  bool valid = path.steps.size > 2;
  if (valid) {
    unsigned start = 0, end = 2;
    while (end < path.steps.size) {
      bool split = false;
      const NavLocation &a = path.steps[start];
      const NavLocation &b = path.steps[end];
      for (unsigned i = start + 1; i < end && !split; ++i) {
        split = BSNavmeshMath_DistanceFromLine(path.steps[i].position, a.position, b.position) >= tolerance;
      }
      if (split) {
        PathingLocation location;
        NiPoint3 offset = direction * scale;
        BSTArray_Add_BSPathingNodeGenerator(out, BSPathingLocation_ctor_BSFastNavmeshEdgeLocation(&location, path.steps[end - 1]),
                      offset);
        start = end - 1;
        end = start + 2;
      } else {
        ++end;
      }
    }
  }
  return valid;
}
}   // namespace ns_GenerateLocationsAndTangents

// @f4 0x142558ae0
namespace ns_GenerateFloatingLocationsAndTangents {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
};
struct __declspec(align(16)) AlignedPoint {
  float x, y, z;
  AlignedPoint(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct BSNavmeshTriangle {
  unsigned short vertices[3], neighbors[3];
  float height;
  unsigned flags;
  signed char traversalFlags;
};
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned i) const {
    const T *entry = static_cast<T *>(data);
    return entry[i];
  }
};
struct BSNavmesh {
  virtual ~BSNavmesh();
  unsigned references;
  PathArray<NiPoint3> vertices;
  PathArray<BSNavmeshTriangle> triangles;
};
struct NavLocation {
  BSNavmesh *mesh;
  unsigned short triangle;
  __declspec(align(8)) int edge;
  __declspec(align(8)) NiPoint3 position;
  const BSNavmeshTriangle *face() const {
    return mesh ? &mesh->triangles[triangle] : 0;
  }
};
struct PathSequence {
  void *owner;
  PathArray<NavLocation> steps;
};
struct PathingLocation {
  NiPoint3 position;
  void *meshInfo, *meshes, *cell;
  unsigned short triangle, flags;
};
struct Waypoints;
extern float BSNavmeshMath_DistanceFromLine(const AlignedPoint &, const AlignedPoint &,
                           const AlignedPoint &);
extern PathingLocation *BSPathingLocation_ctor_BSFastNavmeshEdgeLocation(PathingLocation *, const NavLocation &);
extern void BSTArray_Add_BSPathingNodeGenerator(Waypoints *, PathingLocation *, const NiPoint3 &);

bool GenerateFloatingLocationsAndTangents_BSPathingNodeGenerator(const PathSequence &path, Waypoints *out,
                   const NiPoint3 &direction, float tolerance, float scale) {
  bool valid = path.steps.size > 2;
  if (valid) {
    unsigned start = 0, end = 2;
    while (end < path.steps.size) {
      bool split = false;
      const NavLocation &a = path.steps[start], &b = path.steps[end];
      const BSNavmeshTriangle *first = a.face(), *last = b.face();
      float startHeight = first ? first->height : FLT_MAX;
      float endHeight = last ? last->height : FLT_MAX;
      float height = startHeight > endHeight ? startHeight : endHeight;
      for (unsigned i = start + 1; i < end && !split; ++i) {
        const NavLocation &mid = path.steps[i];
        const BSNavmeshTriangle *face = mid.face();
        split =
            BSNavmeshMath_DistanceFromLine(mid.position, a.position, b.position) >= tolerance ||
            (face && height > face->height);
      }
      if (split) {
        PathingLocation location;
        NiPoint3 offset = direction * scale;
        BSTArray_Add_BSPathingNodeGenerator(out, BSPathingLocation_ctor_BSFastNavmeshEdgeLocation(&location, path.steps[end - 1]),
                      offset);
        start = end - 1;
        end = start + 2;
      } else {
        ++end;
      }
    }
  }
  return valid;
}
}   // namespace ns_GenerateFloatingLocationsAndTangents

// @f4 0x142558de0
namespace ns_BSTArray_Add_BSPathingNodeGenerator {
struct Tag {};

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
    float m0;
    float m4;
    float m8;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern "C" int BSTArrayBase_AddUninitialized(void*, void*, int, int);
extern "C" void* BSPathingLocation_ctor_BSPathingLocation(void*, void*);
extern "C" void* BSPathingLocation_dtor(void*);
extern "C" void* BSPathingNode_ctor_BSPathingLocation_NiPoint3(void*, void*, void*);

int BSTArray_Add_BSPathingNodeGenerator(Object* apArg1, void* apArg2, Object2* apArg3, Tag)
{
    StackObj30 tmp;
    unsigned char tmp2[48];
    StackObj20 tmp3;
    int value = apArg1->m10;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    unsigned int result = BSTArrayBase_AddUninitialized(&apArg1->m18, &tmp, value, 0x48);
    tmp.m0 = BSTArrayBase_IAllocatorFunctor_vftable;
    void* value8 = apArg3;
    if (result != -1)
    {
        float value3 = apArg3->m4;
        tmp3.m0 = apArg3->m0;
        float value4 = apArg3->m8;
        tmp3.m4 = value3;
        tmp3.m8 = value4;
        void* result2 = BSPathingLocation_ctor_BSPathingLocation(tmp2, apArg2);
        void* entry = (uint8_t*)apArg1->m8 + (uint64_t)result * 72;
        if (entry != 0)
        {
            BSPathingNode_ctor_BSPathingLocation_NiPoint3(entry, result2, &tmp3);
        }
        BSPathingLocation_dtor(result2);
        value8 = result2;
    }
    BSPathingLocation_dtor(apArg2);
    return result;
}
}   // namespace ns_BSTArray_Add_BSPathingNodeGenerator

// @f4 0x1425598f0
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSFastNavmeshEdgeLocation {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& rhs)
        : pNavMesh(rhs.pNavMesh), usTriangle(rhs.usTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdge;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned, unsigned, P);
};

template<> template<>
// src: PC_PDB_2019 0x1425598f0
void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::ConstructItems<const BSFastNavmeshEdgeLocation&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFastNavmeshEdgeLocation& aP0) {
    BSFastNavmeshEdgeLocation* next = static_cast<BSFastNavmeshEdgeLocation*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshEdgeLocation(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSFastNavmeshEdgeLocation

// @f4 0x142559a70
namespace ns_BSTArray_ConstructItems_BSPathingNodeGenerator {
struct Elem
{
    char data[0x48];
};

struct Source;
struct Extra;

void BSPathingNode_ctor_BSPathingLocation_NiPoint3(Elem* element, Source* source, Extra* extra);
void BSPathingLocation_dtor(Source* source);

struct Container
{
    char pad[8];
    Elem* elements;   // 0x08

    void BSTArray_ConstructItems_BSPathingNodeGenerator(uint32_t index, uint32_t count, Source* source, Extra* extra);
};

void Container::BSTArray_ConstructItems_BSPathingNodeGenerator(uint32_t index, uint32_t count, Source* source, Extra* extra)
{
    Elem* p = &elements[index];
    if (count != 0)
    {
        uint64_t i = count;
        do
        {
            if (p)
                BSPathingNode_ctor_BSPathingLocation_NiPoint3(p, source, extra);
            ++p;
            --i;
        } while (i != 0);
    }
    BSPathingLocation_dtor(source);
}
}   // namespace ns_BSTArray_ConstructItems_BSPathingNodeGenerator

// @f4 0x142559c40
namespace ns_GenerateNodesForArc_BSPathingNodeGenerator_2 {
// src: PC_PDB_2019 (layout)
struct AngleSinCos
{
    float fCos;     // 00
    float fSin;     // 04
};

// src: PC_PDB_2019 (enum key)
enum ANGLE_DIRECTION
{
};

// src: PC_PDB_2019 (layout); GetAngleLength 0x1424d5350
struct AngleSinCosArc
{
    float GetAngleLength() const;

    AngleSinCos Start;          // 00
    AngleSinCos End;            // 08
    ANGLE_DIRECTION Dir;        // 10
};

// src: PC_PDB_2019 (layout)
struct Sphere
{
    NiPoint3 Center;    // 00
    float fRadius;      // 0c
};

// src: PC_PDB_2019 (layout up to the sphere; the edge handle, cost factor and avoid node are not used here)
struct BSPathSmootherPOV
{
    int eType;              // 00
    Sphere SphereData;      // 04
};

// src: PC_PDB_2019 (class key, 0x28 bytes; its members are not read here)
struct BSFastNavmeshEdgeLocation
{
    uint64_t uiData[5];
};

// src: PC_PDB_2019 (layout)
struct GenerateNodeForArcParameters
{
    float fMinThresholdAngle;   // 00
    float fMinThresholdRadius;  // 04
    float fMaxThresholdAngle;   // 08
    float fStepAngle;           // 0c
};

// src: PC_PDB_2019 (anonymous-namespace NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor>; its operator() is 0x14255a570)
class NodeAndTangentFunctor
{
public:
    bool NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call(const AngleSinCos& arAngle, ANGLE_DIRECTION aeDir, const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arLocation) const;
};

// src: PC_PDB_2019 anonymous-namespace FindArcMidPoint and IterateOverArc<NodeAndTangentFunctor<...> > (addresses only: the
// anonymous namespace names cannot be spelled here)
bool FindArcMidPoint_BSPathingNodeGenerator(const BSPathSmootherPOV& arPOV, const AngleSinCosArc& arArc, const BSFastNavmeshEdgeLocation& arEntryLocation, AngleSinCos& arMidPointAngle, BSFastNavmeshEdgeLocation& arMidPointLocation);
bool IterateOverArc_NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor(NodeAndTangentFunctor& arFunctor, const BSPathSmootherPOV& arPOV, const AngleSinCosArc& arArc, const BSFastNavmeshEdgeLocation& arEntryLocation, const BSFastNavmeshEdgeLocation& arExitLocation, float afStepAngle);

// src: PC_PDB_2019 0x142559c40 (anonymous-namespace GenerateNodesForArc<NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor> >)
bool GenerateNodesForArc_BSPathingNodeGenerator_2(const AngleSinCosArc& arArc, const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arEntryLocation,
                   const BSFastNavmeshEdgeLocation& arExitLocation, const GenerateNodeForArcParameters& arParameters,
                   NodeAndTangentFunctor& arNodeAndTangentFunctor)
{
    const float fAngleLength = arArc.GetAngleLength();
    bool bResult;
    // Q14: the radius test spelled !(threshold >= radius) gives the game's comiss threshold, radius / jb
    if ((fAngleLength > arParameters.fMinThresholdAngle && !(arParameters.fMinThresholdRadius >= arPOV.SphereData.fRadius))
        || fAngleLength > arParameters.fMaxThresholdAngle)
    {
        bResult = IterateOverArc_NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor(arNodeAndTangentFunctor, arPOV, arArc, arEntryLocation, arExitLocation, arParameters.fStepAngle);
    }
    else
    {
        AngleSinCos midPointAngle;
        BSFastNavmeshEdgeLocation midPointLocation;
        bResult = FindArcMidPoint_BSPathingNodeGenerator(arPOV, arArc, arEntryLocation, midPointAngle, midPointLocation);
        if (bResult)
            arNodeAndTangentFunctor.NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call(midPointAngle, arArc.Dir, arPOV, midPointLocation);
    }
    return bResult;
}
}   // namespace ns_GenerateNodesForArc_BSPathingNodeGenerator_2

// @f4 0x142559d20
namespace ns_GenerateNodesForSegment_PathSmootherAddNodeForLargeZDeltaFunctor {
struct BSFastNavmeshEdgeHandle {
    uint64_t navmesh;
    uint64_t edgeData;
    uint64_t extraData;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
    uint32_t pad24;
};

class FindMatchingEdgeFunctorUseHandles {
};

struct BSPathingNode;

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
};

template <class T, class Allocator = BSScrapArrayAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    bool Insert(uint32_t index, const T& item);
};

class PathSmootherAddNodeForLargeZDeltaFunctor {
public:
    BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator> Intersections;
    const BSFastNavmeshEdgeLocation& rStart;
    const BSFastNavmeshEdgeLocation& rEnd;
    const NiPoint3& rUnitDelta;
    float fActorRadius;
    bool bCanFloat;
    float fMaxDistanceFromNavmesh;
    BSTArray<BSPathingNode, BSScrapArrayAllocator>& rOutNodes;
};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& exitLoc, const NiPoint3& entryPos)
        : exitLocation(&exitLoc), entryPosition(&entryPos) {}

    template <class FindFunctor, class AddFunctor>
    bool Cast(FindFunctor& findFunctor, AddFunctor& addFunctor, BSFastNavmeshEdgeLocation& ignoreLoc);

    const BSFastNavmeshEdgeLocation* exitLocation;
    const NiPoint3* entryPosition;
};

bool GenerateLocationsAndTangents_BSPathingNodeGenerator(
    const BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>& intersections,
    BSTArray<BSPathingNode, BSScrapArrayAllocator>& outNodes,
    const NiPoint3& unitDelta,
    float maxDistanceFromNavmesh,
    float actorRadius);

bool GenerateFloatingLocationsAndTangents_BSPathingNodeGenerator(
    const BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>& intersections,
    BSTArray<BSPathingNode, BSScrapArrayAllocator>& outNodes,
    const NiPoint3& unitDelta,
    float maxDistanceFromNavmesh,
    float actorRadius);

bool GenerateNodesForSegment_PathSmootherAddNodeForLargeZDeltaFunctor(
    const BSFastNavmeshEdgeLocation& arExitLocation,
    const BSFastNavmeshEdgeLocation& arEntryLocation,
    PathSmootherAddNodeForLargeZDeltaFunctor& arAddNodeFunctor)
{
    FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
    BSNavmeshRaycast rayCast(arExitLocation, arEntryLocation.Location);
    BSFastNavmeshEdgeLocation ignoreLoc;
    rayCast.Cast(findMatchingEdgeFunctor, arAddNodeFunctor, ignoreLoc);

    bool hasIntersections = arAddNodeFunctor.Intersections.size != 0;
    if (hasIntersections) {
        arAddNodeFunctor.Intersections.Insert(0, arAddNodeFunctor.rStart);
        arAddNodeFunctor.Intersections.Add(arAddNodeFunctor.rEnd);
        if (arAddNodeFunctor.bCanFloat) {
            hasIntersections = GenerateFloatingLocationsAndTangents_BSPathingNodeGenerator(
                arAddNodeFunctor.Intersections,
                arAddNodeFunctor.rOutNodes,
                arAddNodeFunctor.rUnitDelta,
                arAddNodeFunctor.fMaxDistanceFromNavmesh,
                arAddNodeFunctor.fActorRadius);
        } else {
            hasIntersections = GenerateLocationsAndTangents_BSPathingNodeGenerator(
                arAddNodeFunctor.Intersections,
                arAddNodeFunctor.rOutNodes,
                arAddNodeFunctor.rUnitDelta,
                arAddNodeFunctor.fMaxDistanceFromNavmesh,
                arAddNodeFunctor.fActorRadius);
        }
    }
    return hasIntersections;
}
}   // namespace ns_GenerateNodesForSegment_PathSmootherAddNodeForLargeZDeltaFunctor

// @f4 0x142559db0
namespace ns_GenerateNodesForSegment_PathSmootherAddNodeForWaterPath {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18;
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    void* m30;
    float m38;
    float m3c;
    uint8_t pad40[0x10];
    void* m50;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern "C" void* GenerateLocationsAndTangents_BSPathingNodeGenerator(void*, void*, void*, float, float);
extern "C" void* BSNavmeshRaycast_Cast_BSPathingNodeGenerator(void*, void*, void*, void*);
extern "C" void* BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(void*, void*);
extern "C" void* BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Insert(void*, int, void*);

void GenerateNodesForSegment_PathSmootherAddNodeForWaterPath(void* apArg1, Object* apArg2, Object2* apArg3)
{
    StackObj30 tmp;
    unsigned char tmp2[48];
    __int64 tmp3;
    tmp.m0 = apArg1;
    tmp.m8 = &apArg2->m18;
    BSNavmeshRaycast_Cast_BSPathingNodeGenerator(&tmp, &tmp3, apArg3, tmp2);
    bool notEmpty = apArg3->m18 != 0;
    if (notEmpty & notEmpty)
    {
        BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Insert(apArg3, 0, apArg3->m20);
        BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(apArg3, apArg3->m28);
        GenerateLocationsAndTangents_BSPathingNodeGenerator(apArg3, apArg3->m50, apArg3->m30, apArg3->m3c, apArg3->m38);
    }
}
}   // namespace ns_GenerateNodesForSegment_PathSmootherAddNodeForWaterPath

// @f4 0x14255a170
namespace ns_IterateOverArc_NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor {
// src: PC_PDB_2019 0x14255a170
enum ANGLE_DIRECTION
{
    COUNTERCLOCKWISE,
    CLOCKWISE
};

struct AngleSinCos
{
    float cosAngle;
    float sinAngle;

    AngleSinCos(float cosine, float sine) : cosAngle(cosine), sinAngle(sine) {}

    AngleSinCos(const AngleSinCos& other) : cosAngle(other.cosAngle), sinAngle(other.sinAngle) {}

    AngleSinCos& operator=(const AngleSinCos& other)
    {
        cosAngle = other.cosAngle;
        sinAngle = other.sinAngle;
        return *this;
    }

    AngleSinCos() {}

    AngleSinCos operator+(const AngleSinCos& step) const
    {
        AngleSinCos result;
        result.cosAngle = cosAngle * step.cosAngle - sinAngle * step.sinAngle;
        result.sinAngle = cosAngle * step.sinAngle + sinAngle * step.cosAngle;
        return result;
    }

    void Advance(const AngleSinCos& step)
    {
        const float oldCosine = cosAngle;
        cosAngle = cosAngle * step.cosAngle - sinAngle * step.sinAngle;
        sinAngle = oldCosine * step.sinAngle + sinAngle * step.cosAngle;
    }

    void Rotate(const AngleSinCos& step)
    {
        const float originalCosine = cosAngle;
        cosAngle = cosAngle * step.cosAngle - sinAngle * step.sinAngle;
        sinAngle *= step.cosAngle;
        sinAngle += originalCosine * step.sinAngle;
    }
};

struct AngleSinCosArc
{
    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;


    AngleSinCosArc(const AngleSinCos& start, const AngleSinCos& end, ANGLE_DIRECTION direction)
        : Start(start), End(end), Dir(direction)
    {
    }

    float GetAngleLength() const;
};

// src: reasoned names for the edge handle and its position
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct BSFastNavmeshEdgeHandle
{
    const void* navmesh;
    unsigned short triangleIndex;
    __declspec(align(8)) unsigned int edgeIndex;

    BSFastNavmeshEdgeHandle() {}

    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other)
        : navmesh(other.navmesh), triangleIndex(other.triangleIndex), edgeIndex(other.edgeIndex)
    {
    }

    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& other)
    {
        navmesh = other.navmesh;
        triangleIndex = other.triangleIndex;
        edgeIndex = other.edgeIndex;
        return *this;
    }
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;
};

struct Sphere
{
    NiPoint3 center;
    float radius;
};

// src: PC_PDB_2019 0x14255a170
struct BSPathSmootherPOV
{
    enum POV_TYPE : int;

    POV_TYPE eType;
    Sphere SphereData;
    BSFastNavmeshEdgeHandle EdgeHandle;
    float fCostFactor;
    BSPathSmootherPOV* pAvoidNode;
};

namespace BSPathSmootherRayCast
{
bool SimpleCheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation& location,
                                 const Sphere& sphere, const AngleSinCosArc& arc,
                                 BSFastNavmeshEdgeLocation& result);
}

namespace
{
struct WaterNodeAndTangentModifyFunctor;

template <class ModifyFunctor>
struct NodeAndTangentFunctor;
}

typedef NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor> WaterNodeAndTangentFunctor;
void NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call(WaterNodeAndTangentFunctor& functor, const AngleSinCos& angle,
                   ANGLE_DIRECTION direction, const BSPathSmootherPOV& pov,
                   const BSFastNavmeshEdgeLocation& location);

namespace
{
// src: PC_PDB_2019 0x14255a170
template <class Functor>
bool IterateOverArc(Functor& arFunctor, const BSPathSmootherPOV& arPOV,
                    const AngleSinCosArc& arArc,
                    const BSFastNavmeshEdgeLocation& arEntryLocation,
                    const BSFastNavmeshEdgeLocation& arExitLocation, float afStepAngle)
{
    bool success = true;
    NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call(arFunctor, arArc.Start, arArc.Dir, arPOV, arEntryLocation);
    float angleLength = arArc.GetAngleLength();
    if (angleLength > afStepAngle)
    {
        unsigned int stepCount = static_cast<unsigned int>(angleLength / afStepAngle);
        float stepAngle = arArc.Dir == COUNTERCLOCKWISE
                              ? angleLength / static_cast<float>(stepCount + 1)
                              : -(angleLength / static_cast<float>(stepCount + 1));
        float cosine = cosf(stepAngle);
        AngleSinCos step(cosine, sinf(stepAngle));
        BSFastNavmeshEdgeLocation currentLocation = arEntryLocation;
        AngleSinCosArc currentArc(arArc.Start, arArc.Start + step, arArc.Dir);
        for (unsigned int index = 0; index < stepCount && success; ++index)
        {
            BSFastNavmeshEdgeLocation newNodeLocation;
            success = BSPathSmootherRayCast::SimpleCheckArcAgainstNavMesh(
                currentLocation, arPOV.SphereData, currentArc, newNodeLocation);
            if (success)
            {
                NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call(arFunctor, currentArc.End, arArc.Dir, arPOV, newNodeLocation);
                currentArc.Start.Rotate(step);
                currentLocation = newNodeLocation;
            }
            currentArc.End.Advance(step);
        }
    }
    if (success)
        NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call(arFunctor, arArc.End, arArc.Dir, arPOV, arExitLocation);
    return success;
}

template bool IterateOverArc(WaterNodeAndTangentFunctor&, const BSPathSmootherPOV&,
                             const AngleSinCosArc&, const BSFastNavmeshEdgeLocation&,
                             const BSFastNavmeshEdgeLocation&, float);
}
}   // namespace ns_IterateOverArc_NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor

// @f4 0x14255a450
namespace ns_PathSmootherAddNodeForWaterPath_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void PathSmootherAddNodeForWaterPath_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::PathSmootherAddNodeForWaterPath_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_PathSmootherAddNodeForWaterPath_dtor

// @f4 0x14255a570
namespace ns_NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call {
extern "C" const float NiPoint3_ZERO_z;

struct BSFastNavmeshEdgeHandle
{
    const void* pNavmesh;
    uint16_t usTriangleIndex;
    __declspec(align(8)) uint32_t uiEdgeIndex;

    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arHandle)
        : pNavmesh(arHandle.pNavmesh), usTriangleIndex(arHandle.usTriangleIndex),
          uiEdgeIndex(arHandle.uiEdgeIndex)
    {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& arLocation)
        : BSFastNavmeshEdgeHandle(arLocation)
    {
        Location.x = arLocation.Location.x;
        Location.y = arLocation.Location.y;
        Location.z = arLocation.Location.z;
    }
};

struct BSPathSmootherPOV
{
    enum POV_TYPE { SpherePOV };

    POV_TYPE eType;
    struct Sphere
    {
        NiPoint3 Center;
        float fRadius;
    } SphereData;
    BSFastNavmeshEdgeHandle EdgeHandle;
    float fCostFactor;
    BSPathSmootherPOV* pAvoidNode;
};

struct AngleSinCos
{
    float fCos;
    float fSin;
};

enum ANGLE_DIRECTION
{
    COUNTERCLOCKWISE,
    CLOCKWISE
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSFastNavmeshEdgeLocation& arLocation);
    BSPathingLocation(const BSPathingLocation& arLocation);

private:
    uint64_t storage[6];
};

class BSPathingNode
{
public:
    ~BSPathingNode();

private:
    uint64_t storage[9];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class First, class Second>
    unsigned int Add(First first, Second second);

    unsigned int GetSize() const { return this->size; }

    T& operator[](unsigned int index)
    {
        return static_cast<T*>(this->data)[index];
    }

    T& Last()
    {
        const unsigned int count = this->size;
        T* pItems = static_cast<T*>(this->data);
        return pItems[count - 1];
    }

    void RemoveLast()
    {
        (*this)[GetSize() - 1].~T();
        --this->size;
    }
};

namespace
{
    struct WaterNodeAndTangentModifyFunctor
    {
        bool operator()(BSPathingNode& arNode) const;
    };

    template <class T>
    struct NodeAndTangentFunctor
    {
        bool operator()(const AngleSinCos& arAngle, ANGLE_DIRECTION aeDir,
                        const BSPathSmootherPOV& arPOV,
                        const BSFastNavmeshEdgeLocation& arLocation) const;

        BSTArray<BSPathingNode, BSScrapArrayAllocator>* pNodes;
        const T* pModify;
    };

    struct Tangent
    {
        const NiPoint3& vector;

        operator NiPoint3() const
        {
            NiPoint3 point = { vector.x, vector.y, vector.z };
            return point;
        }
    };

    // src: PC_PDB_2019 0x14255a570
    template <>
    bool NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor>::operator()(
        const AngleSinCos& arAngle, ANGLE_DIRECTION aeDir,
        const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arLocation) const
    {
        BSFastNavmeshEdgeLocation newNodeLocation = arLocation;
        NiPoint3 tangent;
        tangent.z = NiPoint3_ZERO_z;
        tangent.x = arAngle.fSin;
        tangent.y = arAngle.fCos;
        if (aeDir == COUNTERCLOCKWISE)
            tangent.x = -tangent.x;
        else
            tangent.y = -tangent.y;

        const float scale = arPOV.SphereData.fRadius * 3.0f;
        tangent.x *= scale;
        tangent.y *= scale;
        tangent.z *= scale;

        const Tangent scaled = { tangent };
        pNodes->Add<BSPathingLocation, NiPoint3>(BSPathingLocation(newNodeLocation), scaled);
        const bool result = (*pModify)(pNodes->Last());
        if (!result)
            pNodes->RemoveLast();
        return result;
    }
}
}   // namespace ns_NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call

// @f4 0x14255a7c0
namespace ns_GroundPathPathingNodeGenerator_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathingNodeGenerator, vtable slot 0 is its scalar deleting destructor)
class IPathingNodeGenerator
{
public:
	virtual ~IPathingNodeGenerator() {}

	void* GroundPathPathingNodeGenerator_scalar_deleting_dtor(unsigned int flags);
};

void* IPathingNodeGenerator::GroundPathPathingNodeGenerator_scalar_deleting_dtor(unsigned int flags)
{
	this->IPathingNodeGenerator::~IPathingNodeGenerator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_GroundPathPathingNodeGenerator_scalar_deleting_dtor

// @f4 0x14255a810
namespace ns_GroundPathRayValidator_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISmoothingRayValidator, vtable slot 0 is its scalar deleting destructor)
class ISmoothingRayValidator
{
public:
	virtual ~ISmoothingRayValidator() {}

	void* GroundPathRayValidator_scalar_deleting_dtor(unsigned int flags);
};

void* ISmoothingRayValidator::GroundPathRayValidator_scalar_deleting_dtor(unsigned int flags)
{
	this->ISmoothingRayValidator::~ISmoothingRayValidator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_GroundPathRayValidator_scalar_deleting_dtor

// @f4 0x14255a860
namespace ns_IPathingNodeGenerator_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathingNodeGenerator, vtable slot 0 is its scalar deleting destructor)
class IPathingNodeGenerator
{
public:
	virtual ~IPathingNodeGenerator() {}

	void* IPathingNodeGenerator_scalar_deleting_dtor(unsigned int flags);
};

void* IPathingNodeGenerator::IPathingNodeGenerator_scalar_deleting_dtor(unsigned int flags)
{
	this->IPathingNodeGenerator::~IPathingNodeGenerator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IPathingNodeGenerator_scalar_deleting_dtor

// @f4 0x14255a8b0
namespace ns_ISmoothingRayValidator_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISmoothingRayValidator, vtable slot 0 is its scalar deleting destructor)
class ISmoothingRayValidator
{
public:
	virtual ~ISmoothingRayValidator() {}

	void* ISmoothingRayValidator_scalar_deleting_dtor(unsigned int flags);
};

void* ISmoothingRayValidator::ISmoothingRayValidator_scalar_deleting_dtor(unsigned int flags)
{
	this->ISmoothingRayValidator::~ISmoothingRayValidator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_ISmoothingRayValidator_scalar_deleting_dtor

// @f4 0x14255a900
namespace ns_WaterPathPathingNodeGenerator_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathingNodeGenerator, vtable slot 0 is its scalar deleting destructor)
class IPathingNodeGenerator
{
public:
	virtual ~IPathingNodeGenerator() {}

	void* WaterPathPathingNodeGenerator_scalar_deleting_dtor(unsigned int flags);
};

void* IPathingNodeGenerator::WaterPathPathingNodeGenerator_scalar_deleting_dtor(unsigned int flags)
{
	this->IPathingNodeGenerator::~IPathingNodeGenerator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_WaterPathPathingNodeGenerator_scalar_deleting_dtor

// @f4 0x14255a950
namespace ns_WaterPathRayValidator_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISmoothingRayValidator, vtable slot 0 is its scalar deleting destructor)
class ISmoothingRayValidator
{
public:
	virtual ~ISmoothingRayValidator() {}

	void* WaterPathRayValidator_scalar_deleting_dtor(unsigned int flags);
};

void* ISmoothingRayValidator::WaterPathRayValidator_scalar_deleting_dtor(unsigned int flags)
{
	this->ISmoothingRayValidator::~ISmoothingRayValidator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_WaterPathRayValidator_scalar_deleting_dtor

// @f4 0x14255a9a0
namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add {
class BSNavmesh;
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other) : BSFastNavmeshTriHandle(other), iEdgeIndex(other.iEdgeIndex) {}
};
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& other) : BSFastNavmeshEdgeHandle(other), Location(other.Location) {}
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    unsigned int Add(const T& aValue);
private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};
// src: PC_PDB_2019 0x14255a9a0
template <>
unsigned int BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Add(const BSFastNavmeshEdgeLocation& aValue)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSFastNavmeshEdgeLocation));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<const BSFastNavmeshEdgeLocation&>(uiIndex, 1, aValue);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add

// @f4 0x14255aa30
namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Insert {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    uint8_t pada[0x6];
    int m10; // +0x10
    uint8_t pad14[0x4];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    uint8_t pada[0x6];
    int m10; // +0x10
    uint8_t pad14[0x4];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
unsigned char BSTArrayBase_InsertUninitialized(void*, void*, void*, int, int, int);

int BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Insert(Object* apArg1, int apArg2, Object2* apArg3)
{
    StackObj30 tmp;
    int value = apArg1->m10;
    void* value2 = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    unsigned char result = BSTArrayBase_InsertUninitialized(&apArg1->m18, &tmp, value2, value, apArg2, 0x28);
    if (result != 0 && ((uint8_t*)apArg1->m8 + (((unsigned __int64)(unsigned int)apArg2) * 5) * 8) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m8 + (((unsigned __int64)(unsigned int)apArg2) * 5) * 8);
        sub->m0 = apArg3->m0;
        sub->m8 = apArg3->m8;
        sub->m10 = apArg3->m10;
        sub->m18 = apArg3->m18;
        sub->m1c = apArg3->m1c;
        sub->m20 = apArg3->m20;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Insert

// @f4 0x14255aae0
namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_RemoveLast {
void BSPathingNode_dtor(void* item);  // destroys one 0x48-byte item

struct Item {
    char bytes[0x48];
};

struct Array {
    void* unused0;
    Item* data;
    void* unused10;
    uint32_t count;
};

// Removes the last 0x48-byte item of the array: destroys it with BSPathingNode_dtor, then lowers the count.
void BSTArray_BSPathingNode_BSScrapArrayAllocator_RemoveLast(Array* array)
{
    BSPathingNode_dtor(&array->data[array->count - 1]);
    --array->count;
}
}   // namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_RemoveLast

// @f4 0x142b3fff0
namespace ns_init_DEG_15_BSPathingNodeGenerator {
extern float DEG_1_BSPathingNodeGenerator;
extern float real_41700000;
extern float DEG_15_BSPathingNodeGenerator;

void init_DEG_15_BSPathingNodeGenerator()
{
	DEG_15_BSPathingNodeGenerator = real_41700000 * DEG_1_BSPathingNodeGenerator;
}
}   // namespace ns_init_DEG_15_BSPathingNodeGenerator

// @f4 0x142b40010
namespace ns_init_DEG_1_BSPathingNodeGenerator {
extern float DEG_TO_RAD_BSPathingNodeGenerator;
extern float DEG_1_BSPathingNodeGenerator;

void init_DEG_1_BSPathingNodeGenerator()
{
    DEG_1_BSPathingNodeGenerator = DEG_TO_RAD_BSPathingNodeGenerator;
}
}   // namespace ns_init_DEG_1_BSPathingNodeGenerator

// @f4 0x142b40030
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingNodeGenerator {
extern float DEG_15_BSPathingNodeGenerator;
extern float fMaxAngleToConsiderForwardC_BSPathingNodeGenerator;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingNodeGenerator()
{
    fMaxAngleToConsiderForwardC_BSPathingNodeGenerator = DEG_15_BSPathingNodeGenerator;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingNodeGenerator

// @f4 0x142b400c0
namespace ns_init_Movement_Constants_fSmallAngleS_BSPathingNodeGenerator {
extern float DEG_1_BSPathingNodeGenerator;
extern float fSmallAngleS_BSPathingNodeGenerator;

void init_Movement_Constants_fSmallAngleS_BSPathingNodeGenerator()
{
    fSmallAngleS_BSPathingNodeGenerator = DEG_1_BSPathingNodeGenerator;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSPathingNodeGenerator

// @f4 0x142b400e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPathingNodeGenerator {
extern float DEG_1_BSPathingNodeGenerator;
extern float fSmallAngleSpeedS_BSPathingNodeGenerator;

void init_Movement_Constants_fSmallAngleSpeedS_BSPathingNodeGenerator()
{
    fSmallAngleSpeedS_BSPathingNodeGenerator = DEG_1_BSPathingNodeGenerator;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPathingNodeGenerator

// @f4 0x142b40170
namespace ns_init_fmaxThresholdAngleC {
extern float DEG_TO_RAD_BSPathingNodeGenerator;
extern float fmaxThresholdAngleC;

// Derives one global setting from another at startup.
void init_fmaxThresholdAngleC()
{
    fmaxThresholdAngleC = DEG_TO_RAD_BSPathingNodeGenerator * 120.0f;
}
}   // namespace ns_init_fmaxThresholdAngleC

// @f4 0x142b40190
namespace ns_init_fminThresholdAngleC {
extern float DEG_TO_RAD_BSPathingNodeGenerator;
extern float fminThresholdAngleC;

// Derives one global setting from another at startup.
void init_fminThresholdAngleC()
{
    fminThresholdAngleC = DEG_TO_RAD_BSPathingNodeGenerator * 20.0f;
}
}   // namespace ns_init_fminThresholdAngleC

// @f4 0x142b401b0
namespace ns_init_fstepAngleC {
extern float DEG_TO_RAD_BSPathingNodeGenerator;
extern float fstepAngleC;

// Derives one global setting from another at startup.
void init_fstepAngleC()
{
    fstepAngleC = DEG_TO_RAD_BSPathingNodeGenerator * 60.0f;
}
}   // namespace ns_init_fstepAngleC

// @f4 0x142c03f00
namespace ns_atexit_fMaxDistanceFromNavmeshMultSC {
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
extern void* fMaxDistanceFromNavmeshMultSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxDistanceFromNavmeshMult:Pathfinding" (the key of the setting at fMaxDistanceFromNavmeshMultSC)
void DestroyINISetting_fMaxDistanceFromNavmeshMult_Pathfinding()
{
	fMaxDistanceFromNavmeshMultSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxDistanceFromNavmeshMultSC));
	Setting_dtor(&fMaxDistanceFromNavmeshMultSC);
}
}   // namespace ns_atexit_fMaxDistanceFromNavmeshMultSC

// @f4 0x142c03f40
namespace ns_atexit_fSmoothingStepHeight {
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
extern void* fSmoothingStepHeight_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSmoothingStepHeight:Pathfinding" (the key of the setting at fSmoothingStepHeight_2)
void DestroyINISetting_fSmoothingStepHeight_Pathfinding()
{
	fSmoothingStepHeight_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSmoothingStepHeight_2));
	Setting_dtor(&fSmoothingStepHeight_2);
}
}   // namespace ns_atexit_fSmoothingStepHeight
