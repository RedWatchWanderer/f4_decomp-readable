// TaskQueueInterface: class, puts tasks for the main thread into queues and carries them out
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
// Not declared, because a type in it has no shared header: QueueHavokMotionChange.
#pragma once
#include "f4_common.h"
#include "enums/BIPED_PART.h"
#include "enums/COL_LAYER.h"
#include "enums/MagicSystem.h"
#include "enums/FLY_STATE.h"
#include "enums/DEFAULT_OBJECT.h"

template <class T> class BGSObjectInstanceT;
template <class T> class NiPointer;
template<class T0, class T1> class BSPointerHandle;
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<int V0, int V1> class BSUntypedPointerHandle;
class ActiveEffect;
class Actor;
class ActorValueInfo;
class AlchemyItem;
class BGSDecalEmitter;
class BGSEquipIndex;
class BGSHeadPart;
class BGSInventoryItem;
class BGSMaterialSwap;
class BGSPerk;
class BGSTextureSet;
class BSFaceGenPendingHeadData;
class BSFixedString;
class BSGeometry;
struct BSPackedTask;
class BSPackedTaskQueue;
class BSTempEffect;
class CombatQueuedEvent;
class Crime;
struct DISMEMBER_DATA;
class EffectItem;
class Hazard;
class HitData;
class MagicItem;
class NiAVObject;
class NiColor;
class NiColorA;
class NiNode;
class NiPoint3;
class Projectile;
class QueuedAnimationObject;
class ShaderReferenceEffect;
class SpellItem;
class TESAmmo;
class TESBoundObject;
class TESObjectCELL;
class TESObjectLIGH;
class TESObjectREFR;
class TESObjectWEAP;
class TESTopicInfo;
class TESWeather;
class TESWorldSpace;
class VatsEffectTarget;
class bhkNPCollisionObject;
class bhkWorld;
namespace BSDismember { struct LimbInput; }
namespace MagicUtilities { struct QuickReleaseParameters; }

class TaskQueueInterface
{
public:
    enum PACKED_TASK_TYPES
    {
        TASK_EXAMPLE_PRINT_FLOAT = 0,
        TASK_EXAMPLE_PRINT_INT = 1,
        TASK_SKY_EMITTANCE_UPDATE = 2,
        TASK_ATTACH_NODE = 3,
        TASK_DETACH_NODE = 4,
        TASK_SSN_REMOVEOBJECT = 5,
        TASK_ACTOR_CREATEBLOOD = 6,
        TASK_UPDATE_DESTRUCTIBLEOBJECT = 7,
        TASK_KILL_ACTOR = 8,
        TASK_ACTOR_MELEEATTACK = 9,
        TASK_ACTOR_KNOCKEXPLOSION = 10,
        TASK_ACTOR_KNOCKPARALYZE = 11,
        TASK_ACTOR_CLEARKNOCK = 12,
        TASK_ACTOR_GETUP_FROM_KNOCK = 13,
        TASK_ACTOR_HITME = 14,
        TASK_MHE_INSTANTIATE_HIT_EFFECTS = 15,
        TASK_3D_HAVOKADD = 0x10,
        TASK_3D_HAVOKREMOVE = 0x11,
        TASK_ATTACH_WEAPON = 0x12,
        TASK_REMOVE_WEAPON = 0x13,
        TASK_REPARENT_WEAPON = 0x14,
        TASK_SET_3D_NULL = 0x15,
        TASK_UPDATE_3D = 0x16,
        TASK_ADD_OBSTACLE_DOOR_OPEN = 0x17,
        TASK_ADD_OBSTACLE_DOOR_CLOSE = 0x18,
        TASK_CHARACTER_RESET3D = 0x19,
        TASK_SET_OPEN_STATE = 0x1a,
        TASK_SCRIPT_FUNCTION_CALL = 0x1b,
        TASK_WEAPON_FIRE = 0x1c,
        TASK_ACTOR_SETPOSITION = 0x1d,
        TASK_ACTOR_SETROTATION = 0x1e,
        TASK_3D_HAVOK_CHANGE_MOTION = 0x1f,
        TASK_3D_HAVOK_CHANGE_COL_LAYER = 0x20,
        TASK_WO_HAVOK_CHANGE_COL_FILTER = 0x21,
        TASK_3D_HAVOK_CHANGE_COL_LAYER_GROUP = 0x22,
        TASK_3D_SCALE_DYNAMIC_MASS = 0x23,
        TASK_WATER_SPLASH_EFFECTS = 0x24,
        TASK_ADD_RIPPLE = 0x25,
        TASK_ACTOR_TRIGGERPAIN = 0x26,
        TASK_ACTOR_APPLYCRITSTAGE = 0x27,
        TASK_HAVOKMOVE = 0x28,
        TASK_HAVOKDETACH = 0x29,
        TASK_ACTOR_MOVECHARCONTROLLER = 0x2a,
        TASK_ACTOR_SET_WORLD_CHARCONTROLLER = 0x2b,
        TASK_HAVOKINIT = 0x2c,
        TASK_DELETE_ACTIVE_EFFECT = 0x2d,
        TASK_DETACH_BIPED_3D = 0x2e,
        TASK_ATTACH_BIPED_AMMO = 0x2f,
        TASK_ATTACH_BIPED_TORCH = 0x30,
        TASK_REMOVE_PICKEDUP_OBJECT = 0x31,
        TASK_ATTACH_DETACH_CASTING_AV = 0x32,
        TASK_REMOVE_ALL_CHILDREN = 0x33,
        TASK_CLEAR_SHADEREFFECT = 0x34,
        TASK_FORCE_WEATHER = 0x35,
        TASK_KILL_HAZARD = 0x36,
        TASK_INITIALIZE_HAZARD_3D = 0x37,
        TASK_ATTACH_HAZARD_LIGHT = 0x38,
        TASK_UPDATE_HAZARD_LIGHT = 0x39,
        TASK_DETACH_HAZARD_LIGHT = 0x3a,
        TASK_QUEUED_ACTIVE_EFFECT_START = 0x3b,
        TASK_ACTOR_SET_FLY_STATE = 0x3c,
        TASK_QUEUE_REMOVE_DECAL = 0x3d,
        TASK_QUEUE_REMOVE_ALL_DECALS = 0x3e,
        TASK_ADD_DECAL_EMITTER = 0x3f,
        TASK_ATTACH_ENCHANTMENT_VISUALS = 0x40,
        TASK_MENU_TEXTURE_DEGRADE = 0x41,
        TASK_SET_RAGDOLL_PHYSICS_WORLD = 0x42,
        TASK_ADD_RAGDOLL_TO_WORLD = 0x43,
        TASK_CHANGE_CHARCON_BUMPER_STATE = 0x44,
        TASK_SHOW_1ST_PERSON = 0x45,
        TASK_COLLISION_GROUP_CHANGE_FOR_FLY_ACTION_REQUEST = 0x46,
        TASK_HAVOK_CONSTRAIN_OBJECTS_AND_ADD = 0x47,
        TASK_ADD_TEMP_EFFECT = 0x48,
        TASK_REMOVE_TEMP_EFFECT = 0x49,
        TASK_DISABLE_REFERENCE = 0x4a,
        TASK_KILL_ALL_ACTORS = 0x4b,
        TASK_MOVE_REF_TO_NEW_SPACE = 0x4c,
        TASK_ACTOR_UPDATE_MODEL = 0x4d,
        TASK_DETACH_TEMP_EFFECT = 0x4e,
        TASK_QUEUE_TUTORIAL_MENU = 0x4f,
        TASK_QUEUE_REMOVE_PERK = 0x50,
        TASK_QUEUE_SEND_SWITCH_RACE_COMPLETE_EVENT = 0x51,
        TASK_QUEUE_UPDATE_ACTOR_IN_WATER = 0x52,
        TASK_QUEUE_ACTOR_DISARM = 0x53,
        TASK_QUEUE_WEAPON_KILL_FORCE = 0x54,
        TASK_REMOVE_SPELL = 0x55,
        TASK_DISPEL_SPELL = 0x56,
        TASK_APPLY_PERK = 0x57,
        TASK_KILL_HAVOK = 0x58,
        TASK_CLOTH_SCALE_SKIN_BONES = 0x59,
        TASK_SWAP_TEXTURES = 0x5a,
        TASK_CULL_PLAYER_GEOMETRY = 0x5b,
        TASK_VATS_EFFECT_HIGHLIGHT = 0x5c,
        TASK_VATS_OCCLUSION_QUERY = 0x5d,
        TASK_VATS_EFFECT_DISABLE = 0x5e,
        TASK_TINT_SCENEGRAPH = 0x5f,
        TASK_ACTORGREETPLAYER = 0x60,
        TASK_ACTORSTARTCOMBAT = 0x61,
        TASK_ACTORSTOPCOMBAT = 0x62,
        TASK_COMBATEVENT = 0x63,
        TASK_PLAYERPASSTIME = 0x64,
        TASK_SHOW_PIPBOY = 0x65,
        TASK_CLOSE_PIPBOY = 0x66,
        TASK_TOGGLE_PIPBOY_LIGHT = 0x67,
        TASK_SET_TIME_SLOWDOWN = 0x68,
        TASK_THROW_LOOKSMENU_PICK = 0x69,
        TASK_SYNC_POWER_ARMOR_VISUALS = 0x6a,
        TASK_ADD_FOLLOWER = 0x6b,
        TASK_POST_HEAD_LOAD = 0x6c,
        TASK_CALL_FOR_HELP = 0x6d,
        TASK_ADD_ACTIVE_EFFECT = 0x6e,
        TASK_REMOVE_ACTIVE_EFFECT = 0x6f,
        TASK_TRANSFER_ACTIVE_EFFECT = 0x70,
        TASK_SET_DISPLACEMENT_SPELL = 0x71,
        TASK_ATTACH_ANIMATION_OBJECT = 0x72,
        TASK_NON_ACTOR_MAGIC_CASTER_UPDATE = 0x73,
        TASK_BREAKABLE_PARTICLE_FX = 0x74,
        TASK_REPLACE_HEAD_PART = 0x75,
        TASK_REBUILD_BENDABLE_SPLINE = 0x76,
        TASK_GET_WORKSHOP_BUDGET_COUNTS = 0x77,
        TASK_ATTACKED_BY = 0x78,
        TASK_SET_LIGHT_STATE = 0x79,
        TASK_ADD_OR_REMOVE_LIGHT = 0x7a,
        TASK_PROJECTILE_COMBAT_HIT = 0x7b,
        TASK_APPLY_MATERIAL_SWAP = 0x7c,
        TASK_REPAIR_WORKSHOP_OBJECT = 0x7d,
        TASK_QUICK_RELEASE_MAGIC = 0x7e,
        TASK_PROCESS_WORKSHOP_SWITCH_EVENT = 0x7f,
        TASK_PROCESS_WORKSHOP_DESTRUCT_EVENT = 0x80,
        TASK_REFILL_SHARED_WORKSHOP_CONTAINER = 0x81,
        TASK_START_ANIMATED_CAMERA = 0x82,
        TASK_STOP_INTERACTING_QUICK = 0x83,
        TASK_ALERT_ACTORS_TO_DOOR_OPEN = 0x84,
        TASK_EQUIP_ITEM = 0x85,
        TASK_SET_SWITCHNODE_INDEX = 0x86,
        TASK_PROJECTILE_3D_LOADED = 0x87,
        TASK_REMOVE_FROM_SKY_CELL = 0x88,
        TASK_INVENTORY_ITEM_STACK_UPDATED = 0x89,
        TASK_TYPE_COUNT = 0x8a,
    };
    bool ProcessQueues(float, unsigned int);
    void FlushQueues();
    void ForceFlushQueues();
    void QueueSkyEmittanceUpdate(NiNode *, NiColor *);
    void QueueScriptFunctionCall(unsigned int, TESObjectREFR *, ...);
    void QueueWeaponFire(TESObjectWEAP *, TESObjectREFR *, BGSEquipIndex, TESAmmo *);
    void QueueCellTransformChildTask(NiNode *);
    void QueueNodeAttach(NiAVObject *, NiNode *, bool, bool);
    void QueueNodeDetach(NiAVObject *);
    void QueueNodeRemoveAllChildren(NiNode *);
    void QueueBiped3DDetach(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, NiAVObject *, bool);
    void QueueSSNRemoveObject(NiAVObject *, int);
    void QueueActorHitMe(Actor *, const HitData &);
    void QueueActorCreateBlood(Actor *, const HitData &);
    void QueueMHEInstantiateHitEffects(ActiveEffect *);
    void QueueActiveEffectStart(ActiveEffect *);
    void QueueUpdateDestructibleObject(TESObjectREFR *, float, const ActorValueInfo *, bool);
    void QueuePickedUpObjectRemoval(TESObjectREFR *, bool);
    void QueueActorKill(Actor *, float, DISMEMBER_DATA *, bool, bool);
    void QueueActorKillAll();
    void QueueActorMeleeAttack(Actor *, BGSEquipIndex, bool);
    void QueueActorKnockParalyze(Actor *, bool);
    void QueueActorKnockExplosion(Actor *, float, float, float, float);
    void QueueActorClearKnock(Actor *, const bool);
    void QueueActorUpdateModel(Actor &, unsigned short);
    void QueueActorGreetPlayer(Actor &, TESTopicInfo *);
    void QueueActorStartCombat(Actor &, Actor &, bool);
    void QueueActorStopCombat(Actor &);
    void QueueCombatEvent(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, CombatQueuedEvent *);
    void QueueGetUpFromKnock(Actor &);
    void QueueHavokInit(TESObjectREFR *);
    void QueueHavokAdd(NiAVObject *, bhkWorld *, unsigned int, BIPED_PART);
    void QueueHavokRemove(NiAVObject *);
    void QueueHavokCollisionLayerChange(NiAVObject *, unsigned int);
    void QueueHavokCollisionFilterChange(bhkNPCollisionObject *, unsigned int);
    void QueueHavokCollisionLayerGroupChange(NiAVObject *, COL_LAYER, unsigned int);
    void QueueHavokScaleDynamicMass(NiAVObject *, float);
    void QueueHavokMove(TESObjectREFR *);
    void QueueHavokDetach(TESObjectREFR *);
    void QueueHavokCollisionGroupChangeForFlyActionRequest(Actor *, bool);
    void QueueHavokConstrainObjectsAndAdd(int, TESObjectREFR *, TESObjectREFR *, NiAVObject *, NiAVObject *, const NiPoint3 &, const NiPoint3 &, unsigned int, float, bool);
    void QueueCharConBumperState(Actor &, bool);
    void QueueKillHavok(NiAVObject *);
    void QueueClothScaleSkinBones(NiAVObject &, Actor &);
    void QueueAttachEnchantmentVisuals(TESObjectREFR *);
    void QueueAttachAnimationObject(QueuedAnimationObject *);
    void QueueAttachWeapon(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex);
    void QueueRemoveWeapon(Actor *, TESObjectWEAP *, BGSEquipIndex);
    void QueueReparentWeapon(Actor *, const TESObjectWEAP *, BGSEquipIndex, bool);
    void QueueAttachTorch(Actor *, TESObjectLIGH *, BGSEquipIndex);
    void QueueAttachAmmo(Actor *, TESAmmo *, BGSEquipIndex);
    void QueueSet3DNull(TESObjectREFR *);
    void QueueUpdate3D(TESObjectREFR *, unsigned int);
    void QueueSetSwitchnodeIndex(TESObjectREFR *, unsigned int);
    void QueueDismemberLimb(const BSDismember::LimbInput &);
    void QueueObstacleDoorOpenClose(TESObjectREFR *, bool);
    void QueueCharacterReset3D(Actor *, bool, unsigned int, unsigned int);
    void QueueSetOpenState(TESObjectREFR *, bool, bool);
    void QueueActorSetPosition(Actor *, TESObjectCELL *, const NiPoint3 &, float, bool, bool);
    void QueueActorSetRotation(Actor &, const NiPoint3 &);
    void QueueActorSetHavokWeapon(Actor *, bool);
    void QueueWaterSplashEffects(float, const NiPoint3 &);
    void QueueAddRipple(float, const NiPoint3 &);
    void QueueActorTriggerPain(Actor *, bool, bool);
    void QueueActorApplyCriticalStage(Actor *);
    void QueueActorMoveCharController(Actor *, bool);
    void QueueActorSetWorldCharController(Actor *, bhkWorld *);
    void QueueDeleteActiveEffect(ActiveEffect *);
    void QueueRemoveSpell(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, SpellItem *);
    void QueueDispelSpell(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, MagicItem *);
    void QueueSetDisplacementSpell(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, AlchemyItem *);
    void QueueNonActorMagicCasterUpdate(TESObjectREFR &, float);
    void QueueQuickRelease(TESObjectREFR *, const MagicUtilities::QuickReleaseParameters &);
    void QueueAttachDetachCastingAudioVisuals(Actor *, MagicSystem::CastingSource, bool, bool);
    void QueueClearShaderReferenceEffect(ShaderReferenceEffect *);
    void QueueForceWeather(TESWeather *, bool);
    void QueueKillHazard(Hazard *);
    void QueueInitializeHazard3D(Hazard *);
    void QueueAttachHazardLight(Hazard *);
    void QueueUpdateHazardLight(Hazard *, float);
    void QueueDetachHazardLight(Hazard *);
    void QueueActorSetFlyState(Actor *, FLY_STATE);
    void QueueRemoveDecal(unsigned int, bool);
    void QueueRemoveAllDecals(bool);
    void QueueAddDecalEmitter(BGSDecalEmitter *);
    void QueueMenuTextureDegrade(unsigned int, unsigned int);
    void QueueSetRagdollPhysicsWorld(Actor *, bhkWorld *);
    void QueueAddRagdollToWorld(Actor *);
    void QueueShow1stPerson(bool);
    void QueueAddTempEffect(BSTempEffect *);
    void QueueRemoveTempEffect(BSTempEffect *);
    void QueueDetachTempEffect(BSTempEffect *);
    void QueueDisableReference(TESObjectREFR *);
    void QueueMoveRefToNewSpace(TESObjectREFR *, TESObjectCELL *, TESWorldSpace *);
    void QueueTutorialMenu(DEFAULT_OBJECT);
    void QueueRemovePerk(Actor *, BGSPerk *, bool);
    void QueueApplyPerk(Actor *, BGSPerk *, unsigned char, unsigned char);
    void QueueSendRaceSwitchComplete(Actor *);
    void QueueUpdateActorInWater(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, bool);
    void QueueActorDisarm(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >);
    void QueueWeaponKillForce(const HitData &);
    void QueueSwapTextures(BSGeometry *, BGSTextureSet *);
    void QueueCullPlayerGeometry(bool, bool);
    void QueueVATSEffectHighlight(const BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount> &, const NiPointer<NiAVObject> &);
    void QueueVATSOcclusionQuery(const BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount> &);
    void QueueVATSEffectDisable();
    void QueueTintScenegraph(NiAVObject *, const NiColorA &);
    void QueuePlayerPassTime(int, bool);
    void QueueShowPipboy(DEFAULT_OBJECT);
    void QueueClosePipboy();
    void QueueTogglePipboyLight();
    void QueueSetTimeSlowdown(float, float);
    void QueueLooksMenuPick();
    void QueueSyncPowerArmorFurnitureVisuals(TESObjectREFR *, bool, BGSInventoryItem *, bool, bool);
    void QueueAddFollower(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, float);
    void QueueActorHeadPostLoad(BSFaceGenPendingHeadData *);
    void QueueCallForHelp(Actor *, Crime *);
    void QueueAddActiveEffect(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, ActiveEffect &);
    void QueueRemoveActiveEffect(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, ActiveEffect &);
    void QueueTransferActiveEffect(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, ActiveEffect &);
    void QueueBreakableParticleFX(unsigned int, NiNode &);
    void QueueReplaceHeadPart(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, BGSHeadPart *, BGSHeadPart *);
    void QueueRebuildBendableSpline(TESObjectREFR &, bool, NiAVObject *);
    void QueueRepairWorkshopObject(TESObjectREFR &);
    void QueueProcessWorkshopSwitchEvent(TESObjectREFR &, TESObjectREFR &, bool);
    void QueueProcessWorkshopDestructionEvent(TESObjectREFR &, TESObjectREFR &, bool, bool);
    void QueueRefillSharedWorkshopContainer();
    void QueueGetWorkshopBudgetCounts(const unsigned int, const unsigned int, const unsigned int, const unsigned int);
    void QueueAttackedBy(Actor &, Actor &, const BGSObjectInstanceT<TESObjectWEAP> *, EffectItem *);
    void QueueSetLightState(TESObjectREFR &, bool);
    void QueueAddOrRemoveLight(TESObjectREFR &, bool, bool);
    void QueueProjectileCombatHit(Projectile &, Actor *);
    void QueueApplyMaterialSwap(NiAVObject *, BGSMaterialSwap *, float, bool, bool);
    void QueueStartAnimatedCamera(const BSFixedString &, bool);
    void QueueStopInteractingQuick(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, bool, bool);
    void QueueRemoveFromSkyCell(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >);
    void QueueAlertActorsToDoorOpen(TESObjectREFR &);
    void QueueEquipItem(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, TESBoundObject *, bool, bool);
    void QueueProjectile3DLoaded(Projectile *);
    void QueueInventoryItemStackUpdated(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > &, TESBoundObject *);
    static void Instantiate(BSPackedTaskQueue &, BSPackedTaskQueue &);
    static void Shutdown();
    static TaskQueueInterface *GetInstance();
    static void TaskUnpackFunc(const BSPackedTask &);
    ~TaskQueueInterface();
    static bool QActive();
    static bool SetActive(bool);
    static void SetProcessingThread(unsigned int);
    static unsigned int QProcessingThread();
    TaskQueueInterface(BSPackedTaskQueue &, BSPackedTaskQueue &);
    TaskQueueInterface();
private:
    BSPackedTaskQueue *GetActiveQueue();
    void QueueIfActive(const BSPackedTask &);
public:
    static bool bActive;
    static unsigned int ThreadID;
    static TaskQueueInterface *pInstance;
    BSPackedTaskQueue *pQueue;   // 0x0
    BSPackedTaskQueue *pSecondaryQueue;   // 0x8
    BSPackedTaskQueue *pActiveQueue;   // 0x10
};   // 0x18
