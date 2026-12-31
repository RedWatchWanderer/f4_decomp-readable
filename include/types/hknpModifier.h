// hknpModifier: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class hkVector4f;
struct hknpAabbQuery;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpCollisionCache;
struct hknpManifold;
struct hknpManifoldCollisionCache;
class hknpModifierSharedData;
struct hknpMotionId;
struct hknpShapeQueryInfo;
class hknpSimulationThreadContext;
struct hknpSolverInfo;
struct hknpStreamContactJacobian;
class hkpSolverResults;

class hknpModifier
{
public:
    virtual ~hknpModifier();
    virtual int getEnabledFunctions();
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, void *);   // hknpModifier::ManifoldCreatedCallbackInput *
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpManifold *);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpManifoldCollisionCache *, int);
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext &, const hknpSolverInfo &, const hknpCdBodyBase &, const hknpCdBodyBase &, const hknpManifoldCollisionCache *, const hknpManifold *, int *, int);
    virtual void postContactJacobianReused(const hknpSimulationThreadContext &, const hknpSolverInfo &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpManifoldCollisionCache *, hknpStreamContactJacobian *);
    virtual void postContactSolve(const hknpSimulationThreadContext &, void *, const hkVector4f &, float);   // const hknpModifier::ContactSolverCallbackInput &
    virtual void postContactImpulseClipped(const hknpSimulationThreadContext &, void *, const float &, const float &);   // const hknpModifier::ContactSolverCallbackInput &
    virtual void postConstraintExport(const hknpSimulationThreadContext &, void *, hkpSolverResults *);   // const hknpModifier::ConstraintSolverCallbackInput &
    virtual int postCompositeQueryAabb(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpShapeQueryInfo &, unsigned int *, int, int);
    virtual void modifyMotionGravity(const hknpSimulationThreadContext &, const hknpMotionId, hkVector4f &);
    virtual void cacheDeactivatedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBodyBase &, const hknpCdBodyBase &, const hknpCollisionCache *);
    virtual void cacheReactivatedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBodyBase &, const hknpCdBodyBase &, const hknpCollisionCache *);
};
