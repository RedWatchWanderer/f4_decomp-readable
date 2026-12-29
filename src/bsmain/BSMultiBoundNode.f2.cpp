// Functions of bsmain/BSMultiBoundNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiTObjectArray.h"

// @f4 0x141cd8890
namespace ns_BSMultiBoundNode_OnVisible {
class NiCullingProcess;

class NiFrustumPlanes
{
public:
    uint8_t unk00;
};

class NiObject
{
public:
    virtual ~NiObject();
    uint32_t m_uiRefCount;   // +0x8
};

class NiAVObject : public NiObject
{
public:
    void Cull(NiCullingProcess& kCuller);
    bool GetAppCulled() const { return ((m_uFlags >> 11) & 1) != 0; }

    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags;       // +0x108
    uint64_t uiUserData;
    uint64_t unk118;
};


class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiAVObject*> m_kChildren;   // +0x120
    uint64_t unk138;
};

class BSNiNode : public NiNode
{
};

class NiVisibleArray;
class NiCamera;
class NiCullingProcess
{
public:
    virtual ~NiCullingProcess();

    bool m_bUseVirtualAppend;      // +0x8
    NiVisibleArray* m_pkVisibleSet;          // +0x10
    const NiCamera* m_pkCamera;        // +0x18
    float m_kFrustum[7];           // +0x20
    NiFrustumPlanes m_kPlanes;     // +0x3c
    uint8_t unk3d;
    uint8_t unk3e;
    uint8_t unk3f;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

class BSCullingProcess : public NiCullingProcess
{
public:
    enum BSCPCullingType
    {
        BSCP_CULL_NORMAL,
        BSCP_CULL_ALLPASS,
        BSCP_CULL_ALLFAIL,
        BSCP_CULL_IGNOREMULTIBOUNDS,
        BSCP_CULL_FORCEMULTIBOUNDSNOUPDATE
    };

    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t kRoomSharedMap_pTerminator;
    uint64_t unk140;
    uint64_t kRoomSharedMap_pTable;
    uint64_t pPortalGraphEntry;
    BSCPCullingType kCullMode;     // +0x158
};

class BSMultiBoundShape : public NiObject
{
public:
    enum CullResult
    {
        BS_CULL_UNTESTED,
        BS_CULL_VISIBLE,
        BS_CULL_CULLED
    };

    virtual void DeleteThis(); virtual void GetRTTI(); virtual void v18(); virtual void v20(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape();
    virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight();
    virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary();
    virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void QType();
    virtual void QMultiBoundRadius(); virtual void v150(); virtual void v158();
    virtual bool WithinFrustum(NiFrustumPlanes& kPlanes);   // +0x160

    CullResult kCullResult;  // +0x10
};

class BSMultiBound : public NiObject
{
public:
    uint32_t uiBoundFrameCount;     // +0x10
    BSMultiBoundShape* spShape;     // +0x18
};

class AccumTimeSource
{
public:
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20();
    virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48();
    virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70();
    virtual void v78(); virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void vA0(); virtual void vA8(); virtual void vB0(); virtual void vB8(); virtual void vC0();
    virtual void vC8(); virtual void vD0(); virtual void vD8(); virtual void vE0(); virtual void vE8();
    virtual void vF0(); virtual void vF8(); virtual void v100(); virtual void v108(); virtual void v110();
    virtual void v118(); virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158(); virtual void v160();
    virtual void v168(); virtual void v170(); virtual void v178();
    virtual float GetAccumTime();   // +0x180
};

extern AccumTimeSource* IRendererResourceManager_pInstance;

class BSMultiBoundNode : public BSNiNode
{
public:
    virtual void OnVisible(NiCullingProcess& kCuller);

    BSMultiBound* spMultiBound;                     // +0x140
    BSCullingProcess::BSCPCullingType CullingMode;  // +0x148
    float fLastAccumTime;                           // +0x14c
};

// src: PC_PDB_2019 0x141cd8890
void BSMultiBoundNode::OnVisible(NiCullingProcess& kCuller)
{
    if (m_kChildren.m_usESize == 0)
        return;

    BSCullingProcess& kBSCuller = static_cast<BSCullingProcess&>(kCuller);
    BSCullingProcess::BSCPCullingType eOldMode = kBSCuller.kCullMode;

    if (!GetAppCulled()
        && eOldMode != BSCullingProcess::BSCP_CULL_ALLPASS
        && eOldMode != BSCullingProcess::BSCP_CULL_IGNOREMULTIBOUNDS
        && spMultiBound)
    {
        BSMultiBoundShape* pShape = spMultiBound->spShape;
        int eResult = pShape->kCullResult;
        if (eOldMode == BSCullingProcess::BSCP_CULL_FORCEMULTIBOUNDSNOUPDATE)
        {
            eResult = pShape->WithinFrustum(kCuller.m_kPlanes) ? BSMultiBoundShape::BS_CULL_VISIBLE
                                                                : BSMultiBoundShape::BS_CULL_CULLED;
        }
        else
        {
            float fAccumTime = IRendererResourceManager_pInstance->GetAccumTime();
            if (fAccumTime != fLastAccumTime)
            {
                fLastAccumTime = fAccumTime;
                eResult = BSMultiBoundShape::BS_CULL_UNTESTED;
            }
        }

        switch (eResult)
        {
        case BSMultiBoundShape::BS_CULL_UNTESTED:
            {
                bool bVisible = spMultiBound->spShape->WithinFrustum(kCuller.m_kPlanes);
                spMultiBound->spShape->kCullResult = bVisible ? BSMultiBoundShape::BS_CULL_VISIBLE
                                                              : BSMultiBoundShape::BS_CULL_CULLED;
                if (!bVisible)
                    return;
            }
            break;
        case BSMultiBoundShape::BS_CULL_VISIBLE:
            break;
        default:
            return;
        }
    }

    if (CullingMode == BSCullingProcess::BSCP_CULL_ALLPASS && eOldMode != BSCullingProcess::BSCP_CULL_IGNOREMULTIBOUNDS)
        kBSCuller.kCullMode = BSCullingProcess::BSCP_CULL_ALLPASS;

    for (uint32_t i = 0; i < m_kChildren.m_usSize; ++i)
    {
        NiAVObject* pkChild = m_kChildren.m_pBase[i];
        if (pkChild)
            pkChild->Cull(kCuller);
    }

    kBSCuller.kCullMode = eOldMode;
}
}   // namespace ns_BSMultiBoundNode_OnVisible
