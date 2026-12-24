// Functions of Havok/common/internal/simplexsolver/hkSimplexSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a8d150
namespace ns_hkSimplexSolverSolve3d {
struct hkSurfaceConstraintInfo // src: reasoned; offsets from this function, other field names guessed
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    hkReal m_staticFriction;
    hkReal m_extraUpStaticFriction;
    hkReal m_extraDownStaticFriction;
    hkReal m_dynamicFriction;
    int m_priority;
};

struct hkSurfaceConstraintInteraction // src: reasoned; offsets from this function, other field names guessed
{
    hkUint8 m_touched;
    hkUint8 m_stopped;
    hkReal m_surfaceTime;
    hkReal m_penaltyDistance;
    int m_status;
};

struct hkSimplexSolverInput // src: reasoned; offsets from this function, other field names guessed
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_maxSurfaceVelocity;
    hkVector4f m_upVector;
    hkReal m_deltaTime;
    hkReal m_minDeltaTime;
    hkSurfaceConstraintInfo* m_constraints;
};

struct hkSimplexSolverOutput // src: reasoned; offsets from this function, other field names guessed
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkReal m_deltaTime;
    hkSurfaceConstraintInteraction* m_planeInteractions;
};

struct hkSupportPlane // src: reasoned; offsets from this function, other field names guessed
{
    int m_index;
    const hkSurfaceConstraintInfo* m_constraint;
    hkSurfaceConstraintInteraction* m_interaction;
};

struct hkSimplexSolverInfo // src: reasoned; offsets from this function, other field names guessed
{
    hkSupportPlane m_supportPlanes[4];
    int m_numSupportPlanes;
    hkVector4f m_currentVelocity;
    hkSimplexSolverInput* m_input;
    hkSimplexSolverOutput* m_output;
};

void hkSimplexSolverSortInfo(hkSimplexSolverInfo& info); // src: PC_PDB_2019 0x141a8c880
// hkSimplexSolverSolve2d (src: PC_PDB_2019 0x141a8cd10); not bound in the shared map
void hkSimplexSolverSolve2d_hkSimplexSolver(hkSimplexSolverInfo& info, const hkSurfaceConstraintInfo& sci0, const hkSurfaceConstraintInfo& sci1, const hkVector4f& velocityIn, hkVector4f& velocityOut);

void hkSimplexSolverSolve3d(hkSimplexSolverInfo& info, const hkSurfaceConstraintInfo& sci0, const hkSurfaceConstraintInfo& sci1, const hkSurfaceConstraintInfo& sci2, hkBool32 allowResort, const hkVector4f& velocityIn, hkVector4f& velocityOut) // src: PC_PDB_2019 0x141a8d150
{
    {
        hkVector4f r[3];
        r[0].setCross(sci1.m_plane, sci2.m_plane);
        r[1].setCross(sci2.m_plane, sci0.m_plane);
        r[2].setCross(sci0.m_plane, sci1.m_plane);

        const hkSimdFloat32 det = sci0.m_plane.dot<3>(r[0]);
        hkSimdFloat32 absDet; absDet.setAbs(det);
        if (!absDet.isLess(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        {
            hkVector4f points;
            points.set(sci0.m_velocity.dot<3>(sci0.m_plane), sci1.m_velocity.dot<3>(sci1.m_plane), sci2.m_velocity.dot<3>(sci2.m_plane), hkSimdFloat32::getConstant<HK_QUADREAL_0>());

            hkVector4f newVelocity;
            newVelocity.setMul(r[0], points.getComponent<0>());
            newVelocity.addMul(r[1], points.getComponent<1>());
            newVelocity.addMul(r[2], points.getComponent<2>());

            hkVector4f detVector; detVector.setAll(det);
            newVelocity.div(detVector);

            hkVector4f absVelocity; absVelocity.setAbs(newVelocity);
            if (!info.m_input->m_maxSurfaceVelocity.less(absVelocity).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>())
            {
                velocityOut = newVelocity;
                return;
            }
        }
    }

    const hkSurfaceConstraintInfo* p0 = &sci0;
    const hkSurfaceConstraintInfo* p1 = &sci1;
    const hkSurfaceConstraintInfo* p2 = &sci2;
    if (allowResort)
    {
        hkSimplexSolverSortInfo(info);
        p0 = info.m_supportPlanes[0].m_constraint;
        p1 = info.m_supportPlanes[1].m_constraint;
        p2 = info.m_supportPlanes[2].m_constraint;
    }

    info.m_output->m_planeInteractions[p0 - info.m_input->m_constraints].m_status = 1;
    info.m_output->m_planeInteractions[p1 - info.m_input->m_constraints].m_status = 1;
    info.m_output->m_planeInteractions[p2 - info.m_input->m_constraints].m_status = 1;

    const int numSupportPlanes = info.m_numSupportPlanes;
    hkSimplexSolverSolve2d_hkSimplexSolver(info, *p0, *p1, velocityIn, velocityOut);
    if (numSupportPlanes == info.m_numSupportPlanes)
    {
        hkSimplexSolverSolve2d_hkSimplexSolver(info, *p0, *p2, velocityOut, velocityOut);
    }
    if (numSupportPlanes == info.m_numSupportPlanes)
    {
        hkSimplexSolverSolve2d_hkSimplexSolver(info, *p1, *p2, velocityOut, velocityOut);
    }
}
}   // namespace ns_hkSimplexSolverSolve3d
