// Functions of shared/tesforms/gameplay/BGSTransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x1402e0c80
namespace ns_BGSTransform_ApplyTo3D {
// addr: 0x1402e0c80
// src: public symbol name, PC_PDB_2019 0x1402e0c80

class NiPoint3 { public: float x, y, z; };

struct NiPoint4
{
    NiPoint4& operator=(const NiPoint4& p) { x = p.x; y = p.y; z = p.z; w = p.w; return *this; }
    float x, y, z, w;
};

struct NiMatrix3_1402e0c80 {};

class NiMatrix3 : NiMatrix3_1402e0c80
{
public:
    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);
    NiMatrix3& operator=(const NiMatrix3& mat)
    {
        for (int i = 0; i < 3; i++) m_pEntry[i] = mat.m_pEntry[i];
        return *this;
    }
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct NiUpdateData
{
    float fTime;
    void* pCamera;
    void* pFlags;
    unsigned int uiFlags;
};

class NiAVObject_1402e0c80
{
public:
    char pad00[0x30];
    NiTransform m_kLocal;
};

class NiAVObject : public NiAVObject_1402e0c80
{
public:
};

struct bhkNPCollisionObject_1402e0c80 {};

class bhkNPCollisionObject : bhkNPCollisionObject_1402e0c80
{
public:
    static void ResetSim(NiAVObject* ap3D, bool abReset);
};

class BGSTransform
{
public:
    char pad00[0x20];
    NiPoint3 kPosition;
    NiPoint3 kRotation;
    float fScale;
};

void ProcessForwardableRequest(void* a, void* b);

void BGSTransform_ApplyTo3D(BGSTransform* pThis, NiAVObject* ap3D)
{
    if (!ap3D) return;
    ap3D->m_kLocal.m_Translate = pThis->kPosition;
    NiMatrix3 rot;
    rot.FromEulerAnglesXYZ(pThis->kRotation.x, pThis->kRotation.y, pThis->kRotation.z);
    ap3D->m_kLocal.m_Rotate = rot;
    ap3D->m_kLocal.m_fScale = fabsf(pThis->fScale);
    bhkNPCollisionObject::ResetSim(ap3D, true);
    NiUpdateData UpdateData;
    UpdateData.pCamera = 0;
    UpdateData.pFlags = 0;
    UpdateData.uiFlags = 0;
    UpdateData.fTime = 0.0f;
    ProcessForwardableRequest(ap3D, &UpdateData);
}
}   // namespace ns_BGSTransform_ApplyTo3D
