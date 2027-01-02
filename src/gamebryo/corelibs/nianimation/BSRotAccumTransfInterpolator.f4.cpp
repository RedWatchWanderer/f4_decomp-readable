// Functions of gamebryo/corelibs/nianimation/BSRotAccumTransfInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include <new>
#include "NiPointer.h"
#include "shared/NiQuaternion.h"
#include "types/NiCloningProcess.h"
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

// @f4 0x141c49400  gamebryo/corelibs/nianimation/BSRotAccumTransfInterpolator.cpp:120

// Sets the thread's memory context for the allocations made while it is in scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};


class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    long m_uiRefCount;
};


class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
};


extern const NiQuaternion NiQuaternion_IDENTITY;   // NiQuaternion::IDENTITY

// the transform data a NiTransformInterpolator starts from (named as in the shared symbol map)
struct NiRefData;

class NiTransformInterpolator : public NiObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiObject* CreateClone(NiCloningProcess&);
    NiTransformInterpolator(NiRefData* apData);
    void CopyMembers(NiTransformInterpolator* apDest, NiCloningProcess& arCloning);
    char cUnk10[0x38];
};

class BSRotAccumTransfInterpolator : public NiTransformInterpolator
{
public:
    BSRotAccumTransfInterpolator() : NiTransformInterpolator(0), m_kRotation(NiQuaternion_IDENTITY) {}
    virtual const NiRTTI* GetRTTI() const;
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    void CopyMembers(BSRotAccumTransfInterpolator* apDest, NiCloningProcess& arCloning)
    {
        NiTransformInterpolator::CopyMembers(apDest, arCloning);
        apDest->m_kRotation = m_kRotation;
    }
    NiQuaternion m_kRotation;
};

// src: PC_PDB_2019 0x141c49400
NiObject* BSRotAccumTransfInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContextScope kContext(0x74);
    BSRotAccumTransfInterpolator* pkObject = new BSRotAccumTransfInterpolator;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}
