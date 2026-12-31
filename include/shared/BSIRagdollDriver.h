#pragma once
#include "f4_common.h"

class bhkWorld;
class hkAabb;
class hknpBSWorld;
class BSIRagdollDriver
{
public:
    virtual ~BSIRagdollDriver();
    virtual bool HasRagdollImpl() const;
    virtual bool GetWroteTransformToCharacterImpl() const;
    virtual bool AddRagdollToPhysicsWorldImpl();
    virtual bool RemoveRagdollFromPhysicsWorldImpl();
    virtual void SetPhysicsWorldImpl(bhkWorld *);
    virtual void ResetRagdollImpl();
    virtual void InitRagdollImpl();
    virtual void UpdateRagdollConstraintsImpl();
    virtual void ChangeMotionOnAttachmentsImpl(int);
    virtual void RemoveAttachmentsFromWorldImpl();
    virtual void RestoreOriginalMassInRagdollImpl();
    virtual void SetRagdollTargetSyncImpl(bool);
    virtual void EaseInConstraintsImpl(float);
    virtual void SetConstraintsEnabledForUnlockedBonesImpl(bool);
    virtual void UpdateRagdollConstraintStateImpl();
    virtual void GetRagdollPoseAABBImpl(hkAabb &) const;
    virtual void GetRagdollPhysicsWorldImpl(hknpBSWorld *&, bhkWorld *&);
    virtual void RagdollInstanceCreatedImpl(hknpBSWorld *);
    virtual bool IsPhysicsDrivenImpl() const;
    virtual void ReleaseRagdollImpl();
    virtual void SetRagdollInWorldCacheValueImpl(bool);
};
