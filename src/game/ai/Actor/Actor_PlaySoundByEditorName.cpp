#include "f4_common.h"
#include "Actor.h"
#include "NiAVObject.h"
#include "types/BGSSoundDescriptorForm.h"
#include "shared/BSISoundDescriptor.h"
#include "types/BSAudioManager.h"


// Sound handle: id and state bytes as written by the constructor path in this function.
class BSSoundHandle {
public:
    uint32_t iSoundID;
    bool bAssumeSuccess;
    bool eState;
    bool Play();
    void SetObjectToFollow(NiAVObject* apObject);
};


namespace BGSAudio {
BGSSoundDescriptorForm* GetSoundDescriptor(const char* apName);
}

BSAudioManager* BSAudioManager_QInstance();


// src: PC_PDB_2019 0x140da9780
BSSoundHandle* Actor_PlaySoundByEditorName(Actor* actor, BSSoundHandle* result, char const* apEditorName, bool abLoop, unsigned int aiSoundType, bool abAllowCopy)
{
    BSSoundHandle& handle = *result;
    handle.iSoundID = 0xFFFFFFFF;
    handle.bAssumeSuccess = false;
    handle.eState = false;

    BGSSoundDescriptorForm* psndDesc = BGSAudio::GetSoundDescriptor(apEditorName);
    if (psndDesc) {
        bool bhasObjToFollow;
        float fdistance;
        if (actor->Get3D(false) && !(aiSoundType & 2)) {
            bhasObjToFollow = true;
            fdistance = BSAudioManager_QInstance()->GetListenerDistance(actor->data.Location);
        } else {
            bhasObjToFollow = false;
            fdistance = 0.0f;
        }
        BSAudioManager_QInstance()->GetSoundHandle(handle, *reinterpret_cast<BSISoundDescriptor*>(reinterpret_cast<char*>(psndDesc) + 0x20), fdistance, aiSoundType, nullptr);
        if (bhasObjToFollow) {
            handle.SetObjectToFollow(static_cast<NiAVObject*>(actor->Get3D()));
        }
        handle.Play();
    }
    return result;
}
