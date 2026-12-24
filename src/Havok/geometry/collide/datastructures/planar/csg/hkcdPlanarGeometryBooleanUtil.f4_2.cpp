// Functions of Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fe9820
namespace ns_hkcdPlanarGeometryBooleanUtil_setOperatorsForInPlaceMerge {
// Reference-counted object the CSG boolean utilities merge.
class hkcdPlanarCsgOperand : public hkReferencedObject   // src: PDB 1.10.155
{
};

struct hkcdPlanarGeometry;   // src: PDB 1.10.155

struct hkcdPlanarGeometryBooleanUtil   // src: PDB 1.10.155
{
    struct BooleanState   // src: PDB 1.10.155
    {
    };

    static BooleanState* setOperatorsForInPlaceMerge(hkcdPlanarCsgOperand* inputOutputOperand, hkcdPlanarGeometry& commonGeom);
};

class hkcdConvexCellsTree3D;
class hkcdConvexCellsTree2D;

// Working state of an in-place CSG merge: the operand to merge, the two convex
// cell trees of the common part and the merged result.
struct hkcdBspBooleanImpl : hkcdPlanarGeometryBooleanUtil::BooleanState   // src: PDB 1.10.155
{
    __forceinline hkcdBspBooleanImpl()
        : m_operandToMerge(nullptr)
        , m_regions(nullptr)
        , m_regions2d(nullptr)
    {
        m_result[0] = nullptr;
        m_result[1] = nullptr;
    }

    // The state is allocated from the thread's heap router.
    static void* operator new(hk_size_t nbytes)
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->heap().blockAlloc(static_cast<int>(nbytes));
    }

    hkRefPtr<hkcdPlanarCsgOperand const> m_operandToMerge;   // 0x00
    hkcdConvexCellsTree3D* m_regions;                        // 0x08
    hkcdConvexCellsTree2D* m_regions2d;                      // 0x10
    bool m_swapInputTrees;                                   // 0x18
    hkRefPtr<hkcdPlanarCsgOperand> m_result[2];              // 0x20
};

struct hkcdPlanarGeometry   // src: PDB 1.10.155
{
    char m_data[0x30];
};

void hkcdBspBooleanImpl_setOperatorsForInPlaceMerge(hkcdBspBooleanImpl* state, hkcdPlanarCsgOperand* inputOutputOperand, hkcdPlanarGeometry& commonGeom);

// Allocates the merge state for an in-place boolean, hands it the operands and
// returns it.
// src: PC_PDB_2019 0x141fe9820
hkcdPlanarGeometryBooleanUtil::BooleanState* hkcdPlanarGeometryBooleanUtil::setOperatorsForInPlaceMerge(
    hkcdPlanarCsgOperand* inputOutputOperand, hkcdPlanarGeometry& commonGeom)
{
    hkcdBspBooleanImpl* state = new hkcdBspBooleanImpl;
    hkcdBspBooleanImpl_setOperatorsForInPlaceMerge(state, inputOutputOperand, commonGeom);
    return state;
}
}   // namespace ns_hkcdPlanarGeometryBooleanUtil_setOperatorsForInPlaceMerge

// @f4 0x141fe9960
namespace ns_hkcdPlanarGeometryBooleanUtil_compute {
class hkcdConvexCellsCollection;
class hkcdConvexCellsTree2D;
class hkcdConvexCellsTree3D;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;

namespace hkcdPlanarGeometryPrimitives
{
template <class Collection>
class CollectionManager;
}

using hkcdPlanarGeometryPrimitives::CollectionManager;

class hkcdPlanarSolid : public hkReferencedObject
{
public:
    bool isValid() const { return m_rootNodeId.isValid(); }

private:
    struct NodeStorage;
    struct NodeIdDiscriminant;
    typedef hkHandle<hkUint32, 0xffffffff, NodeIdDiscriminant> NodeId;

    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
    hkRefPtr<NodeStorage> m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    NodeId m_rootNodeId;
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    const hkcdPlanarSolid* getSolid() const { return m_solid; }

private:
    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
};

class hkcdPlanarGeometryBooleanUtil
{
public:
    enum Operation
    {
        OP_UNION,
        OP_INTERSECTION,
        OP_DIFFERENCE
    };

    static void compute(const hkcdPlanarCsgOperand* operandA, Operation operation, const hkcdPlanarCsgOperand* operandB,
                        hkRefPtr<const hkcdPlanarCsgOperand>* result, hkRefPtr<const hkcdPlanarCsgOperand>* dualResult,
                        bool buildCellConnectivity, bool reuseCollections,
                        CollectionManager<hkcdPlanarGeometryPolygonCollection>* polygonManager,
                        CollectionManager<hkcdConvexCellsCollection>* cellManager);
};

class hkcdBspBooleanImpl
{
public:
    hkcdBspBooleanImpl() : m_inPlaceTree3D(0), m_inPlaceTree2D(0) {}
    ~hkcdBspBooleanImpl();

    void setOperands(const hkcdPlanarCsgOperand* operandA, const hkcdPlanarCsgOperand* operandB, int resultMask,
                     hkcdPlanarGeometryBooleanUtil::Operation operation, bool buildCellConnectivity,
                     CollectionManager<hkcdPlanarGeometryPolygonCollection>* polygonManager,
                     CollectionManager<hkcdConvexCellsCollection>* cellManager);
    void merge(hkcdPlanarGeometryBooleanUtil::Operation operation, bool wantResult, bool wantDualResult,
               bool simplifyFromBoundaries);

    hkRefPtr<const hkcdPlanarCsgOperand> m_operand;
    hkcdConvexCellsTree3D* m_inPlaceTree3D;
    hkcdConvexCellsTree2D* m_inPlaceTree2D;
    bool m_swappedOperands;
    hkRefPtr<hkcdPlanarCsgOperand> m_results[2];
};

// src: shared symbol map
void hkcdPlanarGeometryBooleanUtil::compute(const hkcdPlanarCsgOperand* operandA, Operation operation,
                                           const hkcdPlanarCsgOperand* operandB,
                                           hkRefPtr<const hkcdPlanarCsgOperand>* result,
                                           hkRefPtr<const hkcdPlanarCsgOperand>* dualResult, bool buildCellConnectivity,
                                           bool reuseCollections,
                                           CollectionManager<hkcdPlanarGeometryPolygonCollection>* polygonManager,
                                           CollectionManager<hkcdConvexCellsCollection>* cellManager)
{
    bool wantResult = result != nullptr;
    bool wantDualResult = dualResult != nullptr;
    int resultIndex = 0;
    if (operation == OP_DIFFERENCE)
    {
        hkMath::swap(wantResult, wantDualResult);
        resultIndex = 1;
        operation = OP_INTERSECTION;
    }

    const bool validA = operandA && operandA->getSolid() && operandA->getSolid()->isValid();
    const bool validB = operandB && operandB->getSolid() && operandB->getSolid()->isValid();
    if (validA && validB)
    {
        const int resultMask = (result ? 1 << resultIndex : 0) | (dualResult ? 1 << (1 - resultIndex) : 0);
        hkcdBspBooleanImpl bsp;
        bsp.setOperands(operandA, operandB, resultMask, operation, buildCellConnectivity,
                        reuseCollections ? polygonManager : nullptr, reuseCollections ? cellManager : nullptr);
        bsp.merge(operation, wantResult, wantDualResult, !reuseCollections);
        if (result)
        {
            *result = bsp.m_results[resultIndex].val();
        }
        if (dualResult)
        {
            *dualResult = (bsp.m_results + 1 - resultIndex)->val();
        }
    }
    else if (result)
    {
        const hkcdPlanarCsgOperand* fallback = nullptr;
        if (operation != OP_INTERSECTION)
        {
            fallback = operandA ? operandA : operandB;
        }
        *result = fallback;
    }
}
}   // namespace ns_hkcdPlanarGeometryBooleanUtil_compute
