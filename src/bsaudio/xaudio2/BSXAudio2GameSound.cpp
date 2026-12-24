// Functions of bsaudio/xaudio2/BSXAudio2GameSound in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include <windows.h>
#include <x3daudio.h>
#include <xaudio2.h>
#include <cstring>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTEventSink.h"
#include <type_traits>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141afab40
namespace ns_BSXAudio2GameSound_ctor {
// src: PC_PDB_2019 0x141afab40

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSResource {
    struct FileID { uint32_t uiFile; uint32_t uiExt; };
    struct ID : FileID { uint32_t uiDir; };
}

#pragma pack(push, 1)
struct X3DAUDIO_VECTOR { float x, y, z; };
struct X3DAUDIO_DISTANCE_CURVE_POINT { float Distance; float DSPSetting; };
struct X3DAUDIO_DISTANCE_CURVE { X3DAUDIO_DISTANCE_CURVE_POINT* pPoints; uint32_t PointCount; };
struct X3DAUDIO_CONE {
    float InnerAngle, OuterAngle, InnerVolume, OuterVolume, InnerLPF, OuterLPF, InnerReverb, OuterReverb;
};
struct X3DAUDIO_DSP_SETTINGS {
    float* pMatrixCoefficients;
    float* pDelayTimes;
    uint32_t SrcChannelCount;
    uint32_t DstChannelCount;
    float LPFDirectCoefficient;
    float LPFReverbCoefficient;
    float ReverbLevel;
    float DopplerFactor;
    float EmitterToListenerAngle;
    float EmitterToListenerDistance;
    float EmitterVelocityComponent;
    float ListenerVelocityComponent;
};
struct X3DAUDIO_EMITTER {
    X3DAUDIO_CONE* pCone;
    X3DAUDIO_VECTOR OrientFront;
    X3DAUDIO_VECTOR OrientTop;
    X3DAUDIO_VECTOR Position;
    X3DAUDIO_VECTOR Velocity;
    float InnerRadius;
    float InnerRadiusAngle;
    uint32_t ChannelCount;
    float ChannelRadius;
    float* pChannelAzimuths;
    X3DAUDIO_DISTANCE_CURVE* pVolumeCurve;
    X3DAUDIO_DISTANCE_CURVE* pLFECurve;
    X3DAUDIO_DISTANCE_CURVE* pLPFDirectCurve;
    X3DAUDIO_DISTANCE_CURVE* pLPFReverbCurve;
    X3DAUDIO_DISTANCE_CURVE* pReverbCurve;
    float CurveDistanceScaler;
    float DopplerScaler;
};
#pragma pack(pop)

extern float BSXAudio2GameSound_EmitterAzimuths[];

class BSGameSound {
public:
    BSGameSound(const BSResource::ID& arFile);
    virtual ~BSGameSound();
    virtual void V01();
    char pad[0xc8 - 8];
};

struct IXAudio2VoiceCallback { virtual void OnVoiceProcessingPassStart(uint32_t); };
struct BSXAudio2StreamEvent;
template <class T> struct BSTEventSink { virtual ~BSTEventSink(); };
struct IXAudio2SourceVoice;
struct BSXAudio2StreamState;
template <class T> struct BSTSmartPointer {
    BSTSmartPointer() : pPointer(0) {}
    T* pPointer;
};

class BSXAudio2GameSound : public BSGameSound, public IXAudio2VoiceCallback, public BSTEventSink<BSXAudio2StreamEvent> {
public:
    BSXAudio2GameSound(const BSResource::ID& arFile);
    virtual ~BSXAudio2GameSound();
    virtual void V01();
    virtual void OnVoiceProcessingPassStart(uint32_t);

    X3DAUDIO_DISTANCE_CURVE Curve;
    X3DAUDIO_DISTANCE_CURVE_POINT pCurvePointsA[12];
    X3DAUDIO_DSP_SETTINGS DSPSettings;
    X3DAUDIO_EMITTER Emitter;
    X3DAUDIO_CONE Cone;
    IXAudio2SourceVoice* pSourceVoice;
    BSTSmartPointer<BSXAudio2StreamState> spStreamState;
    uint64_t uiLastPositionUpdate;
    int iNetSamplesAtStart;
    int iSeekSampleOffset;
    uint32_t uiPacketsSubmitted;
    uint16_t usPacketsInQueue;
};

BSXAudio2GameSound::BSXAudio2GameSound(const BSResource::ID& arFile)
    : BSGameSound(arFile), pSourceVoice(0), uiLastPositionUpdate(0), iNetSamplesAtStart(0),
      iSeekSampleOffset(-1), uiPacketsSubmitted(0), usPacketsInQueue(0) {
    MemoryContextScope scope(0x2f);
    Curve.PointCount = 2;
    Curve.pPoints = pCurvePointsA;
    Curve.pPoints[0].Distance = 0.0f;
    Curve.pPoints[0].DSPSetting = 1.0f;
    Curve.pPoints[1].Distance = 1.0f;
    Curve.pPoints[1].DSPSetting = 0.0f;
    memset(&Emitter, 0, sizeof(Emitter));
    Emitter.pVolumeCurve = &Curve;
    Emitter.pLFECurve = 0;
    Emitter.pLPFDirectCurve = 0;
    Emitter.pLPFReverbCurve = 0;
    Emitter.pReverbCurve = 0;
    Emitter.CurveDistanceScaler = 1.0f;
    Emitter.DopplerScaler = 1.0f;
    Emitter.OrientFront.x = 0.0f;
    Emitter.OrientFront.y = 0.0f;
    Emitter.OrientFront.z = 1.0f;
    Emitter.OrientTop.x = 0.0f;
    Emitter.OrientTop.y = 1.0f;
    Emitter.OrientTop.z = 0.0f;
    Emitter.Position.x = 0.0f;
    Emitter.Position.y = 0.0f;
    Emitter.Position.z = 0.0f;
    Emitter.Velocity.x = 0.0f;
    Emitter.Velocity.y = 0.0f;
    Emitter.Velocity.z = 0.0f;
    Emitter.pChannelAzimuths = BSXAudio2GameSound_EmitterAzimuths;
    memset(&Cone, 0, sizeof(Cone));
    Emitter.pCone = &Cone;
    Emitter.pCone->InnerVolume = 1.0f;
    Emitter.pCone->OuterVolume = 1.0f;
    Emitter.pCone->InnerLPF = 1.0f;
    Emitter.pCone->OuterLPF = 1.0f;
    Emitter.pCone->InnerReverb = 1.0f;
    Emitter.pCone->OuterReverb = 1.0f;
    Emitter.InnerRadius = 69.99f;
    Emitter.InnerRadiusAngle = 0.785398163f;
    Emitter.ChannelCount = 1;
    Emitter.ChannelRadius = 0.0f;
    memset(&DSPSettings, 0, sizeof(DSPSettings));
}
}   // namespace ns_BSXAudio2GameSound_ctor

// @f4 0x141afb130
namespace ns_BSXAudio2GameSound_TestAsyncOpenReady {
bool BSXAudio2DataSrc_DoTestAsyncOpenReady(void* format);

struct Voice {
    char unk00[0x68];
    void* format;  // 68
};

// src: reasoned; true when the voice has a format and BSXAudio2DataSrc_DoTestAsyncOpenReady accepts it. Name unknown.
bool BSXAudio2GameSound_TestAsyncOpenReady(const Voice* voice)
{
    void* format = voice->format;
    return format && BSXAudio2DataSrc_DoTestAsyncOpenReady(format);
}
}   // namespace ns_BSXAudio2GameSound_TestAsyncOpenReady

// @f4 0x141afb160
namespace ns_BSXAudio2GameSound_FinishAsyncOpen {
// BSXAudio2GameSound, virtual function slot 8.  src: RTTI
struct BSXAudio2GameSound {
    void* vftable;                  // +0x00
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* soundSource;              // +0x68
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint32_t flags;                 // +0x98
    uint32_t unk9C;

    void FinishAsyncOpen();
};

extern __declspec(thread) int etMemContextS;   // thread slot at SECREL 0x9c0
bool BSXAudio2DataSrc_DoFinishAsyncOpen(void* sound);
void BSGameSound_OpenResult(BSXAudio2GameSound* self, int stopped);

struct TlsSave { int value; };

void BSXAudio2GameSound::FinishAsyncOpen() {
    TlsSave saved;
    saved.value = etMemContextS;
    etMemContextS = 0x2f;
    bool stopped = false;
    void* sound = soundSource;
    if (sound && BSXAudio2DataSrc_DoFinishAsyncOpen(sound)) {
        flags &= ~2u;
        stopped = true;
    }
    BSGameSound_OpenResult(this, stopped);
    etMemContextS = saved.value;
}
}   // namespace ns_BSXAudio2GameSound_FinishAsyncOpen

// @f4 0x141afb550
namespace ns_BSXAudio2GameSound_Copy {
// src: PC_PDB_2019 0x141afb550
// BSXAudio2GameSound::Copy(BSGameSound* apToCopy, bool abPlayable), BSAudio/XAudio2/BSXAudio2GameSound.cpp

extern __declspec(thread) int32_t etMemContextS;     // the thread's memory-context id (.tls+0x9c0)
extern float BSXAudio2GameSound_EmitterAzimuths[6];                       // BSXAudio2GameSound::EmitterAzimuths

void BSGameSound_Copy(void* apThis, void* apToCopy, bool abPlayable) throw();    // BSGameSound::Copy
void BSTSmartPointer_operator_assign_BSXAudio2GameSound(void* apThis, const void* apRhs) throw();                  // BSTSmartPointer<BSXAudio2StreamState>::operator=

struct MemoryContextScope {
    int32_t iPrevious;
    MemoryContextScope(int32_t aiContext) throw() {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() throw() {
        etMemContextS = iPrevious;
    }
};

struct AudioData {
    virtual void DeleteThis(uint32_t auiFlags);
    long iRefCount;
    uint32_t uiFlags;
};

template <class T> struct SmartPtr {
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    SmartPtr& operator=(const SmartPtr& arRhs) {
        T* pNew = arRhs.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew) {
                _InterlockedIncrement(&pNew->iRefCount);
            }
            pObject = pNew;
            if (pOld) {
                if (_InterlockedDecrement(&pOld->iRefCount) == 0) {
                    pOld->DeleteThis(1);
                }
            }
        }
        return *this;
    }
};

class GameSound {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();

    uint8_t pad08[0x60];
    SmartPtr<AudioData> spAudioData;
    uint8_t pad70[0x28];
    uint32_t uiFlags;
    uint8_t pad9c[0x2c];
    void* pVoiceCallbackVtbl;
    void* pStreamEventSinkVtbl;
    X3DAUDIO_DISTANCE_CURVE Curve;
    X3DAUDIO_DISTANCE_CURVE_POINT pCurvePointsA[12];
    X3DAUDIO_DSP_SETTINGS DSPSettings;
    X3DAUDIO_EMITTER Emitter;
    X3DAUDIO_CONE Cone;
    void* pSourceVoice;
    void* spStreamState;
    uint64_t uiLastPositionUpdate;
    int32_t iNetSamplesAtStart;
    int32_t iSeekSampleOffset;
    uint32_t uiPacketsSubmitted;
    uint16_t usPacketsInQueue;

    void SetFlag(uint32_t auiFlag, bool abSet) { uiFlags = abSet ? (uiFlags | auiFlag) : (uiFlags & ~auiFlag); }

    void BSXAudio2GameSound_Copy(GameSound* apToCopy, bool abPlayable) throw();
};

void GameSound::BSXAudio2GameSound_Copy(GameSound* apToCopy, bool abPlayable) throw()
{
    MemoryContextScope scope(0x2f);

    BSGameSound_Copy(this, apToCopy, true);

    pSourceVoice = 0;

    Curve.PointCount = apToCopy->Curve.PointCount;
    memcpy_s(Curve.pPoints, Curve.PointCount * sizeof(X3DAUDIO_DISTANCE_CURVE_POINT), apToCopy->Curve.pPoints,
             Curve.PointCount * sizeof(X3DAUDIO_DISTANCE_CURVE_POINT));
    Emitter.pVolumeCurve = &Curve;

    Emitter.CurveDistanceScaler = apToCopy->Emitter.CurveDistanceScaler;
    Emitter.DopplerScaler = apToCopy->Emitter.DopplerScaler;
    Emitter.InnerRadius = apToCopy->Emitter.InnerRadius;
    Emitter.InnerRadiusAngle = apToCopy->Emitter.InnerRadiusAngle;
    Emitter.ChannelCount = apToCopy->Emitter.ChannelCount;
    Emitter.ChannelRadius = apToCopy->Emitter.ChannelRadius;
    Emitter.pChannelAzimuths = BSXAudio2GameSound_EmitterAzimuths;

    DSPSettings = apToCopy->DSPSettings;
    DSPSettings.pMatrixCoefficients = 0;

    spAudioData = apToCopy->spAudioData;

    if (spAudioData && (spAudioData->uiFlags & 0x3000000) != 0) {
        usPacketsInQueue = 0;
        if (abPlayable) {
            BSTSmartPointer_operator_assign_BSXAudio2GameSound(&spStreamState, &apToCopy->spStreamState);
            vf10();
            vf12();
            SetFlag(0x400, !abPlayable);
            SetFlag(0x800, !abPlayable);
            uiFlags &= ~0x100u;
        }
        uiFlags |= 0xc;
    }
}
}   // namespace ns_BSXAudio2GameSound_Copy

// @f4 0x141afbb60
namespace ns_BSXAudio2GameSound_Update {
class BSXAudio2DataSrc {
public:
    char sourceState[0xc];
    enum Flag { kKeepVoiceRunning = 25 };
    unsigned int flags;
};

class BSXAudio2StreamState {
public:
    void Update();
    unsigned int GetActivePacketCount() const;

    char streamState[0x95];
    int8_t pendingReadPacket;
};

// XAudio2 2.7 predates the Flags parameter added to GetState in 2.8.
struct IXAudio2SourceVoice27 : IXAudio2Voice {
    virtual HRESULT Start(UINT32 flags, UINT32 operationSet) = 0;
    virtual HRESULT Stop(UINT32 flags, UINT32 operationSet) = 0;
    virtual HRESULT SubmitSourceBuffer(const XAUDIO2_BUFFER* buffer, const XAUDIO2_BUFFER_WMA* wma) = 0;
    virtual HRESULT FlushSourceBuffers() = 0;
    virtual HRESULT Discontinuity() = 0;
    virtual HRESULT ExitLoop(UINT32 operationSet) = 0;
    virtual void GetState(XAUDIO2_VOICE_STATE* state) = 0;
};

class BSGameSound {
public:
    virtual void OutputModelChangedImpl();
    virtual ~BSGameSound();
    virtual bool HasCachedPlaybackSample() const;
    virtual uint32_t GetCurrentPlaybackMilliseconds() const;
    virtual bool HasHigherPriority(const BSGameSound& other) const;
    virtual bool Open();
    virtual bool StartAsyncOpen();
    virtual bool IsAsyncOpenReady();
    virtual bool FinishAsyncOpen();
    virtual bool HandleExternalOpen();
    virtual bool Prepare();
    virtual void Copy(BSGameSound* source, bool clone);
    virtual void UpdateEmitterPosition();
    virtual bool Update();
    virtual void UpdateFrequency();

protected:
    char soundState[0x60];
    BSXAudio2DataSrc* dataSource;
    char emitterState[0x28];
    enum PlaybackFlag {
        kPlaying = 7,
        kResumeFromCursor = 9,
        kPastLoopEnd = 12,
        kHasStreamBuffers = 17,
        kPumpsStreamBuffers = 18
    };

    unsigned int playbackFlags;
    char playbackState[0x220 - 0x9c];
};

class BSXAudio2GameSound : public BSGameSound {
public:
    bool Update() override;

private:
    IXAudio2SourceVoice27* voice;
    BSXAudio2StreamState* stream;
    uint64_t lastVoiceUpdate;
    int32_t samplesPlayedOffset;
    int32_t cachedPlaybackSample;
    uint32_t seekSample;
    uint16_t buffersQueued;
};

// src: PC_PDB_2019 0x141afbb60
bool BSXAudio2GameSound::Update()
{
    const uint64_t now = GetTickCount64();
    if (now - lastVoiceUpdate >= 66) {
        lastVoiceUpdate = now;
        UpdateEmitterPosition();
        XAUDIO2_VOICE_STATE state;
        voice->GetState(&state);
        buffersQueued = static_cast<uint16_t>(state.BuffersQueued);
        if (dataSource && !static_cast<bool>((dataSource->flags >> BSXAudio2DataSrc::kKeepVoiceRunning) & 1) &&
            (static_cast<uint8_t>((playbackFlags >> kPlaying) & 1) ||
             static_cast<uint8_t>((playbackFlags >> kResumeFromCursor) & 1)) &&
            uint16_t() == buffersQueued) {
            const bool hasQueuedBuffers = buffersQueued != uint16_t();
            playbackFlags =
                hasQueuedBuffers ? playbackFlags | (1u << kPlaying) : playbackFlags & ~(1u << kPlaying);
            cachedPlaybackSample = -1;
            samplesPlayedOffset = int32_t();
            playbackFlags &= ~(1u << kResumeFromCursor);
            playbackFlags &= ~(1u << kPastLoopEnd);
        }
    }

    if (stream) {
        if (static_cast<uint8_t>((playbackFlags >> kPumpsStreamBuffers) & 1))
            stream->Update();

        const bool pending =
            (static_cast<uint8_t>((playbackFlags >> kPumpsStreamBuffers) & 1) &&
             (stream->GetActivePacketCount() || stream->pendingReadPacket >= 0)) ||
            buffersQueued > 0;
        playbackFlags = pending ? playbackFlags | (1u << kHasStreamBuffers) : playbackFlags & ~(1u << kHasStreamBuffers);
    }
    return BSGameSound::Update();
}
}   // namespace ns_BSXAudio2GameSound_Update

// @f4 0x141afbd30
namespace ns_BSXAudio2GameSound_Seek {
unsigned int BSXAudio2DataSrc_MillisecondsToSamples(void* format);
void BSXAudio2GameSound_SeekInSamples(void* voice, unsigned int value);

struct Voice {
    char unk000[0x68];
    void* format;      // 68
    char unk070[0x1b0];
    void* source;      // 220
};

// src: reasoned; with a source, BSXAudio2GameSound_SeekInSamples with BSXAudio2DataSrc_MillisecondsToSamples of the format. Name unknown.
void BSXAudio2GameSound_Seek(Voice* voice)
{
    if (voice->source) {
        BSXAudio2GameSound_SeekInSamples(voice, BSXAudio2DataSrc_MillisecondsToSamples(voice->format));
    }
}
}   // namespace ns_BSXAudio2GameSound_Seek

// @f4 0x141afbd70
namespace ns_BSXAudio2GameSound_SeekInSamples {
inline uint32_t MinimumUnsignedInt(uint32_t left, uint32_t right) {
    return left < right ? left : right;
}

class BSAudioManager {
public:
    void SignalSeekComplete(uint32_t soundID);
};

extern "C" BSAudioManager* BSAudioManager_QInstance();

class BSXAudio2DataSrc {
public:
    void GetLoopPoints(uint32_t& start, uint32_t& end) const;
    uint32_t GetTotalSamples() const;
    uint32_t GetDataOffsetForSample(uint32_t sample) const;
    void AlignForFormat(uint32_t& sample, bool roundUp) const;
};

class BSXAudio2StreamState {
public:
    enum LoopSection : uint8_t { kBeforeLoop, kInLoop, kAfterLoop };

    void Seek(uint32_t offset);

    char streamState[0x94];
    LoopSection loopSection;
};

class BSGameSound {
public:
    virtual ~BSGameSound();

protected:
    char soundState[0x60];
    BSXAudio2DataSrc* dataSource;
    char emitterState[0x20];
    uint32_t soundID;
    struct {
        uint32_t : 11;
        uint32_t loopRegion : 1;
        uint32_t loopWithTail : 1;
        uint32_t alternateLoop : 1;
    } soundFlags;
    enum PlaybackFlag { kPastLoopEnd = 1 << 12 };
    uint32_t playbackFlags;
    char playbackState[0x220 - 0x9c];
};

class BSXAudio2GameSound : public BSGameSound {
public:
    void SeekInSamples(uint32_t sample);

private:
    void InitialSubmit();
    HRESULT StartXAudio2Voice(uint32_t sample);

    IXAudio2SourceVoice* voice;
    BSXAudio2StreamState* stream;
    char voiceState[0xc];
    uint32_t seekSample;
};

// src: PC_PDB_2019 0x141afbd70
void BSXAudio2GameSound::SeekInSamples(uint32_t sample) {
    if (!voice)
        return;

    sample = MinimumUnsignedInt(sample, dataSource->GetTotalSamples() - 1);
    dataSource->AlignForFormat(sample, false);
    seekSample = sample;

    if (soundFlags.alternateLoop || soundFlags.loopWithTail) {
        uint32_t loopStart = 0;
        uint32_t loopEnd = 0;
        dataSource->GetLoopPoints(loopStart, loopEnd);
        playbackFlags = sample >= loopEnd ? playbackFlags | kPastLoopEnd
                                          : playbackFlags & ~static_cast<uint32_t>(kPastLoopEnd);
    }

    if (stream) {
        if (soundFlags.loopRegion || soundFlags.alternateLoop || soundFlags.loopWithTail) {
            uint32_t loopStart;
            uint32_t loopEnd;
            dataSource->GetLoopPoints(loopStart, loopEnd);
            if (sample < loopStart)
                stream->loopSection = BSXAudio2StreamState::kBeforeLoop;
            else if (sample < loopEnd)
                stream->loopSection = BSXAudio2StreamState::kInLoop;
            else
                stream->loopSection = BSXAudio2StreamState::kAfterLoop;
        }
        stream->Seek(dataSource->GetDataOffsetForSample(sample));
        voice->FlushSourceBuffers();
        return;
    }

    if (FAILED(voice->Stop()) || FAILED(voice->FlushSourceBuffers()))
        return;

    InitialSubmit();
    StartXAudio2Voice(sample);
    BSAudioManager_QInstance()->SignalSeekComplete(soundID);
}
}   // namespace ns_BSXAudio2GameSound_SeekInSamples

// @f4 0x141afbf10
namespace ns_BSXAudio2GameSound_WaitForSyncedSeek {
class Source {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
};

class Voice {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    char unk008[0x218];
    Source* source;  // 220
};

// src: reasoned; vtable slot 19, then slot 22 of the source when there is one. Name unknown.
void BSXAudio2GameSound_WaitForSyncedSeek(Voice* voice)
{
    voice->Slot19();
    Source* source = voice->source;
    if (source) {
        source->Slot22();
    }
}
}   // namespace ns_BSXAudio2GameSound_WaitForSyncedSeek

// @f4 0x141afbf50
namespace ns_BSXAudio2GameSound_SeekForClone {
class BSXAudio2DataSrc {
public:
    uint32_t GetTotalSamples() const;
    void GetLoopPoints(uint32_t& start, uint32_t& end) const;
};

class BSGameSound {
public:
    virtual ~BSGameSound();
    virtual void SeekForClone(const BSGameSound& source);

protected:
    enum PlaybackFlag { kPlaying = 7, kResumeFromCursor = 9 };

    bool UsesLoopPoints() const {
        return formatFlags.loopRegion || formatFlags.alternateLoop || formatFlags.loopWithTail;
    }

    char soundState[0x60];
    BSXAudio2DataSrc* dataSource;
    char emitterState[0x24];
    struct {
        uint32_t : 11;
        uint32_t loopRegion : 1;
        uint32_t loopWithTail : 1;
        uint32_t alternateLoop : 1;
    } formatFlags;
    uint32_t playbackFlags;
};

class BSXAudio2GameSound : public BSGameSound {
public:
    virtual void SeekForClone(const BSGameSound& source);

    uint32_t GetCurrentPlaybackSamples() const;
    void SeekInSamples(uint32_t sample);
};

// src: PC_PDB_2019 0x141afbf50
void BSXAudio2GameSound::SeekForClone(const BSGameSound& source) {
    const BSXAudio2GameSound& original = static_cast<const BSXAudio2GameSound&>(source);
    const uint32_t originalSample = original.GetCurrentPlaybackSamples();
    uint32_t sample = originalSample;
    if (!originalSample && static_cast<uint8_t>((playbackFlags >> kPlaying) & 1) &&
        !static_cast<uint8_t>((playbackFlags >> kResumeFromCursor) & 1)) {
        sample = dataSource->GetTotalSamples();
    } else if (original.UsesLoopPoints() && UsesLoopPoints() && original.dataSource && dataSource) {
        uint32_t sourceStart = 0;
        uint32_t sourceEnd = 0;
        original.dataSource->GetLoopPoints(sourceStart, sourceEnd);
        uint32_t cloneStart = 0;
        uint32_t cloneEnd = 0;
        dataSource->GetLoopPoints(cloneStart, cloneEnd);

        if (originalSample >= sourceStart && originalSample < sourceEnd) {
            const uint32_t lastLoopSample = cloneEnd - 2;
            const uint32_t cloneLoopLength = cloneEnd - cloneStart;
            const float fraction = static_cast<float>(originalSample - sourceStart) / static_cast<float>(sourceEnd - sourceStart);
            const uint32_t remapped = cloneStart + static_cast<uint32_t>(fraction * static_cast<float>(cloneLoopLength));
            sample = remapped < lastLoopSample ? remapped : lastLoopSample;
        } else if (originalSample >= sourceEnd) {
            sample += cloneEnd - sourceEnd;
        }
    }
    SeekInSamples(sample);
}
}   // namespace ns_BSXAudio2GameSound_SeekForClone

// @f4 0x141afc0a0
namespace ns_BSXAudio2GameSound_IsSeeking {
bool BSXAudio2GameSound_IsSeeking(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x23c) != 0xffffffffu;
}
}   // namespace ns_BSXAudio2GameSound_IsSeeking

// @f4 0x141afc0c0
namespace ns_BSXAudio2GameSound_GetCurrentPlaybackSamples {
// src: PC_PDB_2019 0x141afc0c0
// Computes the current playback sample position of an XAudio2 game sound, wrapping for looping sounds.


struct XAUDIO2_VOICE_STATE
{
    void* pCurrentBufferContext;
    uint32_t BuffersQueued;
    uint8_t SamplesPlayedBytes[8];
    uint32_t pad14;

    uint64_t GetSamplesPlayed() const
    {
        uint64_t value;
        memcpy(&value, SamplesPlayedBytes, sizeof(value));
        return value;
    }
};

class IXAudio2SourceVoice
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18();
    virtual void GetState(XAUDIO2_VOICE_STATE* pVoiceState);
};

class BSXAudio2DataSrc
{
public:
    unsigned int GetTotalSamples() const;
};

extern void BSXAudio2DataSrc_GetLoopPoints(BSXAudio2DataSrc* apSrc, unsigned int& auiLoopStart, unsigned int& auiLoopEnd);

struct SoundFlags
{
    uint32_t lowBits : 11;
    uint32_t bLooping : 1;
    uint32_t bEnvelopeLoop : 1;
    uint32_t bRegionLoop : 1;
    uint32_t highBits : 18;
};

class BSXAudio2GameSound
{
public:
    uint8_t pad000[0x68];
    BSXAudio2DataSrc* pDataSrc;
    uint8_t pad070[0x24];
    SoundFlags kFlags;
    uint32_t uiStateFlags;
    uint8_t pad09c[0x184];
    IXAudio2SourceVoice* pSourceVoice;
    uint8_t pad228[0x10];
    int iNetSamplesAtStart;
    int iSeekSampleOffset;

    unsigned int GetCurrentPlaybackSamples() const;
};

unsigned int BSXAudio2GameSound::GetCurrentPlaybackSamples() const
{
    uint64_t uiSamples = 0;
    if (iSeekSampleOffset != -1)
    {
        uiSamples = iSeekSampleOffset;
    }
    else if (pSourceVoice)
    {
        XAUDIO2_VOICE_STATE state;
        pSourceVoice->GetState(&state);
        uiSamples = state.GetSamplesPlayed() - iNetSamplesAtStart;
        if (kFlags.bRegionLoop || kFlags.bEnvelopeLoop)
        {
            if ((static_cast<uint8_t>(uiStateFlags >> 12) & 1) == 0)
            {
                unsigned int uiloopStart;
                unsigned int uiloopEnd;
                BSXAudio2DataSrc_GetLoopPoints(pDataSrc, uiloopStart, uiloopEnd);
                if (uiSamples > uiloopEnd)
                {
                    uiSamples = uiloopStart + (uiSamples - uiloopStart) % (uiloopEnd - uiloopStart);
                }
            }
        }
        else if (kFlags.bLooping)
        {
            uiSamples %= pDataSrc->GetTotalSamples();
        }
    }
    return static_cast<unsigned int>(uiSamples);
}
}   // namespace ns_BSXAudio2GameSound_GetCurrentPlaybackSamples

// @f4 0x141afc1b0
namespace ns_BSXAudio2GameSound_GetCurrentPlaybackPosition {
unsigned int BSXAudio2GameSound_GetCurrentPlaybackSamples(void* voice);
unsigned int BSXAudio2DataSrc_SamplesToMilliseconds(void* format, unsigned int samples);

struct Voice {
    char unk000[0x68];
    void* format;      // 68
    char unk070[0x1b0];
    void* source;      // 220
};

// src: reasoned; BSXAudio2GameSound_GetCurrentPlaybackSamples's value converted through the format (BSXAudio2DataSrc_SamplesToMilliseconds), or 0 without a source. Name unknown.
unsigned int BSXAudio2GameSound_GetCurrentPlaybackPosition(Voice* voice)
{
    if (voice->source) {
        void* format = voice->format;
        return BSXAudio2DataSrc_SamplesToMilliseconds(format, BSXAudio2GameSound_GetCurrentPlaybackSamples(voice));
    }
    return 0;
}
}   // namespace ns_BSXAudio2GameSound_GetCurrentPlaybackPosition

// @f4 0x141afc1f0
namespace ns_BSXAudio2GameSound_ProcessEvent {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The data source of a streamed sound.  src: PC_PDB_2019 (BSXAudio2DataSrc)
class BSXAudio2DataSrc {
public:
    // One packet of streamed sound data.  src: PC_PDB_2019 (BSXAudio2DataSrc::StreamPacket)
    struct StreamPacket {
        uint32_t uiRefCount;
        uint32_t uiPlaybackBufferUtilization;
        uint32_t uiDataOffset;
        uint32_t uiFlags;
    };
};

// Sent by the stream thread about a packet.  src: PC_PDB_2019 (BSXAudio2StreamEvent)
struct BSXAudio2StreamEvent {
    // The real value names are not known.
    enum EventType {
        EVENT_TYPE_1 = 1,
        EVENT_TYPE_2 = 2
    };

    BSXAudio2DataSrc::StreamPacket& rPacket;
    EventType eType;
};

// The stream state of a streamed sound.  src: PC_PDB_2019 (BSXAudio2StreamState)
class BSXAudio2StreamState {
public:
    uint32_t GetActivePacketCount() const;  // src: PC_PDB_2019 0x141af7460
};

// An intrusive smart pointer.  src: PC_PDB_2019 (BSTSmartPointer<BSXAudio2StreamState, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

// A playing sound.  src: PC_PDB_2019 (BSGameSound, 200 bytes)
class BSGameSound {
public:
    virtual ~BSGameSound();

    // BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA, not modelled yet.
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t File;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* spSource;
    const void* pCategory;
    const void* pOutputModel;
    const void* pEffectChain;
    uint64_t uiLastPositionSetTime;
    uint32_t uiSoundID;
    uint32_t uiSoundTypeFlags;
    uint32_t uiStateFlags;
    uint32_t uiSourceID;
    uint32_t uiAlternateID;
    float fCurrentVolume;
    float fDistanceToListener;
    float fInitialFrequencyMult;
    float fCurrentFreqModifier;
    uint16_t usStaticAttenuation;
    uint16_t usSystemAttenuation;
    uint16_t usDistanceAttenuation;
    uint16_t usFaderAttenuation;
    uint8_t ucFreqBase;
    uint8_t ucFreqVariance;
    uint8_t ucPriority;
    uint8_t ucMaxDistCoeff;
    uint8_t ucReverbIndex;
};

// The XAudio2 voice callback interface.  src: PC_PDB_2019 (IXAudio2VoiceCallback)
class IXAudio2VoiceCallback {
public:
    virtual void OnVoiceProcessingPassStart(uint32_t bytesRequired);
};

// A sound played through XAudio2.  src: PC_PDB_2019 (BSXAudio2GameSound, 584 bytes)
class BSXAudio2GameSound : public BSGameSound, public IXAudio2VoiceCallback, public BSTEventSink<BSXAudio2StreamEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const BSXAudio2StreamEvent& arEvent, BSTEventSource<BSXAudio2StreamEvent>*);

private:
    void SubmitStreamPacket(BSXAudio2DataSrc::StreamPacket& rPacket);  // src: PC_PDB_2019 0x141afc730

public:
    // The X3DAudio curve, DSP settings, emitter and cone (packed structures) are not modelled yet.
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    void* pSourceVoice;
    BSTSmartPointer<BSXAudio2StreamState> spStreamState;
    uint64_t uiLastPositionUpdate;
    int iNetSamplesAtStart;
    int iSeekSampleOffset;
    uint32_t uiPacketsSubmitted;
    uint16_t usPacketsInQueue;
};

// src: PC_PDB_2019 0x141afc1f0
BSEventNotifyControl BSXAudio2GameSound::ProcessEvent(const BSXAudio2StreamEvent& arEvent, BSTEventSource<BSXAudio2StreamEvent>*)
{
    BSEventNotifyControl result = BSEventNotify_Continue;
    switch (arEvent.eType) {
    case BSXAudio2StreamEvent::EVENT_TYPE_1:
        if (iSeekSampleOffset != -1) {
            result = BSEventNotify_Stop;
        }
        SubmitStreamPacket(arEvent.rPacket);
        break;
    case BSXAudio2StreamEvent::EVENT_TYPE_2:
        if (arEvent.rPacket.uiFlags & 1) {
            uiStateFlags &= ~0x1080u;
        } else {
            spStreamState->GetActivePacketCount();
        }
        break;
    }
    return result;
}
}   // namespace ns_BSXAudio2GameSound_ProcessEvent

// @f4 0x141afc4f0
namespace ns_BSXAudio2GameSound_ClearDefaultOutputMatrices {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned __int64 pDefaultMonoOutputMatrix;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 pDefaultStereoOutputMatrix;
void MemoryManager_UpdateInitState(void*, void*);

void BSXAudio2GameSound_ClearDefaultOutputMatrices()
{
	unsigned __int64 v0 = pDefaultMonoOutputMatrix;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	unsigned __int64 v1 = pDefaultStereoOutputMatrix;
	pDefaultMonoOutputMatrix = 0;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v1, false);
	pDefaultStereoOutputMatrix = 0;
}
}   // namespace ns_BSXAudio2GameSound_ClearDefaultOutputMatrices

// @f4 0x141afca80
namespace ns_BSXAudio2GameSound_PlayImpl {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x94];
    int m94;
    unsigned int m98;
    uint8_t pad9c[0x184];
    void* m220;
    Object2* m228;
    uint8_t pad230[0x14];
    unsigned short m244;
};

struct Object2
{
    uint8_t pad0[0x97];
    unsigned char m97;
};

void BSXAudio2GameSound_SeekInSamples(Object*, unsigned int);
unsigned int BSXAudio2GameSound_GetCurrentPlaybackSamples(Object*);
void BSXAudio2GameSound_InitialSubmit(Object*);
int BSXAudio2GameSound_StartXAudio2Voice(Object*, unsigned int);

void BSXAudio2GameSound_PlayImpl(Object* apArg1)
{
    unsigned int flags;
    unsigned int flags2;
    unsigned int sample;
    Object2* stream;

    if (apArg1->m220 == 0)
        return;

    flags = apArg1->m98;
    if (((uint8_t)(flags >> 10) & 1) != 0)
        return;

    if (((apArg1->m94 & 0x2000) != 0 || (apArg1->m94 & 0x1000) != 0) &&
        ((uint8_t)(flags >> 12) & 1) != 0 &&
        ((uint8_t)(flags >> 9) & 1) == 0)
    {
        (&apArg1->m98)[0] = flags & ~0x1000u;
        BSXAudio2GameSound_SeekInSamples(apArg1, 0);
        return;
    }

    if (((uint8_t)(flags >> 7) & 1) != 0)
        return;

    if (apArg1->m244 == 0)
        BSXAudio2GameSound_InitialSubmit(apArg1);

    if (((uint8_t)(apArg1->m98 >> 9) & 1) != 0)
        sample = BSXAudio2GameSound_GetCurrentPlaybackSamples(apArg1);
    else
        sample = 0;

    if (BSXAudio2GameSound_StartXAudio2Voice(apArg1, sample) < 0)
        return;

    flags2 = apArg1->m98;
    stream = apArg1->m228;
    flags2 |= 0x80u;
    (&apArg1->m98)[0] = flags2;
    flags2 &= ~0x200u;
    (&apArg1->m98)[0] = flags2;

    if (stream == 0)
        return;

    if (((uint8_t)(flags2 >> 18) & 1) == 0)
        return;

    stream->m97 = 0;
}
}   // namespace ns_BSXAudio2GameSound_PlayImpl

// @f4 0x141afcb70
namespace ns_BSXAudio2GameSound_PauseImpl {
// The source voice a game sound drives.  // src: PDB 1.10.155
class IXAudio2SourceVoice
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0a();
    virtual void Slot0b();
    virtual void Slot0c();
    virtual void Slot0d();
    virtual void Slot0e();
    virtual void Slot0f();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual int Stop(unsigned int flags, unsigned int operationSet);
};

// State bits of a game sound.  // src: PDB 1.10.155
enum SOUND_STATE_FLAG : unsigned int
{
    GSF_PLAYING = 0x80,
    GSF_PAUSED = 0x200,
    GSF_DECAY = 0x1000
};

struct SOUND_STATE_BITS
{
    unsigned int opening : 1;       // GSF_OPENING
    unsigned int asyncOpening : 1;  // GSF_ASYNC_OPENING
    unsigned int opened : 1;        // GSF_OPENED
    unsigned int valid : 1;         // GSF_VALID
    unsigned int prepared : 1;      // GSF_PREPARED
    unsigned int positionSet : 1;   // GSF_POSITION_SET
    unsigned int beamPointSet : 1;  // GSF_BEAM_POINT_SET
    unsigned int playing : 1;       // GSF_PLAYING
    unsigned int hasPlayed : 1;     // GSF_HAS_PLAYED
    unsigned int paused : 1;        // GSF_PAUSED
    unsigned int finished : 1;      // GSF_FINISHED
    unsigned int fading : 1;        // GSF_FADING
    unsigned int decay : 1;         // GSF_DECAY
    unsigned int unused : 19;
};

union SOUND_STATE
{
    unsigned int uiStateFlags;
    SOUND_STATE_BITS bits;
};

class BSXAudio2GameSound
{
public:
    void PauseImpl();

private:
    unsigned char pad00[0x98];
    SOUND_STATE state;
    unsigned char pad9c[0x220 - 0x9c];
    IXAudio2SourceVoice* pSourceVoice;
};

// Pauses the source voice and marks the sound paused.  // src: PDB 1.10.155
void BSXAudio2GameSound::PauseImpl()
{
    IXAudio2SourceVoice* voice = this->pSourceVoice;
    if (voice != nullptr)
    {
        unsigned int state = this->state.uiStateFlags;
        if (((unsigned char)(state >> 12) & 1) == 0 &&
            ((unsigned char)(state >> 9) & 1) == 0 &&
            voice->Stop(0, 0) >= 0)
        {
            unsigned int newState = this->state.uiStateFlags;
            newState |= GSF_PAUSED;
            this->state.uiStateFlags = newState;
            newState &= ~GSF_PLAYING;
            this->state.uiStateFlags = newState;
        }
    }
}
}   // namespace ns_BSXAudio2GameSound_PauseImpl

// @f4 0x141afcbd0
namespace ns_BSXAudio2GameSound_StopImpl {
// The game uses XAudio2 2.7, whose GetState takes no flags argument.
struct IXAudio2SourceVoice27 : IXAudio2Voice {
    virtual HRESULT Start(UINT32 flags = 0, UINT32 operationSet = 0) = 0;
    virtual HRESULT Stop(UINT32 flags = 0, UINT32 operationSet = 0) = 0;
    virtual HRESULT SubmitSourceBuffer(const XAUDIO2_BUFFER* buffer, const XAUDIO2_BUFFER_WMA* wmaBuffer) = 0;
    virtual HRESULT FlushSourceBuffers() = 0;
    virtual HRESULT Discontinuity() = 0;
    virtual HRESULT ExitLoop(UINT32 operationSet = 0) = 0;
    virtual void GetState(XAUDIO2_VOICE_STATE* state) = 0;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class Ranged {
public:
    void GetRange(uint32_t& begin, uint32_t& end);
};

class BSXAudio2DataSrc : public Ranged {
public:
    uint32_t GetTotalSamples() const;

    unsigned char header[0x60];
    BSTArray<uint32_t> seekTable;
};

class BSXAudio2StreamState {
public:
    unsigned char streamData[0x94];
    uint8_t loopExitRequest;
    uint8_t streamStatus;
    bool paused;
    bool stopped;
};

class BSGameSound {
protected:
    static uint32_t CalcEnvFastSeekSample(uint32_t current, uint32_t total, uint32_t loopBegin, uint32_t loopEnd,
                                         const BSTArray<uint32_t>& seekTable, const char* path);

    virtual ~BSGameSound();
    unsigned char soundData[0x60];
    BSXAudio2DataSrc* dataSource;
    unsigned char outputData[0x24];
    enum SoundFlag {
        kEnvelopeLoop = 12,
        kLoop = 13
    };
    enum PlaybackFlag {
        kPlaying = 7,
        kPaused = 9,
        kLeavingLoop = 12,
        kStreaming = 18
    };
    uint32_t soundFlags;
    uint32_t playbackFlags;
};

class BSXAudio2GameSound : public BSGameSound {
public:
    uint32_t GetCurrentPlaybackSamples() const;
    void SeekInSamples(uint32_t sample);

private:
    virtual void StopImpl(bool immediate);
    unsigned char voiceData[0x180];
    IXAudio2SourceVoice27* voice;
    BSXAudio2StreamState* stream;
    unsigned char streamCounters[8];
    int32_t playbackSampleOffset;
};

// src: PC_PDB_2019 0x141afcbd0
void BSXAudio2GameSound::StopImpl(bool immediate)
{
    IXAudio2SourceVoice27* sourceVoice = voice;
    if (!sourceVoice) {
        return;
    }

    if (!immediate &&
        ((soundFlags & (1u << kLoop)) || (soundFlags & (1u << kEnvelopeLoop))) &&
        (static_cast<uint8_t>(playbackFlags >> kPlaying) & 1)) {
        if (static_cast<uint8_t>(playbackFlags >> kLeavingLoop) & 1) {
            return;
        }

        if (static_cast<uint8_t>(soundFlags >> kEnvelopeLoop) & 1) {
            uint32_t loopBegin;
            uint32_t loopEnd;
            dataSource->GetRange(loopBegin, loopEnd);
            uint32_t sample = loopEnd;
            if (dataSource->seekTable.size) {
                sample = CalcEnvFastSeekSample(GetCurrentPlaybackSamples(), dataSource->GetTotalSamples(), loopBegin,
                                               loopEnd, dataSource->seekTable, "");
            }
            SeekInSamples(sample);
        } else {
            XAUDIO2_VOICE_STATE state;
            sourceVoice->GetState(&state);
            playbackSampleOffset = static_cast<uint32_t>(state.SamplesPlayed) - GetCurrentPlaybackSamples();
        }

        uint32_t playback = playbackFlags | (1u << kLeavingLoop);
        playbackFlags = playback;
        BSXAudio2StreamState* streamState = stream;
        if (streamState && (static_cast<uint8_t>(playback >> kStreaming) & 1)) {
            streamState->loopExitRequest = 2;
        } else {
            voice->ExitLoop();
        }
    } else {
        BSXAudio2StreamState* streamState = stream;
        if (streamState && (static_cast<uint8_t>(playbackFlags >> kStreaming) & 1)) {
            streamState->paused = false;
            streamState->stopped = true;
        }
        const uint32_t playback = playbackFlags;
        if (((static_cast<uint8_t>(playback >> kPlaying) & 1) ||
             (static_cast<uint8_t>(playback >> kPaused) & 1)) &&
            SUCCEEDED(voice->Stop())) {
            voice->FlushSourceBuffers();
        }
        playbackFlags &= ~((1u << kPlaying) | (1u << kPaused));
    }
}
}   // namespace ns_BSXAudio2GameSound_StopImpl

// @f4 0x141afcd90
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSXAudio2GameSound_StartSyncedPlaybackImpl {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  struct iterator {
    T *pos;
    explicit iterator(T *p) : pos(p) {}
    T &operator*() const { return *pos; }
    bool operator!=(const iterator &rhs) const { return pos != rhs.pos; }
    iterator &operator++() {
      ++pos;
      return *this;
    }
  };
  iterator begin() { return iterator(empty() ? 0 : static_cast<T *>(data)); }
  iterator end() {
    return iterator(empty() ? 0 : static_cast<T *>(data) + size);
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
class BSXAudio2DataSrc {
public:
  struct StreamPacket {
    unsigned uiReferences, uiSize, uiOffset;
  };
  char resource[12];
  unsigned uiFlags;
  bool IsStreaming() const { return (uiFlags >> 25) & 1; }
  void AlignForFormat(unsigned &, bool) const throw();
  unsigned GetTotalSamples() const throw();
  unsigned GetDataOffsetForSample(unsigned) const throw();
  unsigned GetSampleIndexForDataOffset(unsigned) const throw();
};
struct BSXAudio2StreamEvent;
template <class T> struct BSTEventSink {
  virtual ~BSTEventSink();
};
struct IXAudio2VoiceCallback {
  virtual void OnVoiceProcessingPassStart(unsigned) = 0;
};
class BSXAudio2StreamState {
public:
  void GetActivePackets(BSScrapArray<BSXAudio2DataSrc::StreamPacket *> &) const
      throw();
};
extern void BSXAudio2StreamState_RegisterForStreamEvents(BSXAudio2StreamState *,
                          BSTEventSink<BSXAudio2StreamEvent> *) throw();
struct XAUDIO2_BUFFER;
struct XAUDIO2_BUFFER_WMA;
struct IXAudio2SourceVoice {
  virtual void GetVoiceDetails(void *) = 0;
  virtual long __stdcall SetOutputVoices(const void *) = 0;
  virtual long __stdcall SetEffectChain(const void *) = 0;
  virtual long __stdcall EnableEffect(unsigned, unsigned) = 0;
  virtual long __stdcall DisableEffect(unsigned, unsigned) = 0;
  virtual void __stdcall GetEffectState(unsigned, int *) = 0;
  virtual long __stdcall SetEffectParameters(unsigned, const void *, unsigned,
                                             unsigned) = 0;
  virtual long __stdcall GetEffectParameters(unsigned, void *, unsigned) = 0;
  virtual long __stdcall SetFilterParameters(const void *, unsigned) = 0;
  virtual void __stdcall GetFilterParameters(void *) = 0;
  virtual long __stdcall SetOutputFilterParameters(void *, const void *,
                                                   unsigned) = 0;
  virtual void __stdcall GetOutputFilterParameters(void *, void *) = 0;
  virtual long __stdcall SetVolume(float, unsigned) = 0;
  virtual void __stdcall GetVolume(float *) = 0;
  virtual long __stdcall SetChannelVolumes(unsigned, const float *,
                                           unsigned) = 0;
  virtual void __stdcall GetChannelVolumes(unsigned, float *) = 0;
  virtual long __stdcall SetOutputMatrix(void *, unsigned, unsigned,
                                         const float *, unsigned) = 0;
  virtual void __stdcall GetOutputMatrix(void *, unsigned, unsigned,
                                         float *) = 0;
  virtual void __stdcall DestroyVoice() = 0;
  virtual long __stdcall Start(unsigned, unsigned) = 0;
  virtual long __stdcall Stop(unsigned, unsigned) = 0;
  virtual long __stdcall
  SubmitSourceBuffer(const XAUDIO2_BUFFER *pBuffer,
                     const XAUDIO2_BUFFER_WMA *pBufferWMA) = 0;
  virtual long FlushSourceBuffers() = 0;
};

class BSGameSound {
public:
  virtual void OutputModelChangedImpl() throw();
  virtual ~BSGameSound() throw();
  virtual bool IsSeeking() const throw();
  virtual unsigned int GetCurrentPlaybackPosition() const throw();
  virtual bool PriorityTest(BSGameSound *) const throw();
  virtual bool SyncOpen() throw();
  virtual bool StartAsyncOpen() throw();
  virtual bool TestAsyncOpenReady() throw();
  virtual bool FinishAsyncOpen() throw();
  virtual bool HandleExternalOpen() throw();
  virtual bool Prepare() throw();
  virtual void Copy(BSGameSound *, bool) throw();
  virtual void UpdateEmitterPosition() throw();
  virtual bool Update() throw();
  virtual void DoApplyFrequency() throw();
  virtual void Seek(unsigned int) throw();
  virtual void WaitForSyncedSeek() throw();
  virtual void SeekForClone(BSGameSound const &) throw();
  virtual void PlayImpl() throw();
  virtual void PauseImpl() throw();
  virtual void StopImpl(bool) throw();
  virtual void StartSyncedPlaybackImpl(BSGameSound &) throw();
  virtual void StopSyncedPlaybackImpl(BSGameSound &) throw();
  virtual void SetVolumeImpl() throw();
  virtual void RecalcAttenuationCurveImpl() throw();
  virtual void DoApplyEffectChain() throw();
  char MonitorsA[0x28];
  char positionData[0x68 - 0x30];
  BSXAudio2DataSrc *spSource;
  char categoryData[0x94 - 0x70];
  unsigned uiSoundTypeFlags, uiStateFlags;
  char volumeData[0xc0 - 0x9c];
  unsigned char ucReverbIndex;
  bool OpenResult(bool) throw();
  bool HasTypeFlag(unsigned bit) const {
    return ((uiSoundTypeFlags >> bit) & 1) != 0;
  }
};
class BSXAudio2GameSound : public BSGameSound,
                           public IXAudio2VoiceCallback,
                           public BSTEventSink<BSXAudio2StreamEvent> {
  char spatialAudioData[0x220 - 0xd8];
  IXAudio2SourceVoice *pSourceVoice;
  BSXAudio2StreamState *spStreamState;
  unsigned __int64 uiLastPositionUpdate;
  int iNetSamplesAtStart, iSeekSampleOffset;
  virtual void StartSyncedPlaybackImpl(BSGameSound &) throw();

public:
  unsigned GetCurrentPlaybackSamples() const throw();

private:
  void SubmitStreamPacket(BSXAudio2DataSrc::StreamPacket &) throw();
  void InitialSubmit() throw();
  long StartXAudio2Voice(unsigned) throw();
  void SetState(unsigned bit, bool enabled) {
    const unsigned mask = 1u << bit;
    uiStateFlags = enabled ? uiStateFlags | mask : uiStateFlags & ~mask;
  }
  bool HasStateFlag(unsigned bit) const { return (uiStateFlags >> bit) & 1; }
};
// src: PC_PDB_2019 0x141afcd90
void BSXAudio2GameSound::StartSyncedPlaybackImpl(
    BSGameSound &arBossSound) throw() {
  unsigned uibossPlaybackSamples =
      static_cast<BSXAudio2GameSound &>(arBossSound)
          .GetCurrentPlaybackSamples();
  spSource->AlignForFormat(uibossPlaybackSamples, false);
  unsigned totalSamples = spSource->GetTotalSamples();
  if (totalSamples > 11000 && uibossPlaybackSamples < totalSamples - 11000) {
    iSeekSampleOffset = uibossPlaybackSamples;
    if (spSource->IsStreaming()) {
      bool submit = false;
      unsigned offset = spSource->GetDataOffsetForSample(uibossPlaybackSamples);
      BSScrapArray<BSXAudio2DataSrc::StreamPacket *> activePacketA;
      spStreamState->GetActivePackets(activePacketA);
      if (!activePacketA.empty() && offset < activePacketA[0]->uiOffset) {
        uibossPlaybackSamples =
            spSource->GetSampleIndexForDataOffset(activePacketA[0]->uiOffset);
        spSource->AlignForFormat(uibossPlaybackSamples, false);
        iSeekSampleOffset = uibossPlaybackSamples;
        offset = spSource->GetDataOffsetForSample(uibossPlaybackSamples);
        submit = true;
      }
      for (auto packet : activePacketA) {
        submit = submit || (offset >= packet->uiOffset &&
                            offset < packet->uiOffset + packet->uiSize);
        if (submit)
          SubmitStreamPacket(*packet);
      }
      BSXAudio2StreamState_RegisterForStreamEvents(spStreamState, this);
    } else {
      if (HasStateFlag(7) || HasStateFlag(9)) {
        pSourceVoice->Stop(0, 0);
        pSourceVoice->FlushSourceBuffers();
      }
      InitialSubmit();
      StartXAudio2Voice(uibossPlaybackSamples);
    }
    SetState(7, true);
    SetState(9, false);
  } else {
    SetState(7, false);
    SetState(10, true);
  }
}
}   // namespace ns_BSXAudio2GameSound_StartSyncedPlaybackImpl
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141afcfd0
namespace ns_BSXAudio2GameSound_StopSyncedPlaybackImpl {
class IXAudio2SourceVoice
{
public:
    virtual void s00();
    virtual void s08();
    virtual void s10();
    virtual void s18();
    virtual void s20();
    virtual void s28();
    virtual void s30();
    virtual void s38();
    virtual void s40();
    virtual void s48();
    virtual void s50();
    virtual void s58();
    virtual void s60();
    virtual void s68();
    virtual void s70();
    virtual void s78();
    virtual void s80();
    virtual void s88();
    virtual void s90();
    virtual void s98();
    virtual int32_t Stop(uint32_t flags, uint32_t operationSet);     // 0xa0
    virtual int32_t Start(uint32_t flags, uint32_t operationSet);    // 0xa8
    virtual int32_t FlushSourceBuffers();                            // 0xb0
};

void BSXAudio2StreamState_UnregisterForStreamEvents(void* target, void* argument);

class BSXAudio2GameSound
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void va0();
    virtual void va8();
    virtual void StopSyncedPlaybackImpl();       // 0xb0

    char pad08[0x90];
    uint32_t flags;                     // 0x98
    char pad9c[0x34];
    char argument[0x50];                // 0xd0
    char pad120[0x100];
    IXAudio2SourceVoice* voice;   // 0x220
    void* target;                       // 0x228
};

void BSXAudio2GameSound::StopSyncedPlaybackImpl()
{
    uint32_t f = flags;
    f &= ~0x2000u;
    flags = f;
    bool a = (f >> 7) & 1;
    bool b = (f >> 9) & 1;
    if (a || b)
    {
        if (voice->Stop(0, 0) >= 0)
            voice->FlushSourceBuffers();
    }
    flags &= ~0x280u;
    if (target)
        BSXAudio2StreamState_UnregisterForStreamEvents(target, argument);
}
}   // namespace ns_BSXAudio2GameSound_StopSyncedPlaybackImpl

// @f4 0x141afd060
namespace ns_BSXAudio2GameSound_SetVolumeImpl {
float BSGameSound_CalcEffectiveVolumeAmplitude();

struct Sound
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void SetVolume(float volume, void* extra); // slot 12
};

struct Object
{
    void BSXAudio2GameSound_SetVolumeImpl();

    uint8_t          unk000[0x220];
    Sound* sound; // 0x220
};

void Object::BSXAudio2GameSound_SetVolumeImpl()
{
    if (sound)
    {
        sound->SetVolume(BSGameSound_CalcEffectiveVolumeAmplitude(), NULL);
    }
}
}   // namespace ns_BSXAudio2GameSound_SetVolumeImpl

// @f4 0x141afd7e0
namespace ns_BSXAudio2GameSound_DoApplyReverbIndex {
struct SubObject {
    uint64_t unk00;
};

struct WordContainer {
    uint8_t unk00[0x22];
    uint16_t value;
};

struct Source {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual float unk50();
};

struct Object {
    uint64_t unk00;
    SubObject subObject;
    uint8_t unk010[0x58];
    WordContainer* wordContainer;
    uint8_t unk070[8];
    Source* source;
    uint8_t unk080[0x14];
    uint32_t flags;
    uint8_t unk098[0x28];
    uint8_t byteC0;
    uint8_t unk0c1[0xa3];
    float baseValue;
    uint8_t unk168[0xb8];
    void* ptr220;
};

extern float real_3f800000;
extern void* BSXAudio2GameSound_pAudioImplementation;

bool BSGameSound_Is3DSound(Object* obj);
void BSXAudio2Audio_PatchVoiceToReverbIndex(void* context, void* ptr, uint16_t value, SubObject* sub, uint8_t byte, float amount, bool flag);

void BSXAudio2GameSound_DoApplyReverbIndex(Object* obj)
{
    if (obj->ptr220 == 0)
        return;

    float multiplier = obj->source ? obj->source->unk50() : 0.0f;
    float base = BSGameSound_Is3DSound(obj) ? obj->baseValue : real_3f800000;
    float amount = base * multiplier;

    BSXAudio2Audio_PatchVoiceToReverbIndex(BSXAudio2GameSound_pAudioImplementation, obj->ptr220, obj->wordContainer->value,
                  &obj->subObject, obj->byteC0, amount, (obj->flags >> 15) & 1);
}
}   // namespace ns_BSXAudio2GameSound_DoApplyReverbIndex

// @f4 0x141afda90
namespace ns_BSXAudio2GameSound_GetEmitterPositionImpl {
// src: REASONED copies the observed fields in order.
void CopyDword19CTo0And1A4To4And1A0To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[103];
    dest[1] = src[105];
    dest[2] = src[104];
}
}   // namespace ns_BSXAudio2GameSound_GetEmitterPositionImpl

// @f4 0x141afdac0
namespace ns_BSXAudio2GameSound_StartXAudio2Voice {
struct PlayerInterface;

struct PlaybackInfo
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t position;
    uint64_t unk10;
    uint64_t unk18;
};

// Function table of the playback interface, listed up to the entries this routine uses.
struct PlayerTable
{
    void* slot00;
    void* slot01;
    void* slot02;
    void* slot03;
    void* slot04;
    void* slot05;
    void* slot06;
    void* slot07;
    void* slot08;
    void* slot09;
    void* slot10;
    void* slot11;
    void* slot12;
    void* slot13;
    void* slot14;
    void* slot15;
    void* slot16;
    void* slot17;
    void* slot18;
    int32_t (*SetPosition)(PlayerInterface* player, int32_t position, int32_t flags);
    void* slot20;
    void* slot21;
    void* slot22;
    void* slot23;
    void* slot24;
    int32_t (*GetInfo)(PlayerInterface* player, PlaybackInfo* info);
};

struct PlayerInterface
{
    const PlayerTable* vtable;
};

struct Playback
{
    uint8_t unk00[0x220];
    PlayerInterface* player;
    uint8_t unk228[0x10];
    int32_t offset;

    int32_t BSXAudio2GameSound_StartXAudio2Voice(int32_t base);
};

// Rebases the offset on the player's current position and restarts the player; fails when no player is attached.
int32_t Playback::BSXAudio2GameSound_StartXAudio2Voice(int32_t base)
{
    if (player)
    {
        PlaybackInfo info;
        player->vtable->GetInfo(player, &info);
        offset = info.position - base;
        return player->vtable->SetPosition(player, 0, 0);
    }
    return 0x80004005;
}
}   // namespace ns_BSXAudio2GameSound_StartXAudio2Voice

// @f4 0x141afdb30
namespace ns_BSXAudio2GameSound_OnVoiceProcessingPassStart {
class BSXAudio2GameSound;

void BSXAudio2GameSound_OnVoiceProcessingPassStart(BSXAudio2GameSound*)
{
}
}   // namespace ns_BSXAudio2GameSound_OnVoiceProcessingPassStart

// @f4 0x141afdb40
namespace ns_BSXAudio2GameSound_OnVoiceProcessingPassEnd {
class BSXAudio2GameSound;

void BSXAudio2GameSound_OnVoiceProcessingPassEnd(BSXAudio2GameSound*)
{
}
}   // namespace ns_BSXAudio2GameSound_OnVoiceProcessingPassEnd

// @f4 0x141afdb50
namespace ns_BSXAudio2GameSound_OnStreamEnd {
class BSXAudio2GameSound;

void BSXAudio2GameSound_OnStreamEnd(BSXAudio2GameSound*)
{
}
}   // namespace ns_BSXAudio2GameSound_OnStreamEnd

// @f4 0x141afdb60
namespace ns_BSXAudio2GameSound_OnBufferStart {
class BSXAudio2GameSound;

void BSXAudio2GameSound_OnBufferStart(BSXAudio2GameSound*)
{
}
}   // namespace ns_BSXAudio2GameSound_OnBufferStart

// @f4 0x141afdb70
namespace ns_BSXAudio2GameSound_OnBufferEnd {
struct BSXAudio2GameSound_OnBufferEnd_Data
{
    uint8_t  unk00[0xc];
    uint32_t unkLow : 25; // 0x0c
    uint32_t bit25 : 1;
    uint32_t unkHigh : 6;
    bool IsBit25() const { return bit25 ? true : false; }
};

struct BSXAudio2GameSound_OnBufferEnd_Object
{
    uint8_t       unk00[0x10];
    volatile long refCount; // 0x10
};

// Reasoned: the record holding this part at 0x60; its data pointer is at 0x00.
struct BSXAudio2GameSound_OnBufferEnd_Outer
{
    BSXAudio2GameSound_OnBufferEnd_Data* data;
};

struct BSXAudio2GameSound_OnBufferEnd_Inner
{
    void BSXAudio2GameSound_OnBufferEnd(BSXAudio2GameSound_OnBufferEnd_Object* object);
};

// Adds a reference to the object when the record's data has bit 25 set.
void BSXAudio2GameSound_OnBufferEnd_Inner::BSXAudio2GameSound_OnBufferEnd(BSXAudio2GameSound_OnBufferEnd_Object* object)
{
    const BSXAudio2GameSound_OnBufferEnd_Outer* outer = reinterpret_cast<const BSXAudio2GameSound_OnBufferEnd_Outer*>(reinterpret_cast<const char*>(this) - 0x60);
    if (outer->data->IsBit25() && object)
        _InterlockedIncrement(&object->refCount);
}
}   // namespace ns_BSXAudio2GameSound_OnBufferEnd

// @f4 0x141afdb90
namespace ns_BSXAudio2GameSound_OnLoopEnd {
class BSXAudio2GameSound;

void BSXAudio2GameSound_OnLoopEnd(BSXAudio2GameSound*)
{
}
}   // namespace ns_BSXAudio2GameSound_OnLoopEnd

// @f4 0x141afdba0
namespace ns_BSXAudio2GameSound_OnVoiceError {
class BSXAudio2GameSound;

void BSXAudio2GameSound_OnVoiceError(BSXAudio2GameSound*)
{
}
}   // namespace ns_BSXAudio2GameSound_OnVoiceError

// @f4 0x141afdbb0
namespace ns_NiPoint3ToX3DVector {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And8To4And4To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[0];
    dest[1] = src[2];
    dest[2] = src[1];
}
}   // namespace ns_NiPoint3ToX3DVector

// @f4 0x141afdbd0
namespace ns_X3DVectorToNiPoint3 {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And8To4And4To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[0];
    dest[1] = src[2];
    dest[2] = src[1];
}
}   // namespace ns_X3DVectorToNiPoint3

// @f4 0x141afdc10
namespace ns_HandleCenterOnlyInput {
void HandleCenterOnlyInput(const float (&arLevelA)[8], float *apOutLevels)
{
    float center = arLevelA[2];
    float maxLevel = 1.0f;
    float scaled = center * 0.708f;
    float left = scaled + arLevelA[0];
    float right = scaled + arLevelA[1];

    if (left > maxLevel)
        left = maxLevel;
    if (right > maxLevel)
        right = maxLevel;

    apOutLevels[0] = left;
    apOutLevels[1] = right;
}
}   // namespace ns_HandleCenterOnlyInput

// @f4 0x141afef00
namespace ns_BSXAudio2GameSound_lambda_f37815d3_operator_call {
extern "C" void* BSXAudio2AudioEffects_GetEffect(uint32_t id);
extern "C" void* BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Reserve(void* self);

struct Cls {
    uint8_t unk00[8];
};

extern "C" int BSXAudio2GameSound_lambda_f37815d3_operator_call(Cls* self, void* arg)
{
    void** vtbl = *reinterpret_cast<void***>(arg);
    uint32_t id = reinterpret_cast<uint32_t(*)(void*)>(vtbl[1])(arg);
    void* obj = BSXAudio2AudioEffects_GetEffect(id);
    if (obj != nullptr) {
        void** objVtbl = *reinterpret_cast<void***>(obj);
        int a = reinterpret_cast<int(*)(void*)>(objVtbl[0xf])(obj);
        void** argVtbl = *reinterpret_cast<void***>(arg);
        int b = reinterpret_cast<int(*)(void*)>(argVtbl[1])(arg);
        if (a == b) {
            void** objVtbl2 = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, void*)>(objVtbl2[0x12])(obj, arg);
        }
        void* slot = BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Reserve(*reinterpret_cast<void**>(self));
        if (slot != nullptr) {
            *reinterpret_cast<void**>(slot) = obj;
        }
    }
    return 1;
}
}   // namespace ns_BSXAudio2GameSound_lambda_f37815d3_operator_call

// @f4 0x141afefb0
namespace ns_BSIAudioEffectChain_ForEachEffect_std_reference_wrapper_lambda_f37815d3 {
class DispatchInterface_1d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char BSIAudioEffectVisitor_std_reference_wrapper_lambda_f37815d3_vftable[];

uint64_t BSIAudioEffectChain_ForEachEffect_std_reference_wrapper_lambda_f37815d3(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSIAudioEffectVisitor_std_reference_wrapper_lambda_f37815d3_vftable);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_1d*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace ns_BSIAudioEffectChain_ForEachEffect_std_reference_wrapper_lambda_f37815d3

// @f4 0x141aff040
namespace ns_BSTScatterTableBase_KillTable_uint_float_BSTScatterTableScrapAllocator {
struct ScatterEntry
{
    uint32_t key;    // 00
    uint32_t value;  // 04
    ScatterEntry* next;  // 08
};

struct ScatterTable
{
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    uint32_t freeOffset;     // 0C
    uint64_t unk10;          // 10
    void* allocator;         // 18
    ScatterEntry* entries;   // 20
};

typedef void (*ScatterEntryFunc)(ScatterEntry* entry, uint32_t* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_uint_float_BSTScatterTableScrapAllocator(ScatterTable* table, ScatterEntryFunc func, bool release)
{
    ScatterEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count--) {
            if (entry->next) {
                func(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (release) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeOffset = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_float_BSTScatterTableScrapAllocator

// @f4 0x141aff0e0
namespace ns_BSTScatterTableKernel_SetAt_float_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_uint_float_BSTScatterTableScrapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_float_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_float_BSTScatterTableScrapAllocator(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_float_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor

// @f4 0x141aff250
namespace ns_BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableScrapAllocator_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_float_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_float_BSTScatterTableScrapAllocator(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableScrapAllocator_BSTScatterTableKernel(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_float_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_uint_float_BSTScatterTableScrapAllocator(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableScrapAllocator_BSTScatterTableKernel

// @f4 0x141aff350
namespace ns_BSScrapArray_BSXAudio2DataSrc_StreamPacket_ctor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BSXAudio2DataSrc_StreamPacket_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BSXAudio2DataSrc_StreamPacket_ctor

// @f4 0x141aff380
namespace ns_BSTArray_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator_ctor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator_ctor

// @f4 0x141aff3e0
namespace ns_BSTDefaultScrapScatterTable_unsigned_int_float_ctor {
void BSTScatterTableBase_ctor_float_BSTScatterTableScrapAllocator(void* apThis);

void* BSTDefaultScrapScatterTable_unsigned_int_float_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_float_BSTScatterTableScrapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_unsigned_int_float_ctor

// @f4 0x141aff410
namespace ns_BSTHashMapBase_ctor_float_BSTDefaultScrapScatterTable {
void BSTScatterTableBase_ctor_float_BSTScatterTableScrapAllocator(void*);

void* BSTHashMapBase_ctor_float_BSTDefaultScrapScatterTable(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_float_BSTScatterTableScrapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_float_BSTDefaultScrapScatterTable

// @f4 0x141aff430
namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x141aff470
namespace ns_BSTScatterTableBase_ctor_float_BSTScatterTableScrapAllocator {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_uint_float_BSTScatterTableScrapAllocator;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[1];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x10)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_uint_float_BSTScatterTableScrapAllocator),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_float_BSTScatterTableScrapAllocator

// @f4 0x141aff5b0
namespace ns_BSTScatterTableScrapAllocator_ctor_uint_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_uint_float(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_uint_float

// @f4 0x141aff5f0
namespace ns_BSTScrapHashMap_unsigned_int_float_ctor {
void BSTScatterTableBase_ctor_float_BSTScatterTableScrapAllocator(void*);

void* BSTScrapHashMap_unsigned_int_float_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_float_BSTScatterTableScrapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_unsigned_int_float_ctor

// @f4 0x141aff6e0
namespace ns_BSScrapArray_BSXAudio2DataSrc_StreamPacket_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSXAudio2DataSrc_StreamPacket_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSXAudio2DataSrc_StreamPacket_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSXAudio2DataSrc_StreamPacket_dtor

// @f4 0x141aff710
namespace ns_BSTArray_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSXAudio2DataSrc_StreamPacket_BSScrapArrayAllocator_dtor

// @f4 0x141aff7a0
namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_dtor {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x141aff8c0
namespace ns_BSTScatterTableBase_dtor_uint_float_BSTScatterTableScrapAllocator {
struct HashEntry
{
	uint32_t key;
	uint32_t value;
	HashEntry* next;
};

struct HashTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	HashEntry* sentinel;
	void* allocator;
	HashEntry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint_float_BSTScatterTableScrapAllocator(HashEntry* entry, uint32_t* value);
void ScrapHeap_Deallocate(void* allocator, HashEntry* entries);

// Destroys every used entry, frees the entry block and resets the counts.
void BSTScatterTableBase_dtor_uint_float_BSTScatterTableScrapAllocator(HashTable* table)
{
	HashEntry* entry = table->entries;
	if (entry)
	{
		uint32_t remaining = table->capacity;
		while (remaining)
		{
			--remaining;
			if (entry->next)
			{
				BSTScatterTableKernel_NoOpFunctor_uint_float_BSTScatterTableScrapAllocator(entry, &entry->value);
				entry->next = NULL;
			}
			++entry;
		}
		ScrapHeap_Deallocate(table->allocator, table->entries);
		table->capacity = 0;
		table->freeCount = 0;
		table->entries = NULL;
	}
	else
	{
		table->capacity = 0;
		table->freeCount = 0;
	}
	table->freeOffset = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_float_BSTScatterTableScrapAllocator

// @f4 0x141aff990
namespace ns_BSTSmartPointer_dtor_BSXAudio2StreamState {
struct MemoryManager;
struct AudioResource
{
    long references;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSXAudio2StreamState_dtor(AudioResource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* buffer, bool aligned);

struct AudioResourceReference
{
    AudioResource* resource;

    void BSTSmartPointer_dtor_BSXAudio2StreamState();
};

void AudioResourceReference::BSTSmartPointer_dtor_BSXAudio2StreamState()
{
    AudioResource* held = resource;
    if (held && !_InterlockedDecrement(&held->references))
    {
        BSXAudio2StreamState_dtor(held);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
    }
}
}   // namespace ns_BSTSmartPointer_dtor_BSXAudio2StreamState

// @f4 0x141aff9f0
namespace ns_BSTSmartPointer_operator_assign_BSAudioDataSrcBase_BSXAudio2GameSound {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_BSAudioDataSrcBase_BSXAudio2GameSound(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_BSAudioDataSrcBase_BSXAudio2GameSound(const SmartPointer& other)
{
    RefCounted* newObject = other.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSAudioDataSrcBase_BSXAudio2GameSound

// @f4 0x141affa30
namespace ns_BSTSmartPointer_operator_assign_BSXAudio2GameSound {
struct SharedResource
{
    volatile long references;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);
void BSXAudio2StreamState_dtor(SharedResource* resource);

struct ResourcePtr
{
    SharedResource* resource;

    ResourcePtr& BSTSmartPointer_operator_assign_BSXAudio2GameSound(const ResourcePtr& source);
};

ResourcePtr& ResourcePtr::BSTSmartPointer_operator_assign_BSXAudio2GameSound(const ResourcePtr& source)
{
    SharedResource* replacement = source.resource;
    SharedResource* previous = resource;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        resource = replacement;
        if (previous && !_InterlockedDecrement(&previous->references))
        {
            BSXAudio2StreamState_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, false);
        }
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSXAudio2GameSound

// @f4 0x141affab0
namespace ns_BSTSmartPointer_operator_assign_BSXAudio2GameSound_2 {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Shared_BSXAudio2StreamState_dtor {
    ~Shared_BSXAudio2StreamState_dtor() throw();
    volatile long refCount;
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};

struct Ptr_BSTSmartPointer_operator_assign_BSXAudio2GameSound_2 {
    Shared_BSXAudio2StreamState_dtor* object;
    Ptr_BSTSmartPointer_operator_assign_BSXAudio2GameSound_2* BSTSmartPointer_operator_assign_BSXAudio2GameSound_2(Shared_BSXAudio2StreamState_dtor* other);
};

Ptr_BSTSmartPointer_operator_assign_BSXAudio2GameSound_2* Ptr_BSTSmartPointer_operator_assign_BSXAudio2GameSound_2::BSTSmartPointer_operator_assign_BSXAudio2GameSound_2(Shared_BSXAudio2StreamState_dtor* other)
{
    Shared_BSXAudio2StreamState_dtor* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            delete old;
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSXAudio2GameSound_2

// @f4 0x141affc70
namespace ns_BSIAudioEffectVisitor_operator_call {
uint64_t BSXAudio2GameSound_lambda_f37815d3_operator_call(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSIAudioEffectVisitor_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    return BSXAudio2GameSound_lambda_f37815d3_operator_call(value2, arg2, arg3, arg4);
}
}   // namespace ns_BSIAudioEffectVisitor_operator_call

// @f4 0x141affc7c
namespace ns_BSXAudio2GameSound_vector_deleting_dtor {
// src: RTTI BSXAudio2GameSound base classes
struct BSXAudio2StreamEvent;

class BSGameSound
{
public:
    virtual ~BSGameSound();

private:
    // The stream event sink follows the primary sound object.
    std::aligned_storage<0xD0 - sizeof(void*), 8>::type soundState;
};

static_assert(sizeof(BSGameSound) == 0xD0, "Unexpected size of the primary sound base");

// src: RTTI BSXAudio2GameSound
// src: PC_PDB_2019 0x141affc7c
// The secondary destructor adjusts the sink to the complete sound object.
class BSXAudio2GameSound : public BSGameSound, public BSTEventSink<BSXAudio2StreamEvent>
{
public:
    virtual ~BSXAudio2GameSound();
};

BSXAudio2GameSound::~BSXAudio2GameSound()
{
}
}   // namespace ns_BSXAudio2GameSound_vector_deleting_dtor

// @f4 0x141affc90
namespace ns_BSTEventSink_BSXAudio2StreamEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BSXAudio2StreamEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBSXAudio2StreamEvent@@@@)
template <>
class BSTEventSink<BSXAudio2StreamEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSXAudio2StreamEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSXAudio2StreamEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSXAudio2StreamEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BSXAudio2StreamEvent_scalar_deleting_dtor

// @f4 0x141affce0
namespace ns_BSXAudio2GameSound_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSXAudio2GameSound_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSXAudio2GameSound_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSXAudio2GameSound_dtor(apArg1, apArg2);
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
}   // namespace ns_BSXAudio2GameSound_scalar_deleting_dtor

// @f4 0x141affd40
namespace ns_BSXAudio2StreamState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSXAudio2StreamState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSXAudio2StreamState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSXAudio2StreamState_dtor(apArg1, apArg2);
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
}   // namespace ns_BSXAudio2StreamState_scalar_deleting_dtor

// @f4 0x141affdb0
namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Add {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x141affe00
namespace ns_BSCXAPOWrapper_ApplyParams {
struct Cls {
    void** vtable;
};

extern "C" void BSCXAPOWrapper_ApplyParams(Cls* self, void* arg)
{
    void** argVtable = *reinterpret_cast<void***>(arg);
    uint32_t eax = reinterpret_cast<uint32_t(*)(void*)>(argVtable[1])(arg);
    void** selfVtable = self->vtable;
    uint32_t ebx = eax;
    uint32_t eax2 = reinterpret_cast<uint32_t(*)(void*)>(selfVtable[0x78 / 8])(self);
    if (eax2 == ebx) {
        void** selfVtable2 = self->vtable;
        reinterpret_cast<void(*)(void*, void*)>(selfVtable2[0x90 / 8])(self, arg);
    }
}
}   // namespace ns_BSCXAPOWrapper_ApplyParams

// @f4 0x141affe50
namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Begin {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x141affec0
namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Clear {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x141b00010
namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x141b00190
namespace ns_BSTScatterTableBase_GetAtImpl_uint_float_BSTScatterTableScrapAllocator {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct BSTScatterTableEntry140B00190 {
    uint32_t key;
    float value;
    BSTScatterTableEntry140B00190* next;
};

struct BSTScatterTableBase140B00190 {
    uint8_t pad00[0x4];
    uint32_t bucketCount;
    uint8_t pad08[0x8];
    BSTScatterTableEntry140B00190* sentinel;
    uint8_t pad18[0x8];
    BSTScatterTableEntry140B00190* pTable;

    bool GetAtImpl(const uint32_t& aKey, float& aValue) const;
};

// src: PC_PDB_2019 0x141b00190
bool BSTScatterTableBase140B00190::GetAtImpl(const uint32_t& aKey, float& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    BSTScatterTableEntry140B00190* result = 0;
    BSTScatterTableEntry140B00190* buckets = pTable;
    if (buckets) {
        BSTScatterTableEntry140B00190* entry = buckets + (hash & (bucketCount - 1));
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_float_BSTScatterTableScrapAllocator

// @f4 0x141b00220
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_float_BSTScatterTableScrapAllocator {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_uint_float_BSTScatterTableScrapAllocator(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_float_BSTScatterTableScrapAllocator

// @f4 0x141b00270
namespace ns_BSTSmartPointer_GetPtr_BSAudioDataSrcBase {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTSmartPointer_GetPtr_BSAudioDataSrcBase(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSTSmartPointer_GetPtr_BSAudioDataSrcBase

// @f4 0x141b00280
namespace ns_BSISoundOutputModel_GetReverbSendLevel {
struct vc0 {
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
};


void BSISoundOutputModel_GetReverbSendLevel(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s10();
    return;
}
}   // namespace ns_BSISoundOutputModel_GetReverbSendLevel

// @f4 0x141b00290
namespace ns_BSISoundOutputModel_GetSpeakerBias {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};


void BSISoundOutputModel_GetSpeakerBias(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s3();
    return;
}
}   // namespace ns_BSISoundOutputModel_GetSpeakerBias

// @f4 0x141b002a0
namespace ns_BSISoundOutputModel_GetSupportsMonitor {
struct vc0 {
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
};


void BSISoundOutputModel_GetSupportsMonitor(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s11();
    return;
}
}   // namespace ns_BSISoundOutputModel_GetSupportsMonitor

// @f4 0x141b002b0
namespace ns_BSISoundOutputModel_GetUseDoppler {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void BSISoundOutputModel_GetUseDoppler(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace ns_BSISoundOutputModel_GetUseDoppler

// @f4 0x141b002c0
namespace ns_BSTScatterTableKernel_HashToEntry_BSXAudio2GameSound {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSXAudio2GameSound(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSXAudio2GameSound

// @f4 0x141b002e0
namespace ns_BSTScatterTableKernel_HashToEntry_BSXAudio2GameSound_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSXAudio2GameSound_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSXAudio2GameSound_2

// @f4 0x141b00300
namespace ns_BSTScatterTableKernel_HashToIndex_float_BSTScatterTableScrapAllocator {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_float_BSTScatterTableScrapAllocator(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_float_BSTScatterTableScrapAllocator

// @f4 0x141b00310
namespace ns_BSTScatterTableKernel_InitializeTable_float_BSTScatterTableScrapAllocator {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_float_BSTScatterTableScrapAllocator

// @f4 0x141b00330
namespace ns_BSGameSound_IsEnvelopeLoop {
// src: reasoned layout: state flags at +0x94
struct Voice {
    char unk00[0x94];
    unsigned int flags;  // 94
};

// src: reasoned; true when flag bit 13 or bit 12 is set. Name unknown.
bool BSGameSound_IsEnvelopeLoop(const Voice* voice)
{
    return (voice->flags & 0x2000) != 0 || (voice->flags & 0x1000) != 0;
}
}   // namespace ns_BSGameSound_IsEnvelopeLoop

// @f4 0x141b00350
namespace ns_BSGameSound_IsInDecay {
struct Obj {
    char m_pad_0x0[0x98];
    unsigned m_value;
};

unsigned BSGameSound_IsInDecay(Obj* self) { return (self->m_value >> 12) & 1; }
}   // namespace ns_BSGameSound_IsInDecay

// @f4 0x141b00360
namespace ns_BSGameSound_IsMusic {
// An object with packed flags at +0x94.  src: reasoned name
struct Flags {
    char unknown000[0x94];
    uint32_t bits;

    uint32_t BSGameSound_IsMusic() const;
};

// The 1-bit field at bit 5.
uint32_t Flags::BSGameSound_IsMusic() const
{
    return (bits >> 5) & 1;
}
}   // namespace ns_BSGameSound_IsMusic

// @f4 0x141b00370
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_float_BSTScatterTableScrapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_float_BSTScatterTableScrapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_float_BSTScatterTableScrapAllocator

// @f4 0x141b00380
namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_PageEnd {
void* BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x141b00390
namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_PageEndT {
void* BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x141b003a0
namespace ns_BSXAudio2DataSrc_StreamPacket_QContainsByte {
// src: reasoned; a range (count at +4, start at +8)
struct Range {
    unsigned int unk00;  // 00
    unsigned int count;  // 04
    unsigned int start;  // 08
};

// src: reasoned; true when the position falls inside the range. Name unknown.
bool BSXAudio2DataSrc_StreamPacket_QContainsByte(const Range* range, unsigned int position)
{
    return position >= range->start && position < range->start + range->count;
}
}   // namespace ns_BSXAudio2DataSrc_StreamPacket_QContainsByte

// @f4 0x141b003c0
namespace ns_BSXAudio2DataSrc_QDPDSPacketArray {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* BSXAudio2DataSrc_QDPDSPacketArray(Obj* self) { return self->m_value; }
}   // namespace ns_BSXAudio2DataSrc_QDPDSPacketArray

// @f4 0x141b003d0
namespace ns_BSXAudio2DataSrc_QDPDSPacketCount {
struct Obj {
    char m_pad[0x84];
    int m_value;
};

int BSXAudio2DataSrc_QDPDSPacketCount(Obj* self) { return self->m_value; }
}   // namespace ns_BSXAudio2DataSrc_QDPDSPacketCount

// @f4 0x141b003e0
namespace ns_BSGameSound_QDebugIDCString {
extern char str_empty;

class BGSProcedureRangeExecState
{
public:
    const void* BSGameSound_QDebugIDCString() const;
};

const void* BGSProcedureRangeExecState::BSGameSound_QDebugIDCString() const
{
    return &str_empty;
}
}   // namespace ns_BSGameSound_QDebugIDCString

// @f4 0x141b003f0
namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_QEmpty {
struct ResourceState
{
    uint32_t PendingCount() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x38);
    }
};

uint32_t BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_QEmpty(const ResourceState* state)
{
    return state->PendingCount() == 0;
}
}   // namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_QEmpty

// @f4 0x141b00400
namespace ns_RiffFile_RiffMetaData_QIsxWMA {
// src: reasoned; a record whose first 16 bits are its type
struct Record {
    unsigned short type;  // 00
};

struct Handle {
    Record* record;  // 00
};

// src: reasoned; true when the record type is 0x161. Name unknown.
bool RiffFile_RiffMetaData_QIsxWMA(const Handle* handle)
{
    return 0x161 == handle->record->type;
}
}   // namespace ns_RiffFile_RiffMetaData_QIsxWMA

// @f4 0x141b00410
namespace ns_BSXAudio2DataSrc_StreamPacket_QLastPacket {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
};
unsigned int BSXAudio2DataSrc_StreamPacket_QLastPacket(const Record* record)
{
    return record->unk0c & 0x1u;
}
}   // namespace ns_BSXAudio2DataSrc_StreamPacket_QLastPacket

// @f4 0x141b00420
namespace ns_BSGameSound_QLastPositionSetTime {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* BSGameSound_QLastPositionSetTime(Obj* self) { return self->m_value; }
}   // namespace ns_BSGameSound_QLastPositionSetTime

// @f4 0x141b00430
namespace ns_BSXAudio2StreamState_QLoopState {
// movzx eax, byte ptr [rcx + 0x94]. // src: reasoned name

unsigned char BSXAudio2StreamState_QLoopState(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x94);
}
}   // namespace ns_BSXAudio2StreamState_QLoopState

// @f4 0x141b00440
namespace ns_BSGameSound_QProtectedOutput {
struct Obj {
    char m_pad_0x0[0x94];
    unsigned m_value;
};

unsigned BSGameSound_QProtectedOutput(Obj* self) { return (self->m_value >> 15) & 1; }
}   // namespace ns_BSGameSound_QProtectedOutput

// @f4 0x141b00450
namespace ns_BSXAudio2GameSound_QSeeking {
bool BSXAudio2GameSound_QSeeking(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x23c) != 0xffffffffu;
}
}   // namespace ns_BSXAudio2GameSound_QSeeking

// @f4 0x141b00460
namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_QSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_QSize(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x141b00470
namespace ns_BSXAudio2DataSrc_QSourceChannels {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
    uint16_t unk22;
};

unsigned int BSXAudio2DataSrc_QSourceChannels(UnkObject* self) {
    return self->unk22;
}
}   // namespace ns_BSXAudio2DataSrc_QSourceChannels

// @f4 0x141b00480
namespace ns_BSXAudio2GameSound_QSrc {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

void* BSXAudio2GameSound_QSrc(UnkObject* self) {
    return self->unk68;
}
}   // namespace ns_BSXAudio2GameSound_QSrc

// @f4 0x141b00490
namespace ns_BSXAudio2GameSound_QSrc_2 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

void* BSXAudio2GameSound_QSrc_2(UnkObject* self) {
    return self->unk68;
}
}   // namespace ns_BSXAudio2GameSound_QSrc_2

// @f4 0x141b004a0
namespace ns_BSXAudio2GameSound_QStreamDriver {
struct Object;

struct Object
{
	char pad00[0x98];
	unsigned int u98;
	char pad9c[0x18c];
	unsigned __int64 u228;
};

unsigned char BSXAudio2GameSound_QStreamDriver(Object* apThis)
{
	if (apThis->u228)
	{
	unsigned int v0 = apThis->u98 >> 0x12;
	if (((unsigned char)(v0) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BSXAudio2GameSound_QStreamDriver

// @f4 0x141b004c0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_float_BSTScatterTableScrapAllocator {
extern char BSTScatterTableKernel_deadbeef_uint_float_BSTScatterTableScrapAllocator;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_float_BSTScatterTableScrapAllocator() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_float_BSTScatterTableScrapAllocator() const
{
    return &BSTScatterTableKernel_deadbeef_uint_float_BSTScatterTableScrapAllocator;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_float_BSTScatterTableScrapAllocator

// @f4 0x141b004d0
namespace ns_BSXAudio2Audio_QX3DAudioHandle {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* BSXAudio2Audio_QX3DAudioHandle(UnkObject* self) {
    return &self->unk18;
}
}   // namespace ns_BSXAudio2Audio_QX3DAudioHandle

// @f4 0x141b004e0
namespace ns_BSXAudio2DataSrc_StreamPacket_QueueRelease {
// An object with a 32-bit counter at offset 0x10; the class holding it is not
// known yet. The counter is shared between threads, so it is incremented
// atomically.
struct S_Counter {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    volatile long unk10;
};

void BSXAudio2DataSrc_StreamPacket_QueueRelease(S_Counter* counter)
{
    _InterlockedIncrement(&counter->unk10);
}
}   // namespace ns_BSXAudio2DataSrc_StreamPacket_QueueRelease

// @f4 0x141b004f0
namespace ns_BSAudioDataSrc_BSXAudio2DataSrc_QueuedSyncOpen {
void BSXAudio2DataSrc_DoQueuedSyncOpen();

void BSAudioDataSrc_BSXAudio2DataSrc_QueuedSyncOpen(void)
{
    BSXAudio2DataSrc_DoQueuedSyncOpen();
    return;
}
}   // namespace ns_BSAudioDataSrc_BSXAudio2DataSrc_QueuedSyncOpen

// @f4 0x141b00500
namespace ns_BSTScatterTableBase_Rehash_uint_float_BSTScatterTableScrapAllocator {
struct Entry
{
    uint32_t key;               // 0x00
    char pad04[4];
    void* next;                 // 0x08: null when the slot is empty
};

struct Table
{
    void BSTScatterTableBase_Rehash_uint_float_BSTScatterTableScrapAllocator();
    void BSTScatterTableKernel_SetAt_float_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(Entry* entries, uint32_t hash, Entry* entry) throw();

    char pad00[4];
    uint32_t capacity;          // 0x04
    uint32_t freeCount;         // 0x08
    uint32_t field0c;           // 0x0c
    char pad10[8];
    void* allocator;            // 0x18
    Entry* entries;   // 0x20
};

void* ScrapHeap_Allocate(void* allocator, size_t size, uint32_t alignment) throw();
void ScrapHeap_Deallocate(void* allocator, void* block) throw();
uint32_t* BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t id, int flag) throw();

// Doubles the entry array (8 entries when empty) and reinserts the existing entries.
void Table::BSTScatterTableBase_Rehash_uint_float_BSTScatterTableScrapAllocator()
{
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    Entry* newEntries = (Entry*)ScrapHeap_Allocate(allocator, (size_t)newCapacity << 4, 0x10);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    field0c = newCapacity;
    if (newEntries && newCapacity)
    {
        Entry* e = newEntries;
        for (uint32_t i = newCapacity; i != 0; --i)
        {
            e->next = 0;
            ++e;
        }
    }
    if (oldEntries)
    {
        Entry* e = oldEntries;
        while (oldCapacity != 0)
        {
            --oldCapacity;
            if (e->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_float_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(entries, hash, e);
            }
            ++e;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_float_BSTScatterTableScrapAllocator

// @f4 0x141b005d0
namespace ns_BSTSmartPointerIntrusiveRefCount_BSXAudio2StreamState_Release {
struct MemoryManager;

struct SharedResource
{
    volatile long references;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSXAudio2StreamState_dtor(SharedResource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, uint32_t alignment);

inline void FreeResource(SharedResource* resource)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
}

void BSTSmartPointerIntrusiveRefCount_BSXAudio2StreamState_Release(SharedResource* resource)
{
    if (resource && !_InterlockedDecrement(&resource->references))
    {
        BSXAudio2StreamState_dtor(resource);
        FreeResource(resource);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSXAudio2StreamState_Release

// @f4 0x141b00620
namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x141b006a0
namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Reserve {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x141b00790
namespace ns_BSTScatterTableKernel_SetAt_float_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_float_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_float_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator

// @f4 0x141b00920
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_float {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_float_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_float_BSTScatterTableScrapAllocator(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_float(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_float_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_uint_float_BSTScatterTableScrapAllocator(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_float

// @f4 0x141b00b00
namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_begin {
// Returns the current position as a (pointer, node) iterator: when the read and write positions meet it reports the
// write position (moved to the next block when it has run past the current block's end), otherwise the read
// position of the current node.

struct BlockIterator
{
	BlockIterator(uint8_t* a_ptr, void* a_node) : ptr(a_ptr), node(a_node) {}

	uint8_t* ptr;  // 00
	void* node;    // 08
};

struct BlockQueue
{
	BlockIterator BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_begin() const;

	uint8_t* WritePosition() const
	{
		uint8_t* position = write;
		if (block) {
			uint8_t** next = reinterpret_cast<uint8_t**>(block + 0x100);
			if (position >= reinterpret_cast<uint8_t*>(next) && *next)
				position = *next;
		}
		return position;
	}

	uint64_t unk00;   // 00
	void* node;       // 08
	uint64_t unk10;   // 10
	uint8_t* block;   // 18
	uint64_t unk20;   // 20
	uint8_t* write;   // 28
	uint8_t* read;    // 30
};

BlockIterator BlockQueue::BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_begin() const
{
	return read == write ? BlockIterator(WritePosition(), 0) : BlockIterator(node ? read : 0, node);
}
}   // namespace ns_BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x141b00b70
namespace ns_BSTObjectArena_begin_BSISoundOutputModel {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin_BSISoundOutputModel(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_BSISoundOutputModel

// @f4 0x142aec1c0
namespace ns_init_bShowMissingAudioWarnings {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bShowMissingAudioWarnings;   // INISetting "bShowMissingAudioWarnings:MESSAGES"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bShowMissingAudioWarnings();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bShowMissingAudioWarnings:MESSAGES": registers it with the INISettingCollection.
// src: STRING "bShowMissingAudioWarnings:MESSAGES" (the key of the setting at bShowMissingAudioWarnings)
void InitINISetting_bShowMissingAudioWarnings_MESSAGES()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bShowMissingAudioWarnings);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bShowMissingAudioWarnings);
}
}   // namespace ns_init_bShowMissingAudioWarnings

// @f4 0x142bfcfe0
namespace ns_atexit_bShowMissingAudioWarnings {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bShowMissingAudioWarnings;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bShowMissingAudioWarnings:MESSAGES" (the key of the setting at bShowMissingAudioWarnings)
void DestroyINISetting_bShowMissingAudioWarnings_MESSAGES()
{
	bShowMissingAudioWarnings = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bShowMissingAudioWarnings));
	Setting_dtor(&bShowMissingAudioWarnings);
}
}   // namespace ns_atexit_bShowMissingAudioWarnings
