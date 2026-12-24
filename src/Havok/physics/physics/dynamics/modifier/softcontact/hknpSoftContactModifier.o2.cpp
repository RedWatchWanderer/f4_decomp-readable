// Functions of Havok/physics/physics/dynamics/modifier/softcontact/hknpSoftContactModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x14177f810
namespace ns_hknpSoftContactModifier_postContactJacobianSetup {
namespace hknpContactSolverType { enum Enum { }; }
struct hknpContactJacobian;

namespace hknpContactJacobianUtil
{
void __cdecl scaleEffectiveMass(hknpContactSolverType::Enum type, hknpContactJacobian* jac, float factor);
void __cdecl scalePenetrations(hknpContactSolverType::Enum type, hknpContactJacobian* jac, float factor);
}

struct hknpSimulationThreadContext
{
    char pad0[64];
    hknpContactSolverType::Enum m_contactSolverType;
    char padRest[992 - 68];
};
struct hknpSolverInfo { char pad[320]; };
struct hknpCdBodyBase { char pad[48]; };
struct hknpManifold { char pad[256]; };

// Only the cache bytes this hook inspects are declared.
struct hknpManifoldCollisionCache
{
    char pad0[11];
    unsigned char m_numContactPoints;
    char pad1[12];
    unsigned int m_contactPointData;
    char padRest[80 - 36];
};

struct hknpSoftContactModifier
{
    // src: PC_PDB_2019 0x14177f810
    virtual void postContactJacobianSetup(
        hknpSimulationThreadContext const& tl,
        hknpSolverInfo const& solverInfo,
        hknpCdBodyBase const& cdBodyA,
        hknpCdBodyBase const& cdBodyB,
        hknpManifoldCollisionCache const* cache,
        hknpManifold const* manifold,
        hknpContactJacobian* jac,
        int mxJacIdx);
};

void hknpSoftContactModifier::postContactJacobianSetup(
    hknpSimulationThreadContext const& tl,
    hknpSolverInfo const& solverInfo,
    hknpCdBodyBase const& cdBodyA,
    hknpCdBodyBase const& cdBodyB,
    hknpManifoldCollisionCache const* cache,
    hknpManifold const* manifold,
    hknpContactJacobian* jac,
    int mxJacIdx)
{
    float const* factors = 0;
    if (*(unsigned char const*)((char const*)cache + 0x15) & 4)
    {
        int idx = ((cache->m_contactPointData >> 8) & 0xf)
                + cache->m_numContactPoints * 4;
        factors = (float const*)((char const*)cache + (idx << 2));
    }
    hknpContactJacobianUtil::scaleEffectiveMass(tl.m_contactSolverType, jac, factors[2]);
    hknpContactJacobianUtil::scalePenetrations(tl.m_contactSolverType, jac, factors[1]);
}
}   // namespace ns_hknpSoftContactModifier_postContactJacobianSetup
