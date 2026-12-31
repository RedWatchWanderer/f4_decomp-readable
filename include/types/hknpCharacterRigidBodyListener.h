// hknpCharacterRigidBodyListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpCharacterRigidBody;

class hknpSolverData;
class hknpCharacterRigidBodyListener : public hkReferencedObject
{
public:
    virtual ~hknpCharacterRigidBodyListener();
    virtual unsigned int filterContactPoint(hknpCharacterRigidBody *, void *);   // hknpCharacterRigidBody::ContactPointInfo &
    virtual void onPostCollide(hknpCharacterRigidBody *, hknpSolverData &, void *);   // hkArray<hknpCharacterRigidBody::ContactPointInfo,hkContainerHeapAllocator> &
    virtual void onPostSolve(hknpCharacterRigidBody *);
};   // 0x10
