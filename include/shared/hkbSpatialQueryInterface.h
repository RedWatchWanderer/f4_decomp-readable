#pragma once
#include "f4_common.h"
#include "shared/hkaRaycastInterface.h"

class hkVector4f;
class hkbSpatialQueryInterface : public hkaRaycastInterface
{
public:
    virtual void getNearbyRigidBodies(const hkVector4f &, float, unsigned int, void *) const;   // hkArray<hkReferencedObject *,hkContainerHeapAllocator> &
    virtual void lock();
    virtual void unlock();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void markForRead() const;
    void unmarkForRead() const;
};
