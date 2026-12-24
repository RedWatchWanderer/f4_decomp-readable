// Functions of bsaudio/BSAudioManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include <string.h>
#include "NiRefObject.h"

// @f4 0x141ac9ab0
namespace ns_BSAudioManager_InitSDM {
extern __declspec(thread) int32_t etMemContextS_2;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    int32_t saved;
};

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
public:
    friend class BSAudioManager;
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
void BSAudioAPIInitializer_InitSDM();

class BSAudio {};
class BSNullImplAudio : public BSAudio {};
extern BSNullImplAudio NullAudioPlatform;

class BSAudioManager {
public:
    BSAudioManager() throw();
    static void InitSDM();
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    char pad[568];
};
extern BSAudioManager* tManagerInstanceS;
extern BSAudio* tPlatformInstanceS;

// src: PC_PDB_2019 0x141ac9ab0
void BSAudioManager::InitSDM()
{
    MemoryContextScope scope(0x2e);
    BSAudioAPIInitializer_InitSDM();
    tManagerInstanceS = new BSAudioManager();
    tPlatformInstanceS = &NullAudioPlatform;
}
}   // namespace ns_BSAudioManager_InitSDM

// @f4 0x141ac9b60
namespace ns_BSAudioManager_KillSDM {
extern __declspec(thread) uint32_t etMemContextS_2;

struct ScopedMemContext {
    explicit ScopedMemContext(uint32_t auiContext) : uiSaved(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~ScopedMemContext() { etMemContextS_2 = uiSaved; }
    uint32_t uiSaved;
};

class BSFixedString;

class BSAudio {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual const BSFixedString& vf28();
};

template <class T>
struct IBSTCreator {
    virtual void vf00();
    virtual void vf08();
    virtual void Destroy(T* apObject) const = 0;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager {
public:
    const Creator* GetFactory(const Key& arKey);
};

namespace BSAudioAPIInitializer {
void KillSDM();
}

class MemoryManager {
public:
    void Deallocate(void* apMem, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
    friend class BSAudioManager;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSAudio* tPlatformInstanceS;
extern BSAudio NullAudioPlatform;

class BSAudioManager {
public:
    static void KillSDM();
protected:
    ~BSAudioManager();
};

extern BSAudioManager* tManagerInstanceS;

// src: PC_PDB_2019 0x141ac9b60
void BSAudioManager::KillSDM()
{
    ScopedMemContext kContext(0x2e);

    BSAudio* pPlatform = tPlatformInstanceS;
    if (pPlatform && pPlatform != &NullAudioPlatform) {
        const BSFixedString& rName = pPlatform->vf28();
        typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, BSTSingletonImplicit> FactoryMgr;
        const IBSTCreator<BSAudio>* pFactory = BSTSingletonImplicit<FactoryMgr>::QInstance().GetFactory(rName);
        if (pFactory) {
            pFactory->Destroy(pPlatform);
        }
    }

    tPlatformInstanceS = 0;
    BSAudioAPIInitializer::KillSDM();

    BSAudioManager* pManager = tManagerInstanceS;
    if (pManager) {
        pManager->~BSAudioManager();
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(pManager, false);
    }
    tManagerInstanceS = 0;
}
}   // namespace ns_BSAudioManager_KillSDM

// @f4 0x141aca3d0
namespace ns_BSAudioManager_GetSoundHandleByFile {
struct BSSoundHandle {
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t uiState;
};

namespace BSResource {
struct ID;
}

class NiAVObject;
class NiPoint3;
class BSSoundMessage;
struct RenderCommand;

enum SOUND_MSG {
    SOUND_MSG_PLAY_FILE = 0x16
};

class BSGameSound {
public:
    uint8_t unk00[0x90];
    uint32_t uiID;
    uint32_t uiUsageFlags;
    uint8_t unk98[0x26];
    uint8_t ucPriority;
};

class SoundFactory {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual BSGameSound* Create(const BSResource::ID& arFile);
};

class RenderCommandList {
public:
    void PushBack(RenderCommand* msg);
};

class BSAudioManager {
public:
    int32_t iMessageListIndex;
    int32_t iMessageProcessingListIndex;
    RenderCommandList* pMessages[2];
    uint8_t unk18[0x40];
    uint8_t SoundStateMap[0x30];
    uint8_t unk88[0x184];
    uint32_t uiStateFlags;

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG aeMsg, uint32_t auiID, int64_t alData, void* apData, NiAVObject* apObj, const NiPoint3& arPos);
public:
    void GetSoundHandleByFile(BSSoundHandle& arHandle, const BSResource::ID& arFile, uint32_t auiUsageFlags, uint8_t aucPriority, const char* apDebugString);
};

extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" volatile long uiNextID_2;
extern "C" SoundFactory* tPlatformInstanceS;
extern "C" uint8_t StateMapRWLock[];
extern "C" BSSpinLock MessageSpinLock_2;
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" void SetInitialMapEntry_BSAudioManager(uint32_t id, uint32_t flags, void* a, void* b);

struct AutoMemContext {
    explicit AutoMemContext(uint32_t id) : prev(etMemContextS_2) {
        etMemContextS_2 = id;
    }
    ~AutoMemContext() {
        etMemContextS_2 = prev;
    }
    uint32_t prev;
};

// src: PC_PDB_2019 0x141aca3d0
void BSAudioManager::GetSoundHandleByFile(BSSoundHandle& arHandle, const BSResource::ID& arFile, uint32_t auiUsageFlags, uint8_t aucPriority, const char* apDebugString) {
    AutoMemContext ctx(0x2f);
    arHandle.uiSoundID = 0xffffffffu;
    arHandle.bAssumeSuccess = false;
    arHandle.uiState = 0;
    uint32_t id = static_cast<uint32_t>(_InterlockedExchangeAdd(&uiNextID_2, 1) + 1);
    BSGameSound* sound = tPlatformInstanceS->Create(arFile);
    sound->ucPriority = aucPriority;
    sound->uiUsageFlags = auiUsageFlags;
    sound->uiID = id;
    BSSoundHandle tmp;
    tmp.uiSoundID = id;
    tmp.bAssumeSuccess = false;
    tmp.uiState = 0;
    arHandle = tmp;
    SetInitialMapEntry_BSAudioManager(id, auiUsageFlags, StateMapRWLock, SoundStateMap);
    uint32_t soundID = sound->uiID;
    if (uiStateFlags & 1) {
        MessageSpinLock_2.Lock();
        BSSoundMessage* msg = AcquireMessage(SOUND_MSG_PLAY_FILE, soundID, 0, sound, 0, NiPoint3_ZERO_2);
        pMessages[iMessageListIndex]->PushBack(reinterpret_cast<RenderCommand*>(msg));
        MessageSpinLock_2.Unlock();
    }
}
}   // namespace ns_BSAudioManager_GetSoundHandleByFile

// @f4 0x141aca5d0
namespace ns_BSAudioManager_GetSoundHandle {
struct BSAudioManager;

struct BSSoundHandle
{
    uint32_t iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

struct BSISoundDescriptor
{
    struct ExtraResolutionData
    {
        uint32_t uiTypeID;
        unsigned char pad04[4];
        void* pPayload;
    };

    struct Resolution;

    virtual ~BSISoundDescriptor();
    virtual bool Resolve(Resolution& resolution, float distance, ExtraResolutionData* data) const = 0;
    virtual void FUN_10() const = 0;
    virtual void FUN_18() const = 0;
    virtual bool IsMultisound() const = 0;
};

struct SoundResourceID
{
    uint32_t file;
    uint32_t directory;
    uint32_t extension;
};

struct SmallArrayStorage
{
    uint32_t capacity : 31;
    uint32_t localStorage : 1;
    uint32_t allocationSize;
    void* allocation;
    uint64_t inlineItems[2];
};

void BSResource_ID_ctor_char(SoundResourceID* id, const char* path);
void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayStorage* allocator);

struct BSISoundDescriptor::Resolution
{
    SoundResourceID resource;
    uint32_t playbackFlags;
    uint32_t volume;
    uint32_t frequency;
    uint64_t distanceRange;
    __m128i outputCharacteristics;
    SmallArrayStorage storage;
    BSTArrayBase array;

    void Init(const char* path)
    {
        BSResource_ID_ctor_char(&resource, path);
        storage.capacity = 0;
        playbackFlags = 0;
        volume = 0;
        frequency = 0;
        distanceRange = 0;
        outputCharacteristics = _mm_setzero_si128();
        storage.localStorage = 1;
        BSTArrayBase_ctor(&array);
    }

    void Clear()
    {
        if (storage.localStorage || storage.allocation)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            array.size = 0;
        }
        BSTArrayBase_dtor(&array);
    }
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern const char string_2[];
extern __declspec(thread) unsigned int etMemContextS_2;
struct AutoCtx { unsigned int prev; AutoCtx() : prev(etMemContextS_2) { etMemContextS_2 = 0x2f; } ~AutoCtx() { etMemContextS_2 = prev; } };
void atexit_BSFixedString_QEmptyString_empty();
extern "C" int atexit_atonexit(void (*func)());
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
const char* BSFixedString_QString(const BSFixedString* string);
bool BSAudioManager_GetMultisoundHandle(BSAudioManager* manager, BSSoundHandle& handle, const BSISoundDescriptor& descriptor,
                   float distance, uint32_t flags, BSISoundDescriptor::ExtraResolutionData* data);
bool BSAudioManager_GetSoundHandleFromResolution(BSAudioManager* manager, BSSoundHandle& handle, const BSISoundDescriptor::Resolution& resolution, uint32_t flags);

struct BSAudioManager
{
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance,
                        unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};

// src: PC_PDB_2019 0x141aca5d0
bool BSAudioManager::GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance,
                                    unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData)
{
    AutoCtx ctx;
    bool res = false;

    unsigned int initFlags = BSFixedString_QEmptyString_local_static_guard;
    if ((initFlags & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = initFlags | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    BSISoundDescriptor::Resolution resolution;
    resolution.Init(BSFixedString_QString(&BSFixedString_QEmptyString_empty));

    arHandle.iSoundID = static_cast<uint32_t>(-1);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<char*>(&arHandle) + 4) = 0;

    if (arDescriptor.IsMultisound())
    {
        res = BSAudioManager_GetMultisoundHandle(this, arHandle, arDescriptor, afDistance, auiUsageFlags, apData);
    }
    else if (arDescriptor.Resolve(resolution, afDistance, apData))
    {
        res = BSAudioManager_GetSoundHandleFromResolution(this, arHandle, resolution, auiUsageFlags);
    }

    resolution.Clear();
    return res;
}
}   // namespace ns_BSAudioManager_GetSoundHandle

// @f4 0x141aca860
namespace ns_BSAudioManager_GetSyncedPlaybackSoundHandle {
struct BSSoundHandle {
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t uiState;
};

namespace BSResource {
struct ID;
}

class NiAVObject;
class NiPoint3;
class BSSoundMessage;
struct RenderCommand;

enum SOUND_MSG {
    SOUND_MSG_SYNCED = 0x17
};

class BSGameSound {
public:
    uint8_t unk00[0x90];
    uint32_t uiID;
    uint32_t uiUsageFlags;
};

class SoundFactory {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual BSGameSound* Create(const BSResource::ID& arFile);
};

class RenderCommandList {
public:
    void PushBack(RenderCommand* msg);
};

class BSAudioManager {
public:
    int32_t iMessageListIndex;
    int32_t iMessageProcessingListIndex;
    RenderCommandList* pMessages[2];
    uint8_t unk18[0x40];
    uint8_t SoundStateMap[0x30];
    uint8_t unk88[0x184];
    uint32_t uiStateFlags;

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG aeMsg, uint32_t auiID, int64_t alData, void* apData, NiAVObject* apObj, const NiPoint3& arPos);
public:
    void GetSyncedPlaybackSoundHandle(BSSoundHandle& arOutHandle, const BSSoundHandle& arSourceHandle, uint32_t auiUsageFlags);
};

extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" volatile long uiNextID_2;
extern "C" SoundFactory* tPlatformInstanceS;
extern "C" BSResource::ID NullID_2;
extern "C" uint8_t StateMapRWLock[];
extern "C" BSSpinLock MessageSpinLock_2;
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" void SetInitialMapEntry_BSAudioManager(uint32_t id, uint32_t flags, void* a, void* b);

struct AutoMemContext {
    explicit AutoMemContext(uint32_t id) : prev(etMemContextS_2) {
        etMemContextS_2 = id;
    }
    ~AutoMemContext() {
        etMemContextS_2 = prev;
    }
    uint32_t prev;
};

// src: PC_PDB_2019 0x141aca860
void BSAudioManager::GetSyncedPlaybackSoundHandle(BSSoundHandle& arOutHandle, const BSSoundHandle& arSourceHandle, uint32_t auiUsageFlags) {
    AutoMemContext ctx(0x2f);
    arOutHandle.uiSoundID = 0xffffffffu;
    arOutHandle.bAssumeSuccess = false;
    arOutHandle.uiState = 0;
    uint32_t id = static_cast<uint32_t>(_InterlockedExchangeAdd(&uiNextID_2, 1) + 1);
    BSGameSound* sound = tPlatformInstanceS->Create(NullID_2);
    sound->uiUsageFlags = auiUsageFlags;
    sound->uiID = id;
    BSSoundHandle tmp;
    tmp.uiSoundID = id;
    tmp.bAssumeSuccess = false;
    tmp.uiState = 0;
    arOutHandle = tmp;
    SetInitialMapEntry_BSAudioManager(id, auiUsageFlags, StateMapRWLock, SoundStateMap);
    uint32_t srcID = arSourceHandle.uiSoundID;
    if (uiStateFlags & 1) {
        MessageSpinLock_2.Lock();
        BSSoundMessage* msg = AcquireMessage(SOUND_MSG_SYNCED, srcID, 0, sound, 0, NiPoint3_ZERO_2);
        pMessages[iMessageListIndex]->PushBack(reinterpret_cast<RenderCommand*>(msg));
        MessageSpinLock_2.Unlock();
    }
}
}   // namespace ns_BSAudioManager_GetSyncedPlaybackSoundHandle

// @f4 0x141aca9c0
namespace ns_BSAudioManager_KillAll {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
class BSSoundMessage {
public:
  NiPoint3 position;
  unsigned reserved;
  void *payload[5];
  unsigned id, type;
};
class SoundMessageStack {
public:
  BSSoundMessage *Pop();
};
class SoundMessageList {
public:
  void *head;
  void *tail;
  void AddTail(BSSoundMessage *apMsg);
  bool IsEmpty() const { return !head && !tail; }
};
struct SoundMapKernel {
  void *allocator;
  unsigned state, capacity, freeCount, freeIndex;
  void *sentinel;
  void *storage;
  void *entries;
  bool empty() const { return capacity - freeCount == 0; }
};
extern SoundMapKernel CategoryFadeMap;
extern BSSpinLock MessageSpinLock_2;
extern __declspec(thread) unsigned etMemContextS_2;
extern NiPoint3 NiPoint3_ZERO_2;

struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 0x2e; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
class BSAudioManager {
public:
  int iMessageListIndex, iMessageProcessingListIndex;
  SoundMessageList *pMessages[2];
  SoundMessageStack *pFreeMessages, *pGarbageMessages;
  SoundMapKernel SoundMap;
  char rest[0x20c - 0x58];
  unsigned uiStateFlags;
  void KillAll(bool abWait, unsigned __int64 auiTimeout);
};

// src: PC_PDB_2019 0x141aca9c0
void BSAudioManager::KillAll(bool abWait, unsigned __int64 auiTimeout) {
  unsigned uiSpin = 0;
  if (uiStateFlags & 1) {
    BSAutoLock<BSSpinLock> locker(MessageSpinLock_2);
    BSSoundMessage *msg;
    {
      MemoryContext context;
      BSAutoLock<BSSpinLock> innerLocker(MessageSpinLock_2);
      msg = pFreeMessages->Pop();
    }
    if (msg) {
      for (unsigned i = 0; i < 5; ++i)
        msg->payload[i] = 0;
      msg->id = 0;
      msg->type = 26;
      msg->position = NiPoint3_ZERO_2;
    }
    pMessages[iMessageListIndex]->AddTail(msg);
  }
  unsigned __int64 uiStart = GetTickCount64();
  if (abWait) {
    while (!SoundMap.empty() || !CategoryFadeMap.empty() ||
           (pMessages[0] && !pMessages[0]->IsEmpty()) ||
           (pMessages[1] && !pMessages[1]->IsEmpty())) {
      if (uiSpin < 10000) {
        ++uiSpin;
        Sleep(0);
      } else {
        Sleep(1);
      }
      if (GetTickCount64() - uiStart >= auiTimeout)
        break;
    }
  }
}
}   // namespace ns_BSAudioManager_KillAll

// @f4 0x141acad90
namespace ns_BSAudioManager_SetOPMFrequencyOverride {
class BSISoundOutputModel;
class NiAVObject;

enum MEM_CONTEXT { kAudioMemory = 0x2E };
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS_2) {
        etMemContextS_2 = context;
    }
    ~AutoMemContext() { etMemContextS_2 = previous; }

private:
    MEM_CONTEXT previous;
};

enum SOUND_MSG { kOutputModelFrequency = 0x31 };

class BSSoundMessage {
public:
    void SetFrequencyOverride(const BSISoundOutputModel* model) {
        iData = 0;
        pData = model;
        spData = nullptr;
        pNext = nullptr;
        pPrev = nullptr;
        uiID = 0;
        message = kOutputModelFrequency;
        vector[1] = vector[2] = 0.0f;
    }

    void SetFrequency(float frequency) {
        vector[0] = frequency;
    }

private:
    float vector[3];
    __int64 iData;
    const void* pData;
    NiAVObject* spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    uint32_t uiID;
    SOUND_MSG message;
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class SoundMessageList {
public:
    void AddTail(BSSoundMessage* message);
};

extern BSSpinLock MessageSpinLock_2;

class BSAudioManager {
public:
    void SetOPMFrequencyOverride(const BSISoundOutputModel* model, float frequency);

private:

    int32_t writeQueue;
    SoundMessageList* queues[2];
    SoundMessageStack* freeMessages;
    char audioState[0x20C - 0x20];
    uint32_t flags;
};

// src: PC_PDB_2019 0x141acad90
void BSAudioManager::SetOPMFrequencyOverride(const BSISoundOutputModel* model, float frequency) {
    if (model && (flags & 1)) {
        BSAutoLock<BSSpinLock> lock(MessageSpinLock_2);
        BSSoundMessage* message;
        {
            AutoMemContext context(kAudioMemory);
            BSAutoLock<BSSpinLock> freeListLock(MessageSpinLock_2);
            message = freeMessages->Pop();
        }
        if (message) {
            message->SetFrequencyOverride(model);
            message->SetFrequency(frequency);
        }
        queues[writeQueue]->AddTail(message);
    }
}
}   // namespace ns_BSAudioManager_SetOPMFrequencyOverride

// @f4 0x141acb3e0
namespace ns_BSAudioManager_FadeTo {
class BSSoundMessage {
public:
  NiPoint3 position;
  unsigned reserved;
  unsigned __int64 payload[5];
  unsigned id, type;
};
class SoundMessageStack {
public:
  BSSoundMessage *Pop();
};
class SoundMessageList {
public:
  void *head;
  void *tail;
  void AddTail(BSSoundMessage *apMsg);
};
extern BSSpinLock MessageSpinLock_2;
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 0x2e; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
class BSAudioManager {
public:
  int iMessageListIndex, iMessageProcessingListIndex;
  SoundMessageList *pMessages[2];
  SoundMessageStack *pFreeMessages, *pGarbageMessages;
  char rest[0x20c - 0x28];
  unsigned uiStateFlags;
  void FadeTo(unsigned auiID, unsigned short ausTargetAttenuation, unsigned short ausMilliseconds,
              unsigned auiFollowUpAction);
};

// src: PC_PDB_2019 0x141acb3e0
void BSAudioManager::FadeTo(unsigned auiID, unsigned short ausTargetAttenuation, unsigned short ausMilliseconds,
                            unsigned auiFollowUpAction) {
  unsigned uiPacked = (ausTargetAttenuation << 16) | ausMilliseconds;
  float fFollowUp = static_cast<float>(auiFollowUpAction);
  if (uiStateFlags & 1) {
    BSAutoLock<BSSpinLock> locker(MessageSpinLock_2);
    BSSoundMessage *msg;
    {
      MemoryContext context;
      BSAutoLock<BSSpinLock> innerLocker(MessageSpinLock_2);
      msg = pFreeMessages->Pop();
    }
    if (msg) {
      msg->payload[1] = 0;
      msg->payload[0] = uiPacked;
      for (unsigned i = 2; i < 5; ++i)
        msg->payload[i] = 0;
      msg->id = auiID;
      msg->type = 0x12;
      msg->position.x = fFollowUp;
      msg->position.y = 0.0f;
      msg->position.z = 0.0f;
    }
    pMessages[iMessageListIndex]->AddTail(msg);
  }
}
}   // namespace ns_BSAudioManager_FadeTo

// @f4 0x141acb730
namespace ns_BSAudioManager_IsPaused {
class BSReadWriteLock { unsigned int lockState[2];public: void LockForRead();void UnlockRead(); };
template<class T> struct ReadLockPolicy {
 static void Lock(T& lock) { lock.LockForRead(); }
 static void Unlock(T& lock) { lock.UnlockRead(); }
};
extern BSReadWriteLock StateMapRWLock;
namespace BSCRC32 { void GenerateCRC(unsigned int&,unsigned int,unsigned int); }
class BSSoundInfo { unsigned char soundState[37];public: bool bIsPaused; };
template<class Key,class Value> class BSTDefaultScatterTable {};
template<class Key,class Value,template<class,class>class Table=BSTDefaultScatterTable> class BSTHashMap {
 unsigned char policyState[12];
 unsigned int uiSize,uiFree,uiLastFree;
public:
 struct Entry { Key key;Value value;Entry* next; };
 struct Iterator { const Entry* pEntry; explicit Iterator(const Entry* entry):pEntry(entry) {} };
 Entry* pTerminator;
 void* allocatorState;
 Entry* pTable;
 Iterator Find(const Key& key) const {
  unsigned int hash;
  BSCRC32::GenerateCRC(hash,key,0);
  if(pTable) {
   Entry* entry=pTable+(hash&(uiSize-1));
   if(entry && entry->next) {
    do {
     if(entry->key==key) return Iterator(entry);
     entry=entry->next;
    } while(entry && entry!=pTerminator);
   }
  }
  return Iterator(0);
 }
};
class BSAudioManager {
 unsigned char audioState[88];
 BSTHashMap<unsigned int,BSSoundInfo*> SoundStateMap;
protected: unsigned int GetMultisoundMasterID(unsigned int) const;
public: bool IsPaused(unsigned int) const;
};
// src: PC_PDB_2019 0x141acb730
bool BSAudioManager::IsPaused(unsigned int auiSoundID) const {
 unsigned int masterID=GetMultisoundMasterID(auiSoundID);
 BSAutoLock<BSReadWriteLock,ReadLockPolicy> lock(StateMapRWLock);
 BSTHashMap<unsigned int,BSSoundInfo*>::Iterator iterator=SoundStateMap.Find(masterID);
 const BSTHashMap<unsigned int,BSSoundInfo*>::Entry* entry=iterator.pEntry;
 if(!entry || !entry->value || !entry->value->bIsPaused) return false;
 return true;
}
}   // namespace ns_BSAudioManager_IsPaused

// @f4 0x141acb890
namespace ns_BSAudioManager_CategoryFade {
class BSISoundCategory;

namespace BSISoundCategoryUtils {
enum FadeType : unsigned int;
}

extern BSSpinLock MessageSpinLock_2;
extern __declspec(thread) unsigned int etMemContextS_2;

namespace {
const unsigned int kAudioMessageMemoryCategory = 0x2e;
const unsigned int kCategoryFadeMessage = 0x2f;
const unsigned int kAudioReady = 1;

class AudioMessageMemoryContext {
public:
    explicit AudioMessageMemoryContext(unsigned int category) : previousCategory(etMemContextS_2)
    {
        etMemContextS_2 = category;
    }

    ~AudioMessageMemoryContext() { etMemContextS_2 = previousCategory; }

private:
    unsigned int previousCategory;
};
}

class BSSoundMessage {
public:
    void SetCategoryFade(const BSISoundCategory* fadeCategory, unsigned short fadeDuration,
                         unsigned short fadeDelay, float fadeType)
    {
        payload.Set(fadeDuration, fadeCategory);
        target = 0;
        callback = 0;
        callbackData = 0;
        type = kCategoryFadeMessage;
        delay = fadeDelay;
        position[1] = 0.0f;
        position[2] = 0.0f;
        position[0] = fadeType;
    }

private:
    struct CategoryPayload {
        uint64_t duration;
        const BSISoundCategory* category;

        void Set(uint64_t fadeDuration, const BSISoundCategory* fadeCategory)
        {
            category = fadeCategory;
            duration = fadeDuration;
        }
    };

    float position[3];
    CategoryPayload payload;
    NiAVObject* target;
    void* callback;
    void* callbackData;
    unsigned int delay;
    unsigned int type;
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class SoundMessageList {
public:
    void AddTail(BSSoundMessage* message);
};

class BSAudioManager {
public:
    void CategoryFade(const BSISoundCategory* category, BSISoundCategoryUtils::FadeType fadeType,
                      unsigned short delay, unsigned short duration);

private:
    int commandListIndex;
    SoundMessageList* commandLists[2];
    SoundMessageStack* freeMessages;
    char unused[0x1ec];
    unsigned int flags;
};

// src: PC_PDB_2019 0x141acb890
void BSAudioManager::CategoryFade(const BSISoundCategory* category, BSISoundCategoryUtils::FadeType fadeType,
                                 unsigned short delay, unsigned short duration)
{
    if (!category) {
        return;
    }

    const float messageFadeType = static_cast<float>(fadeType);
    if (flags & kAudioReady) {
        MessageSpinLock_2.Lock();
        BSSoundMessage* message;
        {
            AudioMessageMemoryContext memoryContext(kAudioMessageMemoryCategory);
            BSAutoLock<BSSpinLock> freeMessagesLock(MessageSpinLock_2);
            message = freeMessages->Pop();
        }

        if (message) {
            message->SetCategoryFade(category, duration, delay, messageFadeType);
        }
        commandLists[commandListIndex]->AddTail(message);
        MessageSpinLock_2.Unlock();
    }
}
}   // namespace ns_BSAudioManager_CategoryFade

// @f4 0x141acbda0
namespace ns_BSAudioManager_FadeVolume {
extern BSSpinLock MessageSpinLock_2;
enum MEM_CONTEXT { kAudio = 0x2e };
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previousContext(etMemContextS_2) {
        etMemContextS_2 = context;
    }

    ~AutoMemContext() { etMemContextS_2 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

enum SOUND_MSG { kFadeVolume = 0xe };

class BSSoundMessage {
public:
    NiPoint3 position;
    int64_t value;
    void* data;
    NiAVObject* object;
    BSSoundMessage* next;
    BSSoundMessage* previous;
    unsigned int soundID;
    SOUND_MSG type;
};

class SoundMessageList {
public:
    void AddTail(BSSoundMessage* message);
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class BSAudioManager {
public:
    void FadeVolume(unsigned int soundID, float volume, unsigned short delay, unsigned short fadeIn,
                    unsigned short fadeOut);

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG type, unsigned int soundID, int64_t value, void* data,
                                   NiAVObject* object, const NiPoint3& position) {
        BSSoundMessage* message;
        {
            AutoMemContext context(kAudio, false, 0, 0);
            BSAutoLock<BSSpinLock> lock(MessageSpinLock_2);
            message = freeMessages->Pop();
        }
        if (message) {
            message->data = data;
            int64_t& messageValue = message->value;
            messageValue = value;
            message->object = object;
            if (object) {
                object->IncRefCount();
            }
            message->next = 0;
            message->previous = 0;
            message->soundID = soundID;
            message->type = static_cast<SOUND_MSG>(type & 0x7fffffff);
            float& x = message->position.x;
            float& y = message->position.y;
            float& z = message->position.z;
            x = position.x;
            y = position.y;
            z = position.z;
        }
        return message;
    }

private:
    int activeQueue;
    SoundMessageList* queues[2];
    SoundMessageStack* freeMessages;
    unsigned char reserved[0x1ec];
    unsigned char state;
};

// src: PC_PDB_2019 0x141acbda0
void BSAudioManager::FadeVolume(unsigned int soundID, float volume, unsigned short delay, unsigned short fadeIn,
                                unsigned short fadeOut) {
    volume = volume > 1.0f ? 1.0f : (volume >= 0.0f ? volume : 0.0f);
    NiPoint3 position;
    position.x = volume;
    position.y = static_cast<float>(fadeIn);
    position.z = static_cast<float>(fadeOut);
    if (state & 1) {
        BSAutoLock<BSSpinLock> lock(MessageSpinLock_2);
        queues[activeQueue]->AddTail(AcquireMessage(kFadeVolume, soundID, delay, 0, 0, position));
    }
}
}   // namespace ns_BSAudioManager_FadeVolume

// @f4 0x141acbf50
namespace ns_BSAudioManager_VolumeChanged {
struct RenderCommand {
    float x;
    float y;
    float z;
    uint32_t pad0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t type;
};

struct RenderCommandList {
    void PushBack(RenderCommand* cmd);
};

struct Target {
    int32_t index;
    uint32_t pad04;
    RenderCommandList* lists[2];
    void* unk18;
    uint8_t unk20[0x1ec];
    uint32_t flags;

    void Fn();
};

extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" BSSpinLock MessageSpinLock_2;
extern "C" float NiPoint3_ZERO_2;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;
extern "C" RenderCommand* SoundMessageStack_Pop(void* a);

struct AutoMemContext {
    explicit AutoMemContext(uint32_t id) : prev(etMemContextS_2) {
        etMemContextS_2 = id;
    }
    ~AutoMemContext() {
        etMemContextS_2 = prev;
    }
    uint32_t prev;
};

void Target::Fn() {
    if (flags & 1) {
        MessageSpinLock_2.Lock();
        RenderCommand* cmd;
        {
            AutoMemContext ctx(0x2e);
            MessageSpinLock_2.Lock();
            cmd = SoundMessageStack_Pop(unk18);
            MessageSpinLock_2.Unlock();
        }
        if (cmd) {
            cmd->unk10 = 0;
            cmd->unk18 = 0;
            cmd->unk20 = 0;
            cmd->unk28 = 0;
            cmd->unk30 = 0;
            cmd->unk38 = 0;
            cmd->type = 0x11;
            cmd->x = NiPoint3_ZERO_2;
            cmd->y = NiPoint3_ZERO_y;
            cmd->z = NiPoint3_ZERO_z;
        }
        lists[index]->PushBack(cmd);
        MessageSpinLock_2.Unlock();
    }
}
}   // namespace ns_BSAudioManager_VolumeChanged

// @f4 0x141acc0a0
namespace ns_BSAudioManager_SetFrequency {
class NiAVObject;
class BSSoundMessage;
enum SOUND_MSG { SOUND_MSG_DUMMY };

extern NiPoint3 NiPoint3_ZERO_2;      // NiPoint3::ZERO
extern float real_447a0000;     // 1000.0f
extern BSSpinLock MessageSpinLock_2;    // MessageSpinLock

class SoundMessageList
{
public:
    void AddTail(BSSoundMessage* apMessage);
};

class BSAudioManager
{
public:
    void SetFrequency(unsigned int auiSoundID, float afNewFrequency);
protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG aeType, unsigned int auiSoundID, __int64 aiData, void* apData, NiAVObject* apObject, const NiPoint3& arLocation);

public:
    int iMessageListIndex;
    int iMessageProcessingListIndex;
    SoundMessageList* pMessages[16];
    char pad88[0x20c - 0x88];
    unsigned int uiStateFlags;
};

// src: PC_PDB_2019 0x141acc0a0
void BSAudioManager::SetFrequency(unsigned int auiSoundID, float afNewFrequency)
{
    if (uiStateFlags & 1)
    {
        BSAutoLock<BSSpinLock> lock(MessageSpinLock_2);
        afNewFrequency *= real_447a0000;
        BSSoundMessage* msg = AcquireMessage((SOUND_MSG)15, auiSoundID, (int)afNewFrequency, 0, 0, NiPoint3_ZERO_2);
        pMessages[iMessageListIndex]->AddTail(msg);
    }
}
}   // namespace ns_BSAudioManager_SetFrequency

// @f4 0x141acca00
namespace ns_BSAudioManager_SetAtListener {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct LockGuard {
    __forceinline explicit LockGuard(BSSpinLock* lock) : lock(lock) {
        BSSpinLock_Lock(lock, 0);
    }
    __forceinline ~LockGuard() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock MessageSpinLock_2;
extern uint8_t NiPoint3_ZERO_2[];

struct MessageQueue;
void SoundMessageList_AddTail(MessageQueue* queue, void* message);

struct AudioSystem {
    void* BSAudioManager_AcquireMessage(uint32_t type, uint32_t id, uint32_t flag, void* a, void* b, void* context);
    void BSAudioManager_SetAtListener(uint32_t id, bool flag);

    int32_t current;
    uint32_t pad04;
    MessageQueue* queues[0x40];
    uint32_t unk208;
    uint32_t flags;
};

// Posts message 0x26 for the id when the system is running.
void AudioSystem::BSAudioManager_SetAtListener(uint32_t id, bool flag) {
    if (flags & 1) {
        LockGuard guard(&MessageSpinLock_2);
        void* message = BSAudioManager_AcquireMessage(0x26, id, flag, 0, 0, NiPoint3_ZERO_2);
        SoundMessageList_AddTail(queues[current], message);
    }
}
}   // namespace ns_BSAudioManager_SetAtListener

// @f4 0x141accc40
namespace ns_BSAudioManager_CloneSound {
class NiAVObject;
enum SOUND_MSG {};
struct RenderCommand {};
class BSSoundMessage : public RenderCommand {};

class RenderCommandList {
public:
    void PushBack(RenderCommand* a_command);
};

extern BSSpinLock MessageSpinLock_2;
extern NiPoint3 NiPoint3_ZERO_2;

class BSAudioManager {
public:
    void CloneSound(unsigned int auiSourceID, unsigned int auiDestID);

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG a_type, uint32_t a_id, int64_t a_value, void* a_data, NiAVObject* a_object, const NiPoint3& a_position);

public:
    int32_t current;                    // +0x00
    uint32_t unk04;
    RenderCommandList* lists[0x40];     // +0x08
    uint32_t unk208;
    uint32_t flags;                     // +0x20c
};

// src: PC_PDB_2019 0x141accc40
// When the manager is running: queues a clone message (type 0x30) from the source sound to the destination.
void BSAudioManager::CloneSound(unsigned int auiSourceID, unsigned int auiDestID)
{
    if (flags & 1) {
        BSAutoLock<BSSpinLock> guard(MessageSpinLock_2);
        BSSoundMessage* message = AcquireMessage(static_cast<SOUND_MSG>(0x30), auiSourceID, auiDestID, 0, 0, NiPoint3_ZERO_2);
        lists[current]->PushBack(message);
    }
}
}   // namespace ns_BSAudioManager_CloneSound

// @f4 0x141acd1e0
namespace ns_BSAudioManager_Precache_char_float_u_int {
extern __declspec(thread) uint32_t etMemContextS_2;

// Switches the thread's memory context for the lifetime of the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;
};

struct BSAudioCallbacks
{
    void* pCallback00;
    bool (*pGetSoundDescriptor)(const char* apName, BSISoundDescriptor** appDescriptor);
    void* pCallback10;
};

class BSAudioManager
{
public:
    void Precache(const char* apToCache, float afDistance, unsigned int auiFlags);
    void PrecacheDescriptor(const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtraData);

    uint8_t unk000[0x220];
    BSAudioCallbacks AudioCallbacks;
};

// src: PC_PDB_2019 0x141acd1e0
void BSAudioManager::Precache(const char* apToCache, float afDistance, unsigned int auiFlags)
{
    MemoryContextScope scope(0x2f);
    BSISoundDescriptor* pdescriptor = 0;
    if (AudioCallbacks.pGetSoundDescriptor && AudioCallbacks.pGetSoundDescriptor(apToCache, &pdescriptor) && pdescriptor)
    {
        PrecacheDescriptor(*pdescriptor, afDistance, auiFlags, 0);
    }
}
}   // namespace ns_BSAudioManager_Precache_char_float_u_int

// @f4 0x141ad0b20
namespace ns_BSAudioManager_ProcessSoundUpdates {
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope() : previous(etMemContextS_2) { etMemContextS_2 = 0x2f; }
  ~MemoryContextScope() { etMemContextS_2 = previous; }
};
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Alloc, unsigned N> class BSTObjectArena : public Alloc {
public:
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head, **next, *tail, *free;
  T *endValue, *firstValue;
  unsigned size;
  BSTObjectArena() : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0), size(0) {}
  ~BSTObjectArena() throw();
  void Add(const T &value) {
    T *entry = static_cast<T *>(Reserve());
    if (entry)
      *entry = value;
  }

private:
  void *Reserve() throw();

public:
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *v, Page *p) : value(v), page(p) {}
    void advance() {
      ++value;
      if (value >= page->values + N) {
        page = page->next;
        if (page)
          value = page->values;
      }
    }
  };
  Iterator end() const {
    T *v = endValue;
    if (tail && v >= tail->values + N && tail->next)
      v = tail->next->values;
    return Iterator(v, 0);
  }
  Iterator begin() const {
    return firstValue == endValue ? end() : Iterator(head ? firstValue : 0, head);
  }
};

class BSAudioDataSrcBase {
public:
  virtual ~BSAudioDataSrcBase();
  virtual unsigned GetStorageSize() const;
  virtual unsigned GetDurationMS() const;
  unsigned state, flags;
};
class BSGameSound {
public:
  virtual void OutputModelChangedImpl();
  virtual ~BSGameSound();
  virtual bool IsSeeking() const;
  virtual unsigned GetCurrentPlaybackPosition() const;
  virtual bool PriorityTest(BSGameSound *) const;
  virtual bool SyncOpen();
  virtual bool StartAsyncOpen();
  virtual bool TestAsyncOpenReady();
  virtual bool FinishAsyncOpen();
  char playbackState[0x60];
  BSAudioDataSrcBase *spSource;
  char categoryAndOutput[0x20];
  unsigned uiSoundID, uiSoundTypeFlags, uiStateFlags;
  char fadeState[8];
  float fCurrentVolume;
  char attenuationState[0x14];
  unsigned char ucFreqBase;
  unsigned GetDurationMS() const {
    return spSource && (spSource->flags & 0x3000000) ? spSource->GetDurationMS() : 0;
  }
  bool flagClear(unsigned n) const { return ((~(uiStateFlags >> n)) & 1) != 0; }
  bool HasFlag(unsigned bit) const { return (uiStateFlags >> bit) & 1; }
};
struct BSSoundInfo {
  BSSoundInfo *next;
  unsigned __int64 durationMS;
  float baseFrequency, currentVolume;
  unsigned soundKey, typeFlags, playbackPosition;
  bool looping, paused;
  void update(unsigned position, unsigned soundID, float pitch, float level, unsigned type,
              unsigned duration, bool loopValue, bool pauseValue) {
    typeFlags = type;
    soundKey = soundID;
    baseFrequency = pitch;
    currentVolume = level;
    durationMS = duration;
    playbackPosition = position;
    looping = loopValue;
    paused = pauseValue;
  }
};
struct AudioSystem {
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Update();
  void *listener;
};
extern AudioSystem *tPlatformInstanceS;
struct SoundInfoPool {
  BSSoundInfo *head;
  void put(BSSoundInfo *p) {
    p->soundKey = 0;
    p->next = head;
    head = p;
  }
};
extern SoundInfoPool *pFreeSoundInfos;
class BSReadWriteLock {
public:
  unsigned state[2];
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
extern BSReadWriteLock StateMapRWLock;
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned &, unsigned, unsigned) throw();
template <class T> struct SoundTable {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;
  Entry *end() const { return entries ? entries + capacity : 0; }
  struct Iterator {
    Entry *current;
    Entry *limit;
    ~Iterator() {}
    bool operator!=(const Iterator &other) const { return current != other.current; }
    static bool empty(Entry *p, Entry *lim) { return p < lim && !p->next; }
    void operator++() {
      do {
        ++current;
      } while (empty(current, limit));
    }
  };
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      while (Iterator::empty(it.current, it.limit))
        ++it.current;
    }
    return it;
  }
  Iterator finish() const {
    Entry *last = end();
    Iterator it = {last, last};
    return it;
  }
  __forceinline bool find(unsigned key, Entry *&found) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, key, 0);
    found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  __forceinline bool get(unsigned key, T &value) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      value = entry->value;
    return found;
  }
  __forceinline T remove(unsigned key) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, key, 0);
    if (!entries)
      return 0;
    Entry *e = &entries[hash & (capacity - 1)];
    if (!e->next)
      return 0;
    Entry *previous = 0;
    do {
      if (e->key == key) {
        T value = e->value;
        Entry *next = e->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          e->next = 0;
        } else {
          e->next = 0;
          memcpy_s(e, sizeof(*e), next, sizeof(*next));
          next->next = 0;
        }
        ++freeCount;
        return value;
      }
      previous = e;
      e = e->next;
    } while (e != sentinel);
    return 0;
  }
};
class BSAudioManager {
public:
  char messageLists[0x28];
  SoundTable<BSGameSound *> SoundMap;
  SoundTable<BSSoundInfo *> SoundStateMap;
  struct {
    void *allocator;
    char buckets[40];
  } MovingRefrMap;

protected:
  bool UpdateSound(BSGameSound &) throw();
  void DeleteSound(unsigned) throw();
  void UpdateMultisounds() throw();
  void ProcessSoundUpdates();
};
extern void BSTScatterTableBase_ConditionalRemoveImpl_lambda_037b8cc2(void *, BSAudioManager **) throw();
typedef BSTObjectArena<unsigned, BSTObjectArenaScrapAlloc, 32> KeyArena;
typedef BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32> UpdateArena;

// src: PC_PDB_2019 0x141ad0b20
void BSAudioManager::ProcessSoundUpdates() {
  MemoryContextScope context;
  KeyArena forDeletionA;
  UpdateArena forStateUpdateA;
  typedef SoundTable<BSGameSound *>::Iterator SoundIter;
  for (SoundIter cur = SoundMap.begin(), end = SoundMap.finish(); cur != end; ++cur) {
    SoundTable<BSGameSound *>::Entry *it = cur.current;
    BSGameSound *sound = it->value;
    unsigned key = it->key;
    bool update = sound->flagClear(0);
    if (!update && sound->HasFlag(1) && sound->TestAsyncOpenReady() && sound->FinishAsyncOpen()) {
      if (sound->spSource && (sound->spSource->flags & 0x3000000))
        sound->spSource->GetStorageSize();
      update = true;
    }
    if (!update)
      continue;
    if (UpdateSound(*sound)) {
      forStateUpdateA.Add(sound);
    } else {
      forDeletionA.Add(key);
    }
  }
  StateMapRWLock.LockForWrite();
  for (UpdateArena::Iterator i = forStateUpdateA.begin(), e = forStateUpdateA.end();
       i.value != e.value; i.advance()) {
    BSSoundInfo *info;
    if (SoundStateMap.get((*i.value)->uiSoundID, info)) {
      BSGameSound *&sound = *i.value;
      info->update(sound->GetCurrentPlaybackPosition(), sound->uiSoundID, sound->ucFreqBase * 0.01f,
                   sound->fCurrentVolume, sound->uiSoundTypeFlags, sound->GetDurationMS(),
                   sound->HasFlag(7), sound->HasFlag(9));
    }
  }
  StateMapRWLock.UnlockWrite();
  tPlatformInstanceS->Update();
  if (forDeletionA.size) {
    for (KeyArena::Iterator i = forDeletionA.begin(), e = forDeletionA.end(); i.value != e.value;
         i.advance())
      DeleteSound(*i.value);
    StateMapRWLock.LockForWrite();
    for (KeyArena::Iterator i = forDeletionA.begin(), e = forDeletionA.end(); i.value != e.value;
         i.advance()) {
      BSSoundInfo *removed = SoundStateMap.remove(*i.value);
      if (removed) {
        pFreeSoundInfos->put(removed);
      }
    }
    StateMapRWLock.UnlockWrite();
  }
  {
    MemoryContextScope nested;
    if (tPlatformInstanceS->listener) {
      BSAudioManager *manager = this;
      BSTScatterTableBase_ConditionalRemoveImpl_lambda_037b8cc2(MovingRefrMap.buckets, &manager);
    }
  }
  UpdateMultisounds();
}
}   // namespace ns_BSAudioManager_ProcessSoundUpdates

// @f4 0x141ad1eb0
namespace ns_BSAudioManager_GetFreeMessage {
extern __declspec(thread) uint32_t etMemContextS_2;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS_2) { etMemContextS_2 = a_context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

class BSSoundMessage {
public:
    const BSSoundMessage& operator=(const BSSoundMessage& a_other);
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class BSAudioManager {
protected:
    BSSoundMessage* GetFreeMessage(BSSoundMessage* apInitializer);

public:
    uint8_t unk00[0x18];
    SoundMessageStack* stack;   // +0x18
};

extern BSSpinLock MessageSpinLock_2;

// src: PC_PDB_2019 0x141ad1eb0
// Takes a free message off the stack under the global lock (memory context 0x2e) and copies the initializer into it.
BSSoundMessage* BSAudioManager::GetFreeMessage(BSSoundMessage* apInitializer)
{
    MemoryContextScope context(0x2e);
    BSAutoLock<BSSpinLock> guard(MessageSpinLock_2);
    BSSoundMessage* message = stack->Pop();
    if (apInitializer) {
        *message = *apInitializer;
    }
    return message;
}
}   // namespace ns_BSAudioManager_GetFreeMessage

// @f4 0x141ad31a0
namespace ns_BSAudioManager_GetForwardingList {
// src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

// src: PC_PDB_2019 (class name)
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (namespace and function names)
namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class name).  Reasoned layout.
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pBuffer;          // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator {
public:
    void clear()
    {
        if (pBuffer) {
            Deallocate();
            uiSize = 0;
        }
    }

    unsigned int uiSize;    // 18
};

// src: PC_PDB_2019 (class and member names)
class BSMultisound {
public:
    void GetForwardingList(unsigned int auiSoundID, BSScrapArray<unsigned int>& arListToFill) const;
};

// src: PC_PDB_2019 (class name).  Reasoned layout: capacity +0x0c, end sentinel +0x18, entries +0x28.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;          // 00
        V value;        // 08
        Entry* pNext;   // 10
    };

    Entry* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const K& akKey, V& arValue) const
    {
        Entry* pEntry = Find(akKey);
        const bool bFound = pEntry != nullptr;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    uint8_t pad00[0x0c];
    unsigned int uiCapacity;  // 0C
    uint8_t pad10[0x18 - 0x10];
    Entry* pSentinel;         // 18
    uint8_t pad20[0x28 - 0x20];
    Entry* pEntries;          // 28
};

extern BSReadWriteLock MultisoundMapRWLock;  // the multisound map lock

// src: PC_PDB_2019 (class and member names)
class BSAudioManager {
public:
    void GetForwardingList(unsigned int auiSoundID, BSScrapArray<unsigned int>& arListToFill) const;

    uint8_t pad000[0x118];
    BSTHashMap<unsigned int, BSMultisound*> MultisoundMap;  // 118
};

// src: PC_PDB_2019 0x141ad31a0
void BSAudioManager::GetForwardingList(unsigned int auiSoundID, BSScrapArray<unsigned int>& arListToFill) const
{
    arListToFill.clear();
    BSAutoReadLock kLock(&MultisoundMapRWLock);
    BSMultisound* pMultisound;
    if (MultisoundMap.GetAt(auiSoundID, pMultisound) && pMultisound) {
        pMultisound->GetForwardingList(auiSoundID, arListToFill);
    }
}
}   // namespace ns_BSAudioManager_GetForwardingList

// @f4 0x141ad3330
namespace ns_BSAudioManager_UpdateMultisounds {
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : private Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *endPos;
  T *beginPos;
  unsigned size;
  BSTObjectArena()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~BSTObjectArena() throw();
};

class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  void LockForWrite();
  void UnlockWrite();
};
extern BSReadWriteLock MultisoundMapRWLock;

class BSMultisound;
class BSAudioManager;

struct MultisoundEntry {
  unsigned int key;
  BSMultisound *value;
  MultisoundEntry *next;
};

struct MultisoundMapType {
  unsigned int pad00, capacity, freeList, freeCount;
  void *sentinel;
  void *allocator;
  MultisoundEntry *entries;
};

struct MultisoundCollector {
  BSAudioManager *pManager;
  BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> *pDeadKeys;
};
struct MultisoundRemover {
  BSAudioManager *pManager;
};
extern int lambda_1be2ce7b_operator_call(MultisoundCollector *self, unsigned int key,
                         BSMultisound *value);
extern void BSTObjectArena_ForEach_lambda_67678690(
    BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> *self,
    MultisoundRemover *arFunctor);

static inline bool IsEmptySlot(const MultisoundEntry *cur, const MultisoundEntry *end) {
  return cur < end && cur->next == 0;
}

class BSAudioManager {
public:
  void UpdateMultisounds();

  char pad00[0x120];
  MultisoundMapType MultisoundMap;
};

// src: PC_PDB_2019 0x141ad3330
void BSAudioManager::UpdateMultisounds() {
  BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> deadKeys;
  MultisoundMapRWLock.LockForRead();
  MultisoundCollector collector = {this, &deadKeys};
  MultisoundEntry *pEnd = 0;
  MultisoundEntry *pEntry = 0;
  MultisoundEntry *pLast = 0;
  if (MultisoundMap.entries) {
    pEntry = MultisoundMap.entries;
    pLast = MultisoundMap.entries + MultisoundMap.capacity;
    while (IsEmptySlot(pEntry, pLast))
      ++pEntry;
  }
  if (MultisoundMap.entries)
    pEnd = MultisoundMap.entries + MultisoundMap.capacity;
  int eResult = 1;
  while (pEntry != pEnd && eResult == 1) {
    eResult = lambda_1be2ce7b_operator_call(&collector, pEntry->key, pEntry->value);
    do {
      ++pEntry;
    } while (pEntry < pLast && !pEntry->next);
  }
  MultisoundMapRWLock.UnlockRead();
  MultisoundMapRWLock.LockForWrite();
  MultisoundRemover remover = {this};
  BSTObjectArena_ForEach_lambda_67678690(&deadKeys, &remover);
  MultisoundMapRWLock.UnlockWrite();
}
}   // namespace ns_BSAudioManager_UpdateMultisounds

// @f4 0x141ad37a0
namespace ns_TrackPendingIO {
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  void *GetData() { return ExtendedBuffer.allocator.GetBuffer(); }
  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  __forceinline T *beginN(unsigned n) {
    if (!n)
      return 0;
    return (T *)this->GetData();
  }
  __forceinline T *endN(unsigned n) {
    if (!n)
      return 0;
    return (T *)this->GetData() + n;
  }
  ~BSTArray() {
    if (this->GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

class BSGameSound {
public:
  unsigned char prefix[0x48];
  struct FileID {
    unsigned uiFile, uiExt, uiDir;
  } File;
  unsigned char playback[0x48];
  unsigned uiSourceID;
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, const void *, unsigned,
                          unsigned) throw();
extern void BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_ctor(void *, const void *) throw();
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[], BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
struct AllocatorRef {
  const void *table;
  void *allocator;
  BSTArrayBase::IAllocatorFunctor &get() {
    return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor *>(this);
  }
};
namespace {
struct PendingAudioIO {
  unsigned long long key;
  unsigned handle;
  unsigned pad;
  PendingAudioIO(unsigned long long id, unsigned source)
      : key(id), handle(source) {}
  BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>> sounds;
};
} // namespace

class PendingIterBase {
public:
  ~PendingIterBase() {}
};

struct PendingIter : PendingIterBase {
  PendingAudioIO *ptr;
  PendingIter(PendingAudioIO *p) : ptr(p) {}
  PendingAudioIO *operator->() const { return ptr; }
  PendingIter &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const PendingIter &o) const { return ptr != o.ptr; }
};

struct PendingList : public BSTArrayHeapAllocator, public BSTArrayBase {
  __forceinline PendingIter begin() {
    if (!size)
      return PendingIter(0);
    return PendingIter(static_cast<PendingAudioIO *>(data));
  }
  __forceinline PendingIter end() {
    return PendingIter(!size ? 0 : static_cast<PendingAudioIO *>(data) + size);
  }
};

extern PendingList PendingIOA;

// src: PC_PDB_2019 0x141ad37a0
bool TrackPendingIO(BSGameSound *apSound) {
  PendingList &list = PendingIOA;
  unsigned handle = apSound->uiSourceID;
  unsigned idHigh = apSound->File.uiDir;
  unsigned idLow = apSound->File.uiFile;
  bool found = false;
  PendingIter it = list.begin();
  while (!found && it != list.end()) {
    if ((((unsigned long long)idHigh << 32) | idLow) == it->key ||
        (handle && it->handle == handle))
      found = true;
    else
      ++it;
  }
  if (found) {
    BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>> &sounds =
        it->sounds;
    const unsigned capacity = it->sounds.ExtendedBuffer.allocator.uiAllocSize;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> functor(&sounds);
    unsigned index =
        sounds.AddUninitialized(functor, capacity, sizeof(apSound));
    if (index != ~0u)
      new (static_cast<BSGameSound **>(sounds.GetData()) + index)
          BSGameSound *(apSound);
  } else {
    PendingAudioIO entry(
        (static_cast<unsigned long long>(idHigh) << 32) | idLow, handle);

    BSTArrayBase_ctor(&entry.sounds);
    AllocatorRef initial = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable, &entry.sounds};
    BSTArrayBase_InitialReserve(&entry.sounds, &initial, 4, sizeof(apSound));
    initial.table = BSTArrayBase_IAllocatorFunctor_vftable;
    unsigned index;
    {
      AllocatorRef outer = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, &list};
      index = list.AddUninitialized(outer.get(), list.capacity, sizeof(entry));
      outer.table = BSTArrayBase_IAllocatorFunctor_vftable;
    }
    PendingAudioIO *dest = static_cast<PendingAudioIO *>(list.data) + index;
    if (dest) {
      dest->key = entry.key;
      dest->handle = entry.handle;
      BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_ctor(&dest->sounds, &entry.sounds);
    }
  }
  return found;
}
}   // namespace ns_TrackPendingIO

// @f4 0x141ad39d0
namespace ns_PendingIOComplete {
// The small-buffer block of a BSTSmallArray; bit 31 of the capacity marks the local buffer.
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t capacity;  // 00
};

template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    union {
        void* heap;
        char local[BUFFER_SIZE];
    };  // 08
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : item(item) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *item; }
    T* operator->() const { return item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

void BSTArrayBase_dtor(BSTArrayBase* base);

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->GetData()) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    typedef BSTArrayIterator<T> iterator;

    T* GetItems() { return static_cast<T*>(this->GetData()); }
    iterator begin() { return iterator(!size ? nullptr : GetItems()); }
    iterator end() { return iterator(!size ? nullptr : GetItems() + size); }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetItems() const { return static_cast<T*>(data); }
    iterator begin() { return iterator(!size ? nullptr : GetItems()); }
    iterator end() { return iterator(!size ? nullptr : GetItems() + size); }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moveCount = tail < count ? tail : count;
        T* items = GetItems();
        for (uint32_t i = 0; i < count; ++i) {
            items[index + i].~T();
        }
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }
};

class SoundParams
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Apply(void* source, bool immediate);  // 58
};

struct SoundRequest;

class BSGameSound
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Apply(SoundParams* params, bool immediate);  // 58

protected:
    bool OpenResult(bool success);

    friend void PendingIOComplete(SoundRequest* request, bool apply);
};

struct SoundPoolKey;

class SoundParamsPool
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual SoundParams* Acquire(SoundPoolKey* key);  // 18
    virtual void Release(SoundParams* params);        // 20
};

struct SoundEntry
{
    uint64_t key;                           // 00
    uint32_t id;                            // 08
    BSTSmallArray<BSGameSound*, 4> sounds;  // 10
};

struct SoundRequest
{
    char pad00[0x48];
    uint32_t keyLow;  // 48
    uint32_t pad4C;
    uint32_t keyHigh;  // 50
    char pad54[0x9C - 0x54];
    uint32_t id;  // 9C
};

extern SoundParamsPool* tPlatformInstanceS;
extern SoundPoolKey NullID_2;
extern BSTArray<SoundEntry> PendingIOA;

void OverrideCacheValues_BSGameSound_BSGameSound(BSGameSound* sound, SoundParams* params);

void PendingIOComplete(SoundRequest* request, bool apply)
{
    BSTArray<SoundEntry>& entries = PendingIOA;
    uint32_t id = request->id;
    uint32_t keyHigh = request->keyHigh;
    uint32_t keyLow = request->keyLow;
    bool found = false;
    BSTArray<SoundEntry>::iterator it = entries.begin();
    while (!found && it != entries.end()) {
        if (((static_cast<uint64_t>(keyHigh) << 32) | keyLow) == it->key || (id && it->id == id)) {
            found = true;
        } else {
            ++it;
        }
    }
    if (found) {
        SoundEntry& entry = *it;
        if (apply) {
            for (BSGameSound* sound : entry.sounds) {
                SoundParams* params = tPlatformInstanceS->Acquire(&NullID_2);
                params->Apply(request, false);
                OverrideCacheValues_BSGameSound_BSGameSound(sound, params);
                sound->Apply(params, false);
                tPlatformInstanceS->Release(params);
            }
        } else {
            for (BSGameSound* sound : entry.sounds) {
                sound->OpenResult(false);
            }
        }
        entries.RemoveFast(static_cast<uint32_t>(it.item - entries.GetItems()), 1);
    }
}
}   // namespace ns_PendingIOComplete

// @f4 0x141ad3ed0
namespace ns_AudioLoadToCacheTask_Run {
// src: engine TLS memory-context slot (allocations made in this scope are tagged with the context)
extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiSaved; }

    uint32_t uiSaved;
};

class NiAVObject;
class NiPoint3;

// src: PC_PDB_2019 (BSAudio stream the sound streams from; only what this function touches)
class BSAudioStreamSource
{
public:
    virtual ~BSAudioStreamSource();
    virtual void Open() throw();

    uint32_t uiRefCount;                    // 08
    uint32_t uiFlags;                       // 0C
};

// src: PC_PDB_2019 (BSGameSound)
class BSGameSound
{
public:
    virtual ~BSGameSound();
    virtual void Func1();
    virtual void Func2();
    virtual void Func3();
    virtual void Func4();
    virtual bool CanCache() throw();

    uint8_t aBaseData[0x48 - 8];
    uint32_t uiFileID;                      // 48
    uint32_t uiPad4C;
    uint32_t uiDirID;                       // 50
    uint8_t aMiddleData[0x68 - 0x54];
    BSAudioStreamSource* pStream;           // 68
};

class BSSoundMessage;

enum SOUND_MSG
{
    SOUND_MSG_LOAD_TO_CACHE = 0x1b
};

// src: PC_PDB_2019 (SoundMessageList)
class SoundMessageList
{
public:
    void AddTail(BSSoundMessage* apMessage) throw();
};

// src: PC_PDB_2019 (BSAudioManager)
class BSAudioManager
{
public:
    bool IsInCache(unsigned __int64 auiID) const throw();

    int iCurrentList;                       // 000
    SoundMessageList* pMessageLists[2];     // 008
    uint8_t aData[0x20c - 0x18];
    uint8_t ucFlags;                        // 20C

protected:
    void AddToCache(BSGameSound* apSound) throw();
    BSSoundMessage* AcquireMessage(SOUND_MSG aeMsg, unsigned int auiID, __int64 aiParam, void* apData, NiAVObject* apObject, const NiPoint3& arPos) throw();

    friend class AudioLoadToCacheTask;
};

extern BSAudioManager* tManagerInstanceS;
extern BSSpinLock MessageSpinLock_2;
extern NiPoint3 NiPoint3_ZERO_2;

// src: PC_PDB_2019 (`anonymous-namespace'::AudioLoadTask, base of the audio loader tasks)
class AudioLoadTaskBase
{
public:
    virtual ~AudioLoadTaskBase();
    virtual void Func1();
    virtual void Run() = 0;

    uint8_t aTaskData[0x60 - 8];
};

// src: PC_PDB_2019 (AudioLoadToCacheTask)
class AudioLoadToCacheTask : public AudioLoadTaskBase
{
public:
    virtual void Run();

    BSGameSound* pSound;                    // 60
};

// src: PC_PDB_2019 0x141ad3ed0
void AudioLoadToCacheTask::Run()
{
    MemoryContextScope kScope(0x2f);
    if (tManagerInstanceS->ucFlags & 1)
    {
        if (!tManagerInstanceS->IsInCache(((unsigned __int64)pSound->uiDirID << 32) | pSound->uiFileID) && pSound->CanCache())
        {
            BSAudioStreamSource* pStream = pSound->pStream;
            if (pStream && (pStream->uiFlags & 0x3000000))
                pStream->Open();
            tManagerInstanceS->AddToCache(pSound);
        }
    }
    BSAudioManager* pManager = tManagerInstanceS;
    BSGameSound* pLoaded = pSound;
    if (pManager->ucFlags & 1)
    {
        MessageSpinLock_2.Lock();
        BSSoundMessage* pMessage = pManager->AcquireMessage(SOUND_MSG_LOAD_TO_CACHE, 0, 0, pLoaded, 0, NiPoint3_ZERO_2);
        pManager->pMessageLists[pManager->iCurrentList]->AddTail(pMessage);
        MessageSpinLock_2.Unlock();
    }
}
}   // namespace ns_AudioLoadToCacheTask_Run

// @f4 0x141ad4020
namespace ns_AudioLoadToCacheTask_Cancel {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

extern NiPoint3 NiPoint3_ZERO_2;
extern BSSpinLock MessageSpinLock_2;

struct Sound;
struct SoundList;
void BSGameSound_OpenResult(Sound* sound, uint64_t flags);
void* BSAudioManager_AcquireMessage(struct AudioManager* manager, uint32_t type, uint64_t a, uint64_t b, Sound* sound, uint64_t c, const NiPoint3* position);
void SoundMessageList_AddTail(SoundList* list, void* message);

struct AudioManager {
    int32_t current;
    uint32_t unk04;
    SoundList* lists[0x40];
    uint8_t unk208[4];
    uint8_t flags;
};

extern AudioManager* tManagerInstanceS;

struct AudioLoadToCacheTask {
    void Cancel();

    uint8_t unk00[0x60];
    Sound* sound;
};

// Loads the sound into the cache and queues a notification when the manager is running.
void AudioLoadToCacheTask::Cancel() {
    BSGameSound_OpenResult(sound, 0);
    Sound* current = sound;
    AudioManager* manager = tManagerInstanceS;
    if (manager->flags & 1) {
        BSAutoLock lock(&MessageSpinLock_2);
        void* message = BSAudioManager_AcquireMessage(manager, 0x1b, 0, 0, current, 0, &NiPoint3_ZERO_2);
        SoundMessageList_AddTail(manager->lists[manager->current], message);
    }
}
}   // namespace ns_AudioLoadToCacheTask_Cancel

// @f4 0x141ad41e0
namespace ns_lambda_1c3be51a_operator_call {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const K& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const K& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    bool GetAt(const K& key, V& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return GetAt(entries, hash, key, value);
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

class BSISoundCategory;
class BSISoundOutputModel;
class BSIAudioEffectChain;

class BSGameSound {
public:
    virtual ~BSGameSound();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiPoint3 vBeamEnd;
    NiPoint3 BackupPosition;
    uint32_t fileId0;
    uint32_t fileId1;
    uint32_t fileId2;
    uint32_t fileId3;
    void* pQueuedMessagesHead;
    void* pQueuedMessagesTail;
    void* spSource;
    const BSISoundCategory* pCategory;
    const BSISoundOutputModel* pOutputModel;
    const BSIAudioEffectChain* pEffectChain;
    uint64_t uiLastPositionSetTime;
    uint32_t uiSoundID;
    uint32_t uiSoundTypeFlags;
    uint32_t uiStateFlags;

    void SetVolume(float afVolume);
    bool GetStateFlag(unsigned int auiBit) const { return ((uiStateFlags >> auiBit) & 1) != 0; }
};

namespace {
class VolumeFadeDesc : public BSIntrusiveRefCounted {
public:
    uint32_t uiPad04;
    uint64_t uiElapsed;
    float fStartVolume;
    float fTargetVolume;
    float fEndVolume;
    uint32_t uiFadeInTime;
    uint32_t uiHoldEndTime;
    uint32_t uiTotalEndTime;

    float CalcCurrentVolume();
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject)
    {
        if (apObject)
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            MemoryManager::Instance().Deallocate(apObject, false);
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefManager<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BSAudioManager {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSTHashMap<unsigned int, BSGameSound*> soundMap;
};

// Functor representing BSAudioManager's volume-fade update lambda.
// src: PC_PDB_2019 0x141ad41e0
struct lambda_1c3be51a521af226b955b19dcd9141ec {
    BSAudioManager* pThis;
    uint64_t* pElapsed;

    BSContainer::ForEachResult operator()(unsigned int auiSoundID, BSTSmartPointer<VolumeFadeDesc> aspFadeDesc, bool& arbRemove) const;
};

// src: PC_PDB_2019 0x141ad41e0
BSContainer::ForEachResult lambda_1c3be51a521af226b955b19dcd9141ec::operator()(
    unsigned int auiSoundID, BSTSmartPointer<VolumeFadeDesc> aspFadeDesc, bool& arbRemove) const
{
    uint64_t bRemove = 0; // Q14: 64-bit flag with low-byte test keeps the zeroed register live in edi/dil across the volume calls
    BSGameSound* pSound = 0;
    if (pThis->soundMap.GetAt(auiSoundID, pSound)) {
        if (pSound->GetStateFlag(7)) {
            aspFadeDesc->uiElapsed += *pElapsed;
            pSound->SetVolume(aspFadeDesc->CalcCurrentVolume());
            if (aspFadeDesc->uiHoldEndTime > 0)
                bRemove = aspFadeDesc->uiElapsed > aspFadeDesc->uiTotalEndTime;
            else
                bRemove = aspFadeDesc->uiElapsed > aspFadeDesc->uiFadeInTime;
        }
    } else {
        bRemove = 1;
    }
    if (!static_cast<uint8_t>(bRemove)) // Q14: low-byte test matches test dil, dil and restores r8 for the table pointer
        return BSContainer::kContinue;
    arbRemove = true;
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_1c3be51a_operator_call

// @f4 0x141ad53c0
namespace ns_SetInitialMapEntry {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class BSSoundInfo {
public:
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
    float unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    uint16_t unk24;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x141ad9bc0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

extern "C" void* pFreeSoundInfos;
extern "C" BSSoundInfo* FreeSoundInfoStack_Pop(void* stack);

namespace {

// src: PC_PDB_2019 0x141ad53c0
void SetInitialMapEntry(unsigned int auiID, unsigned int auiFlags, BSReadWriteLock& arRWLock, BSTHashMap<unsigned int, BSSoundInfo*, BSTDefaultScatterTable>& arMap)
{
    BSAutoWriteLock lock(arRWLock);
    BSSoundInfo* psoundInfo = FreeSoundInfoStack_Pop(pFreeSoundInfos);
    psoundInfo->unk08 = 0;
    psoundInfo->unk20 = 0;
    psoundInfo->unk24 = 0;
    BSSoundInfo* entry = psoundInfo;
    entry->unk18 = auiID;
    entry->unk10 = 1.0f;
    entry->unk14 = 1.0f;
    entry->unk1c = auiFlags;
    arMap.SetAt(auiID, psoundInfo);
}

}
}   // namespace ns_SetInitialMapEntry

// @f4 0x141adaaa0
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_12 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}
    Vec3& operator=(const Vec3& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct ScatterEntry {
    const void* key;
    Vec3 value;
    uint32_t unk14;
    ScatterEntry* next;

    ScatterEntry(const void* newKey, const Vec3& newVal, ScatterEntry* nextEntry)
        : key(newKey), value(newVal), next(nextEntry) {}
};

struct ScatterTable;
extern "C" ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSAudioManager_12(ScatterTable* table, ScatterEntry* entries);
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const void* const* key, const Vec3* val);
};

// src: PC_PDB_2019 0x141adaaa0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const void* const* key, const Vec3* val) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *val, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *val;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAudioManager_12(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, reinterpret_cast<uint64_t>(entry->key), 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *val, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *val, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_12

// @f4 0x141ae5ba0
namespace ns_FreeSoundInfoStack_Pop {
class MemoryManager {friend MemoryManager& GetMemoryManager();protected:static void UpdateInitState(char*,unsigned int*);public:void* Allocate(size_t,unsigned int,bool);};
extern char MemoryManager_Instance_cbuffer[];extern unsigned int MemoryManager_Instance_uiinitFence;
inline MemoryManager& GetMemoryManager(){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);}
struct BSSoundInfo {
 BSSoundInfo* pNext;unsigned __int64 uiDuration;float fFrequency,fVolume;unsigned int iID,uiSoundType,uiPlaybackPositionMS;bool bIsPlaying,bIsPaused;
 BSSoundInfo():pNext(0),uiDuration(0),fFrequency(0),fVolume(0),iID(0),uiSoundType(0),uiPlaybackPositionMS(0),bIsPlaying(false),bIsPaused(false){}
 static void* operator new(size_t size){return GetMemoryManager().Allocate(size,0,false);}
};
namespace {
struct FreeSoundInfoStack {BSSoundInfo* pTop;BSSoundInfo* Pop();};
// src: PC_PDB_2019 0x141ae5ba0
BSSoundInfo* FreeSoundInfoStack::Pop(){
 BSSoundInfo* node=pTop;
 if(node){pTop=node->pNext;node->pNext=0;}else node=new BSSoundInfo;return node;
}
}

}   // namespace ns_FreeSoundInfoStack_Pop

// @f4 0x142bfcbf0
namespace ns_atexit_NullMessageC {
// Reference-counted pointer to a NiRefObject-derived object.
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    // Q14: the object is read into a local before the test. With the member tested directly, the release of
    // a pointer that is already empty is dropped before the registers are assigned, and the function loses
    // the rbx save and the second test of the old object that the game has.
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (apObject)
                apObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;   // 0x0
};

class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& arObject);
};

// A pointer whose object is handed to the garbage list when the pointer goes away.
class NiGarbagePointer : public NiPointer<NiRefObject>
{
public:
    ~NiGarbagePointer()
    {
        if (m_pObject)
        {
            NiObjectGarbage::Add(NiPointer<NiRefObject>(m_pObject));
            *static_cast<NiPointer<NiRefObject>*>(this) = 0;
        }
    }
};

// NullMessageC, a constant of the audio manager's file (anonymous namespace).
extern NiGarbagePointer NullMessageC_spData_m_pObject;

// src: PC_PDB_2019 0x142bfcbf0
// `anonymous namespace'::`dynamic atexit destructor for 'NullMessageC'': the exit-time destructor of the
// pointer above. The compiler writes this function for the definition of the object; it is spelled out
// here because the object is only declared.
void atexit_NullMessageC()
{
    NullMessageC_spData_m_pObject.~NiGarbagePointer();
}
}   // namespace ns_atexit_NullMessageC
