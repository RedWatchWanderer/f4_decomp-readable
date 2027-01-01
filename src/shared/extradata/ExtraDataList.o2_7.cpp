// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <stdint.h>
#include "types/ActiveEffectList.h"
#include "ENUM_FORM_ID.h"
#include "enums/EXTRA_DATA_TYPE.h"

// @f4 0x1400a1300  shared/extradata/ExtraDataList.cpp:13993
// src: PC_PDB_2019
class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual void vx01();
    virtual void vx02();
    virtual void vx03();
    virtual void vx04();
    virtual void vx05(class TESObjectREFR* apRef);             // slot 5

    BSExtraData* pNext;         // 08
    uint8_t pad10[0x18 - 0x10];
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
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
    virtual void vf032();
    virtual void vf033();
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
    virtual void vf04c();
    virtual void vf04d();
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
    virtual void vf070();
    virtual void vf071();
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
    virtual void vf08b();
    virtual void* Get3D() const;                                // slot 140

    bool IsCreated() const;
    bool GetIs3DParentFlag() const { return (sInGameFormFlags >> 2) & 1; }  // src: reasoned name

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;           // 14
    uint16_t sInGameFormFlags;  // 18
    uint8_t cFormType;          // 1a
};

class TESObjectREFR;
class Actor;

// Casts a reference to an actor (null for anything else).  src: reasoned name
inline Actor* AsActor(TESObjectREFR* apRef);

// src: PC_PDB_2019
class TESObjectREFR : public TESForm
{
public:
    void AttachToParentRef3D();
    void AttachAllChildRef3D();
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
public:
    static void SayToCallBack(void* apData, bool abSuccess);
};

inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef ? (apRef->cFormType == ACHR_ID ? (Actor*)apRef : 0) : 0;
}

// src: PC_PDB_2019
class BGSLoadFormData
{
public:
    TESObjectREFR* GetReference();

    uint8_t pad00[0x18];
    uint32_t iChangeFlags;      // 18
};

// src: PC_PDB_2019
class BGSLoadFormBuffer
{
public:
    uint8_t pad00[0x28];
    BGSLoadFormData LoadFormData;   // 28
};


// The extra data of type 0x71 (a pending say-to topic).  src: reasoned name (layout from the code)
class TESTopic;
class DialogueItem;
struct ExtraSayToTopicInfo : BSExtraData
{
    TESTopic* pTopic;               // 18 src: PDB 1.10.155 (name)
    DialogueItem* pItem;           // 20 src: PDB 1.10.155 (name)
};

// The extra data of type 0x32 (active effects).  src: reasoned name (layout from the code)
struct ExtraActorMagicEffects : BSExtraData
{
    uint8_t pad18[0x38 - 0x18];
    ActiveEffectList Effects;   // 38
};

// src: PC_PDB_2019
struct ExtraInteraction : BSExtraData
{
    void FinishLoadGame(Actor* apActor);
};

// src: PC_PDB_2019
struct ExtraGroupConstraint : BSExtraData
{
    void FinishLoadGame(TESObjectREFR* apRef);
};

// src: PC_PDB_2019
struct ExtraScriptedAnimDependence : BSExtraData
{
    void FinishLoadGame(TESObjectREFR& arRef);
};

// src: PC_PDB_2019
struct ExtraAliasInstanceArray : BSExtraData
{
    void FinishLoadGame(TESObjectREFR* apRef);

    void* pAliases;             // 18
    uint32_t uiCapacity;        // 20
    uint32_t pad24;
    uint32_t uiSize;            // 28 (array size)
};

// src: PC_PDB_2019
struct ExtraPowerArmor : BSExtraData
{
    void FinishLoadGame(Actor& arActor);
};

namespace Workshop
{
    // src: PC_PDB_2019
    struct ExtraData : BSExtraData
    {
        void FinishLoadGame(TESObjectREFR& arRef);
    };
}

// src: PC_PDB_2019
struct ExtraObjectBreakable : BSExtraData
{
    void FinishLoadGame(TESObjectREFR& arRef);
};

// src: PC_PDB_2019
struct ExtraRadioRepeater : BSExtraData
{
    void FinishLoadGame(TESObjectREFR& arRef);
};

struct ExtraLinkedRef;

// The closure of the linked-ref ForEach lambda.  src: reasoned name
struct LinkedRefFixup
{
    TESObjectREFR** arFunc;
    ExtraLinkedRef* __this;
    bool* abWarn;
};

// The closure of the linked-ref-children ConditionalRemove lambda (captures nothing).  src: reasoned name
struct LinkedRefChildFilter
{
};

// src: PC_PDB_2019 (BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16> >)
struct LinkedRefArray
{
    void BSTArray_ForEach_lambda_ca04d696(LinkedRefFixup& arFunctor);           // ForEach<lambda>
};

// src: PC_PDB_2019 (BSTArray<ExtraLinkedRefChildren::LinkedRefChild, BSTSmallArrayHeapAllocator<16> >)
struct LinkedRefChildArray
{
    void BSTArray_ConditionalRemove_ExtraLinkedRefChildren(LinkedRefChildFilter& arFunctor, bool abShrink);   // ConditionalRemove<lambda>
};

// src: PC_PDB_2019
struct ExtraLinkedRef : BSExtraData
{
    LinkedRefArray LinkedRefs;  // 18
};

// src: PC_PDB_2019
struct ExtraLinkedRefChildren : BSExtraData
{
    LinkedRefChildArray Children;   // 18
};

// The extra data of type 0x16 (a chain of extra data finished with the reference).  src: reasoned name (layout from the code)
struct ExtraDependentList : BSExtraData
{
    BSExtraData* pHead;         // 18
};

// The change flag of each extra data type, indexed by type.  src: reasoned name
extern const uint32_t iExtraChangeFlags[];

// src: PC_PDB_2019
class ExtraDataList
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    BSExtraData* GetExtraData(uint8_t aType) const;
    void RemoveExtra(BSExtraData* apExtra, bool abDelete);

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 0x1400a1300
void ExtraDataList::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESObjectREFR* pref = apLoadGameBuffer->LoadFormData.GetReference();
    if (apLoadGameBuffer->LoadFormData.iChangeFlags & iExtraChangeFlags[0x71]) {
        ExtraSayToTopicInfo* pSay = (ExtraSayToTopicInfo*)GetExtraData(EXTRA_SAY_TO_TOPIC_INFO);
        if (pSay) {
            Actor* pActor = AsActor(pref);
            if (pActor)
                Actor::SayToCallBack((void*)(uintptr_t)pref->iFormID, pSay->pTopic && pSay->pItem);
        }
    }
    if (pref) {
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & iExtraChangeFlags[0x32]) {
            ExtraActorMagicEffects* pextraNonActorMagicTarget = (ExtraActorMagicEffects*)GetExtraData(EXTRA_MAGICTARGET);
            if (pextraNonActorMagicTarget)
                pextraNonActorMagicTarget->Effects.FinishLoad(apLoadGameBuffer);
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & iExtraChangeFlags[0xa9]) {
            ExtraInteraction* pInteraction = (ExtraInteraction*)GetExtraData(EXTRA_ACTOR_INTERACTION);
            if (pInteraction)
                pInteraction->FinishLoadGame(AsActor(pref));
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & iExtraChangeFlags[0xae]) {
            ExtraGroupConstraint* pextraGroupConstraint = (ExtraGroupConstraint*)GetExtraData(EXTRA_GROUP_CONSTRAINT);
            if (pextraGroupConstraint)
                pextraGroupConstraint->FinishLoadGame(pref);
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & iExtraChangeFlags[0xaf]) {
            ExtraScriptedAnimDependence* pscriptedAnimDependExtra = (ExtraScriptedAnimDependence*)GetExtraData(EXTRA_SCRIPTED_ANIM_DEPENDENCE);
            if (pscriptedAnimDependExtra)
                pscriptedAnimDependExtra->FinishLoadGame(*pref);
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & iExtraChangeFlags[0x88]) {
            ExtraAliasInstanceArray* pAliases = (ExtraAliasInstanceArray*)GetExtraData(EXTRA_ALIAS_INSTANCE_ARRAY);
            if (pAliases) {
                pAliases->FinishLoadGame(pref);
                if (pAliases->uiSize == 0)
                    RemoveExtra(pAliases, true);
            }
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & iExtraChangeFlags[0xbb]) {
            ExtraPowerArmor* pinterExtra = (ExtraPowerArmor*)GetExtraData(EXTRA_POWER_ARMOR);
            Actor* pActor = AsActor(pref);
            if (pinterExtra && pActor)
                pinterExtra->FinishLoadGame(*pActor);
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & iExtraChangeFlags[0xbf]) {
            Workshop::ExtraData* pworkshopExtra = (Workshop::ExtraData*)GetExtraData(EXTRA_WORKSHOP);
            if (pworkshopExtra)
                pworkshopExtra->FinishLoadGame(*pref);
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & iExtraChangeFlags[0x50]) {
            ExtraLinkedRef* pLinkedRef = (ExtraLinkedRef*)GetExtraData(EXTRA_LINKED_REF);
            if (pLinkedRef) {
                TESObjectREFR* pOwner = pref;
                bool bChanged = true;
                LinkedRefFixup fixup = { &pOwner, pLinkedRef, &bChanged };
                pLinkedRef->LinkedRefs.BSTArray_ForEach_lambda_ca04d696(fixup);
            }
        }
        ExtraLinkedRefChildren* pChildren = (ExtraLinkedRefChildren*)GetExtraData(EXTRA_LINKED_REF_CHILDREN);
        if (pChildren) {
            LinkedRefChildFilter filter;
            pChildren->Children.BSTArray_ConditionalRemove_ExtraLinkedRefChildren(filter, true);
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & iExtraChangeFlags[0xc6]) {
            ExtraObjectBreakable* pextraBreakable = (ExtraObjectBreakable*)GetExtraData(EXTRA_OBJECT_BREAKABLE);
            if (pextraBreakable)
                pextraBreakable->FinishLoadGame(*pref);
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & iExtraChangeFlags[0x82]) {
            ExtraRadioRepeater* pRepeater = (ExtraRadioRepeater*)GetExtraData(EXTRA_RADIO_REPEATER);
            if (pRepeater)
                pRepeater->FinishLoadGame(*pref);
        }
        if (pref->IsCreated() && pref->Get3D() && pref->GetIs3DParentFlag()) {
            pref->AttachToParentRef3D();
            pref->AttachAllChildRef3D();
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & iExtraChangeFlags[0x16]) {
            ExtraDependentList* pList = (ExtraDependentList*)GetExtraData(EXTRA_INITACTIONS);
            if (pList) {
                for (BSExtraData* pExtra = pList->pHead; pExtra; pExtra = pExtra->pNext)
                    pExtra->vx05(pref);
            }
        }
    }
}
