// Functions of bsaudio/BSGameSound in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include <float.h>
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_24.h"
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include "shared/RefObject.h"
#include "shared/BSIAudioEffectChain.h"
#include "shared/BSISoundCategory.h"
#include "types/BSGameSound.h"

// @f4 0x141aeeaf0  bsaudio/BSGameSound.cpp:257
namespace ns_BSGameSound_OpenResult {
struct BSGameSound
{
    uint8_t unknown000[0x98];
    uint32_t uiStateFlags;
    bool OpenResult(bool enable);
};

bool BSGameSound::OpenResult(bool abResult)
{
    uint32_t flags = uiStateFlags;
    if (abResult)
        flags |= 8;
    else
        flags &= 0xfffffff7;
    flags &= 0xfffffffe;
    flags |= 4;
    uiStateFlags = flags;
    if (!abResult)
    {
        flags |= 0x400;
        uiStateFlags = flags;
    }
    return abResult;
}
}   // namespace ns_BSGameSound_OpenResult

// @f4 0x141aeeb30  bsaudio/BSGameSound.cpp:290
extern "C" float __cdecl powf(float base, float exponent);

short BSGameSound_CalcEffectiveVolumeMillibels(void* object);

// src: reasoned; 10 to the power of BSGameSound_CalcEffectiveVolumeMillibels's millibel value / 2000 (a linear gain). Name unknown.
float BSGameSound_CalcEffectiveVolumeAmplitude(void* object)
{
    return powf(10.0f, (float)BSGameSound_CalcEffectiveVolumeMillibels(object) * 0.0005f);
}

// @f4 0x141aeeb70  bsaudio/BSGameSound.cpp:297
namespace ns_BSGameSound_CalcEffectiveVolumeMillibels {
namespace BSISoundCategoryUtils {
enum FadeType { kEffectiveAttenuation = 6 };
}

class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
    virtual bool Matches(const BSISoundCategory* category, bool includeChildren) const = 0;
    virtual float GetCategoryVolume() const = 0;
    virtual void SetCategoryVolume(float volume) = 0;
    virtual float GetCategoryFrequency() const = 0;
    virtual void SetCategoryFrequency(float frequency) = 0;
    virtual uint16_t GetCategoryAttenuation(BSISoundCategoryUtils::FadeType type) const = 0;
};

class BSISoundOutputModel {
public:
    virtual ~BSISoundOutputModel();
    virtual bool DoGetUsesHRTF() const = 0;
    virtual bool DoGetHasSpeakerBias() const = 0;
    virtual bool Is2D() const = 0;
    virtual bool DoGetAttenuatesWithDistance() const = 0;
    virtual bool UsesSpeakerBias() const = 0;
    virtual bool UsesAttenuationCurve() const = 0;
    virtual bool DoGetAudibility(float distance) const = 0;
    virtual unsigned int GetOutputType() const = 0;
    virtual bool UsesCustomReverb() const = 0;
    virtual float DoGetReverbSendLevel() const = 0;
    virtual unsigned int GetOutputChannels() const = 0;
    virtual uint16_t GetStaticAttenuation() const = 0;
};

class BSGameSound;

class BSAudioManager {
public:
    bool CategoryAttenOverride(const BSGameSound& sound, uint16_t& attenuation);

    char managerState[0x210];
    float fMasterVolume;
};

extern "C" BSAudioManager* BSAudioManager_QInstance();

namespace BSAudioUtil {
short AmplitudeToMillibels(float amplitude);
}

class BSGameSound {
public:
    bool Is3DSound() const {
        bool is3D = static_cast<uint8_t>(uiSoundTypeFlags) & 1;
        if (pOutputModel)
            is3D = pOutputModel->DoGetAttenuatesWithDistance() && pOutputModel->DoGetUsesHRTF();
        return is3D;
    }

    bool Is2DRadiusSound() const {
        bool is2DRadius = static_cast<uint8_t>(uiSoundTypeFlags >> 2) & 1;
        if (pOutputModel)
            is2DRadius = pOutputModel->DoGetAttenuatesWithDistance() && pOutputModel->DoGetHasSpeakerBias();
        return is2DRadius;
    }

protected:
    short CalcEffectiveVolumeMillibels() const;

private:
    char soundState[0x70];
    const BSISoundCategory* pCategory;
    const BSISoundOutputModel* pOutputModel;
    char playbackState[0x14];
    uint32_t uiSoundTypeFlags;
    char volumeState[0xc];
    float fCurrentVolume;
    char envelopeState[0xc];
    uint16_t usStaticAttenuation;
    uint16_t usSystemAttenuation;
    uint16_t usDistanceAttenuation;
    uint16_t usFaderAttenuation;
};

// src: PC_PDB_2019 0x141aeeb70
short BSGameSound::CalcEffectiveVolumeMillibels() const {
    float feffectiveVolume = BSAudioManager_QInstance()->fMasterVolume * fCurrentVolume;
    uint16_t uscategoryAtten = 0;
    if (pCategory) {
        feffectiveVolume *= pCategory->GetCategoryVolume();
        if (!BSAudioManager_QInstance()->CategoryAttenOverride(*this, uscategoryAtten))
            uscategoryAtten = pCategory->GetCategoryAttenuation(BSISoundCategoryUtils::kEffectiveAttenuation);
    }

    int millibels = BSAudioUtil::AmplitudeToMillibels(feffectiveVolume);
    const uint16_t uimodelAttenuation = !pOutputModel ? static_cast<uint16_t>(0) : pOutputModel->GetStaticAttenuation();
    millibels -= usSystemAttenuation + usFaderAttenuation + usStaticAttenuation + uimodelAttenuation + uscategoryAtten;
    if (Is3DSound() || Is2DRadiusSound())
        millibels -= usDistanceAttenuation;
    if (millibels > 0)
        return 0;
    return static_cast<short>(millibels < -10000 ? -10000 : millibels);
}
}   // namespace ns_BSGameSound_CalcEffectiveVolumeMillibels

// @f4 0x141aeeec0  bsaudio/BSGameSound.cpp:367
namespace ns_BSGameSound_UpdateFrequencyModifier {

struct Source {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual float GetLimit();      // 0x20 slot below
};

struct Actor {
  virtual void v0();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual float GetCategoryFrequency();
  virtual void SetCategoryFrequency();
  virtual void GetCategoryAttenuation();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual float GetMinFrequencyMult();
  virtual bool GetBlockSpeedChange();
};

struct Resolver;
Resolver *BSAudioManager_QInstance();
bool BSAudioManager_GetOPMFrequencyOverride(Resolver *r, unsigned __int64 key, float *value);

struct BSGameSound {
  char pad00[0x70];
  Actor *pCategory;
  unsigned __int64 pOutputModel;
  char pad80[0x98 - 0x80];
  unsigned uiStateFlags;
  char padA0[0xb0 - 0x9c];
  float fCurrentFreqModifier;

  bool HasFlag() const { return (uiStateFlags >> 8) & 1; }

  float BSGameSound_UpdateFrequencyModifier();
};

float BSGameSound::BSGameSound_UpdateFrequencyModifier() {
  Actor *pcategory = pCategory;
  float fminMult = 0.1f;
  bool bblockChange = false;
  if (pcategory) {
    fminMult = pcategory->GetMinFrequencyMult();
    bblockChange = pcategory->GetBlockSpeedChange();
  }
  float fmodifier = 1.0f;
  if (HasFlag() && bblockChange)
    return fCurrentFreqModifier;
  unsigned __int64 k = pOutputModel;
  float result;
  if (!BSAudioManager_GetOPMFrequencyOverride(BSAudioManager_QInstance(), k, &fmodifier) && pcategory)
    result = pcategory->GetCategoryFrequency();
  else
    result = fmodifier;
  if (!(result >= fminMult))
    result = fminMult;
  fCurrentFreqModifier = result;
  return result;
}
}   // namespace ns_BSGameSound_UpdateFrequencyModifier

// @f4 0x141aeefa0  bsaudio/BSGameSound.cpp:472
__int64 FindFirstGreaterThanSorted_unsigned_int_BSTArrayHeapAllocator(__int64, __int64);

int BSGameSound_CalcEnvFastSeekSample(int value, int value2, int value3, int value4, __int64 obj, const char* apDebugID)
{
    unsigned int uiprevCue;
    unsigned int value6;
    unsigned int value7;
    unsigned int result;
    __int64 bSTArrayHeapAllocator;
    __int64 value9;
    uiprevCue = value3;
    value6 = *(int*)(obj + 0x10);
    value7 = value;
    result = value4;
    if (value6 != 0) {
        bSTArrayHeapAllocator = FindFirstGreaterThanSorted_unsigned_int_BSTArrayHeapAllocator(obj, (__int64)&value);
        if ((unsigned int)bSTArrayHeapAllocator == -1) {
            value9 = value6 + -1;
        } else {
            if ((unsigned int)bSTArrayHeapAllocator == 0) goto done;
            value9 = (unsigned int)bSTArrayHeapAllocator + -1;
        }
        uiprevCue = *(int*)((char*)*(__int64*)obj + value9 * 4);
        done:
        if (value7 > uiprevCue) {
            result = value7 - uiprevCue + value4;
        }
        result = result > (unsigned int)value2 ? value4 : result;
    }
    return result;
}

// @f4 0x141aef030  bsaudio/BSGameSound.cpp:413
class BSGameSound;

void BSGameSound_OutputModelChangedImpl(BSGameSound*)
{
}

// @f4 0x141aef0a0  bsaudio/BSGameSound.cpp:48
namespace ns_BSGameSound_ctor {
struct BSGameSound;
struct ID;

class BSSoundMessage;
class BSISoundCategory;
class BSISoundOutputModel;
struct BSGameSound
{
    void* m0; // +0x0
    int m8; // +0x8
    char padc[0x1c];
    bool m28; // +0x28
    bool pad29[0x7];
    float vBeamEnd_x; // +0x30
    float vBeamEnd_y; // +0x34
    float vBeamEnd_z; // +0x38
    uint8_t pad3c[0xc];
    uint32_t File_uiFile; // +0x48
    uint32_t File_uiExt; // +0x4c
    int32_t File_uiDir; // +0x50
    uint8_t pad54[0x4];
    void* __restrict m58; // +0x58
    BSSoundMessage* QueuedMessages_pTail; // +0x60
    void* __restrict spSource; // +0x68
    BSISoundCategory* pCategory; // +0x70
    BSISoundOutputModel* pOutputModel; // +0x78
    void* __restrict pEffectChain; // +0x80
    void* __restrict uiLastPositionSetTime; // +0x88
    void* m90; // +0x90
    __int64 m98; // +0x98
    int uiAlternateID; // +0xa0
    int32_t fCurrentVolume; // +0xa4
    uint32_t fDistanceToListener; // +0xa8
    uint32_t fInitialFrequencyMult; // +0xac
    __int64 mb0; // +0xb0
    uint32_t mb8; // +0xb8
    uint32_t mbc; // +0xbc
    uint8_t ucReverbIndex; // +0xc0
};

struct ID
{
    unsigned int uiFile; // +0x0
    uint32_t uiExt; // +0x4
    int uiDir; // +0x8
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern uint32_t BSGameSound_vftable[];
void BSTArrayBase_ctor(void*, void*) throw();
void* BSGameSound_ctor(BSGameSound* apArg1, ID* arFile)
{
    apArg1->m0 = BSGameSound_vftable;
    (&apArg1->m8)[0] = 0x80000000;
    BSTArrayBase_ctor(&apArg1->m28, arFile);
    apArg1->vBeamEnd_x = NiPoint3_ZERO;
    (&apArg1->vBeamEnd_y)[0] = NiPoint3_ZERO_y;
    (&apArg1->vBeamEnd_z)[0] = NiPoint3_ZERO_z;
    (&apArg1->File_uiFile)[0] = (&arFile->uiFile)[0];
    (&apArg1->File_uiExt)[0] = (&arFile->uiExt)[0];
    (&apArg1->File_uiDir)[0] = (&arFile->uiDir)[0];
    (&apArg1->m58)[0] = 0;
    (&apArg1->QueuedMessages_pTail)[0] = 0;
    apArg1->spSource = 0;
    (&apArg1->pCategory)[0] = 0;
    apArg1->pOutputModel = 0;
    (&apArg1->pEffectChain)[0] = 0;
    (&apArg1->uiLastPositionSetTime)[0] = 0;
    (&apArg1->m90)[0] = 0;
    (&apArg1->uiAlternateID)[0] = 0;
    (&apArg1->mb8)[0] = 0;
    (&apArg1->ucReverbIndex)[0] = 0;
    (&apArg1->m98)[0] = 8u;
    (&apArg1->fCurrentVolume)[0] = 0x3f800000;
    (&apArg1->fDistanceToListener)[0] = 0x7f7fffff;
    (&apArg1->fInitialFrequencyMult)[0] = 0x3f800000;
    (&apArg1->mb0)[0] = 0x3f800000;
    (&apArg1->mbc)[0] = 0x64800064u;
    return apArg1;
}
}   // namespace ns_BSGameSound_ctor

// @f4 0x141aef1a0  bsaudio/BSGameSound.cpp:52
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSGameSound_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141aef1a0 (declaration types; members are read and written at byte offsets)
// BSGameSound::~BSGameSound(void) (symbols file); callees SoundMessageList's destructor (0x141aee560, a jump to
// SoundMessageList::Clear), BSTSmallArrayHeapAllocatorCore::Deallocate, BSTArrayBase::~BSTArrayBase

// reference counted at +8, deleted through its virtual destructor
class BSAudioDataSrcBase
{
public:
    virtual ~BSAudioDataSrcBase() throw();

    volatile long refCount;  // 08
};

template <class T>
class SmartPointer
{
public:
    ~SmartPointer() throw()
    {
        T* ptr = pPtr;
        if (ptr) {
            if (_InterlockedDecrement(&ptr->refCount) == 0) {
                delete ptr;
            }
        }
    }

    SmartPointer& operator=(T* a_ptr) throw()
    {
        T* old = pPtr;
        if (old != a_ptr) {
            pPtr = a_ptr;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }

    T* pPtr;
};

// src: RTTI (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate() throw();

    uint32_t capacity : 31;   // 00
    uint32_t local : 1;
    union
    {
        void* heap;           // 08
        char buffer[0x18];
    };
};

// BSTSmallArray<T, N>: the small-buffer allocator, then the element count
template <class T>
class LocalBSTSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase
{
public:
    ~LocalBSTSmallArray() throw()
    {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }

    void* QBuffer() { return local ? buffer : heap; }
};

// SoundMessageList: its destructor clears the list
class SoundMessageList
{
public:
    ~SoundMessageList() throw() { SoundMessageList_dtor(); }

    void SoundMessageList_dtor() throw();

    uint64_t unk00[2];
};

// src: RTTI
class BSGameSound
{
public:
    virtual ~BSGameSound();

    LocalBSTSmallArray<void*> MonitorsA;               // 08
    uint8_t unk30[0x28];                               // 30
    SoundMessageList QueuedMessages;                   // 58
    SmartPointer<BSAudioDataSrcBase> spSource;  // 68
};

BSGameSound::~BSGameSound()
{
    spSource = 0;
}
}   // namespace ns_BSGameSound_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141aef240  bsaudio/BSGameSound.cpp:59
namespace ns_BSGameSound_QueueMessage {
// src: PC_PDB_2019 0x141aef240
class BSSoundMessage {
public:
    char pad00[0x28];
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

struct SoundMessageList {
    BSSoundMessage* pHead;
    BSSoundMessage* pTail;
    void AddHead(BSSoundMessage* m);
    void AddTail(BSSoundMessage* m);
};

class BSGameSound {
public:
    char pad[0x58];
    SoundMessageList QueuedMessages;
    void QueueMessage(BSSoundMessage* apMsgToQueue);
};

void BSGameSound::QueueMessage(BSSoundMessage* apMsgToQueue)
{
    unsigned int type = apMsgToQueue->uiMessage;
    if (type == 0x13 || type - 0x2a <= 1) {
        BSSoundMessage* p = QueuedMessages.pHead;
        int result;
        do {
            if (!p)
                break;
            result = 1;
            if (p->uiMessage == apMsgToQueue->uiMessage) {
                p->uiMessage = 0;
                result = 0;
            }
            p = p->pNext;
        } while (result == 1);
        QueuedMessages.AddHead(apMsgToQueue);
    } else {
        QueuedMessages.AddTail(apMsgToQueue);
    }
}
}   // namespace ns_BSGameSound_QueueMessage

// @f4 0x141aef2b0  bsaudio/BSGameSound.cpp:405
class ReadyCheck {
public:
    virtual void Slot00();
    virtual bool DoGetUsesHRTF();
    virtual void Slot02();
    virtual void Slot03();
    virtual bool DoGetAttenuatesWithDistance();
};

struct ReadyOwner {
    char pad[0x78];
    ReadyCheck* pOutputModel;
    char pad80[0x94 - 0x80];
    uint8_t flags;
};

// src: reasoned name (ready when the delegate is active and ready, else the owner's own flag)
bool BSGameSound_Is3DSound(ReadyOwner* owner)
{
    bool bresult = (owner->flags & 1) != 0;
    if (owner->pOutputModel) {
        bresult = owner->pOutputModel->DoGetAttenuatesWithDistance() && owner->pOutputModel->DoGetUsesHRTF();
    }
    return bresult;
}

// @f4 0x141aef300  bsaudio/BSGameSound.cpp:395
class StateProvider
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool DoGetHasSpeakerBias();
    virtual void Slot3();
    virtual bool DoGetAttenuatesWithDistance();
};

struct StateOwner {
    char header[0x78];
    StateProvider* pOutputModel;
    char pad80[0x14];
    uint32_t uiSoundTypeFlags;
};

// src: reasoned name (asks the provider when present, otherwise reads flag bit 2)
bool BSGameSound_Is2DRadiusSound(StateOwner* owner)
{
    bool result = (owner->uiSoundTypeFlags >> 2) & 1;
    if (owner->pOutputModel)
        result = owner->pOutputModel->DoGetAttenuatesWithDistance() && owner->pOutputModel->DoGetHasSpeakerBias();
    return result;
}

// @f4 0x141aef350  bsaudio/BSGameSound.cpp:86
namespace ns_BSGameSound_Copy {
struct SoundDescriptor;

struct ID
{
    uint32_t start;
    uint32_t end;

    uint64_t Pack() const
    {
        return (static_cast<uint64_t>(end) << 32) | start;
    }

    void Unpack(uint64_t range)
    {
        start = static_cast<uint32_t>(range);
        end = static_cast<uint32_t>(range >> 32);
    }
};

struct BSGameSound
{
    void* dispatch;
    uint8_t descriptorState[0x40];
    ID playbackRange;
    uint32_t playbackRate;
    uint8_t bufferState[0x1c];
    uint64_t position;
    uint64_t velocity;
    uint64_t orientation;
    uint8_t spatialState[0x10];
    volatile uint32_t flags;
    uint32_t mode;
    uint32_t output;
    uint32_t priority;
    uint8_t routingState[0xc];
    uint16_t volume;
    uint16_t attenuation;
    uint16_t balance;
    uint16_t channelCount;
    uint8_t category;
    uint8_t channel;

    SoundDescriptor* Descriptor()
    {
        return reinterpret_cast<SoundDescriptor*>(descriptorState);
    }

    void Copy(BSGameSound& source);
};

void BSTArray_CopyTo_BSAudioMonitor(SoundDescriptor* source, SoundDescriptor* destination);

void BSGameSound::Copy(BSGameSound& apToCopy)
{
    mode = apToCopy.mode;
    output = apToCopy.output;
    playbackRate = apToCopy.playbackRate;
    playbackRange.Unpack(apToCopy.playbackRange.Pack());

    const bool preserveSpatialMode = static_cast<uint8_t>(flags >> 6) & 1;
    uint32_t playbackFlags = apToCopy.flags & 0xc;
    flags = playbackFlags;
    if (preserveSpatialMode)
        playbackFlags |= 0x40;
    else
        playbackFlags &= ~0x40u;
    flags = playbackFlags;

    volume = apToCopy.volume;
    attenuation = apToCopy.attenuation;
    balance = apToCopy.balance;
    priority = apToCopy.priority;
    category = apToCopy.category;
    channel = apToCopy.channel;
    position = apToCopy.position;
    velocity = apToCopy.velocity;
    orientation = apToCopy.orientation;
    BSTArray_CopyTo_BSAudioMonitor(apToCopy.Descriptor(), Descriptor());
}
}   // namespace ns_BSGameSound_Copy

// @f4 0x141aef440  bsaudio/BSGameSound.cpp:121
namespace ns_BSGameSound_Play {
struct BSGameSound;

struct BSGameSound
{
    virtual void OutputModelChangedImpl();
    virtual void vf1();
    virtual void IsSeeking();
    virtual void GetCurrentPlaybackPosition();
    virtual void PriorityTest();
    virtual void SyncOpen();
    virtual void StartAsyncOpen();
    virtual void TestAsyncOpenReady();
    virtual void FinishAsyncOpen();
    virtual void HandleExternalOpen();
    virtual void Prepare();
    virtual void Copy();
    virtual void UpdateEmitterPosition();
    virtual void Update();
    virtual void DoApplyFrequency();
    virtual void Seek();
    virtual void WaitForSyncedSeek();
    virtual void SeekForClone();
    virtual void PlayImpl();
    void Play();
};


void BSGameSound::Play()
{
    PlayImpl();
}
}   // namespace ns_BSGameSound_Play

// @f4 0x141aef450  bsaudio/BSGameSound.cpp:131
class DispatchInterface_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void PauseImpl() = 0;
};

void BSGameSound_Pause(BSGameSound* self, uint64_t abFromCategory)
{
    if (static_cast<uint8_t>(abFromCategory) != 0) {
        const uint32_t value1 = self->uiStateFlags;
        if ((static_cast<uint8_t>((value1 >> 7)) & 1) == 0) {
            return;
        }
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
        reinterpret_cast<DispatchInterface_1e*>(self)->PauseImpl();
        return;
    }
    self->uiStateFlags = (self->uiStateFlags | 0x80000);
    const uint32_t value2 = self->uiStateFlags;
    if ((static_cast<uint8_t>((value2 >> 7)) & 1) == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface_1e*>(self)->PauseImpl();
    return;
}

// @f4 0x141aef480  bsaudio/BSGameSound.cpp:141
class DispatchInterface_50 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void PlayImpl() = 0;
};
class DispatchInterface_3e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual bool CategoryPaused() = 0;
};

void BSGameSound_UnPause(BSGameSound* self, uint64_t abFromCategory)
{
    if (!(static_cast<uint8_t>(abFromCategory) != 0)) {
        self->uiStateFlags = (self->uiStateFlags & 0xfff7ffffu);
    }
    const uint32_t value231 = self->uiStateFlags;
    if (!((static_cast<uint8_t>((value231 >> 9)) & 1) == 0)) {
        if (static_cast<uint8_t>(abFromCategory) == 0) {
            const uint64_t value501 = reinterpret_cast<uint64_t>(self->pCategory);
            if (value501 == 0) {
                const uint64_t value691 = *reinterpret_cast<const uint64_t*>(self);
                reinterpret_cast<DispatchInterface_50*>(self)->PlayImpl();
            } else {
                const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value501);
                const uint64_t callResult621 = reinterpret_cast<DispatchInterface_3e*>(value501)->CategoryPaused();
                if (!(static_cast<uint8_t>(callResult621) != 0)) {
                    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(self);
                    reinterpret_cast<DispatchInterface_50*>(self)->PlayImpl();
                }
            }
        } else {
            if (!((static_cast<uint8_t>((value231 >> 0x13)) & 1) != 0)) {
                const uint64_t value501 = reinterpret_cast<uint64_t>(self->pCategory);
                if (value501 == 0) {
                    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(self);
                    reinterpret_cast<DispatchInterface_50*>(self)->PlayImpl();
                } else {
                    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value501);
                    const uint64_t callResult621 = reinterpret_cast<DispatchInterface_3e*>(value501)->CategoryPaused();
                    if (!(static_cast<uint8_t>(callResult621) != 0)) {
                        const uint64_t value691 = *reinterpret_cast<const uint64_t*>(self);
                        reinterpret_cast<DispatchInterface_50*>(self)->PlayImpl();
                    }
                }
            }
        }
    }
}

// @f4 0x141aef4f0  bsaudio/BSGameSound.cpp:165
namespace ns_BSGameSound_Stop {
class BSGameSound {
public:
    virtual void OutputModelChangedImpl();
    virtual void Slot01();
    virtual void IsSeeking();
    virtual void GetCurrentPlaybackPosition();
    virtual void PriorityTest();
    virtual void SyncOpen();
    virtual void StartAsyncOpen();
    virtual void TestAsyncOpenReady();
    virtual void FinishAsyncOpen();
    virtual void HandleExternalOpen();
    virtual void Prepare();
    virtual void Copy();
    virtual void UpdateEmitterPosition();
    virtual void Update();
    virtual void DoApplyFrequency();
    virtual void Seek();
    virtual void WaitForSyncedSeek();
    virtual void SeekForClone();
    virtual void PlayImpl();
    virtual void PauseImpl();
    virtual void StopImpl();
    char unk08[0x90];
    unsigned int uiStateFlags;  // 98
public:
    void Stop();
};

// src: reasoned; clears flag 0x2000 and calls vtable slot 20. Name unknown.
void BSGameSound::Stop()
{
    uiStateFlags &= ~0x2000u;
    StopImpl();
}
}   // namespace ns_BSGameSound_Stop

// @f4 0x141aef510  bsaudio/BSGameSound.cpp:450
namespace ns_BSGameSound_StartSyncedPlayback {
struct BSGameSound;

struct BSGameSound
{
    virtual void OutputModelChangedImpl();
    virtual void vf1();
    virtual void IsSeeking();
    virtual void GetCurrentPlaybackPosition();
    virtual void PriorityTest();
    virtual void SyncOpen();
    virtual void StartAsyncOpen();
    virtual void TestAsyncOpenReady();
    virtual void FinishAsyncOpen();
    virtual void HandleExternalOpen();
    virtual void Prepare();
    virtual void Copy();
    virtual void UpdateEmitterPosition();
    virtual void Update();
    virtual void DoApplyFrequency();
    virtual void Seek();
    virtual void WaitForSyncedSeek();
    virtual void SeekForClone();
    virtual void PlayImpl();
    virtual void PauseImpl();
    virtual void StopImpl();
    virtual void StartSyncedPlaybackImpl();
    void StartSyncedPlayback();
};


void BSGameSound::StartSyncedPlayback()
{
    StartSyncedPlaybackImpl();
}
}   // namespace ns_BSGameSound_StartSyncedPlayback

// @f4 0x141aef520  bsaudio/BSGameSound.cpp:457
namespace ns_BSGameSound_StopSyncedPlayback {
struct BSGameSound;

struct BSGameSound
{
    virtual void OutputModelChangedImpl();
    virtual void vf1();
    virtual void IsSeeking();
    virtual void GetCurrentPlaybackPosition();
    virtual void PriorityTest();
    virtual void SyncOpen();
    virtual void StartAsyncOpen();
    virtual void TestAsyncOpenReady();
    virtual void FinishAsyncOpen();
    virtual void HandleExternalOpen();
    virtual void Prepare();
    virtual void Copy();
    virtual void UpdateEmitterPosition();
    virtual void Update();
    virtual void DoApplyFrequency();
    virtual void Seek();
    virtual void WaitForSyncedSeek();
    virtual void SeekForClone();
    virtual void PlayImpl();
    virtual void PauseImpl();
    virtual void StopImpl();
    virtual void StartSyncedPlaybackImpl();
    virtual void StopSyncedPlaybackImpl();
    void StopSyncedPlayback();
};


void BSGameSound::StopSyncedPlayback()
{
    StopSyncedPlaybackImpl();
}
}   // namespace ns_BSGameSound_StopSyncedPlayback

// @f4 0x141aef570  bsaudio/BSGameSound.cpp:173
namespace ns_BSGameSound_Update {

struct BSIAttenuationCharacteristics
{
    virtual void unk00();
    virtual float GetMaxDistance();
};

struct BSISoundOutputModel
{
    virtual void unk00();
    virtual bool DoGetUsesHRTF();
    virtual bool DoGetHasSpeakerBias();
    virtual void DoGetSpeakerBias();
    virtual bool DoGetAttenuatesWithDistance();
    virtual void DoGetUseDoppler();
    virtual void DoGetUseSoSDelay();
    virtual void DoGetAudibility();
    virtual void DoGetSupportedInputChannels();
    virtual BSIAttenuationCharacteristics* DoGetAttenuation();
};

struct BSGameSound
{
    virtual void OutputModelChangedImpl();
    virtual void unk08();
    virtual void IsSeeking();
    virtual void GetCurrentPlaybackPosition();
    virtual void PriorityTest();
    virtual void SyncOpen();
    virtual void StartAsyncOpen();
    virtual void TestAsyncOpenReady();
    virtual void FinishAsyncOpen();
    virtual void HandleExternalOpen();
    virtual void Prepare();
    virtual void Copy();
    virtual void UpdateEmitterPosition();
    virtual void Update();
    virtual void DoApplyFrequency();
    virtual void Seek();
    virtual void WaitForSyncedSeek();
    virtual void SeekForClone();
    virtual void PlayImpl();
    virtual void PauseImpl();
    virtual void StopImpl(bool flag);

    uint8_t unk08Bytes[0x70];
    BSISoundOutputModel* pOutputModel;
    uint8_t unk80Bytes[0x14];
    uint32_t uiSoundTypeFlags;
    uint32_t uiStateFlags;
    uint8_t unk9cBytes[0xc];
    float fDistanceToListener;
};

bool BSGameSound_Update(BSGameSound* state)
{
    if ((uint8_t)(state->uiStateFlags >> 15) & 1)
    {
        state->DoApplyFrequency();
        state->uiStateFlags &= 0xffff7fff;
    }

    float value = FLT_MAX;
    if (state->pOutputModel && state->pOutputModel->DoGetAttenuatesWithDistance())
        value = state->pOutputModel->DoGetAttenuation()->GetMaxDistance();

    bool alt = (state->uiSoundTypeFlags & 1) != 0;
    if (state->pOutputModel)
        alt = state->pOutputModel->DoGetAttenuatesWithDistance() && state->pOutputModel->DoGetUsesHRTF();
    if (alt)
        goto altBlock;

    alt = ((uint8_t)(state->uiSoundTypeFlags >> 2) & 1) != 0;
    if (state->pOutputModel)
        alt = state->pOutputModel->DoGetAttenuatesWithDistance() && state->pOutputModel->DoGetHasSpeakerBias();
    if (alt)
        goto altBlock;

normalBlock:
    {
        if (((uint8_t)(state->uiStateFlags >> 13) & 1) &&
            !((uint8_t)(state->uiStateFlags >> 9) & 1) &&
            value > state->fDistanceToListener)
        {
            state->uiStateFlags &= ~(1u << 13);
            state->PlayImpl();
        }
        return true;
    }

altBlock:
    {
        uint32_t flagsA = state->uiSoundTypeFlags;
        if ((uint8_t)(flagsA >> 4) & 1)
            goto normalBlock;
        uint32_t flagsB = state->uiStateFlags;
        if (!((uint8_t)(flagsB >> 7) & 1))
            goto normalBlock;
        if (!((flagsA & (1u << 11)) || (flagsA & (1u << 13)) || (flagsA & (1u << 12))))
            goto normalBlock;
        if ((uint8_t)(flagsA >> 12) & 1)
            goto normalBlock;
        if (value >= state->fDistanceToListener)
            goto normalBlock;
        state->uiStateFlags = flagsB & ~(1u << 13);
        state->StopImpl(true);
        state->uiStateFlags |= (1u << 13);
        return true;
    }
}
}   // namespace ns_BSGameSound_Update

// @f4 0x141aef6f0  bsaudio/BSGameSound.cpp:199
namespace ns_BSGameSound_SetEmitterPosition {

class BSGameSound {
public:
    virtual void OutputModelChangedImpl();
    virtual void Slot01();
    virtual void IsSeeking();
    virtual void GetCurrentPlaybackPosition();
    virtual void PriorityTest();
    virtual void SyncOpen();
    virtual void StartAsyncOpen();
    virtual void TestAsyncOpenReady();
    virtual void FinishAsyncOpen();
    virtual void HandleExternalOpen();
    virtual void Prepare();
    virtual void Copy();
    virtual void UpdateEmitterPosition();
    virtual void Update();
    virtual void DoApplyFrequency();
    virtual void Seek();
    virtual void WaitForSyncedSeek();
    virtual void SeekForClone();
    virtual void PlayImpl();
    virtual void PauseImpl();
    virtual void StopImpl();
    virtual void StartSyncedPlaybackImpl();
    virtual void StopSyncedPlaybackImpl();
    virtual void SetVolumeImpl();
    virtual void RecalcAttenuationCurveImpl();
    virtual void DoApplyEffectChain();
    virtual void DoApplyReverbIndex();
    virtual void SetEmitterPositionImpl();
    char unk08[0x34];
    NiPoint3 BackupPosition;  // 3c
public:
    void SetEmitterPosition(const NiPoint3& position);
};

// src: reasoned; stores the position and calls vtable slot 27 to apply it. Name unknown.
void BSGameSound::SetEmitterPosition(const NiPoint3& arPosition)
{
    BackupPosition = arPosition;
    SetEmitterPositionImpl();
}
}   // namespace ns_BSGameSound_SetEmitterPosition

// @f4 0x141aef720  bsaudio/BSGameSound.cpp:207
namespace ns_BSGameSound_GetEmitterPosition {
struct BSGameSound;

struct BSGameSound
{
    virtual void OutputModelChangedImpl();
    virtual void vf1();
    virtual void IsSeeking();
    virtual void GetCurrentPlaybackPosition();
    virtual void PriorityTest();
    virtual void SyncOpen();
    virtual void StartAsyncOpen();
    virtual void TestAsyncOpenReady();
    virtual void FinishAsyncOpen();
    virtual void HandleExternalOpen();
    virtual void Prepare();
    virtual void Copy();
    virtual void UpdateEmitterPosition();
    virtual void Update();
    virtual void DoApplyFrequency();
    virtual void Seek();
    virtual void WaitForSyncedSeek();
    virtual void SeekForClone();
    virtual void PlayImpl();
    virtual void PauseImpl();
    virtual void StopImpl();
    virtual void StartSyncedPlaybackImpl();
    virtual void StopSyncedPlaybackImpl();
    virtual void SetVolumeImpl();
    virtual void RecalcAttenuationCurveImpl();
    virtual void DoApplyEffectChain();
    virtual void DoApplyReverbIndex();
    virtual void SetEmitterPositionImpl();
    virtual void GetEmitterPositionImpl();
    void GetEmitterPosition();
};


void BSGameSound::GetEmitterPosition()
{
    GetEmitterPositionImpl();
}
}   // namespace ns_BSGameSound_GetEmitterPosition

// @f4 0x141aef730  bsaudio/BSGameSound.cpp:235
namespace ns_BSGameSound_GetMaxDistance {
struct BSIAttenuationCharacteristics
{
    virtual void unknown000();
    virtual float GetMaxDistance();
};

struct BSISoundOutputModel
{
    virtual void unknown000();
    virtual void DoGetUsesHRTF();
    virtual void DoGetHasSpeakerBias();
    virtual void DoGetSpeakerBias();
    virtual bool DoGetAttenuatesWithDistance();
    virtual void DoGetUseDoppler();
    virtual void DoGetUseSoSDelay();
    virtual void DoGetAudibility();
    virtual void DoGetSupportedInputChannels();
    virtual BSIAttenuationCharacteristics* DoGetAttenuation();
};

struct BSGameSound
{
    uint8_t unknown000[0x78];
    BSISoundOutputModel* pOutputModel;
    float GetMaxDistance();
};


float BSGameSound::GetMaxDistance()
{
    if (pOutputModel != NULL && pOutputModel->DoGetAttenuatesWithDistance())
        return pOutputModel->DoGetAttenuation()->GetMaxDistance();
    return FLT_MAX;
}
}   // namespace ns_BSGameSound_GetMaxDistance

// @f4 0x141aef780  bsaudio/BSGameSound.cpp:244
namespace ns_BSGameSound_CalcInitialFrequency {
// src: PC_PDB_2019 0x141aef780

namespace BSRandom {
float Float(float fMin, float fMax);
}

class BSGameSound
{
public:
    void CalcInitialFrequency();

private:
    char m_pad0[172];
    float fInitialFrequencyMult;
    float fCurrentFreqModifier;
    unsigned short usStaticAttenuation;
    unsigned short usSystemAttenuation;
    unsigned short usDistanceAttenuation;
    unsigned short usFaderAttenuation;
    unsigned char ucFreqBase;
    unsigned char ucFreqVariance;
    unsigned char ucPriority;
    unsigned char ucMaxDistCoeff;
    unsigned char ucReverbIndex;
    char m_pad1[7];
};

// Randomize the playback frequency by a small percentage around the base value.
void BSGameSound::CalcInitialFrequency()
{
    float ffreq = ucFreqBase * 0.01f;
    float fvariance = ucFreqVariance * 0.01f;

    if (fvariance > 0.0f)
        ffreq += BSRandom::Float(0.0f, fvariance * 2.0f) - fvariance;
    fInitialFrequencyMult = ffreq;
}
}   // namespace ns_BSGameSound_CalcInitialFrequency

// @f4 0x141aef820  bsaudio/BSGameSound.cpp:274
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual bool Check() = 0;  // vtable +0x8
};

// An object with an optional part at +0x70.  src: reasoned name
struct Owner {
    char unknown000[0x70];
    Part* part;

    bool BSGameSound_IsInCategory() const;
};

// True when there is a part and it says yes.
bool Owner::BSGameSound_IsInCategory() const
{
    return part && part->Check();
}

// @f4 0x141aef850  bsaudio/BSGameSound.cpp:419
namespace ns_BSGameSound_SetOutputModel {
class BSAudioDataSrcBase;
class BSSoundMessage;

namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };
}

class BSISoundOutputModel
{
public:
    virtual ~BSISoundOutputModel();                                 // 0x00
    virtual bool DoGetUsesHRTF() const = 0;                         // 0x08
    virtual bool DoGetHasSpeakerBias() const = 0;                   // 0x10
    virtual void unresolved_vfunc_03() const = 0;                   // 0x18
    virtual bool DoGetAttenuatesWithDistance() const = 0;           // 0x20
    virtual void unresolved_vfunc_05() const = 0;                   // 0x28
    virtual void unresolved_vfunc_06() const = 0;                   // 0x30
    virtual bool DoGetAudibility(float afDistance) const = 0;       // 0x38
    virtual void unresolved_vfunc_08() const = 0;                   // 0x40
    virtual void unresolved_vfunc_09() const = 0;                   // 0x48
    virtual float DoGetReverbSendLevel() const = 0;                 // 0x50
    virtual void unresolved_vfunc_11() const = 0;                   // 0x58
    virtual void unresolved_vfunc_12() const = 0;                   // 0x60
    virtual const BSIAudioEffectChain* DoGetEffectChain() const = 0;// 0x68
};

class BSGameSound
{
public:
    virtual void OutputModelChangedImpl() = 0;                      // 0x00
    virtual ~BSGameSound();                                         // 0x08
    virtual void unresolved_vfunc_02() = 0;                         // 0x10
    virtual void unresolved_vfunc_03() = 0;                         // 0x18
    virtual void unresolved_vfunc_04() = 0;                         // 0x20
    virtual void unresolved_vfunc_05() = 0;                         // 0x28
    virtual bool StartAsyncOpen() = 0;                              // 0x30
    virtual void unresolved_vfunc_07() = 0;                         // 0x38
    virtual void unresolved_vfunc_08() = 0;                         // 0x40
    virtual bool HandleExternalOpen() = 0;                          // 0x48
    virtual bool Prepare() = 0;                                     // 0x50
    virtual void Copy(BSGameSound* apTarget, bool abForClone);      // 0x58
    virtual void UpdateEmitterPosition() = 0;                       // 0x60
    virtual bool Update();                                          // 0x68
    virtual void UpdateFrequency() = 0;                             // 0x70
    virtual void unresolved_vfunc_15() = 0;                         // 0x78
    virtual void unresolved_vfunc_16() = 0;                         // 0x80
    virtual void SeekForClone(const BSGameSound& arOther) = 0;      // 0x88
    virtual void PlayImpl() = 0;                                    // 0x90
    virtual void unresolved_vfunc_19() = 0;                         // 0x98
    virtual void StopImpl(bool abFade) = 0;                         // 0xa0
    virtual void StartSyncedPlaybackImpl(BSGameSound& arOther) = 0; // 0xa8
    virtual void unresolved_vfunc_22() = 0;                         // 0xb0
    virtual void unresolved_vfunc_23() = 0;                         // 0xb8
    virtual void RecalcAttenuationCurveImpl() = 0;                  // 0xc0
    virtual void DoApplyEffectChain() = 0;                          // 0xc8
    virtual void DoApplyReverbIndex() = 0;                          // 0xd0
    virtual void SetEmitterPositionImpl(const NiPoint3& arPos) = 0; // 0xd8

    enum SoundTypeFlag
    {
        kTypeFlag_3D = 1u << 0,
        kTypeFlag_2D = 1u << 1,
        kTypeFlag_2DRadius = 1u << 2,
        kTypeFlag_SpatialMask = kTypeFlag_3D | kTypeFlag_2D | kTypeFlag_2DRadius
    };

    enum StateBit
    {
        kStateBit_HasPosition = 5
    };

    BSTSmallArrayHeapAllocator<24> MonitorsAAlloc;      // 0x08
    BSTArrayBase MonitorsABase;                         // 0x28
    uint32_t uiMonitorsATailPad;                        // 0x2c (BSTSmallArray<...,3> 8-byte alignment tail)
    NiPoint3 vBeamEnd;                                  // 0x30
    NiPoint3 BackupPosition;                            // 0x3c
    BSResource::ID File;                                // 0x48
    BSSimpleList<BSSoundMessage*> QueuedMessages;       // 0x58
    BSAudioDataSrcBase* spSource;                       // 0x68
    const BSISoundCategory* pCategory;                  // 0x70
    const BSISoundOutputModel* pOutputModel;            // 0x78
    const BSIAudioEffectChain* pEffectChain;            // 0x80
    uint64_t uiLastPositionSetTime;                     // 0x88
    uint32_t uiSoundID;                                 // 0x90
    uint32_t uiSoundTypeFlags;                          // 0x94
    uint32_t uiStateFlags;                              // 0x98
    uint32_t uiSourceID;                                // 0x9c
    uint32_t uiAlternateID;                             // 0xa0
    float fCurrentVolume;                               // 0xa4
    float fDistanceToListener;                          // 0xa8
    float fInitialFrequencyMult;                        // 0xac
    float fCurrentFreqModifier;                         // 0xb0
    uint16_t usStaticAttenuation;                       // 0xb4
    uint16_t usSystemAttenuation;                       // 0xb6
    uint16_t usDistanceAttenuation;                     // 0xb8
    uint16_t usFaderAttenuation;                        // 0xba
    uint8_t ucFreqBase;                                 // 0xbc
    uint8_t ucFreqVariance;                             // 0xbd
    uint8_t ucPriority;                                 // 0xbe
    uint8_t ucMaxDistCoeff;                             // 0xbf
    uint8_t ucReverbIndex;                              // 0xc0

    void SetOutputModel(BSISoundOutputModel const* apNewModel);

    bool Is3DSound() const
    {
        bool bResult = (uiSoundTypeFlags & kTypeFlag_3D) != 0;
        if (pOutputModel)
            bResult = pOutputModel->DoGetAttenuatesWithDistance() && pOutputModel->DoGetUsesHRTF();
        return bResult;
    }

    bool Is2DRadiusSound() const
    {
        bool bResult = ((uiSoundTypeFlags >> 2) & 1) != 0;
        if (pOutputModel)
            bResult = pOutputModel->DoGetAttenuatesWithDistance() && pOutputModel->DoGetHasSpeakerBias();
        return bResult;
    }

    bool HasStateFlag(uint32_t uiBit) const
    {
        return ((uiStateFlags >> uiBit) & 1) != 0;
    }
};

static_assert(sizeof(BSGameSound) == 200, "BSGameSound size");
static_assert(offsetof(BSGameSound, vBeamEnd) == 48, "vBeamEnd");
static_assert(offsetof(BSGameSound, BackupPosition) == 60, "BackupPosition");
static_assert(offsetof(BSGameSound, File) == 72, "File");
static_assert(offsetof(BSGameSound, QueuedMessages) == 88, "QueuedMessages");
static_assert(offsetof(BSGameSound, pOutputModel) == 120, "pOutputModel");
static_assert(offsetof(BSGameSound, pEffectChain) == 128, "pEffectChain");
static_assert(offsetof(BSGameSound, uiSoundTypeFlags) == 148, "uiSoundTypeFlags");
static_assert(offsetof(BSGameSound, uiStateFlags) == 152, "uiStateFlags");

// src: PC_PDB_2019 0x141aef850
void BSGameSound::SetOutputModel(BSISoundOutputModel const* apNewModel)
{
    pOutputModel = apNewModel;
    if (apNewModel)
    {
        if (apNewModel->DoGetAttenuatesWithDistance())
            RecalcAttenuationCurveImpl();

        uiSoundTypeFlags &= ~kTypeFlag_SpatialMask;

        // Q14: two-branch read of bit 0 (CSE'd with Is3DSound's bit 0 load) reserves the
        // first caller home slot [rsp+8] so rbx is saved at [rsp+0x10]/[rsp+0x38].
        const bool bBit0 = (uiSoundTypeFlags & kTypeFlag_3D) != 0;
        uint32_t ui3DFlag = kTypeFlag_3D;
        if (bBit0)
            ui3DFlag = kTypeFlag_3D;
        if (!bBit0)
            ui3DFlag = kTypeFlag_3D;

        uint32_t uiNewTypeFlags;
        if (Is3DSound())
            uiNewTypeFlags = ui3DFlag;
        else
            uiNewTypeFlags = (Is2DRadiusSound() ? kTypeFlag_2DRadius : 0u) | kTypeFlag_2D;
        uiSoundTypeFlags |= uiNewTypeFlags;

        const BSIAudioEffectChain* pChain = apNewModel->DoGetEffectChain();
        if (pEffectChain != pChain)
        {
            pEffectChain = pChain;
            DoApplyEffectChain();
        }
    }

    OutputModelChangedImpl();

    if (apNewModel && apNewModel->DoGetAttenuatesWithDistance() && HasStateFlag(kStateBit_HasPosition))
        SetEmitterPositionImpl(BackupPosition);
}
}   // namespace ns_BSGameSound_SetOutputModel

// @f4 0x141aef980  bsaudio/BSGameSound.cpp:213
namespace ns_BSGameSound_Calc2DAttenuation {

namespace BSAudioUtil {
    short AmplitudeToMillibels(float amplitude);
}

class BSIAttenuationCharacteristics {
public:
    virtual void v0();
    virtual float GetMaxDistance();                 // 0x08
    virtual void GetAttenCurve();
    virtual float GetVolumeFromDistance(float distance); // 0x18
};

class BSISoundOutputModel {
public:
    virtual void v0();
    virtual void DoGetUsesHRTF();
    virtual void DoGetHasSpeakerBias();
    virtual void DoGetSpeakerBias();
    virtual bool DoGetAttenuatesWithDistance() const;    // 0x20
    virtual void DoGetUseDoppler();
    virtual void DoGetUseSoSDelay();
    virtual void DoGetAudibility();
    virtual void DoGetSupportedInputChannels();
    virtual BSIAttenuationCharacteristics* DoGetAttenuation() const; // 0x48
};

class BSGameSound {
public:
    unsigned short Calc2DAttenuation() const;

    virtual ~BSGameSound();
    char pad08[0x70];
    const BSISoundOutputModel* pOutputModel;    // 0x78
    char pad80[0x28];
    float fDistanceToListener;                  // 0xa8
};

// src: PC_PDB_2019 0x141aef980
unsigned short BSGameSound::Calc2DAttenuation() const
{
    float maxDistance = FLT_MAX;
    float fcurrVol = 0.00001f;
    if (pOutputModel && pOutputModel->DoGetAttenuatesWithDistance())
        maxDistance = pOutputModel->DoGetAttenuation()->GetMaxDistance();
    if (maxDistance > fDistanceToListener && pOutputModel && pOutputModel->DoGetAttenuatesWithDistance())
        fcurrVol = pOutputModel->DoGetAttenuation()->GetVolumeFromDistance(fDistanceToListener);
    return -BSAudioUtil::AmplitudeToMillibels(fcurrVol);
}
}   // namespace ns_BSGameSound_Calc2DAttenuation

// @f4 0x141aefa70  bscore/bstarrayalg.inl:286
namespace ns_FindFirstGreaterThanSorted_uint {
// src: PC_PDB_2019 0x141aefa70
// FindFirstGreaterThanSorted<unsigned int,ArrayQuickSortFunctor<unsigned int>,BSTArrayHeapAllocator,unsigned int>
// (BSAudio/BSGameSound.cpp)

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aiIndex) { return Allocator::data[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return static_cast<const T*>(Allocator::data)[aiIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& arLeft, const T& arRight) const { return arLeft > arRight; }
};

template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterThanSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor)
{
    if (arArray.size != 0) {
        unsigned int uiLow = 0;
        unsigned int uiHigh = arArray.size - 1;
        while (uiLow != uiHigh) {
            unsigned int uimid = uiLow + ((uiHigh - uiLow) >> 1);
            if (arFunctor(arValue, arArray[uimid]) || !arFunctor(arArray[uimid], arValue)) {
                uiLow = uimid + 1;
            } else {
                if (uimid <= uiLow)
                    break;
                uiHigh = uimid - 1;
            }
        }
        if (!arFunctor(arValue, arArray[uiLow]) && arFunctor(arArray[uiLow], arValue))
            return uiLow;
        if (uiLow == arArray.size - 1)
            return 0xFFFFFFFF;
        return uiLow + 1;
    }
    return 0xFFFFFFFF;
}

template unsigned int FindFirstGreaterThanSorted<unsigned int, ArrayQuickSortFunctor<unsigned int>, BSTArrayHeapAllocator, unsigned int>(const BSTArray<unsigned int, BSTArrayHeapAllocator>&, const unsigned int&, const ArrayQuickSortFunctor<unsigned int>&);
}   // namespace ns_FindFirstGreaterThanSorted_uint

// @f4 0x141aefb10  bscore/bstarrayalg.inl:329
namespace ns_FindFirstGreaterThanSorted_unsigned_int_BSTArrayHeapAllocator {
// src: reasoned name unknown; kept as the placeholder.
// Binary search in a sorted key array: the index of the first key greater than *key, or -1 when there is none.

struct BSTArray_unsigned_int
{
    uint32_t* pBuffer;
    void* unk08;
    uint32_t iSize;

    static int Compare(const uint32_t& a, const uint32_t& b)
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }

    int32_t FindFirstGreaterThanSorted_unsigned_int_BSTArrayHeapAllocator(const uint32_t* key) const;
};

int32_t BSTArray_unsigned_int::FindFirstGreaterThanSorted_unsigned_int_BSTArrayHeapAllocator(const uint32_t* arValue) const
{
    if (iSize != 0)
    {
        uint32_t lo = 0;
        uint32_t hi = iSize - 1;
        while (lo != hi)
        {
            uint32_t mid = lo + (hi - lo) / 2;
            if (Compare(*arValue, pBuffer[mid]) < 0)
            {
                if (mid <= lo)
                    break;
                hi = mid - 1;
            }
            else
            {
                lo = mid + 1;
            }
        }
        if (Compare(*arValue, pBuffer[lo]) < 0)
            return lo;
        if (lo == iSize - 1)
            return -1;
        return lo + 1;
    }
    return -1;
}
}   // namespace ns_FindFirstGreaterThanSorted_unsigned_int_BSTArrayHeapAllocator

// @f4 0x141aefc20  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* pPtr;

    RefPtr* BSTSmartPointer_operator_assign_BSGameSound(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_BSGameSound(RefObject* other)
{
    RefObject* ptmp = pPtr;
    if (other != ptmp) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        pPtr = other;
        if (ptmp && _InterlockedDecrement(&ptmp->refCount) == 0)
            delete ptmp;
    }
    return this;
}

// @f4 0x141aefc60
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSGameSound_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSGameSound_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSGameSound_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141aefcd0  bsaudio/BSGameSound.h:392
class BSGameSound;

void BSGameSound_DoApplyFrequency(BSGameSound*)
{
}

// @f4 0x141aefce0  bsaudio/BSISoundOutputModel.h:63
namespace ns_BSISoundOutputModel_GetAttenuatesWithDistance {
struct BSISoundOutputModel {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual bool DoGetAttenuatesWithDistance();
};


void BSISoundOutputModel_GetAttenuatesWithDistance(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((BSISoundOutputModel*)((__int64)(self)))->DoGetAttenuatesWithDistance();
    return;
}
}   // namespace ns_BSISoundOutputModel_GetAttenuatesWithDistance

// @f4 0x141aefcf0  bsaudio/BSISoundOutputModel.h:73
namespace ns_BSISoundOutputModel_GetEffectChain {
struct BSISoundOutputModel {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void DoGetEffectChain();
};


void BSISoundOutputModel_GetEffectChain(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((BSISoundOutputModel*)((__int64)(self)))->DoGetEffectChain();
    return;
}
}   // namespace ns_BSISoundOutputModel_GetEffectChain

// @f4 0x141aefd00  bsaudio/BSISoundOutputModel.h:62
namespace ns_BSISoundOutputModel_GetHasSpeakerBias {
// src: PC_PDB_2019 0x141aefd00
class BSISoundOutputModel
{
public:
    unsigned short GetStaticAttenuation() const;

private:
    // src: reasoned from the virtual dispatch in GetStaticAttenuation
    virtual void Slot0() = 0;
    virtual void DoGetUsesHRTF() = 0;
    virtual unsigned short DoGetStaticAttenuation() const = 0;
};

// src: PC_PDB_2019 0x141aefd00
unsigned short BSISoundOutputModel::GetStaticAttenuation() const
{
    return DoGetStaticAttenuation();
}
}   // namespace ns_BSISoundOutputModel_GetHasSpeakerBias

// @f4 0x141aefd10  bscore/BSTArray.inl:537
// Reasoned: a BSTArray of 32-bit values; its last entry.
struct BSTArray_unsigned_int_BSTArrayHeapAllocator_GetLast_Array
{
    uint32_t* BSTArray_unsigned_int_BSTArrayHeapAllocator_GetLast();

    uint32_t* pBuffer;     // 0x00
    uint64_t  capacity; // 0x08
    uint32_t  size;     // 0x10
};

uint32_t* BSTArray_unsigned_int_BSTArrayHeapAllocator_GetLast_Array::BSTArray_unsigned_int_BSTArrayHeapAllocator_GetLast()
{
    return &pBuffer[size - 1];
}

// @f4 0x141aefd20  bsaudio/BSISoundOutputModel.h:72
namespace ns_BSISoundOutputModel_GetStaticAttenuation {
struct BSISoundOutputModel {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual unsigned short DoGetStaticAttenuation();
};


void BSISoundOutputModel_GetStaticAttenuation(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((BSISoundOutputModel*)((__int64)(self)))->DoGetStaticAttenuation();
    return;
}
}   // namespace ns_BSISoundOutputModel_GetStaticAttenuation

// @f4 0x141aefd30  bsaudio/BSISoundOutputModel.h:61
namespace ns_BSISoundOutputModel_GetUsesHRTF {
struct BSISoundOutputModel {
    virtual void s0();
    virtual bool DoGetUsesHRTF();
};


void BSISoundOutputModel_GetUsesHRTF(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((BSISoundOutputModel*)((__int64)(self)))->DoGetUsesHRTF();
    return;
}
}   // namespace ns_BSISoundOutputModel_GetUsesHRTF

// @f4 0x141aefd40  bsaudio/BSGameSound.h:229
namespace ns_BSGameSound_IsEnvelopeLoopFast {
struct BSGameSound {
    char m_pad_0x0[0x94];
    unsigned uiSoundTypeFlags;
    unsigned IsEnvelopeLoopFast();
};

unsigned BSGameSound::IsEnvelopeLoopFast() { return (uiSoundTypeFlags >> 12) & 1; }
}   // namespace ns_BSGameSound_IsEnvelopeLoopFast

// @f4 0x141aefd50  bsaudio/BSGameSound.h:227
// Reasoned: whether any of flags 11, 13 or 12 (0x94) is set.
struct BSGameSound_IsLoopingSound_Object
{
    bool BSGameSound_IsLoopingSound() const;

    uint8_t  unk00[0x94];
    uint32_t flags; // 0x94
};

bool BSGameSound_IsLoopingSound_Object::BSGameSound_IsLoopingSound() const
{
    return (flags & 0x800) || (flags & 0x2000) || (flags & 0x1000);
}

// @f4 0x141aefd70  bsaudio/BSGameSound.h:316
// Reasoned: orders two objects by the priority byte at 0xbe.
struct BSGameSound_PriorityTest_Object
{
    bool BSGameSound_PriorityTest(const BSGameSound_PriorityTest_Object* apToCompare) const;

    uint8_t unk00[0xbe];
    uint8_t ucPriority; // 0xbe
};

bool BSGameSound_PriorityTest_Object::BSGameSound_PriorityTest(const BSGameSound_PriorityTest_Object* apToCompare) const
{
    return ucPriority < apToCompare->ucPriority;
}

// @f4 0x141aefd90  bsaudio/BSGameSound.h:367
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    float vBeamEnd_z;
    unsigned char BackupPosition[0xc];
};

void* BSGameSound_QBackupPosition(UnkObject* self) {
    return self->BackupPosition;
}

// @f4 0x141aefda0  bsaudio/BSGameSound.h:182
namespace ns_BSGameSound_QFreqDirty {
struct BSGameSound {
    char m_pad_0x0[0x98];
    unsigned uiStateFlags;
    unsigned QFreqDirty();
};

unsigned BSGameSound::QFreqDirty() { return (uiStateFlags >> 15) & 1; }
}   // namespace ns_BSGameSound_QFreqDirty

// @f4 0x141aefdb0  bsaudio/BSGameSound.h:369
namespace ns_BSGameSound_RecalcAttenuationCurve {
struct BSGameSound;

struct BSGameSound
{
    virtual void OutputModelChangedImpl();
    virtual void vf1();
    virtual void IsSeeking();
    virtual void GetCurrentPlaybackPosition();
    virtual void PriorityTest();
    virtual void SyncOpen();
    virtual void StartAsyncOpen();
    virtual void TestAsyncOpenReady();
    virtual void FinishAsyncOpen();
    virtual void HandleExternalOpen();
    virtual void Prepare();
    virtual void Copy();
    virtual void UpdateEmitterPosition();
    virtual void Update();
    virtual void DoApplyFrequency();
    virtual void Seek();
    virtual void WaitForSyncedSeek();
    virtual void SeekForClone();
    virtual void PlayImpl();
    virtual void PauseImpl();
    virtual void StopImpl();
    virtual void StartSyncedPlaybackImpl();
    virtual void StopSyncedPlaybackImpl();
    virtual void SetVolumeImpl();
    virtual void RecalcAttenuationCurveImpl();
    void RecalcAttenuationCurve();
};


void BSGameSound::RecalcAttenuationCurve()
{
    RecalcAttenuationCurveImpl();
}
}   // namespace ns_BSGameSound_RecalcAttenuationCurve

// @f4 0x141aefdc0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSAudioDataSrcBase_Release {
struct BSAudioDataSrcBase
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long uiRefCount;
};

void BSTSmartPointerIntrusiveRefCount_BSAudioDataSrcBase_Release(BSAudioDataSrcBase* apPtr)
{
	if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
		apPtr->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSAudioDataSrcBase_Release

// @f4 0x141aefde0  bsaudio/BSGameSound.h:366
// src: PDB 1.10.155 name BSGameSound::SaveBackupPosition; description (ours): copies the observed fields in order.
void BSGameSound_SaveBackupPosition(uint32_t* dest, const uint32_t* arPosition) {
    dest[15] = arPosition[0];
    dest[16] = arPosition[1];
    dest[17] = arPosition[2];
}

// @f4 0x141aefe00  bsaudio/BSGameSound.h:193
// src: PDB 1.10.155 name BSGameSound::SetInaudible; description (ours): sets or clears one field bit according to the requested state.
void BSGameSound_SetInaudible(uint32_t* fields, bool abIn) {
    if (abIn) {
        fields[38] |= 0x2000;
    } else {
        fields[38] &= ~0x2000;
    }
}

// @f4 0x141aefe20  bsaudio/BSGameSound.h:154
// src: PDB 1.10.155 name BSGameSound::SetOpened; description (ours): sets or clears one field bit according to the requested state.
void BSGameSound_SetOpened(uint32_t* fields, bool abIn) {
    if (abIn) {
        fields[38] |= 0x4;
    } else {
        fields[38] &= ~0x4;
    }
}

// @f4 0x141aefe40  bsaudio/BSGameSound.h:169
// src: PDB 1.10.155 name BSGameSound::SetValid; description (ours): sets or clears one field bit according to the requested state.
void BSGameSound_SetValid(uint32_t* fields, bool abIn) {
    if (abIn) {
        fields[38] |= 0x8;
    } else {
        fields[38] &= ~0x8;
    }
}
