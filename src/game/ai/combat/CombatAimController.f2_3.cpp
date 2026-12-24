// Functions of game/ai/combat/CombatAimController in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "Setting.h"
#include <math.h>

// @f4 0x140ff2b70
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatProjectileAimController_CheckProjectileAim {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

enum { kActorReference = 65 };

inline bool HasFormFlag(const TESForm &form, unsigned bit) { return ((form.iFormFlags >> bit) & 1) != 0; }
inline float SqrLength(const NiPoint3 &point) { return point.Dot(point); }

class BGSProjectile;
class BGSExplosion;
class CombatAimController {
  public:
    char controllerState[52];
    unsigned Flags;
    bool HasFlag(unsigned bit) const { return ((Flags >> bit) & 1) != 0; }
    char UpdateTimer[8];
};
class CombatProjectileAimController : public CombatAimController {
  public:
    BGSProjectile *pProjectile;
    float fProjectileSpeed, fProjectileRadius;
    bool CheckProjectileAim(Actor *, TESObjectREFR *, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &) const;
};

extern SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFireHitFraction,
    fCombatAimProjectileDestructibleMinDistance, fCombatAimProjectileDestructibleExplosionMinDamage,
    fCombatAimProjectileDestructibleMaxDamage;
extern bool CombatUtilities_CalculateProjectileLOS(class Actor *apActor, class BGSProjectile *apProjectile, float afProjectileSpeed,
                          class NiPoint3 const &arStartLocation, class NiPoint3 const &arTargetedPoint,
                          class NiPoint3 *apHitLocation, class TESObjectREFR **apRefHit,
                          float *apDistanceFraction);
extern bool Actor_IsInCombatWithActor(Actor const *self, class Actor *apActor);
extern bool MagicCaster_RunExplosionLOSPick(class NiPoint3 const &arLocation, class Actor *apTarget);
extern bool CombatAimController_IsTargetSeen(CombatAimController const *self);
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(class TESObjectREFR const *apRef, class NiPoint3 const &arLocation);
extern float BGSDestructibleObjectForm_CalculateDangerousExplosionDamage_TESObjectREFR_float_float_BGSExplosion(class TESObjectREFR *apRef, float afRequiredRadius, float afRequiredDamage,
                           class BGSExplosion **apOutExplosion);

// src: PC_PDB_2019 0x140ff2b70
bool CombatProjectileAimController::CheckProjectileAim(Actor *apAttacker, TESObjectREFR *apTarget,
                                                       const NiPoint3 &arFireLocation,
                                                       const NiPoint3 &arAimLocation,
                                                       const NiPoint3 &arTargetLocation) const {
    TESObjectREFR *phitRef = 0;
    float fhitFraction = 0.0f;
    NiPoint3 hitLocation = NiPoint3::ZERO;
    bool clear = true;
    if (!CombatUtilities_CalculateProjectileLOS(apAttacker, pProjectile, fProjectileSpeed, arFireLocation, arAimLocation, &hitLocation,
                       &phitRef, &fhitFraction)) {
        clear = false;
        Actor *hitActor = 0;
        if (phitRef)
            hitActor = phitRef->cFormType == kActorReference ? static_cast<Actor *>(phitRef) : 0;
        Actor *targetActor = 0;
        if (apTarget)
            targetActor = apTarget->cFormType == kActorReference ? static_cast<Actor *>(apTarget) : 0;
        if (phitRef && (phitRef == apTarget ||
                        (HasFlag(2) && targetActor && hitActor && Actor_IsInCombatWithActor(apAttacker, hitActor)))) {
            clear = true;
        } else if (targetActor && !hitActor && fProjectileRadius > 0.0f &&
                   SqrLength(hitLocation - arTargetLocation) < fProjectileRadius * fProjectileRadius) {
            NiPoint3 modifiedHitLocation = hitLocation - (hitLocation - arFireLocation) * 0.0001f;
            if (MagicCaster_RunExplosionLOSPick(modifiedHitLocation, targetActor))
                clear = true;
        }
        if (!clear && !hitActor) {
            if ((Flags & 0x3000) && fhitFraction > fCombatAimProjectileSuppressiveFireHitFraction.Float() &&
                !CombatAimController_IsTargetSeen(this)) {
                clear = true;
            } else if (phitRef && HasFormFlag(*phitRef, 24) && !HasFormFlag(*phitRef, 23)) {
                if (CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(phitRef, arFireLocation) >
                    fCombatAimProjectileDestructibleMinDistance.Float() *
                        fCombatAimProjectileDestructibleMinDistance.Float()) {
                    float requiredDamage = fCombatAimProjectileDestructibleExplosionMinDamage.Float();
                    float distance = sqrtf(CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(phitRef, arTargetLocation));
                    if (fCombatAimProjectileDestructibleMaxDamage.Float() >
                        BGSDestructibleObjectForm_CalculateDangerousExplosionDamage_TESObjectREFR_float_float_BGSExplosion(phitRef, distance, requiredDamage, 0))
                        clear = true;
                }
            }
        }
    }
    return clear;
}
}   // namespace ns_CombatProjectileAimController_CheckProjectileAim
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
