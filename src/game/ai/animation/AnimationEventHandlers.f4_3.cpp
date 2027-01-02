// Functions of game/ai/animation/AnimationEventHandlers in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "IHandlerFunctor.h"
#include "AnimationEventHandlers.h"
#include "BSTCreateFactory.inl"

// @f4 0x140f875b0  bssystem/bstcreatefactory.h:110
class Actor;
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87610  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87670  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AlertStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f876d0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87730  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87790  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f877f0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87850  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f878b0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87910  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87970  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f879d0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87a30  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87a90  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87af0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87b50  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87bb0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87c10  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87c70  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87cd0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87d30  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87d90  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87df0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AttackWinStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87e50  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87eb0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87f10  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87f70  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f87fd0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88030  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88090  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f880f0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88150  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f881b0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88210  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88270  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f882d0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88330  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88390  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f883f0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88450  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f884b0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88510  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88570  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f885d0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88630  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88690  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f886f0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88750  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f887b0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88810  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88870  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f888d0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88930  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88990  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f889f0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88a50  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88ab0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88b10  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88b70  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88bd0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<FlightCruisingHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88c30  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<FlightHoveringHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88c90  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88cf0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88d50  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88db0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88e10  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88e70  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88ed0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<GetUpStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88f30  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<GunDownStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88f90  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f88ff0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89050  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<HeadTrackingRotationOffHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f890b0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89110  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89170  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f891d0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89230  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<IdleDialogueExitHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89290  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f892f0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89350  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f893b0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89410  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<KillMoveEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89470  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f894d0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89530  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89590  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f895f0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89650  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f896b0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89710  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89770  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<NPCAttachHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f897d0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89830  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89890  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f898f0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89950  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f899b0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89a10  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89a70  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89ad0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89b30  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89b90  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89bf0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89c50  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89cb0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89d10  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89d70  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89dd0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89e30  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89e90  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89ef0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89f50  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f89fb0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a010  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a070  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a0d0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a130  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a190  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a1f0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a250  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a2b0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a310  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<StartFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a370  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a3d0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a430  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a490  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a4f0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<SyncEarlyExitHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a550  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a5b0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<UncullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a610  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a670  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<UpdateSightedHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a6d0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a730  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a790  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a7f0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a850  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a8b0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a910  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a970  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8a9d0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8aa30  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<WeaponFireHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8aa90  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8aaf0  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<WeaponSwingHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;

// @f4 0x140f8ab50  bssystem/bstcreatefactory.h:110
template IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>::Create() const;
