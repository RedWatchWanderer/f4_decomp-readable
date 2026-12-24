// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140c8c190
namespace ns_TESAudio_CategorizeVoice {
// Builds a named entry for a form and adds it to the global entry list.

struct TESForm {
    void* vtable;      // 00
    void* unk08;
    uint32_t unk10;
    uint32_t formID;   // 14
    uint16_t unk18;
    uint8_t formType;  // 1A
};

struct Actor : TESForm {
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    void* unk3F8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    uint32_t actorFlags;  // 440
};

struct NameSource {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* name;  // 30
};

struct NameBuffer {
    const char* text;  // 00
};

// A ref-counted list entry (count at +0).
struct ListEntry {
    long refCount;
};

extern TESForm* TESObjectREFR_pPlayerRefr;
extern uint8_t TESAudio_DuckingMgmt_DuckingLock;
extern bool TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;
extern const char NonHighlightSpeech[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern BSSpinLock TESAudio_VoiceCategoryMgmt_SpeechLock;
extern BSTArrayHeapAllocator TESAudio_VoiceCategoryMgmt_SpeakingA;
extern BSTArrayBase TESAudio_VoiceCategoryMgmt_SpeakingA_iSize;

NameSource* BGSAudio_QPlayerVoiceSoundCategory();
NameSource* BGSAudio_QDialogVoiceSoundCategory();
void BSSoundHandle_SetSoundCategory(NameBuffer* dst, const void* src, uint32_t maxLength);
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);
void TESAudio_DuckingMgmt_AddRemoveCategoryDucking(int mode, bool flag);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);
ListEntry* TESAudio_VoiceCategoryMgmt_SpeechEntry_ctor(void* mem, TESForm* form, const char* name, void* arg3, void* arg4, void* arg5);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

void TESAudio_CategorizeVoice(TESForm* form, NameBuffer* name, void* arg3, void* arg4, void* arg5)
{
    if (form == TESObjectREFR_pPlayerRefr) {
        NameSource* source = BGSAudio_QPlayerVoiceSoundCategory();
        BSSoundHandle_SetSoundCategory(name, source ? &source->name : 0, 1000);
        BSReadWriteLock_LockForWrite(&TESAudio_DuckingMgmt_DuckingLock);
        if (TESAudio_DuckingMgmt_DialogueMenuDuckingQueued) {
            TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = false;
            TESAudio_DuckingMgmt_AddRemoveCategoryDucking(2, true);
        }
        BSReadWriteLock_UnlockWrite(&TESAudio_DuckingMgmt_DuckingLock);
    } else {
        Actor* actor = form->formType == 0x41 ? static_cast<Actor*>(form) : 0;
        if (actor && (bool)((actor->actorFlags >> 3) & 1)) {
            NameSource* source = BGSAudio_QDialogVoiceSoundCategory();
            BSSoundHandle_SetSoundCategory(name, source ? &source->name : 0, 1000);
        } else {
            BSSoundHandle_SetSoundCategory(name, NonHighlightSpeech, 1000);
        }
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
    ListEntry* entry;
    if (mem) {
        entry = TESAudio_VoiceCategoryMgmt_SpeechEntry_ctor(mem, form, name->text, arg3, arg4, arg5);
        if (entry)
            _InterlockedIncrement(&entry->refCount);
    } else {
        entry = 0;
    }
    BSSpinLock_Lock(&TESAudio_VoiceCategoryMgmt_SpeechLock, 0);
    {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&TESAudio_VoiceCategoryMgmt_SpeakingA);
    uint32_t index = TESAudio_VoiceCategoryMgmt_SpeakingA_iSize.AddUninitialized(functor, TESAudio_VoiceCategoryMgmt_SpeakingA.capacity, 8);
    if (index != 0xffffffff) {
        ListEntry** slot = static_cast<ListEntry**>(TESAudio_VoiceCategoryMgmt_SpeakingA.data) + index;
        if (slot) {
            *slot = entry;
            if (entry)
                _InterlockedIncrement(&entry->refCount);
        }
    }
    }
    TESAudio_VoiceCategoryMgmt_SpeechLock.Unlock();
    if (entry && _InterlockedDecrement(&entry->refCount) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
    }
}
}   // namespace ns_TESAudio_CategorizeVoice

// @f4 0x140c8c570
namespace ns_TESAudio_DoUpdates {
void BGSAnimSoundStateManager_Update();
void BGSAddonNodeSoundHandleExtra_UpdateLoopingSounds();
void RefrAudioUtils_UpdateRefrLoopingSounds();
void TESAudio_UpdateVoiceCategories();
void TESAudio_UpdateTimeSensitiveAudio();
void TESAudio_UpdateRegionSounds();
void TESAudio_UpdateCategoryDucking();
void TESAudio_UpdateRepeaterRefs();
void TESAudio_UpdateActiveSnapshot();
void RadioManager_Update();
void BGSAcousticSpaceListener_Update();

void TESAudio_DoUpdates()
{
    TESAudio_UpdateTimeSensitiveAudio();
    TESAudio_UpdateVoiceCategories();
    TESAudio_UpdateRegionSounds();
    RadioManager_Update();
    TESAudio_UpdateActiveSnapshot();
    TESAudio_UpdateCategoryDucking();
    BGSAcousticSpaceListener_Update();
    TESAudio_UpdateRepeaterRefs();
    RefrAudioUtils_UpdateRefrLoopingSounds();
    BGSAddonNodeSoundHandleExtra_UpdateLoopingSounds();
    BGSAnimSoundStateManager_Update();
}
}   // namespace ns_TESAudio_DoUpdates

// @f4 0x140c8cff0
namespace ns_TESAudio_SoundDistanceTest {
// addr: 0x140c8cff0
// src: PC_PDB_2019 0x140c8cff0
// src: public symbol name, PC_PDB_2019 0x140c8cff0

struct __declspec(align(16)) NiPoint3
{
    float x;
    float y;
    float z;
};

struct BGSSoundDescriptorForm;

struct TESObjectREFR
{
    uint8_t aucForm[0xd0];
    NiPoint3 location;
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

bool BGSSoundDescriptorForm_GetIsLoop(BGSSoundDescriptorForm const& arSound, TESObjectREFR const& arRef);
bool TESObjectREFR_IsCellAttached(TESObjectREFR const& arRef);
void* BSAudioManager_QInstance();
NiPoint3* BSAudioManager_GetListenerPosition(void* apAudioManager);
float BGSSoundDescriptorForm_GetMaxAudibleDistance(BGSSoundDescriptorForm const* apSound);

bool TESAudio_SoundDistanceTest(BGSSoundDescriptorForm const& arSound, TESObjectREFR const& arRef,
                   NiPoint3 const* apOverrideLoc)
{
    if (&arRef == TESObjectREFR_pPlayerRefr || BGSSoundDescriptorForm_GetIsLoop(arSound, arRef))
        return true;

    if (TESObjectREFR_IsCellAttached(arRef))
    {
        const NiPoint3& rSourceLoc = apOverrideLoc ? *apOverrideLoc : arRef.location;
        NiPoint3 soundLoc;
        soundLoc.x = rSourceLoc.x;
        soundLoc.y = rSourceLoc.y;
        soundLoc.z = rSourceLoc.z;
        NiPoint3 const& rListen = *BSAudioManager_GetListenerPosition(BSAudioManager_QInstance());
        NiPoint3 listenLoc;
        listenLoc.x = rListen.x;
        listenLoc.y = rListen.y;
        listenLoc.z = rListen.z;
        float fDistance = BGSSoundDescriptorForm_GetMaxAudibleDistance(&arSound);

        __m128 vOffset = _mm_sub_ps(_mm_load_ps(&soundLoc.x), _mm_load_ps(&listenLoc.x));
        __m128 vAbsOffset = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), vOffset), vOffset);

        return (_mm_movemask_ps(_mm_cmple_ps(vAbsOffset, _mm_set1_ps(fDistance))) & 7) == 7 ? true : false;
    }

    return false;
}
}   // namespace ns_TESAudio_SoundDistanceTest
