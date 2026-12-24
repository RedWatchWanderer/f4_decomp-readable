// Functions of gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"

// @f4 0x141c60ab0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPSysHavokUpdateModifier_Initialize {
#define NIPOINT3_SPECIAL_MEMBERS

class NiRTTI;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiCloningProcess;
class NiStream;
class NiNode;
class NiPSysData;
class NiParticleSystem;
class NiColorA;
class NiQuaternion;
class NiTimeController;
class NiCollisionObject;
class NiExtraDataContainer;

template<class T> class NiPointer
{
public:
    T* m_pObject;
};

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }
    NiPoint4 m_pEntry[3];
};

class NiTransform { public: NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
class __declspec(align(16)) NiBound { public: NiPoint3 m_kCenter; float m_fRadius; };

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class NiParticleInfo
{
public:
    NiPoint3 velocity;  // name is a guess: passed on as the linear velocity
    float uiUnknown0C;  // meaning unknown
    float uiUnknown10;  // meaning unknown
    float uiUnknown14;  // meaning unknown
    unsigned short uiUnknown18; // meaning unknown
    unsigned short uiUnknown1A; // meaning unknown
    unsigned short uiUnknown1C;   // meaning unknown
    unsigned short uiUnknown1E;   // meaning unknown
};

class NiParticlesData : public NiObject
{
public:
    bool uiUnknown10; // meaning unknown
    unsigned short uiUnknown12; // meaning unknown
    unsigned short uiUnknown14; // meaning unknown
    NiBound uiUnknown18; // meaning unknown
    NiQuaternion* uiUnknown30; // meaning unknown
    void* uiUnknown38; // meaning unknown
    void* uiUnknown40; // meaning unknown
    void* uiUnknown48; // meaning unknown
    void* uiUnknown50; // meaning unknown
    float* uiUnknown58; // meaning unknown
    NiPoint3* rotationAxes; // name is a guess: scaled by m_pfRotationSpeeds into the angular velocity
    NiColorA* uiUnknown68; // meaning unknown
    unsigned char* uiUnknown70; // meaning unknown
    unsigned int uiUnknown78; // meaning unknown
    float uiUnknown7C; // meaning unknown
    float uiUnknown80; // meaning unknown
    float uiUnknown84; // meaning unknown
    float uiUnknown88; // meaning unknown
    unsigned short uiUnknown8C; // meaning unknown
};

class NiPSysData : public NiParticlesData
{
public:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
};

class NiMeshPSysData : public NiPSysData
{
public:
    NiPointer<NiNode> m_spParticleMeshes;
};

class NiPSysModifier : public NiObject
{
public:
    virtual bool Update(float, NiPSysData*, NiPoint3*, NiPoint3*, NiColorA*);
    virtual void Initialize(NiPSysData*, unsigned short, NiPoint3*);
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiPSysRotationModifier : public NiPSysModifier {};

class NiPSysMeshUpdateModifier : public NiPSysModifier
{
public:
    virtual void Initialize(NiPSysData*, unsigned short, NiPoint3*);
    NiTObjectArray<NiPointer<NiAVObject> > m_kMeshes;
};

class BSPSysHavokUpdateModifier : public NiPSysMeshUpdateModifier
{
public:
    class ICollisionObjectHandler
    {
    public:
        virtual void UnknownVirtual00();
        virtual void UnknownVirtual08(NiAVObject*, const NiPoint3&, const NiPoint3&);
    };
    ICollisionObjectHandler* pCollisionObjectHandler;
    NiPointer<NiPSysRotationModifier> spRotationModifier;
    virtual void Initialize(NiPSysData*, unsigned short, NiPoint3*);
};

extern NiMatrix3 NiMatrix3_IDENTITY;
extern NiPoint3 NiPoint3_ZERO_2;

// src: PC_PDB_2019 0x141c60ab0
void BSPSysHavokUpdateModifier::Initialize(NiPSysData* apData, unsigned short ausNewParticle, NiPoint3* apVerts)
{
    NiPSysMeshUpdateModifier::Initialize(apData, ausNewParticle, apVerts);
    NiAVObject* mesh = static_cast<NiMeshPSysData*>(apData)->m_spParticleMeshes.m_pObject->m_kChildren.m_pBase[ausNewParticle].m_pObject;
    const NiPoint3& velocity = apData->m_pkParticleInfo[ausNewParticle].velocity;
    mesh->m_kLocal.m_Translate = apVerts[ausNewParticle];
    mesh->m_kLocal.m_Rotate = NiMatrix3_IDENTITY;
    NiPoint3 linearVelocity;
    linearVelocity.x = velocity.x;
    linearVelocity.y = velocity.y;
    linearVelocity.z = velocity.z;
    if (spRotationModifier.m_pObject)
        spRotationModifier.m_pObject->Initialize(apData, ausNewParticle, apVerts);
    NiPoint3 angularVelocity;
    if (apData->rotationAxes && apData->m_pfRotationSpeeds)
    {
        const NiPoint3& axis = apData->rotationAxes[ausNewParticle];
        float speed = apData->m_pfRotationSpeeds[ausNewParticle];
        angularVelocity = NiPoint3(speed * axis.x, speed * axis.y, speed * axis.z);
    }
    else
    {
        angularVelocity.x = NiPoint3_ZERO_2.x;
        angularVelocity.y = NiPoint3_ZERO_2.y;
        angularVelocity.z = NiPoint3_ZERO_2.z;
    }
    if (pCollisionObjectHandler)
        pCollisionObjectHandler->UnknownVirtual08(mesh, linearVelocity, angularVelocity);
}
}   // namespace ns_BSPSysHavokUpdateModifier_Initialize
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
