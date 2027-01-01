// Actor::UpdateActor3DPosition: moves the reference's 3D to the actor's position and rotation, re-attaches it to the
// cell's multibounds and drops a stale flag on its fade node. Only the target is defined.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "ActorState.h"
#include "MagicTarget.h"
#include "BSExtraData.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "stddef.h"
#include "NiPointer.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "types/TESObjectCELL.h"

class BSFadeNode;
class PlayerCharacter;
template <class T, template <class> class T1> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// NiPoint4: a row of NiMatrix3. The shared header has the layout; this copy adds the engine's inline Set and assignment,
// which copy the four entries one by one (the game never moves a row as one 16-byte block): with them the implicit
// NiMatrix3 and NiTransform assignments compile to the kept copies 0x140042ab0 and 0x1400acef0, and NiAVObject's
// SetWorldRotate (0x1404a67f0) and SetLocalTransform (0x1401c8e20) to theirs, byte for byte.
// src: PC_PDB_2019 class layout
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;   // 0x0
        float y;   // 0x4
        float z;   // 0x8
        float w;   // 0xc
    };
    union
    {
        NiPoint4Struct v;   // 0x0
        float m_pt[4];      // 0x0
    };

    void Set(float fX, float fY, float fZ, float fW)
    {
        v.x = fX;
        v.y = fY;
        v.z = fZ;
        v.w = fW;
    }

    NiPoint4& operator=(const NiPoint4& kPt)
    {
        Set(kPt.v.x, kPt.v.y, kPt.v.z, kPt.v.w);
        return *this;
    }
};

// NiMatrix3: the shared header's layout (NiPoint4 m_pEntry[3]); its rows are the NiPoint4 above. Only the member this
// function calls is declared.
// src: PC_PDB_2019 class layout
class NiMatrix3
{
public:
    void FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle);   // 0x141b92840

    NiPoint4 m_pEntry[3];   // 0x0
};

// NiAVObject: the scene graph object behind a reference's 3D. Only what this function touches is declared, at its
// offsets: the reference count (NiRefObject), the local transform, the flag unit at 0x108 and the slots it calls.
// src: PC_PDB_2019 class layout
class NiAVObject : public NiRefObject
{
public:
    virtual void unresolved_vfunc_002();   // slot 2 (+0x10): GetRTTI
    virtual void unresolved_vfunc_003();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_004();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_005();   // slot 5 (+0x28)
    virtual BSFadeNode* GetAsBSFadeNode(); // slot 6 (+0x30): BSFadeNode answers with itself (0x140304fa0), NiAVObject with null

    enum
    {
        kUnkFlag14 = 0x4000,         // bit 14: BSFadeNode::ComputeGeomArray raises it (and CopyMembers carries it over)
        kUnkFlag30 = 0x40000000      // bit 30: ShadowSceneNode::UpdateQueuedObjectLightingList raises it; every path that
                                     //   (re)attaches a reference's 3D clears it on the fade node
    };

    unsigned char unk010[0x20];   // 0x10: NiObjectNET's members
    NiMatrix3 m_kLocalRotate;     // 0x30
    NiPoint3 m_kLocalTranslate;   // 0x60
    float m_fLocalScale;          // 0x6c
    NiMatrix3 m_kWorldRotate;     // 0x70
    NiPoint3 m_kWorldTranslate;   // 0xa0
    float m_fWorldScale;          // 0xac
    unsigned char unk0B0[0x58];   // 0xb0: parent, previous world transform, bound, collision object
    unsigned __int64 m_uiFlags;   // 0x108: one 64-bit unit, read and written through a mask

    bool GetFlag(unsigned __int64 auiFlag) const { return (m_uiFlags & auiFlag) != 0; }
    void SetFlag(unsigned __int64 auiFlag, bool abSet)
    {
        if (abSet)
            m_uiFlags |= auiFlag;
        else
            m_uiFlags &= ~auiFlag;
    }
};

class BSFadeNode : public NiAVObject
{
public:
    virtual BSFadeNode* GetAsBSFadeNode();   // slot 6: returns this
};


class PlayerCharacter
{
public:
    bool IsSleepingorResting();   // 0x140e99520
};

extern NiPointer<PlayerCharacter> pPlayer;

BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* apExtraList);   // 0x1400971c0

// TESObjectREFR: a private copy with a virtual table, because this function calls Get3D (slot 140 of the
// game's table 0x142c87ae8). The members are the shared header's, at their offsets.
// src: PC_PDB_2019 class layout

static_assert(offsetof(TESObjectREFR, pParentCell) == 0xb8, "parent cell");
static_assert(offsetof(TESObjectREFR, data.Location) == 0xd0, "position");
static_assert(offsetof(TESObjectREFR, spExtraList) == 0x100, "extra data");
static_assert(sizeof(TESObjectREFR) == 0x110, "actor base");

// Actor: the shared header gives the layout but neither the virtual table nor the two members this function needs.
// The bases are the shared ones, so ActorState's bitfields keep their offsets (ActorState at 0x128).
// src: PC_PDB_2019 class layout

// src: PC_PDB_2019 0x140dbd2f0
void Actor::UpdateActor3DPosition()
{
    NiMatrix3 kRotate;   // Q14: declared with the other locals, before Get3D: declared at its first use the scheduler interleaves the row copies
    NiAVObject* p3D = Get3D();
    if (p3D)
    {
        p3D->IncRefCount();
        // Q14: built from the three coordinates: a plain assignment of data.Location copies them as plain words
        p3D->m_kLocalTranslate = NiPoint3(data.Location.x, data.Location.y, data.Location.z);

        NiPoint3 rot;
        const NiPoint3& actorRot = GetActorRotation(rot);
        kRotate.FromEulerAnglesZXY(actorRot.z, actorRot.x, actorRot.y);
        p3D->m_kLocalRotate = kRotate;

        if (!pPlayer->IsSleepingorResting())
        {
            TESObjectCELL* pCell = pParentCell;
            if (pCell && (nFlyState == 0 || nFlyState == 5))
            {
                pCell->AttachObjectToMultibounds(this, true, GetDismemberedLimbsExtraData(spExtraList.pPtr) != nullptr);
            }

            if (p3D->GetFlag(NiAVObject::kUnkFlag14))
            {
                BSFadeNode* pfn = p3D->GetAsBSFadeNode();
                if (pfn)
                    pfn->SetFlag(NiAVObject::kUnkFlag30, false);
            }
        }

        p3D->DecRefCount();
    }
}
