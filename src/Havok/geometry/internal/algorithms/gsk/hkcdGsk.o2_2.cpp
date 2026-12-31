// Functions of Havok/geometry/internal/algorithms/gsk/hkcdGsk in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141515e70  Havok/geometry/internal/algorithms/gsk/hkcdGskImpl.inl:335
namespace ns_hkcdGskBase_process_point_edge_1 {
class hkcdGskBase
{
protected:
    template <int Sign>
    static int process_point_edge(hkVector4f* __restrict point, hkVector4f* __restrict vertices, int vertexCount,
                                  hkVector4f* __restrict direction);
};

// src: PC_PDB_2019 0x141515e70
template <>
int hkcdGskBase::process_point_edge<1>(hkVector4f* __restrict vertexA, hkVector4f* __restrict vertexB, int,
                                       hkVector4f* __restrict support)
{
    const hkVector4f end = vertexB[1];
    const hkVector4f origin = *vertexA;
    const hkVector4f start = vertexB[0];
    hkVector4f edge;
    edge.setSub(end, start);
    hkVector4f fromPointToEnd;
    fromPointToEnd.setSub(end, origin);
    hkVector4f fromPointToStart;
    fromPointToStart.setSub(start, origin);
    const hkSimdFloat32 adot = fromPointToEnd.dot<3>(edge);
    const hkSimdFloat32 bdot = fromPointToStart.dot<3>(edge);
    int count;

    if ((bdot * adot).isLessZero()) {
        const hkSimdFloat32 edgeLen2 = edge.lengthSquared<3>();
        hkVector4f fromStart;
        fromStart.setMul(fromPointToStart, adot);
        hkVector4f fromEnd;
        fromEnd.setMul(fromPointToEnd, bdot);
        hkVector4f difference;
        difference.setSub(fromStart, fromEnd);
        hkVector4f c;
        c.setCross(edge, difference);
        hkSimdFloat32 invLengthSquared;
        invLengthSquared.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(edgeLen2);
        hkVector4f normal;
        normal.setCross(edge, c);
        support->setMul(normal, invLengthSquared);
        count = 2;
    } else {
        hkVector4f newVertexB;
        newVertexB.setSelect(adot.lessEqualZero(), end, start);
        vertexB[0] = newVertexB;
        support->setSub(origin, newVertexB);
        count = 1;
    }
    return count;
}
}   // namespace ns_hkcdGskBase_process_point_edge_1

// @f4 0x141515fa0  Havok/geometry/internal/algorithms/gsk/hkcdGskImpl.inl:335
namespace ns_hkcdGskBase_process_point_edge_1_2 {
class hkcdGskBase {
protected:
    template <int Direction>
    static int process_point_edge(hkVector4f* __restrict point,
                                  hkVector4f* __restrict edge, int numVertices,
                                  hkVector4f* __restrict closest);
};

// src: PC_PDB_2019 0x141515fa0
template <>
int hkcdGskBase::process_point_edge<-1>(hkVector4f* __restrict vertexA,
                                      hkVector4f* __restrict vertexB, int,
                                      hkVector4f* __restrict support)
{
    const hkVector4f end = vertexB[1];
    const hkVector4f start = vertexB[0];
    hkVector4f direction;
    direction.setSub(end, start);
    hkVector4f toEnd;
    toEnd.setSub(end, vertexA[0]);
    hkVector4f toStart;
    toStart.setSub(start, vertexA[0]);
    const hkSimdFloat32 adot = toEnd.dot<3>(direction);
    const hkSimdFloat32 bdot = toStart.dot<3>(direction);

    int result;
    if ((adot * bdot).isLessZero()) {
        const hkSimdFloat32 edgeLen2 = direction.lengthSquared<3>();
        toEnd.mul(bdot);
        toStart.mul(adot);
        toStart.sub(toEnd);
        hkVector4f c;
        c.setCross(direction, toStart);
        hkSimdFloat32 inverseLengthSquared;
        inverseLengthSquared.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(edgeLen2);
        support->setCross(c, direction);
        support->mul(inverseLengthSquared);
        result = 2;
    } else {
        hkVector4f newVertexB;
        newVertexB.setSelect(adot.lessEqualZero(), end, start);
        hkVector4f distance;
        distance.setSub(newVertexB, vertexA[0]);
        *support = distance;
        vertexB[0] = newVertexB;
        result = 1;
    }
    return result;
}
}   // namespace ns_hkcdGskBase_process_point_edge_1_2
