#include "NiAVObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"

class ExtraDataList;
class TESObjectCELL;
class TESNPC;
class TES;
class Actor;
struct OBJ_REFR {
    char positionAndRotation[32];
    TESBoundObject* pObjectReference;
    char alignment[8];
};
class TESObjectREFR : public TESForm {
public:
    char referenceBases[152];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    void* pLoadedData;
    void* pInventoryList;
    ExtraDataList* spExtraList;
};
class TESBoundObject : public TESForm {};
class CreatureSounds;
class TESNPC : public TESBoundObject {
public:
    const CreatureSounds* GetEffectiveCreatureSounds() const;
};
class Actor : public TESObjectREFR {};
class BSISoundDescriptor {
public:
    virtual ~BSISoundDescriptor();
};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
class BSAudioManager {};
class BSAudio : public BSAudioManager {};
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
extern class NiAVObject * TESObjectREFR_Get3D_void(TESObjectREFR const *self);
extern bool TES_IsCellLoaded(TES *self, class TESObjectCELL * apCell, bool abIgnorebuffered);
extern bool GetLifeStateStopsAwakeSound(class Actor const & arActor, class CreatureSounds const & arCreatureSounds);
extern bool GetFurnitureStopsAwakeSound_Actor(class Actor const & arActor);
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
    const BGSSoundDescriptorForm* descriptor = 0;
    unsigned descriptorID = 0;
    NiAVObject* object = TESObjectREFR_Get3D_void(&arActor);
    if (object && TES_IsCellLoaded(tes_2, arActor.pParentCell, true)) {
        const TESNPC* base = static_cast<const TESNPC*>(arActor.data.pObjectReference);
        if (base) {
            const CreatureSounds* sounds = base->GetEffectiveCreatureSounds();
            if (sounds && !GetLifeStateStopsAwakeSound(arActor, *sounds) && !GetFurnitureStopsAwakeSound_Actor(arActor)) {
                const BGSKeyword* filter = ActorUtils_GetKeywordForType(arActor, 7);
                descriptor = CreatureSounds_PickCreatureSound(sounds, CreatureSounds_QAwakeTag(), filter);
                descriptorID = descriptor ? descriptor->iFormID : 0;
            }
        }
    }

    BGSAwakeSoundData localData;
    bool hadSound = ExtraDataList_GetCreatureAwakeSound(arActor.spExtraList, localData);
    if (!descriptor && !hadSound)
        return;
    bool stopped = localData.eState != 0;
    if (hadSound && (localData.uiSoundFormID != descriptorID || !descriptor || stopped)) {
        BSSoundHandle_FadeOutAndRelease(&localData.hSound, uAwakeSoundTransitionTimeMS_uValue_str);
        localData.hSound.iSoundID = ~0u;
        localData.hSound.bAssumeSuccess = false;
        localData.hSound.eState = 0;
        localData.uiSoundFormID = 0;
    }
    if (descriptor) {
        if (!stopped) {
            if (localData.uiSoundFormID != descriptorID || !static_cast<unsigned char>(BSSoundHandle_IsValid(&localData.hSound))) {
                float distance = BSAudioManager_GetListenerDistance(&BSAudioManager_QInstance(), object->m_kWorld.m_Translate);
                BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), localData.hSound, *descriptor, distance, 0, 0);
                BSSoundHandle_SetObjectToFollow(&localData.hSound, object);
                localData.uiSoundFormID = descriptorID;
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
