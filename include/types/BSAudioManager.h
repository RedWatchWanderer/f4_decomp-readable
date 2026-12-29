// BSAudioManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/BSAudioCallbacks.h"
#include "types/BSAudioInit.h"

class BSAudio;
struct BSAudioInit;
class BSAudioManagerThread;
class BSGameSound;
class BSIReverbType;
class BSISoundCategory;
class BSISoundDescriptor;
class BSISoundOutputModel;
class BSSoundHandle;
class BSSoundMessage;
class NiAVObject;
class NiPoint3;
class NiPoint3A;
class SoundMessageList;
class SoundMessageStack;

class BSAudioManager
{
public:
    static BSAudioManager &QInstance();
    static BSAudio &QPlatformInstance();
    static void InitSDM();
    static void KillSDM();
    void Initialize(BSAudioInit &);
    void Shutdown();
    void SuspendAudioThread();
    void ResumeAudioThread();
    void SetAudioThreadSleepTime(unsigned int);
    void GetSoundHandleByName(BSSoundHandle &, const char *, float, unsigned int, void *);
    bool GetSoundHandle(BSSoundHandle &, const BSISoundDescriptor &, float, unsigned int, void *);
    void GetSyncedPlaybackSoundHandle(BSSoundHandle &, BSSoundHandle &, unsigned int);
    void KillAll(bool, unsigned __int64);
    void RegisterObjectOutputOverride(const NiAVObject *, const BSISoundOutputModel *);
    void UnRegisterObjectOutputOverride(const NiAVObject *);
    void SetOPMFrequencyOverride(const BSISoundOutputModel *, float);
    void SetLocationOverride(const NiAVObject *, const NiPoint3A &);
    void ClearLocationOverride(const NiAVObject *);
    void FadeTo(unsigned int, unsigned short, unsigned short, unsigned int);
    void FadeInPlay(unsigned int, unsigned short);
    bool IsPlaying(unsigned int) const;
    bool IsPaused(unsigned int) const;
    void CategoryFade(const BSISoundCategory *, int, unsigned short, unsigned short);
    bool CategoryAttenOverride(const BSGameSound &, unsigned short &);
    void FadeVolume(unsigned int, float, unsigned short, unsigned short, unsigned short);
    void VolumeChanged();
    void SetFrequency(unsigned int, float);
    void Release(unsigned int, bool);
    void CloneSound(unsigned int, unsigned int);
    void StopMovingSounds(NiAVObject *, float, unsigned int);
    void PositionListener(const NiPoint3 &);
    void OrientListener(const NiPoint3 &, const NiPoint3 &);
    const NiPoint3 &GetListenerPosition() const;
    float GetListenerDistance(const NiPoint3 &) const;
    float GetListenerDistanceSq(const NiPoint3 &) const;
    void ApplyReverbType(unsigned char, const BSIReverbType *, unsigned __int64);
    void SetMasterVolume(float);
    void SetCacheEnabled(bool);
    bool GetCacheEnabled() const;
    bool Precache(BSGameSound *);
    void Precache(const char *, float, unsigned int);
    void PrecacheDescriptor(const BSISoundDescriptor &, float, unsigned int, void *);
    bool IsInCache(unsigned __int64) const;
    void SetSpeedOfSound(float);
    void SignalSeekComplete(unsigned int);
    void ProcessMessages();
    int ProcessMessage(BSSoundMessage *);
    bool DropOrDeferMessage(BSSoundMessage &, BSGameSound *&, int &);
    void ProcessSoundUpdates();
    bool UpdateSound(BSGameSound &);
    void PostPrepareStuff(BSGameSound &);
    void DeleteSound(unsigned int);
    void HandleRegisterMovingSound(unsigned int, const NiPointer<NiAVObject> &);
    void HandleUnRegisterMovingSound(unsigned int);
    void HandleStopMovingSoundOnTarget(BSSoundMessage *);
    void DoStartPlayback(BSGameSound &);
    void DoApplySeek(BSGameSound &, unsigned int);
    BSSoundMessage *GetFreeMessage(BSSoundMessage *);
    void FreeMessage(BSSoundMessage *);
    BSSoundMessage *AcquireMessage(int, unsigned int, __int64, void *, NiAVObject *, const NiPoint3 &);
    void StartAudioThread();
    void StopAudioThread();
    void ClearMaps();
    void AddToCache(BSGameSound *);
    BSGameSound *GetFromCache(unsigned __int64, unsigned int, unsigned int, unsigned int);
    void ClearCache();
    bool GetMultisoundHandle(BSSoundHandle &, const BSISoundDescriptor &, float, unsigned int, void *);
    unsigned int GetMultisoundMasterID(unsigned int) const;
    void UpdateMultisounds();

    int iMessageListIndex;   // 0x0
    int iMessageProcessingListIndex;   // 0x4
    SoundMessageList *pMessages[2];   // 0x8
    SoundMessageStack *pFreeMessages;   // 0x18
    SoundMessageStack *pGarbageMessages;   // 0x20
    __declspec(align(8)) uint8_t SoundMap[0x30];   // BSTHashMap<unsigned int,BSGameSound *,BSTDefaultScatterTable>, 0x28
    __declspec(align(8)) uint8_t SoundStateMap[0x30];   // BSTHashMap<unsigned int,BSSoundInfo *,BSTDefaultScatterTable>, 0x58
    __declspec(align(8)) uint8_t MovingRefrMap[0x30];   // BSTHashMap<unsigned int,NiPointer<NiAVObject>,BSTDefaultScatterTable>, 0x88
    __declspec(align(8)) uint8_t OutputOverrideMap[0x30];   // BSTHashMap<NiAVObject const *,BSISoundOutputModel const *,BSTDefaultScatterTable>, 0xb8
    __declspec(align(8)) uint8_t OPMFrequencyOverrideMap[0x30];   // BSTHashMap<BSISoundOutputModel const *,float,BSTDefaultScatterTable>, 0xe8
    __declspec(align(8)) uint8_t MultisoundMap[0x30];   // BSTHashMap<unsigned int,BSMultisound *,BSTDefaultScatterTable>, 0x118
    __declspec(align(8)) uint8_t LocationOverrideMap[0x30];   // BSTHashMap<NiAVObject const *,NiPoint3,BSTDefaultScatterTable>, 0x148
    __declspec(align(8)) uint8_t SyncManager[0x18];   // BSAudioManager::SyncedPlaybackManager, 0x178
    __declspec(align(8)) uint8_t CachedSoundList[0x8];   // BSTList<BSGameSound *,BSTListHeapAllocator>, 0x190
    unsigned int uiCurrentCacheSize;   // 0x198
    unsigned int uiAudioThreadID;   // 0x19c
    BSAudioManagerThread *pUpdateThread;   // 0x1a0
    unsigned int uiAudioThreadSleepTime;   // 0x1a8
    unsigned int uiAudioHWThread;   // 0x1ac
    BSAudioInit InitSettings;   // 0x1b0
    unsigned int uiAudioCacheSize;   // 0x200
    unsigned int uiMaxAudioCacheSize;   // 0x204
    unsigned int uiMaxSizeForCachedSound;   // 0x208
    unsigned int uiStateFlags;   // 0x20c
    float fMasterVolume;   // 0x210
    unsigned char ucAsyncPriorityThreshold;   // 0x214
    float fInvSpeedInUnitsPerMS;   // 0x218
    BSAudioCallbacks AudioCallbacks;   // 0x220
};   // 0x238
