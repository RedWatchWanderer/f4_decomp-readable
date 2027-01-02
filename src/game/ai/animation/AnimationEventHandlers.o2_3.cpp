// Functions of game/ai/animation/AnimationEventHandlers in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ScatterEntry.h"
#include "types/BGSSoundDescriptorForm.h"
#include "enums/GUN_STATE.h"
#include "types/TESBoundObject.h"
#include "layout/PipboyManager.h"
#include "BSFixedString.h"
#include "IHandlerFunctor.h"
#include "BSTCreateFactory.h"

// @f4 0x140f8ad30  bssystem/bstcreatefactory.h:111
class ArrowDetachHandler;
class Actor;
template void BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8ad50  bssystem/bstcreatefactory.h:111
class AttachReferenceHandler;
class Actor;
template void BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8ad70  bssystem/bstcreatefactory.h:111
class AttackStateChangeHandler0;
class Actor;
template void BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8ad90  bssystem/bstcreatefactory.h:111
class AttackStateChangeHandler1;
class Actor;
template void BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8adb0  bssystem/bstcreatefactory.h:111
class AttackStateChangeHandler2;
class Actor;
template void BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8add0  bssystem/bstcreatefactory.h:111
class AttackStateChangeHandler3;
class Actor;
template void BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8adf0  bssystem/bstcreatefactory.h:111
class AttackStateChangeHandler4;
class Actor;
template void BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8ae10  bssystem/bstcreatefactory.h:111
class AttackStateChangeHandler;
class Actor;
template void BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8ae30  bssystem/bstcreatefactory.h:111
class AttackStopHandler;
class Actor;
template void BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8ae50  bssystem/bstcreatefactory.h:111
class AttackWinEndHandler;
class Actor;
template void BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8ae70  bssystem/bstcreatefactory.h:111
class AttackWinStartHandler;
class Actor;
template void BSTDerivedCreator<AttackWinStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8ae90  bssystem/bstcreatefactory.h:111
class AwakeSoundFadeHandler;
class Actor;
template void BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8aeb0  bssystem/bstcreatefactory.h:111
class AwakeSoundPauseHandler;
class Actor;
template void BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8aed0  bssystem/bstcreatefactory.h:111
class AwakeSoundResumeHandler;
class Actor;
template void BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8aef0  bssystem/bstcreatefactory.h:111
class AwakeSoundStopHandler;
class Actor;
template void BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8af10  bssystem/bstcreatefactory.h:111
class BedEnterHandler;
class Actor;
template void BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8af30  bssystem/bstcreatefactory.h:111
class BedFurnitureExitHandler;
class Actor;
template void BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8af50  bssystem/bstcreatefactory.h:111
class BowDrawnHandler;
class Actor;
template void BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8af70  bssystem/bstcreatefactory.h:111
class BowReleaseHandler;
class Actor;
template void BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8af90  bssystem/bstcreatefactory.h:111
class BowZoomStartHandler;
class Actor;
template void BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8afb0  bssystem/bstcreatefactory.h:111
class BowZoomStopHandler;
class Actor;
template void BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8afd0  bssystem/bstcreatefactory.h:111
class CameraOverrideStartHandler;
class Actor;
template void BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8aff0  bssystem/bstcreatefactory.h:111
class CameraOverrideStopHandler;
class Actor;
template void BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b010  bssystem/bstcreatefactory.h:111
class CameraShakeHandler;
class Actor;
template void BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b030  bssystem/bstcreatefactory.h:111
class ChairEnterHandler;
class Actor;
template void BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b050  bssystem/bstcreatefactory.h:111
class ChairFurnitureExitHandler;
class Actor;
template void BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b070  bssystem/bstcreatefactory.h:111
class CullFurnitureBoneHandler;
class Actor;
template void BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b090  bssystem/bstcreatefactory.h:111
class CullWeaponsHandler;
class Actor;
template void BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b0b0  bssystem/bstcreatefactory.h:111
class DeathEmoteHandler;
class Actor;
template void BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b0d0  bssystem/bstcreatefactory.h:111
class DeathStopHandler;
class Actor;
template void BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b0f0  bssystem/bstcreatefactory.h:111
class DesyncInteractionHandler;
class Actor;
template void BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b110  bssystem/bstcreatefactory.h:111
class DisableCharacterBumperHandler;
class Actor;
template void BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b130  bssystem/bstcreatefactory.h:111
class DisableCharacterPitchHandler;
class Actor;
template void BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b150  bssystem/bstcreatefactory.h:111
class DisableCollisionHandler;
class Actor;
template void BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b170  bssystem/bstcreatefactory.h:111
class DoNotInterruptAnimationHandler;
class Actor;
template void BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b190  bssystem/bstcreatefactory.h:111
class EjectShellCasingHandler;
class Actor;
template void BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b1b0  bssystem/bstcreatefactory.h:111
class EnableCharacterBumperHandler;
class Actor;
template void BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b1d0  bssystem/bstcreatefactory.h:111
class EnableCharacterPitchHandler;
class Actor;
template void BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b1f0  bssystem/bstcreatefactory.h:111
class EnableCollisionHandler;
class Actor;
template void BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b210  bssystem/bstcreatefactory.h:111
class EndSummonAnimationHandler;
class Actor;
template void BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b230  bssystem/bstcreatefactory.h:111
class FaceEmotionalIdleHandler;
class Actor;
template void BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b250  bssystem/bstcreatefactory.h:111
class FlightActionEndHandler;
class Actor;
template void BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b270  bssystem/bstcreatefactory.h:111
class FlightActionEntryEndHandler;
class Actor;
template void BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b290  bssystem/bstcreatefactory.h:111
class FlightActionGrabHandler;
class Actor;
template void BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b2b0  bssystem/bstcreatefactory.h:111
class FlightActionHandler;
class Actor;
template void BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b2d0  bssystem/bstcreatefactory.h:111
class FlightActionReleaseHandler;
class Actor;
template void BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b2f0  bssystem/bstcreatefactory.h:111
class FlightCrashLandStartHandler;
class Actor;
template void BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b310  bssystem/bstcreatefactory.h:111
class FlightCruisingHandler;
class Actor;
template void BSTDerivedCreator<FlightCruisingHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b330  bssystem/bstcreatefactory.h:111
class FlightHoveringHandler;
class Actor;
template void BSTDerivedCreator<FlightHoveringHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b350  bssystem/bstcreatefactory.h:111
class FlightLandEndHandler;
class Actor;
template void BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b370  bssystem/bstcreatefactory.h:111
class FlightLandHandler;
class Actor;
template void BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b390  bssystem/bstcreatefactory.h:111
class FlightLandingHandler;
class Actor;
template void BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b3b0  bssystem/bstcreatefactory.h:111
class FlightPerchingHandler;
class Actor;
template void BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b3d0  bssystem/bstcreatefactory.h:111
class FlightTakeOffHandler;
class Actor;
template void BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b3f0  bssystem/bstcreatefactory.h:111
class GetUpEndHandler;
class Actor;
template void BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b410  bssystem/bstcreatefactory.h:111
class GetUpStartHandler;
class Actor;
template void BSTDerivedCreator<GetUpStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b430  bssystem/bstcreatefactory.h:111
class GunDownStateChangeHandler;
class Actor;
template void BSTDerivedCreator<GunDownStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b450  bssystem/bstcreatefactory.h:111
class HeadTrackingOffHandler;
class Actor;
template void BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b470  bssystem/bstcreatefactory.h:111
class HeadTrackingOnHandler;
class Actor;
template void BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b490  bssystem/bstcreatefactory.h:111
class HeadTrackingRotationOffHandler;
class Actor;
template void BSTDerivedCreator<HeadTrackingRotationOffHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b4b0  bssystem/bstcreatefactory.h:111
class HeadTrackingRotationOnHandler;
class Actor;
template void BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b4d0  bssystem/bstcreatefactory.h:111
class HitFrameHandler;
class Actor;
template void BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b4f0  bssystem/bstcreatefactory.h:111
class HolotapeLoadedHandler;
class Actor;
template void BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b510  bssystem/bstcreatefactory.h:111
class IdleDialogueEnterHandler;
class Actor;
template void BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b530  bssystem/bstcreatefactory.h:111
class IdleDialogueExitHandler;
class Actor;
template void BSTDerivedCreator<IdleDialogueExitHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b550  bssystem/bstcreatefactory.h:111
class IdleFlavorHandler;
class Actor;
template void BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b570  bssystem/bstcreatefactory.h:111
class InterruptCastHandler;
class Actor;
template void BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b590  bssystem/bstcreatefactory.h:111
class JumpAnimEventHandler;
class Actor;
template void BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b5b0  bssystem/bstcreatefactory.h:111
class KillActorHandler;
class Actor;
template void BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b5d0  bssystem/bstcreatefactory.h:111
class KillMoveEndHandler;
class Actor;
template void BSTDerivedCreator<KillMoveEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b5f0  bssystem/bstcreatefactory.h:111
class KillMoveStartHandler;
class Actor;
template void BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b610  bssystem/bstcreatefactory.h:111
class KnockdownHandler;
class Actor;
template void BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b630  bssystem/bstcreatefactory.h:111
class KnockdownTargetHandler;
class Actor;
template void BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b650  bssystem/bstcreatefactory.h:111
class LeftHandSpellCastHandler;
class Actor;
template void BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b670  bssystem/bstcreatefactory.h:111
class LeftHandSpellFireHandler;
class Actor;
template void BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b690  bssystem/bstcreatefactory.h:111
class LoopingActivateHandler;
class Actor;
template void BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b6b0  bssystem/bstcreatefactory.h:111
class MotionDrivenHandler;
class Actor;
template void BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b6d0  bssystem/bstcreatefactory.h:111
class MountDismountEndHandler;
class Actor;
template void BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b6f0  bssystem/bstcreatefactory.h:111
class NPCAttachHandler;
class Actor;
template void BSTDerivedCreator<NPCAttachHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b710  bssystem/bstcreatefactory.h:111
class NPCDetachHandler;
class Actor;
template void BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b730  bssystem/bstcreatefactory.h:111
class PairedAttackDialogueHandler;
class Actor;
template void BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b750  bssystem/bstcreatefactory.h:111
class PairedStopHandler;
class Actor;
template void BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b770  bssystem/bstcreatefactory.h:111
class PerformActivationHandler;
class Actor;
template void BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b790  bssystem/bstcreatefactory.h:111
class PickNewIdleHandler;
class Actor;
template void BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b7b0  bssystem/bstcreatefactory.h:111
class PipboyBootSequenceHandler;
class Actor;
template void BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b7d0  bssystem/bstcreatefactory.h:111
class PitchOverrideEndHandler;
class Actor;
template void BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b7f0  bssystem/bstcreatefactory.h:111
class PitchOverrideStartHandler;
class Actor;
template void BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b810  bssystem/bstcreatefactory.h:111
class PlayerBedEnterHandler;
class Actor;
template void BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b830  bssystem/bstcreatefactory.h:111
class PlayerChairEnterHandler;
class Actor;
template void BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b850  bssystem/bstcreatefactory.h:111
class PlayerFastEquipSoundHandler;
class Actor;
template void BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b870  bssystem/bstcreatefactory.h:111
class PlayerFurnitureExitHandler;
class Actor;
template void BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b890  bssystem/bstcreatefactory.h:111
class PlayerSightedStateChangeHandler;
class Actor;
template void BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b8b0  bssystem/bstcreatefactory.h:111
class PlayerSneakStateChangeHandler;
class Actor;
template void BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b8d0  bssystem/bstcreatefactory.h:111
class PlayerTerminalEnterHandler;
class Actor;
template void BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b8f0  bssystem/bstcreatefactory.h:111
class RagdollAndGetUpHandler;
class Actor;
template void BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b910  bssystem/bstcreatefactory.h:111
class RagdollStartHandler;
class Actor;
template void BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b930  bssystem/bstcreatefactory.h:111
class ReadyStateChangeHandler;
class Actor;
template void BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b950  bssystem/bstcreatefactory.h:111
class RecoilStopHandler;
class Actor;
template void BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b970  bssystem/bstcreatefactory.h:111
class ReevaluateGraphStateHandler;
class Actor;
template void BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b990  bssystem/bstcreatefactory.h:111
class RelaxedStateChangeHandler;
class Actor;
template void BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b9b0  bssystem/bstcreatefactory.h:111
class ReloadCompleteHandler;
class Actor;
template void BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b9d0  bssystem/bstcreatefactory.h:111
class ReloadStateChangeHandler;
class Actor;
template void BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8b9f0  bssystem/bstcreatefactory.h:111
class RemoveRagdollHandler;
class Actor;
template void BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8ba10  bssystem/bstcreatefactory.h:111
class RightHandSpellCastHandler;
class Actor;
template void BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8ba30  bssystem/bstcreatefactory.h:111
class RightHandSpellFireHandler;
class Actor;
template void BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8ba50  bssystem/bstcreatefactory.h:111
class SandManKillHandler;
class Actor;
template void BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8ba70  bssystem/bstcreatefactory.h:111
class SightedStateChangeHandler;
class Actor;
template void BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8ba90  bssystem/bstcreatefactory.h:111
class SneakStateChangeHandler;
class Actor;
template void BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bab0  bssystem/bstcreatefactory.h:111
class StaggeredStopHandler;
class Actor;
template void BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bad0  bssystem/bstcreatefactory.h:111
class StartFloatingHandler;
class Actor;
template void BSTDerivedCreator<StartFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8baf0  bssystem/bstcreatefactory.h:111
class StartPCapVoiceHandler;
class Actor;
template void BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bb10  bssystem/bstcreatefactory.h:111
class StopFloatingHandler;
class Actor;
template void BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bb30  bssystem/bstcreatefactory.h:111
class StopMountCameraHandler;
class Actor;
template void BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bb50  bssystem/bstcreatefactory.h:111
class SyncDeferDeathHandler;
class Actor;
template void BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bb70  bssystem/bstcreatefactory.h:111
class SyncEarlyExitHandler;
class Actor;
template void BSTDerivedCreator<SyncEarlyExitHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bb90  bssystem/bstcreatefactory.h:111
class UncullBoneHandler;
class Actor;
template void BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bbb0  bssystem/bstcreatefactory.h:111
class UncullFurnitureBoneHandler;
class Actor;
template void BSTDerivedCreator<UncullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bbd0  bssystem/bstcreatefactory.h:111
class UncullWeaponsHandler;
class Actor;
template void BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bbf0  bssystem/bstcreatefactory.h:111
class UpdateSightedHandler;
class Actor;
template void BSTDerivedCreator<UpdateSightedHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bc10  bssystem/bstcreatefactory.h:111
class UseStealthBoyHandler;
class Actor;
template void BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bc30  bssystem/bstcreatefactory.h:111
class UseStimpakHandler;
class Actor;
template void BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bc50  bssystem/bstcreatefactory.h:111
class VoiceSpellCastHandler;
class Actor;
template void BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bc70  bssystem/bstcreatefactory.h:111
class VoiceSpellFireHandler;
class Actor;
template void BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bc90  bssystem/bstcreatefactory.h:111
class WeaponAttachHandler;
class Actor;
template void BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bcb0  bssystem/bstcreatefactory.h:111
class WeaponBeginDrawHandler;
class Actor;
template void BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bcd0  bssystem/bstcreatefactory.h:111
class WeaponBeginSheatheHandler;
class Actor;
template void BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bcf0  bssystem/bstcreatefactory.h:111
class WeaponDetachHandler;
class Actor;
template void BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bd10  bssystem/bstcreatefactory.h:111
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
class Actor;
class BSFixedString;
class WeaponDrawHandler;
template <class TDerived, class TBase> struct BSTDerivedCreator;
template <class T0, class T1> class IHandlerFunctor;
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};
void Destroy(BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
class WeaponDrawHandler;
class Actor;
template void BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bd30  bssystem/bstcreatefactory.h:111
class WeaponFireHandler;
class Actor;
template void BSTDerivedCreator<WeaponFireHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bd50  bssystem/bstcreatefactory.h:111
class WeaponSheatheHandler;
class Actor;
template void BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bd70  bssystem/bstcreatefactory.h:111
class WeaponSwingHandler;
class Actor;
template void BSTDerivedCreator<WeaponSwingHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bd90  bssystem/bstcreatefactory.h:111
class ZeroPitchHandler;
class Actor;
template void BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>::Destroy(const IHandlerFunctor<Actor, BSFixedString>*) const;

// @f4 0x140f8bdb0  shared/tesforms/objects/TESObjectWEAP.h:671
namespace ns_TESObjectWEAP_GetEquipSound {
struct TESObjectWEAP
{
    uint8_t unk00[0x1d0];
    BGSSoundDescriptorForm* WeaponData_pEquipSound;
};

struct InstanceData
{
    uint8_t unk00[0x38];
    void* pEquipSound;
};

extern "C" void* TESObjectWEAP_GetEquipSound(const TESObjectWEAP* self, InstanceData* apData)
{
    if (apData != nullptr)
    {
        return apData->pEquipSound;
    }

    return self->WeaponData_pEquipSound;
}
}   // namespace ns_TESObjectWEAP_GetEquipSound

// @f4 0x140f8bdd0  shared/tesforms/objects/TESObjectWEAP.h:681
namespace ns_TESObjectWEAP_GetFastEquipSound {
struct TESObjectWEAP
{
    uint8_t unk00[0x1e0];
    BGSSoundDescriptorForm* WeaponData_pFastEquipSound;
};

struct InstanceData
{
    uint8_t unk00[0x48];
    void* pFastEquipSound;
};

extern "C" void* TESObjectWEAP_GetFastEquipSound(const TESObjectWEAP* self, InstanceData* apData)
{
    if (apData != nullptr)
    {
        return apData->pFastEquipSound;
    }

    return self->WeaponData_pFastEquipSound;
}
}   // namespace ns_TESObjectWEAP_GetFastEquipSound

// @f4 0x140f8bdf0  game/interface/PipboyManager.h:97
// PipboyManager_GetItemAnimOnClose: qword field getter at far offset 0x1b0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
TESBoundObject* PipboyManager_GetItemAnimOnClose(layout::PipboyManager* self) { return self->pItemAnimOnClose; }

// @f4 0x140f8be00  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSFixedString, IBSTCreator<IHandlerFunctor<Actor,BSFixedString>>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry {
    void* key;
    void* Value;
    BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IHandlerFunctor<Actor,BSFixedString>>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* GetNewEntry(BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* apTable);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* apTable)
{
    BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* presult = nullptr;
    if (uiFree) {
        uint32_t uimask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & uimask;
            if (!apTable[uiLastFree].next) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}

// @f4 0x140f8bee0  shared/ai/ActorValue.h:204
namespace ns_ActorValue_QBOW_SPEED_BONUS {
struct Ret {
    char m_pad_0x0[0x68];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QBOW_SPEED_BONUS() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x68); }
}   // namespace ns_ActorValue_QBOW_SPEED_BONUS

// @f4 0x140f8bf70  shared/ai/ActorValue.h:260
namespace ns_ActorValue_QSHOUT_RECOVERY_MULT {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot220() {
    return BSTSingletonImplicit_ActorValue_QInstance()[68];
}
}   // namespace ns_ActorValue_QSHOUT_RECOVERY_MULT

// @f4 0x140f8bfa0  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_IHandlerFunctor {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_IHandlerFunctor(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_IHandlerFunctor_256(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_IHandlerFunctor(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_IHandlerFunctor_256(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_IHandlerFunctor

// @f4 0x140f8bfc0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_IHandlerFunctor_256 {
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_IHandlerFunctor_256(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x1818);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x100;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x1818) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t uioldsize = oldCap;
        do {
            --uioldsize;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers_2(self, *reinterpret_cast<void**>(base + 0x1818), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (uioldsize != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_IHandlerFunctor_256

// @f4 0x140f8c080  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers_2 {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_IHandlerFunctor_256(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers_2(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_IHandlerFunctor_256(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers_2

// @f4 0x140f8c1d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers_2 {

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    ScatterEntry Buffer[256];
    ScatterEntry* pTable;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers(BSTScatterTableBase* table, ScatterEntry* entries, uint32_t hash, void** key, void* value, bool* result);
void BSTScatterTableBase_Rehash_IHandlerFunctor_256(BSTScatterTableBase* table);

// Inserts key/value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_IHandlerFunctor_256(BSTScatterTableBase* table, void** aKey, void* aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers(table, table->pTable, keyHash, aKey, aValue, &result))
    {
        BSTScatterTableBase_Rehash_IHandlerFunctor_256(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers_2

// @f4 0x140f8c2a0  game/ai/ActorState.h:130
extern "C" void ActorState_SetGunState(void* self, uint32_t size, uint8_t flag);

extern "C" void ActorState_SetReloading(void* self, uint8_t abReloading)
{
    uint8_t saved = abReloading;
    ActorState_SetGunState(self, GUN_STATE_RELOADING, abReloading);
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Func)(void*, uint8_t);
    Func fn = reinterpret_cast<Func>(vtable[0x130 / 8]);
    fn(self, saved);
}

// @f4 0x142ab34a0  game/ai/combat/CombatEvent.inl:23
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatMotionStateChangeEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatMotionStateChangeEvent_uiEventID_AnimationEventHandlers()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatMotionStateChangeEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}

// @f4 0x142ab34c0  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers();

void init_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers

// @f4 0x142ab34d0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AnimationEventHandlers {
extern float DEG_1_AnimationEventHandlers;
extern float DEG_15_AnimationEventHandlers;

// Derives one global setting from another at startup.
void init_DEG_15_AnimationEventHandlers()
{
    DEG_15_AnimationEventHandlers = DEG_1_AnimationEventHandlers * 15.0f;
}
}   // namespace ns_init_DEG_15_AnimationEventHandlers

// @f4 0x142ab34f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AnimationEventHandlers {
extern float DEG_TO_RAD_AnimationEventHandlers;
extern float DEG_1_AnimationEventHandlers;

void init_DEG_1_AnimationEventHandlers()
{
    DEG_1_AnimationEventHandlers = DEG_TO_RAD_AnimationEventHandlers;
}
}   // namespace ns_init_DEG_1_AnimationEventHandlers

// @f4 0x142ab3510  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AnimationEventHandlers[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationEventHandlers()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AnimationEventHandlers, 0);
}

// @f4 0x142ab3520  game/ai/animation/AnimationEventHandlers.cpp:142
namespace ns_init_FlavorIdleFilterIndexStrSC {
class BSFixedString;

extern BSFixedString FlavorIdleFilterIndexStrSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_FlavorIdleFilterIndexStrSC();

// src: The initializer's string literal supplies the name.
void InitializeIFlavorIdleFilterIndexFixedString()
{
    BSFixedString_ctor_char(&FlavorIdleFilterIndexStrSC, "iFlavorIdleFilterIndex");
    atexit_atonexit(atexit_FlavorIdleFilterIndexStrSC);
}
}   // namespace ns_init_FlavorIdleFilterIndexStrSC

// @f4 0x142ab3550  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_AnimationEventHandlers {
extern float fHk2BSScaleSC_AnimationEventHandlers;
extern float fBS2HkScaleSC_AnimationEventHandlers;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_AnimationEventHandlers()
{
    fBS2HkScaleSC_AnimationEventHandlers = 1.0f / fHk2BSScaleSC_AnimationEventHandlers;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AnimationEventHandlers

// @f4 0x142ab35e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AnimationEventHandlers {
extern float DEG_15_AnimationEventHandlers;
extern float fMaxAngleToConsiderForwardC_AnimationEventHandlers;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AnimationEventHandlers()
{
    fMaxAngleToConsiderForwardC_AnimationEventHandlers = DEG_15_AnimationEventHandlers;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AnimationEventHandlers

// @f4 0x142ab3600  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationEventHandlers {
extern float DEG_15_AnimationEventHandlers;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationEventHandlers;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationEventHandlers()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationEventHandlers = DEG_15_AnimationEventHandlers;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationEventHandlers

// @f4 0x142ab3620  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_AnimationEventHandlers {
extern float DEG_1_AnimationEventHandlers;
extern float fSmallAngleS_AnimationEventHandlers;

void init_Movement_Constants_fSmallAngleS_AnimationEventHandlers()
{
    fSmallAngleS_AnimationEventHandlers = DEG_1_AnimationEventHandlers;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AnimationEventHandlers

// @f4 0x142ab3640  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AnimationEventHandlers {
extern float DEG_1_AnimationEventHandlers;
extern float fSmallAngleSpeedS_AnimationEventHandlers;

void init_Movement_Constants_fSmallAngleSpeedS_AnimationEventHandlers()
{
    fSmallAngleSpeedS_AnimationEventHandlers = DEG_1_AnimationEventHandlers;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AnimationEventHandlers

// @f4 0x142ab36c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_AnimationEventHandlers {
extern float fBS2HkScaleSC_AnimationEventHandlers;
extern float vBS2HkScaleSC_AnimationEventHandlers;
extern float vBS2HkScaleSC_m128_f32_1_AnimationEventHandlers;
extern float vBS2HkScaleSC_m128_f32_2_AnimationEventHandlers;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_AnimationEventHandlers()
{
    vBS2HkScaleSC_AnimationEventHandlers = fBS2HkScaleSC_AnimationEventHandlers;
    vBS2HkScaleSC_m128_f32_1_AnimationEventHandlers = fBS2HkScaleSC_AnimationEventHandlers;
    vBS2HkScaleSC_m128_f32_2_AnimationEventHandlers = fBS2HkScaleSC_AnimationEventHandlers;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AnimationEventHandlers

// @f4 0x142ab36f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_AnimationEventHandlers {
extern float fHk2BSScaleSC_AnimationEventHandlers;
extern float vHk2BSScaleSC_AnimationEventHandlers;
extern float vHk2BSScaleSC_m128_f32_1_AnimationEventHandlers;
extern float vHk2BSScaleSC_m128_f32_2_AnimationEventHandlers;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_AnimationEventHandlers()
{
    vHk2BSScaleSC_AnimationEventHandlers = fHk2BSScaleSC_AnimationEventHandlers;
    vHk2BSScaleSC_m128_f32_1_AnimationEventHandlers = fHk2BSScaleSC_AnimationEventHandlers;
    vHk2BSScaleSC_m128_f32_2_AnimationEventHandlers = fHk2BSScaleSC_AnimationEventHandlers;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AnimationEventHandlers

// @f4 0x142be7300
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142be73e0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSAttachTechniques::AttachTechniqueM'

extern char AttachTechniqueM_at_8_AnimationEventHandlers;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_AnimationEventHandlers); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers

// @f4 0x142be73f0
namespace ns_atexit_FlavorIdleFilterIndexStrSC {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::FlavorIdleFilterIndexStrSC'

extern char FlavorIdleFilterIndexStrSC;
void BSFixedString_dtor(void *object);

void atexit_FlavorIdleFilterIndexStrSC() { BSFixedString_dtor(&FlavorIdleFilterIndexStrSC); }
}   // namespace ns_atexit_FlavorIdleFilterIndexStrSC

// @f4 0x142be7400
namespace ns_atexit_AnimationEventHandlers_InitSDM_PlayerSightedStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::PlayerSightedStateChangeHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* PlayerSightedStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_PlayerSightedStateChangeHandler()
{
    PlayerSightedStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_PlayerSightedStateChangeHandler

// @f4 0x142be7410
namespace ns_atexit_AnimationEventHandlers_InitSDM_alertStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::alertStateChangeHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* alertStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_alertStateChangeHandler()
{
    alertStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_alertStateChangeHandler

// @f4 0x142be7420
namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler0 {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::attackStateChangeHandler0'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* attackStateChangeHandler0;

void atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler0()
{
    attackStateChangeHandler0 = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler0

// @f4 0x142be7430
namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler1 {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::attackStateChangeHandler1'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* attackStateChangeHandler1;

void atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler1()
{
    attackStateChangeHandler1 = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler1

// @f4 0x142be7440
namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler2 {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::attackStateChangeHandler2'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* attackStateChangeHandler2;

void atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler2()
{
    attackStateChangeHandler2 = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler2

// @f4 0x142be7450
namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler3 {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::attackStateChangeHandler3'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* attackStateChangeHandler3;

void atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler3()
{
    attackStateChangeHandler3 = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler3

// @f4 0x142be7460
namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler4 {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::attackStateChangeHandler4'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* attackStateChangeHandler4;

void atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler4()
{
    attackStateChangeHandler4 = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler4

// @f4 0x142be7470
namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::attackStateChangeHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* attackStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler()
{
    attackStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler

// @f4 0x142be74c0
namespace ns_atexit_AnimationEventHandlers_InitSDM_gunDownStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::gunDownStateChangeHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* gunDownStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_gunDownStateChangeHandler()
{
    gunDownStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_gunDownStateChangeHandler

// @f4 0x142be74d0
namespace ns_atexit_AnimationEventHandlers_InitSDM_playerSneakStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::playerSneakStateChangeHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* playerSneakStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_playerSneakStateChangeHandler()
{
    playerSneakStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_playerSneakStateChangeHandler

// @f4 0x142be74e0
namespace ns_atexit_AnimationEventHandlers_InitSDM_readyStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::readyStateChangeHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* readyStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_readyStateChangeHandler()
{
    readyStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_readyStateChangeHandler

// @f4 0x142be74f0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerActionActivateDoneHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerActionActivateDoneHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerActionActivateDoneHandler;

void atexit_AnimationEventHandlers_InitSDM_registerActionActivateDoneHandler()
{
    registerActionActivateDoneHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerActionActivateDoneHandler

// @f4 0x142be7500
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAddRagdollHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAddRagdollHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAddRagdollHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAddRagdollHandler()
{
    registerAddRagdollHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAddRagdollHandler

// @f4 0x142be7510
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAllowRotationHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAllowRotationHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAllowRotationHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAllowRotationHandler()
{
    registerAllowRotationHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAllowRotationHandler

// @f4 0x142be7520
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraDeltaStartHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAnimatedCameraDeltaStartHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAnimatedCameraDeltaStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraDeltaStartHandler()
{
    registerAnimatedCameraDeltaStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraDeltaStartHandler

// @f4 0x142be7530
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraEndHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAnimatedCameraEndHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAnimatedCameraEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraEndHandler()
{
    registerAnimatedCameraEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraEndHandler

// @f4 0x142be7540
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraStartHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAnimatedCameraStartHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAnimatedCameraStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraStartHandler()
{
    registerAnimatedCameraStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraStartHandler

// @f4 0x142be7550
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimationDrivenHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAnimationDrivenHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAnimationDrivenHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAnimationDrivenHandler()
{
    registerAnimationDrivenHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimationDrivenHandler

// @f4 0x142be7560
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimationObjectDrawHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAnimationObjectDrawHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAnimationObjectDrawHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAnimationObjectDrawHandler()
{
    registerAnimationObjectDrawHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimationObjectDrawHandler

// @f4 0x142be7570
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimationObjectLoadHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAnimationObjectLoadHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAnimationObjectLoadHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAnimationObjectLoadHandler()
{
    registerAnimationObjectLoadHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimationObjectLoadHandler

// @f4 0x142be7580
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnticipateAttackHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAnticipateAttackHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAnticipateAttackHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAnticipateAttackHandler()
{
    registerAnticipateAttackHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnticipateAttackHandler

// @f4 0x142be7590
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerArrowAttachHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerArrowAttachHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerArrowAttachHandler;

void atexit_AnimationEventHandlers_InitSDM_registerArrowAttachHandler()
{
    registerArrowAttachHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerArrowAttachHandler

// @f4 0x142be75a0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerArrowDetachHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerArrowDetachHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerArrowDetachHandler;

void atexit_AnimationEventHandlers_InitSDM_registerArrowDetachHandler()
{
    registerArrowDetachHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerArrowDetachHandler

// @f4 0x142be75b0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttachReferenceHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAttachReferenceHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAttachReferenceHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAttachReferenceHandler()
{
    registerAttachReferenceHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttachReferenceHandler

// @f4 0x142be75c0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttackStopHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAttackStopHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAttackStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAttackStopHandler()
{
    registerAttackStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttackStopHandler

// @f4 0x142be75d0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttackWinEndHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAttackWinEndHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAttackWinEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAttackWinEndHandler()
{
    registerAttackWinEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttackWinEndHandler

// @f4 0x142be75e0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttackWinStartHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAttackWinStartHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAttackWinStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAttackWinStartHandler()
{
    registerAttackWinStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttackWinStartHandler

// @f4 0x142be75f0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundFadeHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAwakeSoundFadeHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAwakeSoundFadeHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundFadeHandler()
{
    registerAwakeSoundFadeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundFadeHandler

// @f4 0x142be7600
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundPauseHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAwakeSoundPauseHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAwakeSoundPauseHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundPauseHandler()
{
    registerAwakeSoundPauseHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundPauseHandler

// @f4 0x142be7610
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundResumeHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAwakeSoundResumeHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAwakeSoundResumeHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundResumeHandler()
{
    registerAwakeSoundResumeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundResumeHandler

// @f4 0x142be7620
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundStopHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerAwakeSoundStopHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAwakeSoundStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundStopHandler()
{
    registerAwakeSoundStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundStopHandler

// @f4 0x142be7630
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBedEnterHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerBedEnterHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerBedEnterHandler;

void atexit_AnimationEventHandlers_InitSDM_registerBedEnterHandler()
{
    registerBedEnterHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBedEnterHandler

// @f4 0x142be7640
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBedFurnitureExitHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerBedFurnitureExitHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerBedFurnitureExitHandler;

void atexit_AnimationEventHandlers_InitSDM_registerBedFurnitureExitHandler()
{
    registerBedFurnitureExitHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBedFurnitureExitHandler

// @f4 0x142be7650
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowDrawnHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerBowDrawnHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerBowDrawnHandler;

void atexit_AnimationEventHandlers_InitSDM_registerBowDrawnHandler()
{
    registerBowDrawnHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowDrawnHandler

// @f4 0x142be7660
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowReleaseHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerBowReleaseHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerBowReleaseHandler;

void atexit_AnimationEventHandlers_InitSDM_registerBowReleaseHandler()
{
    registerBowReleaseHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowReleaseHandler

// @f4 0x142be7670
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowZoomStartHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerBowZoomStartHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerBowZoomStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerBowZoomStartHandler()
{
    registerBowZoomStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowZoomStartHandler

// @f4 0x142be7680
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowZoomStopHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerBowZoomStopHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerBowZoomStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerBowZoomStopHandler()
{
    registerBowZoomStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowZoomStopHandler

// @f4 0x142be7690
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCameraOverrideStartHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerCameraOverrideStartHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerCameraOverrideStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerCameraOverrideStartHandler()
{
    registerCameraOverrideStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCameraOverrideStartHandler

// @f4 0x142be76a0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCameraOverrideStopHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerCameraOverrideStopHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerCameraOverrideStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerCameraOverrideStopHandler()
{
    registerCameraOverrideStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCameraOverrideStopHandler

// @f4 0x142be76b0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCameraShakeHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerCameraShakeHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerCameraShakeHandler;

void atexit_AnimationEventHandlers_InitSDM_registerCameraShakeHandler()
{
    registerCameraShakeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCameraShakeHandler

// @f4 0x142be76c0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerChairEnterHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerChairEnterHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerChairEnterHandler;

void atexit_AnimationEventHandlers_InitSDM_registerChairEnterHandler()
{
    registerChairEnterHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerChairEnterHandler

// @f4 0x142be76d0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerChairFurnitureExitHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerChairFurnitureExitHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerChairFurnitureExitHandler;

void atexit_AnimationEventHandlers_InitSDM_registerChairFurnitureExitHandler()
{
    registerChairFurnitureExitHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerChairFurnitureExitHandler

// @f4 0x142be76e0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCullFurnitureBoneHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerCullFurnitureBoneHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerCullFurnitureBoneHandler;

void atexit_AnimationEventHandlers_InitSDM_registerCullFurnitureBoneHandler()
{
    registerCullFurnitureBoneHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCullFurnitureBoneHandler

// @f4 0x142be76f0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCullWeaponsHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerCullWeaponsHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerCullWeaponsHandler;

void atexit_AnimationEventHandlers_InitSDM_registerCullWeaponsHandler()
{
    registerCullWeaponsHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCullWeaponsHandler

// @f4 0x142be7700
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDeathEmoteHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerDeathEmoteHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDeathEmoteHandler;

void atexit_AnimationEventHandlers_InitSDM_registerDeathEmoteHandler()
{
    registerDeathEmoteHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDeathEmoteHandler

// @f4 0x142be7710
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDeathStopHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerDeathStopHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDeathStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerDeathStopHandler()
{
    registerDeathStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDeathStopHandler

// @f4 0x142be7720
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDesyncInteractionHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerDesyncInteractionHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDesyncInteractionHandler;

void atexit_AnimationEventHandlers_InitSDM_registerDesyncInteractionHandler()
{
    registerDesyncInteractionHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDesyncInteractionHandler

// @f4 0x142be7730
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDialogueExitHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerDialogueExitHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDialogueExitHandler;

void atexit_AnimationEventHandlers_InitSDM_registerDialogueExitHandler()
{
    registerDialogueExitHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDialogueExitHandler

// @f4 0x142be7740
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDisableCharacterBumperHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerDisableCharacterBumperHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDisableCharacterBumperHandler;

void atexit_AnimationEventHandlers_InitSDM_registerDisableCharacterBumperHandler()
{
    registerDisableCharacterBumperHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDisableCharacterBumperHandler

// @f4 0x142be7750
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDisableCharacterPitchHandlerr {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerDisableCharacterPitchHandlerr'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDisableCharacterPitchHandlerr;

void atexit_AnimationEventHandlers_InitSDM_registerDisableCharacterPitchHandlerr()
{
    registerDisableCharacterPitchHandlerr = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDisableCharacterPitchHandlerr

// @f4 0x142be7760
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDisableCollisionHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerDisableCollisionHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDisableCollisionHandler;

void atexit_AnimationEventHandlers_InitSDM_registerDisableCollisionHandler()
{
    registerDisableCollisionHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDisableCollisionHandler

// @f4 0x142be7770
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDoNotInterruptAnimationHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerDoNotInterruptAnimationHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDoNotInterruptAnimationHandler;

void atexit_AnimationEventHandlers_InitSDM_registerDoNotInterruptAnimationHandler()
{
    registerDoNotInterruptAnimationHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDoNotInterruptAnimationHandler

// @f4 0x142be7780
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEjectShellCasingHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerEjectShellCasingHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerEjectShellCasingHandler;

void atexit_AnimationEventHandlers_InitSDM_registerEjectShellCasingHandler()
{
    registerEjectShellCasingHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEjectShellCasingHandler

// @f4 0x142be7790
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEnableCharacterBumperHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerEnableCharacterBumperHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerEnableCharacterBumperHandler;

void atexit_AnimationEventHandlers_InitSDM_registerEnableCharacterBumperHandler()
{
    registerEnableCharacterBumperHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEnableCharacterBumperHandler

// @f4 0x142be77a0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEnableCharacterPitchHandlerr {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerEnableCharacterPitchHandlerr'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerEnableCharacterPitchHandlerr;

void atexit_AnimationEventHandlers_InitSDM_registerEnableCharacterPitchHandlerr()
{
    registerEnableCharacterPitchHandlerr = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEnableCharacterPitchHandlerr

// @f4 0x142be77b0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEnableCollisionHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerEnableCollisionHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerEnableCollisionHandler;

void atexit_AnimationEventHandlers_InitSDM_registerEnableCollisionHandler()
{
    registerEnableCollisionHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEnableCollisionHandler

// @f4 0x142be77c0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEndSummonAnimationHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerEndSummonAnimationHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerEndSummonAnimationHandler;

void atexit_AnimationEventHandlers_InitSDM_registerEndSummonAnimationHandler()
{
    registerEndSummonAnimationHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEndSummonAnimationHandler

// @f4 0x142be77d0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFaceEmotionalIdleHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerFaceEmotionalIdleHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFaceEmotionalIdleHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFaceEmotionalIdleHandler()
{
    registerFaceEmotionalIdleHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFaceEmotionalIdleHandler

// @f4 0x142be77e0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionEndHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerFlightActionEndHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightActionEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightActionEndHandler()
{
    registerFlightActionEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionEndHandler

// @f4 0x142be77f0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionEntryEndHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerFlightActionEntryEndHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightActionEntryEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightActionEntryEndHandler()
{
    registerFlightActionEntryEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionEntryEndHandler

// @f4 0x142be7800
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionGrabHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerFlightActionGrabHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightActionGrabHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightActionGrabHandler()
{
    registerFlightActionGrabHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionGrabHandler

// @f4 0x142be7810
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerFlightActionHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightActionHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightActionHandler()
{
    registerFlightActionHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionHandler

// @f4 0x142be7820
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionReleaseHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerFlightActionReleaseHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightActionReleaseHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightActionReleaseHandler()
{
    registerFlightActionReleaseHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionReleaseHandler

// @f4 0x142be7830
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightCrashLandStartHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerFlightCrashLandStartHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightCrashLandStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightCrashLandStartHandler()
{
    registerFlightCrashLandStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightCrashLandStartHandler

// @f4 0x142be7840
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightCruisingHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerFlightCruisingHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightCruisingHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightCruisingHandler()
{
    registerFlightCruisingHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightCruisingHandler

// @f4 0x142be7850
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightHoveringHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerFlightHoveringHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightHoveringHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightHoveringHandler()
{
    registerFlightHoveringHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightHoveringHandler

// @f4 0x142be7860
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightLandEndHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerFlightLandEndHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightLandEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightLandEndHandler()
{
    registerFlightLandEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightLandEndHandler

// @f4 0x142be7870
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightLandHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerFlightLandHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightLandHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightLandHandler()
{
    registerFlightLandHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightLandHandler

// @f4 0x142be7880
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightLandingHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerFlightLandingHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightLandingHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightLandingHandler()
{
    registerFlightLandingHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightLandingHandler

// @f4 0x142be7890
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightPerchingHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerFlightPerchingHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightPerchingHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightPerchingHandler()
{
    registerFlightPerchingHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightPerchingHandler

// @f4 0x142be78a0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightTakeOffHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerFlightTakeOffHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightTakeOffHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightTakeOffHandler()
{
    registerFlightTakeOffHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightTakeOffHandler

// @f4 0x142be78b0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerGetUpEndHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerGetUpEndHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerGetUpEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerGetUpEndHandler()
{
    registerGetUpEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerGetUpEndHandler

// @f4 0x142be78c0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerGetUpStartHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerGetUpStartHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerGetUpStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerGetUpStartHandler()
{
    registerGetUpStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerGetUpStartHandler

// @f4 0x142be78d0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingOffHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerHeadTrackingOffHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerHeadTrackingOffHandler;

void atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingOffHandler()
{
    registerHeadTrackingOffHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingOffHandler

// @f4 0x142be78e0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingOnHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerHeadTrackingOnHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerHeadTrackingOnHandler;

void atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingOnHandler()
{
    registerHeadTrackingOnHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingOnHandler

// @f4 0x142be78f0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingRotationOffHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerHeadTrackingRotationOffHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerHeadTrackingRotationOffHandler;

void atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingRotationOffHandler()
{
    registerHeadTrackingRotationOffHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingRotationOffHandler

// @f4 0x142be7900
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingRotationOnHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerHeadTrackingRotationOnHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerHeadTrackingRotationOnHandler;

void atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingRotationOnHandler()
{
    registerHeadTrackingRotationOnHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingRotationOnHandler

// @f4 0x142be7910
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHitFrameHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerHitFrameHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerHitFrameHandler;

void atexit_AnimationEventHandlers_InitSDM_registerHitFrameHandler()
{
    registerHitFrameHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHitFrameHandler

// @f4 0x142be7920
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHolotapeLoadedHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerHolotapeLoadedHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerHolotapeLoadedHandler;

void atexit_AnimationEventHandlers_InitSDM_registerHolotapeLoadedHandler()
{
    registerHolotapeLoadedHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHolotapeLoadedHandler

// @f4 0x142be7930
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerIdleDialogueEnterHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerIdleDialogueEnterHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerIdleDialogueEnterHandler;

void atexit_AnimationEventHandlers_InitSDM_registerIdleDialogueEnterHandler()
{
    registerIdleDialogueEnterHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerIdleDialogueEnterHandler

// @f4 0x142be7940
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerIdleFlavorHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerIdleFlavorHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerIdleFlavorHandler;

void atexit_AnimationEventHandlers_InitSDM_registerIdleFlavorHandler()
{
    registerIdleFlavorHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerIdleFlavorHandler

// @f4 0x142be7950
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerInterruptCastHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerInterruptCastHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerInterruptCastHandler;

void atexit_AnimationEventHandlers_InitSDM_registerInterruptCastHandler()
{
    registerInterruptCastHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerInterruptCastHandler

// @f4 0x142be7960
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerJumpHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerJumpHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerJumpHandler;

void atexit_AnimationEventHandlers_InitSDM_registerJumpHandler()
{
    registerJumpHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerJumpHandler

// @f4 0x142be7970
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKillActorHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerKillActorHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerKillActorHandler;

void atexit_AnimationEventHandlers_InitSDM_registerKillActorHandler()
{
    registerKillActorHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKillActorHandler

// @f4 0x142be7980
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKillMoveEndHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerKillMoveEndHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerKillMoveEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerKillMoveEndHandler()
{
    registerKillMoveEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKillMoveEndHandler

// @f4 0x142be7990
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKillMoveStartHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerKillMoveStartHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerKillMoveStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerKillMoveStartHandler()
{
    registerKillMoveStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKillMoveStartHandler

// @f4 0x142be79a0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKnockdownHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerKnockdownHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerKnockdownHandler;

void atexit_AnimationEventHandlers_InitSDM_registerKnockdownHandler()
{
    registerKnockdownHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKnockdownHandler

// @f4 0x142be79b0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKnockdownTargetHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerKnockdownTargetHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerKnockdownTargetHandler;

void atexit_AnimationEventHandlers_InitSDM_registerKnockdownTargetHandler()
{
    registerKnockdownTargetHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKnockdownTargetHandler

// @f4 0x142be79c0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerLeftHandSpellCastHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerLeftHandSpellCastHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerLeftHandSpellCastHandler;

void atexit_AnimationEventHandlers_InitSDM_registerLeftHandSpellCastHandler()
{
    registerLeftHandSpellCastHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerLeftHandSpellCastHandler

// @f4 0x142be79d0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerLeftHandSpellFireHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerLeftHandSpellFireHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerLeftHandSpellFireHandler;

void atexit_AnimationEventHandlers_InitSDM_registerLeftHandSpellFireHandler()
{
    registerLeftHandSpellFireHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerLeftHandSpellFireHandler

// @f4 0x142be79e0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerLoopingActivateHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerLoopingActivateHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerLoopingActivateHandler;

void atexit_AnimationEventHandlers_InitSDM_registerLoopingActivateHandler()
{
    registerLoopingActivateHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerLoopingActivateHandler

// @f4 0x142be79f0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerMotionDrivenHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerMotionDrivenHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerMotionDrivenHandler;

void atexit_AnimationEventHandlers_InitSDM_registerMotionDrivenHandler()
{
    registerMotionDrivenHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerMotionDrivenHandler

// @f4 0x142be7a00
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerMountDismountEndHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerMountDismountEndHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerMountDismountEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerMountDismountEndHandler()
{
    registerMountDismountEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerMountDismountEndHandler

// @f4 0x142be7a10
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerNPCAttachHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerNPCAttachHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerNPCAttachHandler;

void atexit_AnimationEventHandlers_InitSDM_registerNPCAttachHandler()
{
    registerNPCAttachHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerNPCAttachHandler

// @f4 0x142be7a20
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerNPCDetachHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerNPCDetachHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerNPCDetachHandler;

void atexit_AnimationEventHandlers_InitSDM_registerNPCDetachHandler()
{
    registerNPCDetachHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerNPCDetachHandler

// @f4 0x142be7a30
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPairedAttackDialogueHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerPairedAttackDialogueHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPairedAttackDialogueHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPairedAttackDialogueHandler()
{
    registerPairedAttackDialogueHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPairedAttackDialogueHandler

// @f4 0x142be7a40
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPairedStopHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerPairedStopHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPairedStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPairedStopHandler()
{
    registerPairedStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPairedStopHandler

// @f4 0x142be7a50
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPerformActivationHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerPerformActivationHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPerformActivationHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPerformActivationHandler()
{
    registerPerformActivationHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPerformActivationHandler

// @f4 0x142be7a60
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPickNewIdleHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerPickNewIdleHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPickNewIdleHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPickNewIdleHandler()
{
    registerPickNewIdleHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPickNewIdleHandler

// @f4 0x142be7a70
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPipboyBootSequenceHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerPipboyBootSequenceHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPipboyBootSequenceHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPipboyBootSequenceHandler()
{
    registerPipboyBootSequenceHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPipboyBootSequenceHandler

// @f4 0x142be7a80
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPitchOverrideEndHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerPitchOverrideEndHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPitchOverrideEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPitchOverrideEndHandler()
{
    registerPitchOverrideEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPitchOverrideEndHandler

// @f4 0x142be7a90
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPitchOverrideStartHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerPitchOverrideStartHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPitchOverrideStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPitchOverrideStartHandler()
{
    registerPitchOverrideStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPitchOverrideStartHandler

// @f4 0x142be7aa0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerBedEnterHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerPlayerBedEnterHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPlayerBedEnterHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPlayerBedEnterHandler()
{
    registerPlayerBedEnterHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerBedEnterHandler

// @f4 0x142be7ab0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerChairEnterHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerPlayerChairEnterHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPlayerChairEnterHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPlayerChairEnterHandler()
{
    registerPlayerChairEnterHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerChairEnterHandler

// @f4 0x142be7ac0
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerPlayerFastEquipSoundHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPlayerFastEquipSoundHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPlayerFastEquipSoundHandler()
{
    registerPlayerFastEquipSoundHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}

// @f4 0x142be7ad0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerFurnitureExitHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerPlayerFurnitureExitHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPlayerFurnitureExitHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPlayerFurnitureExitHandler()
{
    registerPlayerFurnitureExitHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerFurnitureExitHandler

// @f4 0x142be7ae0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerTerminalEnterHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerPlayerTerminalEnterHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPlayerTerminalEnterHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPlayerTerminalEnterHandler()
{
    registerPlayerTerminalEnterHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerTerminalEnterHandler

// @f4 0x142be7af0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRagdollAndGetUpHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerRagdollAndGetUpHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerRagdollAndGetUpHandler;

void atexit_AnimationEventHandlers_InitSDM_registerRagdollAndGetUpHandler()
{
    registerRagdollAndGetUpHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRagdollAndGetUpHandler

// @f4 0x142be7b00
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRecoilStopHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerRecoilStopHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerRecoilStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerRecoilStopHandler()
{
    registerRecoilStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRecoilStopHandler

// @f4 0x142be7b10
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerReevaluateGraphStateHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerReevaluateGraphStateHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerReevaluateGraphStateHandler;

void atexit_AnimationEventHandlers_InitSDM_registerReevaluateGraphStateHandler()
{
    registerReevaluateGraphStateHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerReevaluateGraphStateHandler

// @f4 0x142be7b20
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRemCharConHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerRemCharConHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerRemCharConHandler;

void atexit_AnimationEventHandlers_InitSDM_registerRemCharConHandler()
{
    registerRemCharConHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRemCharConHandler

// @f4 0x142be7b30
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRemRagdollHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerRemRagdollHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerRemRagdollHandler;

void atexit_AnimationEventHandlers_InitSDM_registerRemRagdollHandler()
{
    registerRemRagdollHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRemRagdollHandler

// @f4 0x142be7b40
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRightHandSpellCastHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerRightHandSpellCastHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerRightHandSpellCastHandler;

void atexit_AnimationEventHandlers_InitSDM_registerRightHandSpellCastHandler()
{
    registerRightHandSpellCastHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRightHandSpellCastHandler

// @f4 0x142be7b50
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRightHandSpellFireHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerRightHandSpellFireHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerRightHandSpellFireHandler;

void atexit_AnimationEventHandlers_InitSDM_registerRightHandSpellFireHandler()
{
    registerRightHandSpellFireHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRightHandSpellFireHandler

// @f4 0x142be7b60
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerSandManKillHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerSandManKillHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerSandManKillHandler;

void atexit_AnimationEventHandlers_InitSDM_registerSandManKillHandler()
{
    registerSandManKillHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerSandManKillHandler

// @f4 0x142be7b70
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStaggeredStopHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerStaggeredStopHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerStaggeredStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerStaggeredStopHandler()
{
    registerStaggeredStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStaggeredStopHandler

// @f4 0x142be7b80
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStartFloatingHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerStartFloatingHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerStartFloatingHandler;

void atexit_AnimationEventHandlers_InitSDM_registerStartFloatingHandler()
{
    registerStartFloatingHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStartFloatingHandler

// @f4 0x142be7b90
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStartPCapVoiceHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerStartPCapVoiceHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerStartPCapVoiceHandler;

void atexit_AnimationEventHandlers_InitSDM_registerStartPCapVoiceHandler()
{
    registerStartPCapVoiceHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStartPCapVoiceHandler

// @f4 0x142be7ba0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStopFloatingHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerStopFloatingHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerStopFloatingHandler;

void atexit_AnimationEventHandlers_InitSDM_registerStopFloatingHandler()
{
    registerStopFloatingHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStopFloatingHandler

// @f4 0x142be7bb0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStopMountCameraHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerStopMountCameraHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerStopMountCameraHandler;

void atexit_AnimationEventHandlers_InitSDM_registerStopMountCameraHandler()
{
    registerStopMountCameraHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStopMountCameraHandler

// @f4 0x142be7bc0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerSyncDeferDeathHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerSyncDeferDeathHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerSyncDeferDeathHandler;

void atexit_AnimationEventHandlers_InitSDM_registerSyncDeferDeathHandler()
{
    registerSyncDeferDeathHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerSyncDeferDeathHandler

// @f4 0x142be7bd0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerSyncEarlyExitHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerSyncEarlyExitHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerSyncEarlyExitHandler;

void atexit_AnimationEventHandlers_InitSDM_registerSyncEarlyExitHandler()
{
    registerSyncEarlyExitHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerSyncEarlyExitHandler

// @f4 0x142be7be0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUncullBoneHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerUncullBoneHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerUncullBoneHandler;

void atexit_AnimationEventHandlers_InitSDM_registerUncullBoneHandler()
{
    registerUncullBoneHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUncullBoneHandler

// @f4 0x142be7bf0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUncullFurnitureBoneHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerUncullFurnitureBoneHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerUncullFurnitureBoneHandler;

void atexit_AnimationEventHandlers_InitSDM_registerUncullFurnitureBoneHandler()
{
    registerUncullFurnitureBoneHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUncullFurnitureBoneHandler

// @f4 0x142be7c00
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUncullWeaponsHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerUncullWeaponsHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerUncullWeaponsHandler;

void atexit_AnimationEventHandlers_InitSDM_registerUncullWeaponsHandler()
{
    registerUncullWeaponsHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUncullWeaponsHandler

// @f4 0x142be7c10
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUpdateSightedHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerUpdateSightedHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerUpdateSightedHandler;

void atexit_AnimationEventHandlers_InitSDM_registerUpdateSightedHandler()
{
    registerUpdateSightedHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUpdateSightedHandler

// @f4 0x142be7c20
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUseStealthBoyHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerUseStealthBoyHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerUseStealthBoyHandler;

void atexit_AnimationEventHandlers_InitSDM_registerUseStealthBoyHandler()
{
    registerUseStealthBoyHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUseStealthBoyHandler

// @f4 0x142be7c30
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUseStimpakHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerUseStimpakHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerUseStimpakHandler;

void atexit_AnimationEventHandlers_InitSDM_registerUseStimpakHandler()
{
    registerUseStimpakHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUseStimpakHandler

// @f4 0x142be7c40
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerVoiceSpellCastHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerVoiceSpellCastHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerVoiceSpellCastHandler;

void atexit_AnimationEventHandlers_InitSDM_registerVoiceSpellCastHandler()
{
    registerVoiceSpellCastHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerVoiceSpellCastHandler

// @f4 0x142be7c50
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerVoiceSpellFireHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerVoiceSpellFireHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerVoiceSpellFireHandler;

void atexit_AnimationEventHandlers_InitSDM_registerVoiceSpellFireHandler()
{
    registerVoiceSpellFireHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerVoiceSpellFireHandler

// @f4 0x142be7c60
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponAttachHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerWeaponAttachHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerWeaponAttachHandler;

void atexit_AnimationEventHandlers_InitSDM_registerWeaponAttachHandler()
{
    registerWeaponAttachHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponAttachHandler

// @f4 0x142be7c70
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponBeginDrawHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerWeaponBeginDrawHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerWeaponBeginDrawHandler;

void atexit_AnimationEventHandlers_InitSDM_registerWeaponBeginDrawHandler()
{
    registerWeaponBeginDrawHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponBeginDrawHandler

// @f4 0x142be7c80
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponBeginSheatheHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerWeaponBeginSheatheHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerWeaponBeginSheatheHandler;

void atexit_AnimationEventHandlers_InitSDM_registerWeaponBeginSheatheHandler()
{
    registerWeaponBeginSheatheHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponBeginSheatheHandler

// @f4 0x142be7c90
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponDetachHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerWeaponDetachHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerWeaponDetachHandler;

void atexit_AnimationEventHandlers_InitSDM_registerWeaponDetachHandler()
{
    registerWeaponDetachHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponDetachHandler

// @f4 0x142be7ca0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponDrawHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerWeaponDrawHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerWeaponDrawHandler;

void atexit_AnimationEventHandlers_InitSDM_registerWeaponDrawHandler()
{
    registerWeaponDrawHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponDrawHandler

// @f4 0x142be7cb0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponSheatheHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerWeaponSheatheHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerWeaponSheatheHandler;

void atexit_AnimationEventHandlers_InitSDM_registerWeaponSheatheHandler()
{
    registerWeaponSheatheHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponSheatheHandler

// @f4 0x142be7cc0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponSwingHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerWeaponSwingHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerWeaponSwingHandler;

void atexit_AnimationEventHandlers_InitSDM_registerWeaponSwingHandler()
{
    registerWeaponSwingHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponSwingHandler

// @f4 0x142be7cd0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerZeroPitchHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::registerZeroPitchHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerZeroPitchHandler;

void atexit_AnimationEventHandlers_InitSDM_registerZeroPitchHandler()
{
    registerZeroPitchHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerZeroPitchHandler

// @f4 0x142be7ce0
namespace ns_atexit_AnimationEventHandlers_InitSDM_relaxedStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::relaxedStateChangeHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* relaxedStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_relaxedStateChangeHandler()
{
    relaxedStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_relaxedStateChangeHandler

// @f4 0x142be7cf0
namespace ns_atexit_AnimationEventHandlers_InitSDM_reloadCompleteHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::reloadCompleteHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* reloadCompleteHandler;

void atexit_AnimationEventHandlers_InitSDM_reloadCompleteHandler()
{
    reloadCompleteHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_reloadCompleteHandler

// @f4 0x142be7d00
namespace ns_atexit_AnimationEventHandlers_InitSDM_reloadStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::reloadStateChangeHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* reloadStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_reloadStateChangeHandler()
{
    reloadStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_reloadStateChangeHandler

// @f4 0x142be7d50
namespace ns_atexit_AnimationEventHandlers_InitSDM_sightedStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::sightedStateChangeHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* sightedStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_sightedStateChangeHandler()
{
    sightedStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_sightedStateChangeHandler

// @f4 0x142be7d60
namespace ns_atexit_AnimationEventHandlers_InitSDM_sneakStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::sneakStateChangeHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* sneakStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_sneakStateChangeHandler()
{
    sneakStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_sneakStateChangeHandler

// @f4 0x142be7d70
namespace ns_atexit_AnimationEventHandlers_InitSDM_weaponFireHandler {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'AnimationEventHandlers::InitSDM::weaponFireHandler'

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* weaponFireHandler;

void atexit_AnimationEventHandlers_InitSDM_weaponFireHandler()
{
    weaponFireHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_weaponFireHandler
