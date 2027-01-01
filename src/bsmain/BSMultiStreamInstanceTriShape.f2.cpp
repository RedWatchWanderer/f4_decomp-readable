// Functions of bsmain/BSMultiStreamInstanceTriShape in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiTransform.h"
#include <string.h>
#include "types/NiCamera.h"

// @f4 0x141cc45a0  bsmain/BSMultiStreamInstanceTriShape.cpp:598
namespace ns_BSMultiStreamInstanceTriShape_OnVisible {
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

struct NiPlane {
    NiPoint3 m_kNormal;
    float m_fConstant;
};

struct NiFrustumPlanesExtra {
    uint32_t field_0;
    uint32_t field_4;
};

struct NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    uint32_t m_uiActivePlanes;
    uint32_t m_uiBasePlaneStates;
    NiFrustumPlanesExtra m_Pad;
};

struct NiMatrix3 {
    float m_pEntry[3][4];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct NiCamera {
    uint8_t field_00[0x70];
    NiTransform m_kWorld;
};

struct NiCullingProcess {
    uint8_t field_00[0x18];
    NiCamera* m_pkCamera;
    uint8_t field_20[0x1c];
    NiFrustumPlanes m_kPlanes;
};

struct BSMultiStreamInstanceTriShape_InstanceGroup {
    virtual void vfunc_00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void QType();
    virtual void QMultiBoundRadius();
    virtual void vfunc_2a();
    virtual void vfunc_2b();
    virtual bool IsVisible(NiFrustumPlanes& planes);

    uint8_t field_08[0x48];
    bool bVisible;
    bool bHidden;
};

struct BSMultiStreamInstanceTriShape {
    uint8_t field_00[0x170];
    BSTArrayHeapAllocator instanceAllocator;
    BSTArrayBase instanceArray;
    uint8_t field_184[0xc];
    float fMaxFar;
};

NiPlane* NiPlane_ctor_NiPoint3(NiPlane* plane, const NiPoint3& normal, const NiPoint3& point);
void BSGeometry_OnVisible(BSMultiStreamInstanceTriShape* shape, NiCullingProcess* process);

// Tests every instance against the culling planes, with the far plane pulled in to the view distance when one is
// set, and reports the shape as visible when any instance passed.
void BSMultiStreamInstanceTriShape_OnVisible(BSMultiStreamInstanceTriShape* shape, NiCullingProcess& arCuller)
{
    NiFrustumPlanes planes = arCuller.m_kPlanes;
    float viewDistance = shape->fMaxFar;
    if (viewDistance != 0.0f) {
        const NiTransform& xform = arCuller.m_pkCamera->m_kWorld;
        NiPoint3 direction(xform.m_Rotate.m_pEntry[0][0], xform.m_Rotate.m_pEntry[0][1], xform.m_Rotate.m_pEntry[0][2]);
        NiPoint3 pt = direction * viewDistance;
        pt += xform.m_Translate;
        NiPoint3 normal = -direction;
        NiPlane farPlane;
        planes.m_akCullingPlanes[1] = *NiPlane_ctor_NiPoint3(&farPlane, normal, pt);
    }

    uint32_t uinumVisible = 0;
    for (uint32_t i = 0; i < shape->instanceArray.size; ++i) {
        BSMultiStreamInstanceTriShape_InstanceGroup* pgroup = static_cast<BSMultiStreamInstanceTriShape_InstanceGroup**>(shape->instanceAllocator.data)[i];
        if (pgroup) {
            if (!pgroup->bHidden) {
                uint32_t activePlanes = planes.m_uiActivePlanes;
                bool bvisible = pgroup->IsVisible(planes);
                pgroup->bVisible = bvisible;
                planes.m_uiActivePlanes = activePlanes;
                uinumVisible += bvisible;
            } else {
                pgroup->bVisible = false;
            }
        }
    }
    if (uinumVisible != 0) {
        BSGeometry_OnVisible(shape, &arCuller);
    }
}
}   // namespace ns_BSMultiStreamInstanceTriShape_OnVisible

// @f4 0x141cc4870  bsmain/BSMultiStreamInstanceTriShape.cpp:555
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSMultiStreamInstanceTriShape_CullGroups {
// src: PDB functions_linked ?CullGroups@BSMultiStreamInstanceTriShape@@QEBA_NPEBUXMFLOAT4@DirectX@@PEBVNiCamera@@@Z in BSMain/BSMultiStreamInstanceTriShape.obj (params apPlanes, apCamera; local planes)
// src: PDB classes facts (mathisto) for BSMultiStreamInstanceTriShape/InstanceGroup/BSMultiBoundAABB/NiAVObject offsets; verified sibling donor donors/141cc45a0.cpp for BSTArray split layout, NiTransform at camera+0x70 and the direction/point/normal far-plane form; shared NiPoint3/NiTransform headers for the vector operators
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace DirectX {
struct XMFLOAT4 {
    float x;
    float y;
    float z;
    float w;
};
struct __declspec(align(16)) XMFLOAT4A : XMFLOAT4 {
};
}


class BSMultiBoundAABB {
public:
    bool WithinPlanes(const DirectX::XMFLOAT4A* apPlanes) const;

    uint8_t field_00[64];
};

class BSMultiStreamInstanceTriShape {
public:
    struct InstanceGroup {
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        uint32_t uiNumTriangles;
        uint32_t uiInstanceCount;
        bool bVisible;
        bool bHidden;
    };

    bool CullGroups(const DirectX::XMFLOAT4* apPlanes, const NiCamera* apCamera) const;

    uint8_t field_00[0x170];
    BSTArrayHeapAllocator instanceAllocator;
    BSTArrayBase instanceArray;
    uint8_t field_184[0xc];
    float fMaxFar;
};

bool BSMultiStreamInstanceTriShape::CullGroups(const DirectX::XMFLOAT4* apPlanes, const NiCamera* apCamera) const
{
    DirectX::XMFLOAT4A planes[6];
    memcpy_s(planes, sizeof(planes), apPlanes, sizeof(planes));
    if (fMaxFar != 0.0f) {
        const NiTransform& kWorld = apCamera->m_kWorld;
        NiPoint3 direction;
        direction.x = kWorld.m_Rotate.m_pEntry[0].v.x;
        direction.y = kWorld.m_Rotate.m_pEntry[0].v.y;
        direction.z = kWorld.m_Rotate.m_pEntry[0].v.z;
        NiPoint3 point = direction * fMaxFar;
        point += kWorld.m_Translate;
        NiPoint3 normal = -direction;
        planes[1].x = normal.x;
        planes[1].y = normal.y;
        planes[1].z = normal.z;
        planes[1].w = point * normal;
    }

    uint32_t uinumVisible = 0;
    for (uint32_t i = 0; i < instanceArray.size; ++i) {
        InstanceGroup* pGroup = static_cast<InstanceGroup**>(instanceAllocator.data)[i];
        if (pGroup) {
            if (!pGroup->bHidden) {
                bool bVisible = pGroup->Bound.WithinPlanes(planes);
                pGroup->bVisible = bVisible;
                uinumVisible += bVisible;
            } else {
                pGroup->bVisible = false;
            }
        }
    }

    return uinumVisible != 0;
}
}   // namespace ns_BSMultiStreamInstanceTriShape_CullGroups
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
