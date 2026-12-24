// Functions of shared/havok/BGSMotorAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"

// @f4 0x14005b030
namespace ns_BGSMotorAction_FanMotor_Remove {
struct NiAVObject : public NiRefObject
{
};

template <typename T>
struct NiPointer
{
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
};

struct BSFlattenedBoneRef
{
    NiPointer<NiAVObject> spBone;
    int iIndex;

    BSFlattenedBoneRef() : iIndex(-1) {}
};

struct TESObjectREFR_VTable
{
    void* slots[0x460 / 8];
    NiAVObject* (__fastcall* Get3D)(const TESObjectREFR*);
};

struct bhkNPCollisionObject;
struct hknpBSWorld;

struct InitActionI
{
    virtual ~InitActionI();
    void* upNext;
};

namespace BGSMotorAction
{
    enum Errors
    {
        ERR_OK = 0,
        ERR_NO_3D = 1,
        ERR_BAD_TARGET = 2,
        ERR_NO_WORLD = 3,
        ERR_ALREADY_ADDED = 4,
        ERR_NOT_FOUND = 5
    };

    struct Action : public hkReferencedObject
    {
    };

    struct FanMotor : public InitActionI
    {
        mutable hkRefPtr<Action> spAction;
        BSFixedString Target;
        hkVector4f VelForce;
        bool bOn;

        Errors Remove(TESObjectREFR& arReference) const;
    };
}

extern "C" bool BSFlattenedBoneTree_GetBoneByName(NiAVObject*, const BSFixedString&, BSFlattenedBoneRef&) throw();
bhkNPCollisionObject* bhkNPCollisionObject_GetbhkNPCollisionObject(NiAVObject*);
hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject*);
bool BGSMotorAction_Action_Detach(BGSMotorAction::Action*, hknpBSWorld*);

BGSMotorAction::Errors BGSMotorAction::FanMotor::Remove(TESObjectREFR& arReference) const
{
    Errors result = ERR_NOT_FOUND;
    if (spAction)
    {
        result = ERR_NO_3D;
        NiAVObject* p3D = (*(TESObjectREFR_VTable**)&arReference)->Get3D(&arReference);
        if (p3D)
        {
            BSFlattenedBoneRef refData;
            if (BSFlattenedBoneTree_GetBoneByName(p3D, Target, refData))
            {
                if (refData.spBone.m_pObject)
                {
                    bhkNPCollisionObject* pCol = bhkNPCollisionObject_GetbhkNPCollisionObject(refData.spBone.m_pObject);
                    if (pCol)
                    {
                        hknpBSWorld* pWorld = bhkNPCollisionObject_AccessWorld(pCol);
                        if (pWorld)
                        {
                            BGSMotorAction_Action_Detach(spAction, pWorld);
                            result = ERR_OK;
                        }
                        else
                        {
                            result = ERR_NO_WORLD;
                        }
                    }
                }
            }
        }

        spAction = 0;
    }

    return result;
}
}   // namespace ns_BGSMotorAction_FanMotor_Remove
