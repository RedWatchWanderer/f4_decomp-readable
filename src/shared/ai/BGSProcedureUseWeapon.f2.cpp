// Functions of shared/ai/BGSProcedureUseWeapon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "AIProcess.h"
#include "types/BGSProcedureUseWeaponExecState.h"
#include "enums/BSContainer.h"

// @f4 0x1407124b0  shared/ai/BGSProcedureUseWeapon.cpp:890
namespace ns_BGSProcedureUseWeapon_lambda_36a9ba64_operator_call {
// <lambda_36a9ba64d93d9b07b73d77ce660cc4c0>::operator()  // src: PC_PDB_2019 0x1407124b0
// Aim-target predicate of BGSProcedureUseWeapon::ProcessHigh.



class TESObjectREFR;

// A reference held by a smart pointer handle (NiPointer<TESObjectREFR>).  // src: PDB 1.10.155
struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject;
};

typedef bool (*IsDeadFn)(TESObjectREFR* pRefr, bool bCheckKillFlag);
typedef float (*GetAngleZFn)(TESObjectREFR* pRefr);

struct TESObjectREFRVtable
{
    void* pEntries[192];       // 0x0000
    IsDeadFn IsDead;           // 0x0600
    void* pEntries2[6];        // 0x0608
    GetAngleZFn GetAngleZ;     // 0x0638
};

class TESFileArray;
class TESForm
{
public:
    TESObjectREFRVtable* vtable;        // 0x000
    TESFileArray* SourceFiles;                 // 0x008
    unsigned int iFormFlags;            // 0x010
    unsigned int iFormID;               // 0x014
    unsigned short sInGameFormFlags;    // 0x018
    unsigned char cFormType;            // 0x01A
};

class TESObjectREFR : public TESForm
{
public:
    unsigned char pad_020[0xA0];        // 0x020
    OBJ_REFR data;                      // 0x0C0
};


// Captures of the predicate.  // src: PDB 1.10.155
struct AimTargetFilter
{
    TESObjectREFR* ractor;                              // 0x00
    BSPointerHandleSmartPointer* spattackTarget;                          // 0x08
    float* fdistSquaredToTarget;                        // 0x10
    float* fhalfCircleRadiusSq;                         // 0x18
    bool* breadyToFire;                                 // 0x20
    BGSProcedureUseWeaponExecState* rexecState;         // 0x28
    AIProcess** pproc;                                  // 0x30

    unsigned int operator()(TESObjectREFR* arRef);
};

extern float fAIAimBlockedToleranceDegrees_uValue_str;         // degrees of the aim tolerance
extern float TWOPI_BGSProcedureUseWeapon;         // TWOPI
extern float DEG_TO_RAD_BGSProcedureUseWeapon;         // DEG_TO_RAD
extern float DEG_90_BGSProcedureUseWeapon;         // DEG_90

float NiPoint3_GetZAngleFromVector(const NiPoint3* pVector);   // NiPoint3::GetZAngleFromVector
void AIProcess_SetProcedureHeadTrackTarget(AIProcess* pProcess, TESObjectREFR* pActor, TESObjectREFR* pTarget);  // AIProcess::SetProcedureHeadTrackTarget

unsigned int AimTargetFilter::operator()(TESObjectREFR* arRef)
{
    BSContainer::ForEachResult retVal = BSContainer::Continue;
    TESObjectREFR* pTarget = arRef->cFormType == 0x41 ? arRef : nullptr;  // kFormType_ACHR

    if (pTarget != nullptr
        && pTarget != this->ractor
        && pTarget != this->spattackTarget->m_pObject
        && ((unsigned char)((unsigned int)pTarget->iFormFlags >> 0xb) & 1) == 0
        && !pTarget->vtable->IsDead(pTarget, false))
    {
        NiPoint3 toDetectedActor = pTarget->data.Location;
        toDetectedActor.x -= this->ractor->data.Location.x;
        toDetectedActor.y -= this->ractor->data.Location.y;
        toDetectedActor.z -= this->ractor->data.Location.z;

        float fdistSqToBlocker = toDetectedActor.x * toDetectedActor.x
                         + toDetectedActor.y * toDetectedActor.y
                         + toDetectedActor.z * toDetectedActor.z;

        if (fdistSqToBlocker < *this->fdistSquaredToTarget
            && (toDetectedActor.x != 0.0f || toDetectedActor.y != 0.0f))
        {
            float ftargetangle = NiPoint3_GetZAngleFromVector(&toDetectedActor);
            float angleDelta = ftargetangle - this->ractor->vtable->GetAngleZ(this->ractor);

            if (angleDelta != 0.0f)
            {
                if (angleDelta < 0.0f)
                {
                    if (angleDelta > -3.1415927f)
                        angleDelta = -angleDelta;
                    else
                        angleDelta += TWOPI_BGSProcedureUseWeapon;
                }
                else if (angleDelta > 3.1415927f)
                {
                    angleDelta = TWOPI_BGSProcedureUseWeapon - angleDelta;
                }
            }

            float absAngleDelta = angleDelta < 0.0f ? -angleDelta : angleDelta;
            if (absAngleDelta < DEG_TO_RAD_BGSProcedureUseWeapon * fAIAimBlockedToleranceDegrees_uValue_str
                || (absAngleDelta < DEG_90_BGSProcedureUseWeapon && fdistSqToBlocker < *this->fhalfCircleRadiusSq))
            {
                *this->breadyToFire = false;
                this->rexecState->eUseWeaponStatus = 7;
                AIProcess_SetProcedureHeadTrackTarget(*this->pproc, this->ractor, pTarget);
                retVal = BSContainer::Stop;
            }
        }
    }

    return retVal;
}
}   // namespace ns_BGSProcedureUseWeapon_lambda_36a9ba64_operator_call
