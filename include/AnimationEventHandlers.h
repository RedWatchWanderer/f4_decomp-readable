// AnimationEventHandlers.h: the objects that handle the animation events of an actor, one class for each kind of event
// src: PC_PDB_2019 (the type records: bases and methods)
#pragma once
#include "f4_common.h"
#include "IHandlerFunctor.h"

class Actor;
class BSFixedString;
class BGSEquipIndex;

class ActionActivateDoneHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AddRagdollHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AlertStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AllowRotationHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AnimatedCameraDeltaStartHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AnimatedCameraEndHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AnimatedCameraStartHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AnimationDrivenHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AnimationObjectDrawHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AnimationObjectLoadHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AnticipateAttackHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class ArrowAttachHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class ArrowDetachHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AttachReferenceHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AttackStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    void HandleAttackStateChange(Actor&, const BSFixedString&, BGSEquipIndex);
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AttackStateChangeHandler0 : public AttackStateChangeHandler
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AttackStateChangeHandler1 : public AttackStateChangeHandler
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AttackStateChangeHandler2 : public AttackStateChangeHandler
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AttackStateChangeHandler3 : public AttackStateChangeHandler
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AttackStateChangeHandler4 : public AttackStateChangeHandler
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AttackStopHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AttackWinEndHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AttackWinStartHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AwakeSoundFadeHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AwakeSoundPauseHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AwakeSoundResumeHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class AwakeSoundStopHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class BedEnterHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class BedFurnitureExitHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class BowDrawnHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class BowReleaseHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class BowZoomStartHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class BowZoomStopHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class CameraOverrideStartHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class CameraOverrideStopHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class CameraShakeHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class ChairEnterHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class ChairFurnitureExitHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class CullFurnitureBoneHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class CullWeaponsHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class DeathEmoteHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class DeathStopHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class DesyncInteractionHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class DisableCharacterBumperHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class DisableCharacterPitchHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class DisableCollisionHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class DoNotInterruptAnimationHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class EjectShellCasingHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class EnableCharacterBumperHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class EnableCharacterPitchHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class EnableCollisionHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class EndSummonAnimationHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class FaceEmotionalIdleHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class FlightActionEndHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class FlightActionEntryEndHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class FlightActionGrabHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class FlightActionHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class FlightActionReleaseHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class FlightCrashLandStartHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class FlightCruisingHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class FlightHoveringHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class FlightLandEndHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class FlightLandHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class FlightLandingHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class FlightPerchingHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class FlightTakeOffHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class GetUpEndHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class GetUpStartHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class GunDownStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class HeadTrackingOffHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class HeadTrackingOnHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class HeadTrackingRotationOffHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class HeadTrackingRotationOnHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class HitFrameHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class HolotapeLoadedHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class IdleDialogueEnterHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class IdleDialogueExitHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class IdleFlavorHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class InterruptCastHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class JumpAnimEventHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class KillActorHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class KillMoveEndHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class KillMoveStartHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class KnockdownHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class KnockdownTargetHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class LeftHandSpellCastHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class LeftHandSpellFireHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class LoopingActivateHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class MotionDrivenHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class MountDismountEndHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class NPCAttachHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class NPCDetachHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class PairedAttackDialogueHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class PairedStopHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class PerformActivationHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class PickNewIdleHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class PipboyBootSequenceHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class PitchOverrideEndHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class PitchOverrideStartHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class PlayerBedEnterHandler : public BedEnterHandler
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class PlayerChairEnterHandler : public ChairEnterHandler
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class PlayerFastEquipSoundHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class PlayerFurnitureExitHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class PlayerSightedStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class PlayerSneakStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class PlayerTerminalEnterHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class RagdollAndGetUpHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class RagdollStartHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class ReadyStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class RecoilStopHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class ReevaluateGraphStateHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class RelaxedStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class ReloadCompleteHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class ReloadStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class RemoveRagdollHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class RightHandSpellCastHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class RightHandSpellFireHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class SandManKillHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class SightedStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class SneakStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class StaggeredStopHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class StartFloatingHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class StartPCapVoiceHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class StopFloatingHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class StopMountCameraHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class SyncDeferDeathHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class SyncEarlyExitHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class UncullBoneHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class UncullFurnitureBoneHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class UncullWeaponsHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class UpdateSightedHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class UseStealthBoyHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class UseStimpakHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class VoiceSpellCastHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class VoiceSpellFireHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class WeaponAttachHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class WeaponBeginDrawHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class WeaponBeginSheatheHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class WeaponDetachHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class WeaponDrawHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class WeaponFireHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class WeaponSheatheHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class WeaponSwingHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

class ZeroPitchHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};
