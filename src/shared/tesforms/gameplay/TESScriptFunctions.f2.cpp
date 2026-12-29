// Functions of shared/tesforms/gameplay/TESScriptFunctions in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"
#include "shared/ConditionCheckParams.h"
#include "shared/BSISoundCategory.h"

// @f4 0x1404f0f90
namespace ns_Script_SetActorValueFunction {
class Script;

// stand-in: ActorValueInfo (TESForm virtuals up to the editor id; only the fields used here)
class ActorValueInfo {
public:
    virtual ~ActorValueInfo();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf28(); virtual void vf30(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void vf190(); virtual void vf198(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID();          // 1d0

    bool IsEnumeration() const { return (m_avFlags >> 2) & 1; }

    uint8_t pad08[0x16c - 0x08];
    uint32_t m_avFlags;                 // 16c (bit 2: takes one of a fixed set of whole values)
    uint8_t pad170[0x178 - 0x170];
    uint32_t m_numEnumValues;           // 178
};

// stand-in: ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual void GetActorValue(); virtual void GetPermanentActorValue(); virtual void GetBaseActorValue();
    virtual void SetBaseActorValue(); virtual void ModBaseActorValue(); virtual void ModActorValue(); virtual void GetModifier();
    virtual void RestoreActorValue();
    virtual void SetActorValue(const ActorValueInfo& info, float value);   // 48
};

// stand-in: TESObjectREFR (only its actor value owner is used here)
class TESObjectREFR {
public:
    uint8_t pad00[0x58];
    ActorValueOwner m_actorValueOwner;  // 58
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetValue)
bool Cmd_SetValue_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    ActorValueInfo* info = 0;
    float value = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &info, &value))
        return false;

    if (thisObj && info) {
        if (info->IsEnumeration() && (value != (float)(int)value || value >= (float)info->m_numEnumValues)) {
            if (Script_m_bSystemOutput) {
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                log->PrintLine("%s - attempt made to set illegal value (%.2f).", info->GetFormEditorID(), value);
            }
            return true;
        }
        thisObj->m_actorValueOwner.SetActorValue(*info, value);
    }
    return true;
}
}   // namespace ns_Script_SetActorValueFunction

// @f4 0x1404f4690
namespace ns_Script_ModScaleFunction {
class Script;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vf028(); virtual void vf030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered(bool arg);       // updates the reference after its 3D changed

    float GetScale();              // the scale of the reference
    void SetScale(float scale);    // sets the scale of the reference
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: ModScale)
bool Cmd_ModScale_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float scale = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scale))
        return false;
    if (thisObj) {
        scale += thisObj->GetScale();
        if (scale > 2.0f)
            scale = 2.0f;
        else if (scale < 0.5f)
            scale = 0.5f;
        thisObj->SetScale(scale);
        thisObj->SetAltered(true);
    }
    return true;
}
}   // namespace ns_Script_ModScaleFunction

// @f4 0x1404f55f0
namespace ns_Script_FadeSFXFunction {
class Script;


// stand-in: a fader of a sound category
struct SoundCategoryFader {
    void BSSoundCategoryHandle_ctor(BSISoundCategory* category);         // sets the fader up for a category
    void BSSoundCategoryHandle_Pause(uint32_t volume, int64_t milliseconds);  // fades the category to a volume

    uint64_t m_data;                    // 00
};

// stand-in: the owner of the sound effect category
struct SFXCategoryOwner {
    uint8_t pad00[0x30];
    BSISoundCategory m_category;        // 30
};

// stand-in: the audio settings
struct AudioSettings {
    uint8_t pad000[0x618];
    SFXCategoryOwner* m_sfx;            // 618
};

AudioSettings* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();         // the audio settings singleton
extern const float real_42700000;       // 60.0f

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: FadeSFX)
bool Cmd_FadeSFX_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float fadeTime = 1.0f;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &fadeTime)) {
        SFXCategoryOwner* sfx = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->m_sfx;
        if (sfx) {
            if (fadeTime > 60.0f)
                fadeTime = 60.0f;
            else if (fadeTime < 0.0f)
                fadeTime = 0.0f;
            SoundCategoryFader fader;
            fader.BSSoundCategoryHandle_ctor(&sfx->m_category);
            fader.BSSoundCategoryHandle_Pause(0, (int64_t)(fadeTime * 1000.0f));
        }
    }
    return true;
}
}   // namespace ns_Script_FadeSFXFunction

// @f4 0x1404fda70
namespace ns_Script_AddFlamesFunction {
class Script;
class NiNode;
class NiCamera;

// stand-in: NiUpdateData
struct NiUpdateData {
    float m_time;                       // 00
    NiCamera* m_camera;                 // 08
    uint64_t m_flags;                   // 10
    uint32_t m_renderObjects;           // 18
};

// stand-in: NiAVObject (virtuals up to the node cast)
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis(); virtual void GetRTTI(); virtual void vf018();
    virtual NiNode* IsNode();           // 20
};

// stand-in: NiNode
class NiNode : public NiAVObject {
public:
    void NiAVObject_Update(NiUpdateData& data);     // updates the node
};

bool TESObjectREFR_AddAddonNodes(NiNode* root);       // adds flame effects under a node

// stand-in: TESObjectREFR (virtuals up to the 3D getter)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf028(); virtual void vf030(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void vf190(); virtual void vf198(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void vf260();
    virtual void vf268(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition();
    virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene();
    virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight();
    virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void vf380();
    virtual void vf388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster();
    virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok();
    virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D();
    virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void vf458();
    virtual NiAVObject* GetCurrent3D(); // 460
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: AddFlames)
bool Cmd_AddFlames_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj && thisObj->GetCurrent3D()) {
        NiAVObject* obj = thisObj->GetCurrent3D();
        NiNode* node = 0;
        if (obj)
            node = obj->IsNode();
        result = TESObjectREFR_AddAddonNodes(node);
        if (node && result != 0.0f) {
            NiUpdateData data;
            data.m_time = 0;
            data.m_camera = 0;
            data.m_flags = 1;
            data.m_renderObjects = 0;
            node->NiAVObject_Update(data);
        }
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("AddFlames >> %0.2f", result);
    }
    return true;
}
}   // namespace ns_Script_AddFlamesFunction

// @f4 0x140503d00
namespace ns_Script_GetIgnoreFriendlyHitsFunction {
class Script;


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetIgnoreFriendlyHitsConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetIgnoreFriendlyHits)

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIgnoreFriendlyHits)
bool Cmd_GetIgnoreFriendlyHits_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(thisObj);
    const bool ok = Script_GetIgnoreFriendlyHitsConditionFunction(params, 0, 0, result);
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("%s", result != 0.0f ? "Actor ignores friendly hits" : "Actor counts friendly hits");
    return ok;
}
}   // namespace ns_Script_GetIgnoreFriendlyHitsFunction

// @f4 0x140503ec0
namespace ns_Script_SetActorRefractionFunction {
class Script;
class TESObjectREFR;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

class ActorValueInfo;

// stand-in: ActorValueOwner (the actor value interface of an actor)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(ActorValueInfo* value);     // 08: the current value
};

// stand-in: the actor value list
class ActorValueList {
public:
    uint8_t pad00[0x108];
    ActorValueInfo* m_chameleon;        // 108
};

ActorValueList* BSTSingletonImplicit_ActorValue_QInstance();        // the actor value list
float MagicSystem_GetInvisibilityMaxRefraction();                  // a refraction setting
float MagicSystem_GetInvisibilityMinRefraction();                  // a refraction setting

// stand-in: AIProcess
class AIProcess {
public:
    void SetScriptRefractionPower(float refraction);   // stores the refraction value
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf028();
    virtual void vf030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf190();
    virtual void vf198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf260();
    virtual void vf268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf380();
    virtual void vf388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf458();
    virtual void vf460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf508();
    virtual void vf510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void vf630();
    virtual void vf638();
    virtual void vf640();
    virtual void vf648();
    virtual void vf650();
    virtual void vf658();
    virtual void vf660();
    virtual void vf668();
    virtual void vf670();
    virtual void vf678();
    virtual void vf680();
    virtual void vf688();
    virtual void vf690();
    virtual void vf698();
    virtual void vf6a0();
    virtual void vf6a8();
    virtual void vf6b0();
    virtual void vf6b8();
    virtual void vf6c0();
    virtual void vf6c8();
    virtual void vf6d0();
    virtual void vf6d8();
    virtual void vf6e0();
    virtual void vf6e8();
    virtual void vf6f0();
    virtual void vf6f8();
    virtual void vf700();
    virtual void vf708();
    virtual void vf710();
    virtual void vf718();
    virtual void vf720();
    virtual void vf728();
    virtual void vf730();
    virtual void vf738();
    virtual void vf740(bool enable, float refraction);  // 740: sets the refraction shader
    virtual void vf748();
    virtual void vf750();
    virtual void vf758();
    virtual void vf760();
    virtual void vf768();
    virtual void vf770();
    virtual void vf778();
    virtual void vf780();
    virtual void vf788();
    virtual void vf790();
    virtual void vf798();
    virtual void vf7a0();
    virtual void vf7a8();
    virtual void vf7b0();
    virtual void vf7b8();
    virtual void vf7c0();
    virtual void vf7c8();
    virtual void vf7d0();
    virtual void vf7d8();               // 7d8: clears the refraction shader
    virtual void vf7e0(float alpha);    // 7e0

    const char* GetBaseFullName();        // the reference's name

    uint8_t pad08[0x58 - 0x08];
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    ActorValueOwner m_actorValueOwner;  // 58
    uint8_t pad60[0x300 - 0x60];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
};

extern PlayerCharacter* pPlayer_2;              // the player

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetActorRefraction)
bool Cmd_SetActorRefraction_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float refraction = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &refraction))
        return false;
    if (!thisObj)
        thisObj = pPlayer_2;
    const float capped = refraction < 10.0f ? refraction : 10.0f;
    refraction = capped > 0.0f ? capped : 0.0f;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && actor->m_currentProcess) {
        actor->m_currentProcess->SetScriptRefractionPower(refraction);
        ActorValueInfo* value = BSTSingletonImplicit_ActorValue_QInstance()->m_chameleon;
        float chameleon = actor->m_actorValueOwner.GetActorValue(value);
        const float floored = chameleon < 0.0f ? 0.0f : chameleon;
        chameleon = floored > 1.0f ? 1.0f : floored;
        if (chameleon > 0.0f && actor == pPlayer_2) {
            actor->vf7e0(1.0f);
            const float high = MagicSystem_GetInvisibilityMaxRefraction();
            const float low = MagicSystem_GetInvisibilityMinRefraction();
            actor->vf740(true, (1.0f - chameleon * 0.01f) * (high - low) + low);
        } else if (refraction > 0.0f) {
            actor->vf740(true, refraction);
        } else {
            actor->vf740(false, 0.0f);
            actor->vf7d8();
        }
        if (Script_m_bSystemOutput) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%s refraction has been set to %f", thisObj->GetBaseFullName(), refraction);
        }
    }
    return true;
}
}   // namespace ns_Script_SetActorRefractionFunction

// @f4 0x140507b10
namespace ns_Script_GetLeveledEncounterValueFunction {
class Script;

// stand-in: TESObjectREFR (only the level query is used here)
class TESObjectREFR {
public:
    uint16_t GetCalcLevel(bool adjusted);  // the level of the reference
};

float ExtraLevCreaModifier_GetMultiplier_LEV_CREA_MODIFIER(uint32_t difficulty);           // the encounter value multiplier of a difficulty

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: GetLeveledEncounterValue)
bool Cmd_GetLeveledEncounterValue_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    uint32_t difficulty = 4;
    bool parsed = false;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &difficulty)) {
        parsed = true;
        if (thisObj) {
            result = thisObj->GetCalcLevel(false);
            result = floorf(ExtraLevCreaModifier_GetMultiplier_LEV_CREA_MODIFIER(difficulty) * result);
            if (result < 1.0f)
                result = 1.0f;
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetLeveledEncounterValue >> %0.2f", result);
        }
    }
    return parsed;
}
}   // namespace ns_Script_GetLeveledEncounterValueFunction

// @f4 0x14050b6b0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Script_ApplyHavokImpulse {
#define NIPOINT3_SPECIAL_MEMBERS

extern unsigned tls_index;                              // _tls_index
extern "C" __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;  // per-thread physics world lock state

extern const float real_3f800000;   // 1.0f
extern const float real_358637bd;   // 1e-06f, the unitize tolerance
extern const float NiPoint3_ZERO;   // NiPoint3::ZERO.x
extern const float NiPoint3_ZERO_y;   // NiPoint3::ZERO.y
extern const float NiPoint3_ZERO_z;   // NiPoint3::ZERO.z

class hknpBSWorld;
class NiAVObject;

// The physics world a cell keeps for its collision.  src: PDB 1.10.155
struct bhkWorld
{
    unsigned char pad00[0x60];
    hknpBSWorld* pWorldNP;   // 0x60
};

extern "C" bhkWorld* TESObjectCELL_GetbhkWorld(TESObjectCELL* apCell);   // TESObjectCELL::GetbhkWorld
extern "C" void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);         // hknpBSWorld::markForWrite
extern "C" void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);         // hknpBSWorld::unmarkForWrite
extern "C" void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);         // hknpBSWorld::unmarkForRead

extern "C" bool Script_ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              unsigned int* auiOffset, void* apRefObject, void* apContainer, void* apScript,
                              void* apScriptLocals, float* afImpulseMag, float* afx, float* afy, float* afz);

// The lock the impulse holds on the physics world while it is being pushed.  src: PDB 1.10.155
class hknpBSWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    hknpBSWorldLock(hknpBSWorld* apWorld, LockType aeType) : m_pWorld(apWorld), m_eType(aeType)
    {
        if (bhkAutoWorldMark_UseEmptyMarks == 0)
        {
            if (m_pWorld != nullptr)
            {
                if (m_eType == kRead)
                    hknpBSWorld_unmarkForRead(m_pWorld);
                else
                    hknpBSWorld_markForWrite(m_pWorld);
            }
        }
        else
        {
            m_pWorld = nullptr;
            m_eType = kNone;
        }
    }

    void UnlockRead() { hknpBSWorld_unmarkForRead(m_pWorld); }
    void UnlockWrite() { hknpBSWorld_unmarkForWrite(m_pWorld); }
    void Unlock()
    {
        if (m_eType == kRead) UnlockRead(); else UnlockWrite();
    }
    ~hknpBSWorldLock()
    {
        if (m_pWorld != nullptr)
        {
            if (m_eType == kRead)
                hknpBSWorld_unmarkForRead(m_pWorld);
            else
                hknpBSWorld_unmarkForWrite(m_pWorld);
        }
    }

    hknpBSWorld* m_pWorld;   // 0x00
    LockType m_eType;        // 0x08
};

// What the traversal applies to every collision object of the reference.
struct ApplyImpulseVisitor
{
    ApplyImpulseVisitor(float afX, float afY, float afZ, float afMagnitude, hknpBSWorld* apWorld)
        : m_kDirection(afX, afY, afZ), m_fMagnitude(afMagnitude), m_pWorld(apWorld) {}

    NiPoint3 m_kDirection;   // 0x00
    float m_fMagnitude;      // 0x0c
    hknpBSWorld* m_pWorld;   // 0x10
};

extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_059e7a10(NiAVObject* apObject, const ApplyImpulseVisitor& arVisitor);

typedef NiAVObject* (__fastcall* Get3DFn)(void* pObject);

class Script
{
public:
    static bool ApplyHavokImpulse(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                  TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                  ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Pushes the collision of the reference along the direction the parameters give.
// src: PC_PDB_2019 0x14050b6b0
bool Script::ApplyHavokImpulse(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                               TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                               ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float fimpulseMag = 0.0f;
    float fx = 0.0f;
    float fy = 0.0f;
    float fz = 0.0f;

    if (Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript,
                      apScriptLocals, &fimpulseMag, &fx, &fy, &fz))
    {
        NiAVObject* pObject3D = ((Get3DFn)(*(void***)apRefObject)[0x460 / 8])(apRefObject);
        if (pObject3D != nullptr && (fx != NiPoint3_ZERO || fy != NiPoint3_ZERO_y || fz != NiPoint3_ZERO_z))
        {
        NiPoint3 kDirection(fx, fy, fz);
        float fLength = sqrtf(kDirection.x * kDirection.x + kDirection.y * kDirection.y + kDirection.z * kDirection.z);
        if (fLength > real_358637bd)
        {
            float fRecip = real_3f800000 / fLength;
            kDirection.x *= fRecip;
            kDirection.y *= fRecip;
            kDirection.z *= fRecip;
        }
        else
        {
            kDirection.x = 0.0f;
            kDirection.y = 0.0f;
            kDirection.z = 0.0f;
        }

        TESObjectCELL* pParentCell = apRefObject->pParentCell;
        hknpBSWorld* pWorldNP = pParentCell != nullptr ? TESObjectCELL_GetbhkWorld(pParentCell)->pWorldNP : nullptr;
        hknpBSWorld* pLockWorld = pWorldNP;
        hknpBSWorldLock::LockType eType = hknpBSWorldLock::kWrite;
        if (bhkAutoWorldMark_UseEmptyMarks == 0)
        {
            if (pLockWorld != nullptr)
                hknpBSWorld_markForWrite(pLockWorld);
        }
        else
        {
            pLockWorld = nullptr;
            eType = hknpBSWorldLock::kNone;
        }
        BSVisit_TraverseScenegraphNPCollision_lambda_059e7a10(pObject3D, ApplyImpulseVisitor(kDirection.x, kDirection.y, kDirection.z, fimpulseMag, pWorldNP));
        if (pLockWorld != nullptr)
        {
            if (eType == hknpBSWorldLock::kRead)
            {
                hknpBSWorld_unmarkForRead(pLockWorld);
                return true;
            }
            hknpBSWorld_unmarkForWrite(pLockWorld);
            return true;
        }
        return true;
        }
        return true;
    }
    return false;
}
}   // namespace ns_Script_ApplyHavokImpulse
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14050d530
namespace ns_Script_IsSmallBumpFunction {
class Script;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsSmallBump condition, evaluated into result.
bool Script_IsSmallBumpConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsSmallBump", opcode 0x1112; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates the condition on the calling reference, prints True/False when console echo is on, and returns its status.
bool Cmd_IsSmallBump_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool evaluated = Script_IsSmallBumpConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        const char* answer = "True";
        if (result == 0.0f) {
            answer = "False";
        }
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Small Bump is: %s", answer);
    }
    return evaluated;
}
}   // namespace ns_Script_IsSmallBumpFunction

// @f4 0x14050d9e0
namespace ns_Script_IsRotatingFunction {
class Script;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsRotating condition, evaluated into result.
bool Script_IsRotatingConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsRotating", opcode 0x1051; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates the condition on the calling reference, prints True/False when console echo is on, and returns its status.
bool Cmd_IsRotating_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool evaluated = Script_IsRotatingConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        const char* answer = "True";
        if (result == 0.0f) {
            answer = "False";
        }
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("The actor is rotating: %s", answer);
    }
    return evaluated;
}
}   // namespace ns_Script_IsRotatingFunction

// @f4 0x14050f850
namespace ns_Script_IsInWaterFunction {
class Script;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton

// The IsInWater condition: 1.0 when the subject is in water.
bool Script_IsInWaterConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInWater" (help "Returns if an actor is in water or not."), opcode 0x1321; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Evaluates the condition on the calling reference, prints the answer and returns the condition's status.
bool Cmd_IsInWater_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool evaluated = Script_IsInWaterConditionFunction(params, NULL, NULL, result);
    const char* answer = "false";
    if (result != 0.0f) {
        answer = "true";
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsInWater: %s", answer);
    return evaluated;
}
}   // namespace ns_Script_IsInWaterFunction

// @f4 0x14050f8d0
namespace ns_Script_IsUnderWaterFunction {
class Script;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton

// The IsUnderWater condition: 1.0 when the subject is under water.
bool Script_IsUnderWaterConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsUnderWater" (help "Returns if an actor is under water or not."), opcode 0x1323; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Evaluates the condition on the calling reference, prints the answer and returns the condition's status.
bool Cmd_IsUnderWater_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool evaluated = Script_IsUnderWaterConditionFunction(params, NULL, NULL, result);
    const char* answer = "false";
    if (result != 0.0f) {
        answer = "true";
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsUnderWater: %s", answer);
    return evaluated;
}
}   // namespace ns_Script_IsUnderWaterFunction

// @f4 0x14050f9e0
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

class TESObjectREFR;

extern float RAD_TO_DEG_TESScriptFunctions;             // degrees per radian
extern float DEG_TO_RAD_TESScriptFunctions;             // radians per degree

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Sin)
bool Cmd_Sin_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float value = 0;
    int32_t arcSine = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &value,
            &arcSine))
        return false;
    if (arcSine) {
        float clamped = value;
        if (clamped < -1.0f)
            clamped = -1.0f;
        else if (clamped > 1.0f)
            clamped = 1.0f;
        result = asinf(clamped) * RAD_TO_DEG_TESScriptFunctions;
        return true;
    }
    result = sinf(value * DEG_TO_RAD_TESScriptFunctions);
    return true;
}

// @f4 0x14050fac0
bool Script_ParseParameters(void* a, void* b, void* h, void* c, void* d, void* e, void* f, float* value, int32_t* isAngle);

extern float real_bf800000;
extern float real_3f800000;
extern float RAD_TO_DEG_TESScriptFunctions;
extern float DEG_TO_RAD_TESScriptFunctions;

// Runs the lookup and converts its result: an angle cosine back to degrees, or degrees to a cosine.
bool Script_CosFunction(void* a, void* b, void* c, void* d, void* e, void* f, float* result, void* h) {
    float value = 0.0f;
    int32_t isAngle = 0;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &value, &isAngle)) {
        return false;
    }
    if (isAngle) {
        float clamped = value;
        if (clamped < real_bf800000) {
            clamped = real_bf800000;
        } else if (clamped > real_3f800000) {
            clamped = real_3f800000;
        }
        *result = acosf(clamped) * RAD_TO_DEG_TESScriptFunctions;
    } else {
        *result = cosf(DEG_TO_RAD_TESScriptFunctions * value);
    }
    return true;
}

// @f4 0x14050fc60
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "Sqrt", opcode 0x121c; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Returns the square root of its float argument as the command result.
bool Cmd_Sqrt_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                      TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                      uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    result = sqrtf(value);
    return true;
}

// @f4 0x14050fce0
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Log)
bool Cmd_Log_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float value = 0;
    float base = 2.7182817f;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &value, &base))
        return false;

    if (base == 1.0f)
        result = 0;
    else
        result = logf(value) / logf(base);
    return true;
}

// @f4 0x14050fdc0
struct SCRIPT_PARAMETER; // src: PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155
struct Script; // src: PDB 1.10.155
struct ScriptLocals; // src: PDB 1.10.155

bool __fastcall Script_ParseParameters(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    unsigned int *auiOffset, TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
    Script *apScript, ScriptLocals *apScriptLocals, float *afValue);

// Script::AbsFunction  // src: PDB 1.10.155
bool __fastcall Script_AbsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
    ScriptLocals *apScriptLocals, float *afReturnValue, unsigned int *auiOffset)
{
    float farg = 0.0f;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                       apScript, apScriptLocals, &farg))
        return false;
    *afReturnValue = (float)fabs((double)farg);
    return true;
}

// @f4 0x140514ac0
namespace ns_BGSListForm_ForEachInList_CheckFlagFunctor {
// addr: 0x140514ac0
// src: PC_PDB_2019 0x140514ac0
// src: public symbol name BGSListForm::ForEachInList<CheckFlagFunctor>

class TESForm
{
public:
    virtual void Slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot05();
    virtual void Slot06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual bool IsBoundObject(); // boolean type query; exact name unknown
};

class ScriptLocals
{
public:
    // CheckActionFlag
    bool ScriptLocals_CheckActionFlag(TESForm* apForm, unsigned int aiFlag);
};

// Sets the result to one when the form has the action flag in the script locals.
struct LocalCheckFlagFunctor
{
    void* pScript;          // 0x00
    ScriptLocals* pLocals;  // 0x08
    float* pResult;         // 0x10

    bool operator()(TESForm* apForm)
    {
        TESForm* pObject = apForm->IsBoundObject() ? apForm : 0;
        ScriptLocals* pLoc = pLocals;
        float* pRes = pResult;
        *pRes = 0.0f;
        if (pScript && pLoc && pLoc->ScriptLocals_CheckActionFlag(pObject, 0x100))
            *pRes = 1.0f;
        return *pResult == 0.0f;
    }
};

// A form holding a list of other forms.
class LocalBGSListForm
{
public:
    uint8_t pad00[0x20];
    TESForm** pForms;       // 0x20 array data
    uint32_t uiCapacity;    // 0x28
    uint32_t pad2C;
    uint32_t uiSize;        // 0x30

    // Forward iterator over the form pointers.
    struct Iter
    {
        TESForm** p;
        Iter() : p(0) {}
        Iter(TESForm** ap) : p(ap) {}
        bool operator!=(const Iter& o) const { return p != o.p; }
        Iter& operator++() { ++p; return *this; }
        TESForm* operator*() const { return *p; }
    };
    Iter begin()
    {
        TESForm** p = 0;
        if (uiSize)
            p = pForms;
        return Iter(p);
    }
    Iter end() { return Iter(!uiSize ? 0 : pForms + uiSize); }

    void BGSListForm_ForEachInList_CheckFlagFunctor(LocalCheckFlagFunctor& arFunc);
};

void LocalBGSListForm::BGSListForm_ForEachInList_CheckFlagFunctor(LocalCheckFlagFunctor& arFunc)
{
    Iter kIter = begin();
    Iter kEnd = end();
    for (; kIter != kEnd; ++kIter)
    {
        if (!arFunc(*kIter))
            break;
    }
}
}   // namespace ns_BGSListForm_ForEachInList_CheckFlagFunctor

// @f4 0x140515ec0
namespace ns_CheckFlagFunctor_operator_call {
// src: modding community (TESForm; only the virtual table up to slot 0x2e is modelled)
class TESForm {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual bool PassesCollectTest() const;  // slot 0x2e (reasoned name: the visitor keeps the forms it accepts)
};

class FormQuery;

// src: reasoned name. Asks the query whether it holds the form; 0x100 is the query mode the game passes here.
bool ScriptLocals_CheckActionFlag(FormQuery* query, TESForm* form, uint32_t mode);

// src: reasoned name. A visitor that looks for the first form the query holds and reports it as 1.0.
class FindQueriedFormVisitor {
public:
    uint32_t CheckFlagFunctor_operator_call(TESForm* form);

    void* enabled;     // 00
    FormQuery* query;  // 08
    float* result;     // 10
};

// Sets the result to 1.0 when the query holds the form (forms failing the slot 0x2e test are passed as null),
// else 0.0; stops the walk once something was found.
uint32_t FindQueriedFormVisitor::CheckFlagFunctor_operator_call(TESForm* form)
{
    TESForm* candidate = form->PassesCollectTest() ? form : 0;
    FormQuery* target = query;
    void* active = enabled;
    float* out = result;
    *out = 0.0f;
    if (active && target && ScriptLocals_CheckActionFlag(target, candidate, 0x100)) {
        *out = 1.0f;
    }
    if (*result != 0.0f) {
        return 0;
    }
    return 1;
}
}   // namespace ns_CheckFlagFunctor_operator_call
