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
#include "BSTCreateFactoryManager.h"

// @f4 0x140f72680  bssystem/bstcreatefactory.h:124
class Actor;
template AutoRegisterCreator<ActionActivateDoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f726d0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AddRagdollHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72720  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AlertStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72770  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AllowRotationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f727c0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AnimatedCameraDeltaStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72810  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AnimatedCameraEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72860  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AnimatedCameraStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f728b0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AnimationDrivenHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72900  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AnimationObjectDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72950  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AnimationObjectLoadHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f729a0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AnticipateAttackHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f729f0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<ArrowAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72a40  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<ArrowDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72a90  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AttachReferenceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72ae0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AttackStateChangeHandler0, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72b30  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AttackStateChangeHandler1, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72b80  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AttackStateChangeHandler2, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72bd0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AttackStateChangeHandler3, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72c20  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AttackStateChangeHandler4, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72c70  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AttackStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72cc0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AttackStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72d10  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AttackWinEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72d60  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AttackWinStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72db0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AwakeSoundFadeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72e00  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AwakeSoundPauseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72e50  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AwakeSoundResumeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72ea0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<AwakeSoundStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72ef0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BedEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72f40  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BedFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72f90  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BowDrawnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f72fe0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BowReleaseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73030  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BowZoomStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73080  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BowZoomStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f730d0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CameraOverrideStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73120  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CameraOverrideStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73170  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CameraShakeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f731c0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<ChairEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73210  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<ChairFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73260  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CullFurnitureBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f732b0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CullWeaponsHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73300  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<DeathEmoteHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73350  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<DeathStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f733a0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<DesyncInteractionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f733f0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<DisableCharacterBumperHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73440  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<DisableCharacterPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73490  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<DisableCollisionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f734e0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<DoNotInterruptAnimationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73530  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<EjectShellCasingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73580  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<EnableCharacterBumperHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f735d0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<EnableCharacterPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73620  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<EnableCollisionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73670  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<EndSummonAnimationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f736c0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<FaceEmotionalIdleHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73710  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<FlightActionEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73760  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<FlightActionEntryEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f737b0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<FlightActionGrabHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73800  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<FlightActionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73850  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<FlightActionReleaseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f738a0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<FlightCrashLandStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f738f0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<FlightCruisingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73940  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<FlightHoveringHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73990  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<FlightLandEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f739e0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<FlightLandHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73a30  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<FlightLandingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73a80  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<FlightPerchingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73ad0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<FlightTakeOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73b20  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<GetUpEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73b70  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<GetUpStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73bc0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<GunDownStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73c10  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<HeadTrackingOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73c60  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<HeadTrackingOnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73cb0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<HeadTrackingRotationOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73d00  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<HeadTrackingRotationOnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73d50  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<HitFrameHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73da0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<HolotapeLoadedHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73df0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<IdleDialogueEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73e40  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<IdleDialogueExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73e90  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<IdleFlavorHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73ee0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<InterruptCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73f30  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<JumpAnimEventHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73f80  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<KillActorHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f73fd0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<KillMoveEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74020  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<KillMoveStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74070  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<KnockdownHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f740c0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<KnockdownTargetHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74110  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<LeftHandSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74160  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<LeftHandSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f741b0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<LoopingActivateHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74200  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MotionDrivenHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74250  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MountDismountEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f742a0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<NPCAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f742f0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<NPCDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74340  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PairedAttackDialogueHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74390  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PairedStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f743e0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PerformActivationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74430  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PickNewIdleHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74480  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PipboyBootSequenceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f744d0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PitchOverrideEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74520  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PitchOverrideStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74570  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PlayerBedEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f745c0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PlayerChairEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74610  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PlayerFastEquipSoundHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74660  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PlayerFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f746b0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PlayerSightedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74700  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PlayerSneakStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74750  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PlayerTerminalEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f747a0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<RagdollAndGetUpHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f747f0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<RagdollStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74840  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<ReadyStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74890  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<RecoilStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f748e0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<ReevaluateGraphStateHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74930  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<RelaxedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74980  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<ReloadCompleteHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f749d0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<ReloadStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74a20  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<RemoveRagdollHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74a70  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<RightHandSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74ac0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<RightHandSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74b10  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<SandManKillHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74b60  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<SightedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74bb0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<SneakStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74c00  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<StaggeredStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74c50  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<StartFloatingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74ca0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<StartPCapVoiceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74cf0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<StopFloatingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74d40  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<StopMountCameraHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74d90  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<SyncDeferDeathHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74de0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<SyncEarlyExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74e30  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<UncullBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74e80  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<UncullFurnitureBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74ed0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<UncullWeaponsHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74f20  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<UpdateSightedHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74f70  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<UseStealthBoyHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f74fc0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<UseStimpakHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f75010  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<VoiceSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f75060  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<VoiceSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f750b0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<WeaponAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f75100  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<WeaponBeginDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f75150  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<WeaponBeginSheatheHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f751a0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<WeaponDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f751f0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<WeaponDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f75240  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<WeaponFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f75290  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<WeaponSheatheHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f752e0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<WeaponSwingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f75330  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f75380  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f753d0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75420  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AlertStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75470  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f754c0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75510  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75560  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f755b0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75600  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75650  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f756a0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f756f0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75740  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75790  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f757e0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75830  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75880  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f758d0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75920  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75970  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f759c0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75a10  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75a60  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AttackWinStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75ab0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75b00  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75b50  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75ba0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75bf0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75c40  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75c90  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75ce0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75d30  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75d80  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75dd0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75e20  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75e70  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75ec0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75f10  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75f60  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f75fb0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76000  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76050  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f760a0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f760f0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76140  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76190  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f761e0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76230  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76280  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f762d0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76320  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76370  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f763c0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76410  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76460  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f764b0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76500  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76550  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f765a0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f765f0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<FlightCruisingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76640  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<FlightHoveringHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76690  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f766e0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76730  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76780  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f767d0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76820  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76870  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<GetUpStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f768c0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<GunDownStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76910  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76960  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f769b0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<HeadTrackingRotationOffHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76a00  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76a50  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76aa0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76af0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76b40  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<IdleDialogueExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76b90  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76be0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76c30  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f76c80  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::AutoRegisterFactory(const BSFixedString&);
