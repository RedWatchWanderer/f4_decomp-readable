#include "NiAVObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "OBJ_REFR.h"
#include "shared/BSISoundDescriptor.h"
#include "shared/BSAudioManager.h"
#include "shared/BSAudio.h"
#include "types/BGSKeyword.h"

class ExtraDataList;
class TESObjectCELL;
class TESNPC;
class TES;
class Actor;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm {
public:
    char referenceBases[152];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
};
class TESBoundObject : public TESForm {};
class CreatureSounds;
class TESNPC : public TESBoundObject {
public:
    const CreatureSounds* GetEffectiveCreatureSounds() const;
};
class Actor : public TESObjectREFR {};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
class BSSoundHandle {
public:
    unsigned iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
    BSSoundHandle() : iSoundID(~0u), bAssumeSuccess(false), eState(0) {}
};
struct BGSAwakeSoundData {
    BSSoundHandle hSound;
    unsigned uiSoundFormID;
    float fVolume;
    unsigned eState;
    BGSAwakeSoundData() : uiSoundFormID(0), fVolume(1.0f), eState(0) {}
};
extern TES* tes_2;
extern unsigned short uAwakeSoundTransitionTimeMS_uValue_str;
extern class NiAVObject * TESObjectREFR_Get3D(TESObjectREFR const *self);
extern bool TES_IsCellLoaded(TES *self, class TESObjectCELL * apCell, bool abIgnorebuffered);
extern bool GetLifeStateStopsAwakeSound(class Actor const & arActor, class CreatureSounds const & arCreatureSounds);
extern bool GetFurnitureStopsAwakeSound(class Actor const & arActor);
extern class BGSKeyword const * ActorUtils_GetKeywordForType(class Actor const & arActor, int aeType);
extern class BSFixedString const & CreatureSounds_QAwakeTag();
extern class BGSSoundDescriptorForm const * CreatureSounds_PickCreatureSound(CreatureSounds const *self, class BSFixedString const & arTag, class BGSKeyword const * apFilterKeyword);
extern bool ExtraDataList_GetCreatureAwakeSound(ExtraDataList const *self, struct BGSAwakeSoundData & arData);
extern bool BSSoundHandle_FadeOutAndRelease(BSSoundHandle *self, unsigned short ausMilliseconds);
extern unsigned int BSSoundHandle_IsValid(BSSoundHandle const *self);
extern class BSAudio & BSAudioManager_QInstance();
extern float BSAudioManager_GetListenerDistance(BSAudioManager const *self, class NiPoint3 const & arEmitterPosition);
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *self, class BSSoundHandle & arHandle, class BSISoundDescriptor const & arDescriptor, float afDistance, unsigned int auiUsageFlags, void * apData);
extern void BSSoundHandle_SetObjectToFollow(BSSoundHandle *self, class NiAVObject * apObj);
extern bool BSSoundHandle_SetVolume(BSSoundHandle *self, float aiNewVolume);
extern bool BSSoundHandle_IsPlaying(BSSoundHandle const *self);
extern bool BSSoundHandle_FadeInPlay(BSSoundHandle *self, unsigned short ausMilliseconds);
extern void ExtraDataList_SetCreatureAwakeSound(ExtraDataList *self, struct BGSAwakeSoundData const * apNewData);

namespace ActorSounds {
    void UpdateAwakeSound(Actor& arActor);
}

// src: PC_PDB_2019 0x140d6e290
void ActorSounds::UpdateAwakeSound(Actor& arActor)
{
    const BGSSoundDescriptorForm* pdesiredSound = 0;
    unsigned uidesiredID = 0;
    NiAVObject* p3d = TESObjectREFR_Get3D(&arActor);
    if (p3d && TES_IsCellLoaded(tes_2, arActor.pParentCell, true)) {
        const TESNPC* pnpc = static_cast<const TESNPC*>(arActor.data.pObjectReference);
        if (pnpc) {
            const CreatureSounds* pcreatureSounds = pnpc->GetEffectiveCreatureSounds();
            if (pcreatureSounds && !GetLifeStateStopsAwakeSound(arActor, *pcreatureSounds) && !GetFurnitureStopsAwakeSound(arActor)) {
                const BGSKeyword* pcurrArchetypeKeyword = ActorUtils_GetKeywordForType(arActor, BGSKeyword::AnimArchetype);
                pdesiredSound = CreatureSounds_PickCreatureSound(pcreatureSounds, CreatureSounds_QAwakeTag(), pcurrArchetypeKeyword);
                uidesiredID = pdesiredSound ? pdesiredSound->iFormID : 0;
            }
        }
    }

    BGSAwakeSoundData localData;
    bool bhasData = ExtraDataList_GetCreatureAwakeSound(arActor.spExtraList, localData);
    if (!pdesiredSound && !bhasData)
        return;
    bool buserStopped = localData.eState != 0;
    if (bhasData && (localData.uiSoundFormID != uidesiredID || !pdesiredSound || buserStopped)) {
        BSSoundHandle_FadeOutAndRelease(&localData.hSound, uAwakeSoundTransitionTimeMS_uValue_str);
        localData.hSound.iSoundID = ~0u;
        localData.hSound.bAssumeSuccess = false;
        localData.hSound.eState = 0;
        localData.uiSoundFormID = 0;
    }
    if (pdesiredSound) {
        if (!buserStopped) {
            if (localData.uiSoundFormID != uidesiredID || !static_cast<unsigned char>(BSSoundHandle_IsValid(&localData.hSound))) {
                float fdistance = BSAudioManager_GetListenerDistance(&BSAudioManager_QInstance(), p3d->m_kWorld.m_Translate);
                BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), localData.hSound, *pdesiredSound, fdistance, 0, 0);
                BSSoundHandle_SetObjectToFollow(&localData.hSound, p3d);
                localData.uiSoundFormID = uidesiredID;
            }
            BSSoundHandle_SetVolume(&localData.hSound, localData.fVolume);
            if (!BSSoundHandle_IsPlaying(&localData.hSound))
                BSSoundHandle_FadeInPlay(&localData.hSound, uAwakeSoundTransitionTimeMS_uValue_str);
        }
        if (!(localData.fVolume >= 1.0f) || localData.eState)
            arActor.AddChange(0x80000000);
    }
    ExtraDataList_SetCreatureAwakeSound(arActor.spExtraList, &localData);
}
