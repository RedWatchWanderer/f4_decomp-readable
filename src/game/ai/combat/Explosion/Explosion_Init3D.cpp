// src: PC_PDB_2019 0x140fac0c0
// src: fnv_decomp src/fallout/ai/combat/explosion_o2_variant_od_noo2_variant.cpp:1063
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include <float.h>
#include <math.h>
#include "NiObjectNET.h"
#include "types/NiControllerSequence.h"

class NiNode;
class NiSwitchNode;
class BSFadeNode;
class NiCamera;
class bhkWorld;
struct bhkIAddToWorld;


class NiAVObject : public NiObjectNET {
public:
    bool GetBit(uint64_t auiMask) const { return (m_uFlags & auiMask) != 0; }
    static void CopyRow(NiPoint4& dst, const NiPoint4& src) {
        dst.v.x = src.v.x;
        dst.v.y = src.v.y;
        dst.v.z = src.v.z;
        dst.v.w = src.v.w;
    }
    void SetRotate(const NiMatrix3& akRotate) {
        CopyRow(m_kLocal.m_Rotate.m_pEntry[0], akRotate.m_pEntry[0]);
        CopyRow(m_kLocal.m_Rotate.m_pEntry[1], akRotate.m_pEntry[1]);
        CopyRow(m_kLocal.m_Rotate.m_pEntry[2], akRotate.m_pEntry[2]);
    }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    unsigned char pad_00b0[0x58];
    uint64_t m_uFlags;
    unsigned char pad_0110[0x10];
};

class NiNode : public NiAVObject {
public:
    unsigned char pad_0120[0x20];
};

class BSFadeNode : public NiNode {
public:
    void SetRange(float fNear, float fFar);
    unsigned char pad_0140[0x80];
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apObject, const BSFixedString& arName, bool abOnlyVisible, bool abCheckChildren);
};

class NiUpdateData {
public:
    NiUpdateData()
        : fTime(0.0f)
        , pCamera(0)
        , Flags(0)
        , RenderObjects(0)
        , FadeNodeDepth(0)
    {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class bhkWorld {
public:
    static bool UpdatePosition(NiAVObject* apObject, bool abRecurse, bool abUpdateChildren);
    bool AddObjects(NiAVObject* apObject, bool abRecurse, bool abAddCollision, unsigned int auiFlags, bool abAddJoints, const bhkIAddToWorld* apAddToWorld);
};

class TESObjectCELL : public TESForm {
public:
    bool IsDistantFlag() const { return (iFormFlags & 0x2000) != 0; }

    unsigned char pad_0020[0xd0];
    bhkWorld* GetHavokWorld();
};

class NiTimeController : public NiObject {
public:
    static void StartAnimations(NiObjectNET* apObject);

    unsigned short m_uFlags;
    unsigned char pad_0012[0x36];
};


class NiControllerManager : public NiTimeController {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    NiControllerSequence* GetSequenceByName(const BSFixedString& arName);
    void DeactivateAll(float afEaseOutTime);

    unsigned char pad_0048[0x80];
};

void ProcessForwardableRequest(void* apObject, void* apData);

extern BSFixedString FixedStrings_strBlastRadiusNode;
extern BSFixedString FixedStrings_strSpecialIdle_AreaEffect;

bool TESObjectREFR_HasAddonFlags(NiNode* apNode);   // TESObjectREFR::HasAddonFlags
bool TESObjectREFR_AddMasterParticleAddonNodes(NiNode* apNode, bool abForce);   // TESObjectREFR::AddMasterParticleAddonNodes

class Explosion : public TESObjectREFR {
public:

    void Init3D();

    unsigned char pad_0110[0x41c];
    float f3dLifetime;
    unsigned char pad_0530[0xc];
    float fOuterRadius;
    unsigned char pad_0540[0xb4];
    float fScale;
    unsigned char pad_05f8[0x8];
};

void Explosion::Init3D()
{
    NiAVObject* pav = Get3D();
    if (pav)
    {
        if ((!pParentCell || pParentCell->IsDistantFlag()) && pav->GetBit(0x4000))
        {
            BSFadeNode* pfade = pav->IsFadeNode();
            if (pfade)
            {
                pfade->SetRange(FLT_MAX, FLT_MAX);
            }
        }
        NiAVObject* pradiusNode = BSUtilities::GetObjectByName(pav, FixedStrings_strBlastRadiusNode, true, true);
        float scale;
        if (pradiusNode)
        {
            scale = fOuterRadius / pradiusNode->m_kLocal.m_Translate.Length();
        }
        else
        {
            scale = 1.0f;
        }
        pav->m_kLocal.m_fScale = fabsf(scale * fScale);
        pav->m_kLocal.m_Translate = data.Location;
        NiPoint3A angle;
        angle = data.Angle;
        NiMatrix3 rot;
        rot.FromEulerAnglesZXY(angle.z, angle.x, angle.y);
        pav->SetRotate(rot);
        if (pParentCell && pParentCell->GetHavokWorld())
        {
            // Original calls GetHavokWorld() before UpdatePosition as well as AddObjects.
            pParentCell->GetHavokWorld();
            bhkWorld::UpdatePosition(pav, true, true);
            NiUpdateData update;
            ProcessForwardableRequest(pav, &update);
            pParentCell->GetHavokWorld()->AddObjects(pav, true, true, 0, true, 0);
        }
        NiNode* pnode = pav->IsNode();
        if (pnode && TESObjectREFR_HasAddonFlags(pnode))
        {
            TESObjectREFR_AddMasterParticleAddonNodes(pnode, false);
        }
        NiControllerManager* pmanager = NiControllerManager::GetNiControllerManager(pav);
        if (!pmanager)
        {
            pmanager = NiControllerManager::GetNiControllerManager(pnode);
        }
        NiControllerSequence* sequence;
        if (pmanager && (sequence = pmanager->GetSequenceByName(FixedStrings_strSpecialIdle_AreaEffect)) != 0)
        {
            pmanager->DeactivateAll(0.0f);
            sequence->Activate(0, false, 1.0f, 0.0f, 0, false);
            pmanager->m_uFlags |= 8;
            sequence->m_fOffset = -FLT_MAX;
            if (f3dLifetime < sequence->m_fEndKeyTime)
            {
                f3dLifetime = sequence->m_fEndKeyTime;
            }
        }
        else
        {
            NiTimeController::StartAnimations(pav);
        }
    }
}
