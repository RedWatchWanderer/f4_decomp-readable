// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "Setting.h"
#include <math.h>

// @f4 0x140dcc830
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("V10")
#pragma push_macro("V5")
namespace ns_lambda_efdc1428_operator_call {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiAVObject;

class BGSProjectile {
public:
    int GetSoundLevelValue() const;
};

class Projectile : public TESObjectREFR {
public:
    unsigned char pad_0110[0x1a8 - 0x110];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hShooter;   // 0x1a8
    BGSProjectile *GetProjectileBase() const;
};

template <class T>
class NiPointer {
public:
    T *m_pObject;
};

struct DetectionFormulaData {
    int eLOSLocation;
    float fTimeStamp;
    int iAmbush;
    int iTargetRaceSize;
    int iTargetActionSound;
    float fLightLevel;
    float fModifiedLightLevel;
    float fVisualDetectionDistance;
    float fSoundDetectionDistance;
    float fPerception;
    float fBasePerception;
    float fBlindness;
    float fDeafness;
    float fTargetDistance;
    float fTargetAngle;
    float fTargetVerticalAngle;
    float fTargetAgility;
    float fTargetSneakSkill;
    float fTargetBaseStealth;
    float fTargetEquippedWeight;
    float fTargetMovementNoiseMult;
    float fTargetStealth;
    float fTargetVisibility;
    float fVisualDetectionLevel;
    float fSoundDetectionLevel;
    bool bLOS;
    bool b360LOS;
    bool bExterior;
    bool bAlert;
    bool bSleeping;
    bool bNightEye;
    bool bTargetMoving;
    bool bTargetRunning;
    bool bTargetSneaking;
    bool bTargetInvisible;
    bool bTargetInCover;
    bool bTargetObserved;
    bool bCombatTarget;
    bool bFlying;
};

class DetectionLevels {
public:
    short sVisualLevel;
    short sSoundLevel;
    void SetLevels(int aiVisual, int aiSound) { sVisualLevel = (short)aiVisual; sSoundLevel = (short)aiSound; }
    short GetHighestLevel() const { return sVisualLevel > sSoundLevel ? sVisualLevel : sSoundLevel; }
};

struct DetectionData : DetectionFormulaData {
    NiPoint3 LastLocation;      // 0x74
    DetectionLevels Levels;     // 0x80
    int eSource;                // 0x84
};

class AiFormulas {
public:
    static void CalculateDetectionEventFormula(DetectionFormulaData &arDetectionData);
};

class CombatUtilities {
public:
    static void CalculateClosestProjectileLocation(const Projectile &arProjectile, const NiPoint3 &arLocation,
                                                   float afTime, NiPoint3 &arProjectileLocation);
};

// Slots 74..228 are not in the shared Actor header yet; only GetEyeHeading (slot 229) is called here.
#define V5(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); virtual void v##n##4();
#define V10(n) V5(n) virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7(); virtual void v##n##8(); virtual void v##n##9();
class ActorVirtuals : public Actor {
public:
    V10(08) V10(09) V10(10) V10(11) V10(12) V10(13) V10(14) V10(15)
    V10(16) V10(17) V10(18) V10(19) V10(20) V10(21) V10(22) V5(23)
    virtual float GetEyeHeading() const;
};

struct FindProjectile {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &htarget;
    NiPoint3 &actorHeadLocation;
    DetectionData &projectileDetectionData;
    ActorVirtuals *pObserver;
    Actor &arTarget;
    DetectionData &arDetectionData;
};

extern SettingT<GameSettingCollection> fDetectProjectileTime;
extern SettingT<GameSettingCollection> fDetectionViewCone;
extern SettingT<GameSettingCollection> iDetectEventLightLevelInterior;
extern SettingT<GameSettingCollection> iDetectEventLightLevelExterior;
extern float DEG_360_Actor;
extern float DEG_1_Actor;
extern float DEG_180_Actor;

extern NiAVObject *Actor_CalculateLOS_NiPoint3_NiPoint3_float(Actor *, const NiPoint3 &, NiPoint3 &, float);
extern TESObjectREFR *TESObjectREFR_FindReferenceFor3D(NiAVObject *);
extern float NiPoint3_GetZAngleFromVector(const NiPoint3 *);
extern float GetAngleDelta_float_float(float, float);
extern float Actor_CalculateViewDelta_NiPoint3(const Actor *, const NiPoint3 &);

static __forceinline bool CalculateLOS(Actor *apActor, TESObjectREFR *apTarget, const NiPoint3 &arLOSLocation, float afFOV)
{
    bool bresult = false;
    if (apTarget) {
        NiPoint3 hitLocation;
        NiAVObject *pobject = Actor_CalculateLOS_NiPoint3_NiPoint3_float(apActor, arLOSLocation, hitLocation, afFOV);
        if (!pobject || TESObjectREFR_FindReferenceFor3D(pobject) == apTarget)
            bresult = true;
    }
    return bresult;
}

static __forceinline float CalculateViewDelta(ActorVirtuals *apActor, const NiPoint3 &arPoint)
{
    NiPoint3 vec = arPoint - apActor->data.Location;
    if (vec.x == 0.0f && vec.y == 0.0f)
        return 0.0f;
    return fabsf(GetAngleDelta_float_float(apActor->GetEyeHeading(), NiPoint3_GetZAngleFromVector(&vec)));
}

static __forceinline bool IsInViewCone(ActorVirtuals *apActor, const NiPoint3 &arPoint)
{
    float fviewCone = fDetectionViewCone.uValue.f * DEG_1_Actor;
    return CalculateViewDelta(apActor, arPoint) < fviewCone * 0.5f;
}

template <class T> static __forceinline T BSMax(T a, T b) { return a > b ? a : b; }

static inline float SqrDistance(const NiPoint3 &a, const NiPoint3 &b)
{
    NiPoint3 d = a - b;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

// <lambda_efdc14287c8bf08b2b51cbb05a886515>::operator()
// src: PC_PDB_2019 0x140dcc830
int lambda_efdc1428_operator_call(FindProjectile *self, const NiPointer<Projectile> &aspProjectile)
{
    if (aspProjectile.m_pObject && aspProjectile.m_pObject->hShooter.iBits == self->htarget.iBits) {
        NiPoint3 projectileLocation;
        CombatUtilities::CalculateClosestProjectileLocation(*aspProjectile.m_pObject, self->actorHeadLocation,
                                                            fDetectProjectileTime.uValue.f, projectileLocation);
        float fdistanceSq = SqrDistance(self->actorHeadLocation, projectileLocation);
        if (fdistanceSq < self->projectileDetectionData.fVisualDetectionDistance *
                          self->projectileDetectionData.fVisualDetectionDistance) {
            self->projectileDetectionData.b360LOS =
                CalculateLOS(self->pObserver, aspProjectile.m_pObject, projectileLocation, DEG_360_Actor);
            self->projectileDetectionData.bLOS = self->projectileDetectionData.b360LOS &&
                IsInViewCone(self->pObserver, projectileLocation);
            self->projectileDetectionData.fTargetDistance = sqrtf(fdistanceSq);
            self->projectileDetectionData.fModifiedLightLevel =
                (float)(self->projectileDetectionData.bExterior ? iDetectEventLightLevelExterior.uValue.i
                                                                : iDetectEventLightLevelInterior.uValue.i);
            self->projectileDetectionData.iTargetActionSound =
                aspProjectile.m_pObject->GetProjectileBase()->GetSoundLevelValue();
            AiFormulas::CalculateDetectionEventFormula(self->projectileDetectionData);
            if (self->projectileDetectionData.fVisualDetectionLevel > 0.0f ||
                self->projectileDetectionData.fSoundDetectionLevel > 0.0f) {
                if (self->projectileDetectionData.fVisualDetectionLevel > 0.0f) {
                    float fviewCone = DEG_180_Actor;
                    if (Actor_CalculateViewDelta_NiPoint3(self->pObserver, self->arTarget.data.Location) >= fviewCone * 0.5f) {
                        self->projectileDetectionData.fSoundDetectionLevel =
                            BSMax(self->projectileDetectionData.fSoundDetectionLevel,
                                  self->projectileDetectionData.fVisualDetectionLevel);
                        self->projectileDetectionData.fVisualDetectionLevel = 0.0f;
                    }
                }
                self->arDetectionData.Levels.SetLevels(
                    self->projectileDetectionData.fVisualDetectionLevel > 0.0f ? 0 : -1000,
                    self->projectileDetectionData.fSoundDetectionLevel > 0.0f ? 0 : -1000);
                self->arDetectionData.eSource = 1;
                self->arDetectionData.LastLocation = self->arTarget.data.Location;
            }
        }
    }
    return self->arDetectionData.Levels.GetHighestLevel() >= 0;
}
}   // namespace ns_lambda_efdc1428_operator_call
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("V10")
#pragma pop_macro("V5")
