// Functions of bsmain/BSPSysSubTexModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "MemoryManager.h"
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

// @f4 0x141cfda20  bsmain/BSPSysSubTexModifier.cpp:99
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kSubTex = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    virtual void DeleteThis();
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
    virtual NiObject* CreateClone(NiCloningProcess&);
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiCloningProcess;

class NiPSysModifier : public NiObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    void CopyMembers(NiPSysModifier* clone, NiCloningProcess& kCloning);

protected:
    __declspec(nothrow) NiPSysModifier();

    unsigned char m_padding[0x30 - 0x10];
};

class BSPSysSubTexModifier : public NiPSysModifier
{
public:
    __declspec(nothrow) BSPSysSubTexModifier() {}

    virtual const NiRTTI* GetRTTI() const;
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    float fStartFrame;
    float fStartFrameFudge;
    float fEndFrame;
    float fLoopStartFrame;
    float fLoopStartFrameFudge;
    float fFrameCount;
    float fFrameCountFudge;
};

// src: PC_PDB_2019 0x141cfda20
NiObject* BSPSysSubTexModifier::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kSubTex);
    BSPSysSubTexModifier* pkObject = new BSPSysSubTexModifier;
    NiPSysModifier::CopyMembers(pkObject, kCloning);
    pkObject->fStartFrame = fStartFrame;
    pkObject->fStartFrameFudge = fStartFrameFudge;
    pkObject->fEndFrame = fEndFrame;
    pkObject->fLoopStartFrame = fLoopStartFrame;
    pkObject->fLoopStartFrameFudge = fLoopStartFrameFudge;
    pkObject->fFrameCount = fFrameCount;
    pkObject->fFrameCountFudge = fFrameCountFudge;
    return pkObject;
}
