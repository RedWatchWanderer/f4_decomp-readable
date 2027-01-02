// Functions of bsshader/BSPSysSimpleColorModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "shared/NiColorA.h"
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

// @f4 0x1428c6b10  bsshader/BSPSysSimpleColorModifier.cpp:260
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



class NiPSysModifier : public NiObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    void CopyMembers(NiPSysModifier* clone, NiCloningProcess& kCloning);

protected:
    __declspec(nothrow) NiPSysModifier();

    unsigned char m_padding[0x30 - 0x10];
};

class BSPSysSimpleColorModifier : public NiPSysModifier
{
public:
    __declspec(nothrow) BSPSysSimpleColorModifier()
        : kColor1(), kColor2(), kColor3(),
          fFadeInPct(0), fFadeOutPct(0), fColor1EndPct(0),
          fColor2StartPct(0), fColor2EndPct(0), fColor3StartPct(0),
          bSetupSystem(false) {}

    virtual const NiRTTI* GetRTTI() const;
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSPSysSimpleColorModifier* clone, NiCloningProcess& kCloning);

private:
    NiColorA kColor1;
    NiColorA kColor2;
    NiColorA kColor3;
    float fFadeInPct;
    float fFadeOutPct;
    float fColor1EndPct;
    float fColor2StartPct;
    float fColor2EndPct;
    float fColor3StartPct;
    bool bSetupSystem;
    unsigned char m_padding[7];
};

// src: PC_PDB_2019 0x1428c6b10
NiObject* BSPSysSimpleColorModifier::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kSubTex);
    BSPSysSimpleColorModifier* pkObject = new BSPSysSimpleColorModifier;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}
