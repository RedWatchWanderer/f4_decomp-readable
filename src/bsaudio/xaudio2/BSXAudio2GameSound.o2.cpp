// Functions of bsaudio/xaudio2/BSXAudio2GameSound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <x3daudio.h>
#include <xaudio2.h>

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

extern __declspec(thread) int etMemContextS_2;   // thread slot at SECREL 0x9c0
bool BSXAudio2DataSrc_DoFinishAsyncOpen(void* sound);
void BSGameSound_OpenResult(BSXAudio2GameSound* self, int stopped);

struct TlsSave { int value; };

void BSXAudio2GameSound::FinishAsyncOpen() {
    TlsSave saved;
    saved.value = etMemContextS_2;
    etMemContextS_2 = 0x2f;
    bool stopped = false;
    void* sound = soundSource;
    if (sound && BSXAudio2DataSrc_DoFinishAsyncOpen(sound)) {
        flags &= ~2u;
        stopped = true;
    }
    BSGameSound_OpenResult(this, stopped);
    etMemContextS_2 = saved.value;
}
}   // namespace ns_BSXAudio2GameSound_FinishAsyncOpen

// @f4 0x141afb550
namespace ns_BSXAudio2GameSound_Copy {
// src: PC_PDB_2019 0x141afb550
// BSXAudio2GameSound::Copy(BSGameSound* apToCopy, bool abPlayable), BSAudio/XAudio2/BSXAudio2GameSound.cpp

extern __declspec(thread) int32_t etMemContextS_2;     // the thread's memory-context id (.tls+0x9c0)
extern float BSXAudio2GameSound_EmitterAzimuths[6];                       // BSXAudio2GameSound::EmitterAzimuths

void BSGameSound_Copy(void* apThis, void* apToCopy, bool abPlayable) throw();    // BSGameSound::Copy
void BSTSmartPointer_operator_assign_BSXAudio2GameSound_2(void* apThis, const void* apRhs) throw();                  // BSTSmartPointer<BSXAudio2StreamState>::operator=

struct MemoryContextScope {
    int32_t iPrevious;
    MemoryContextScope(int32_t aiContext) throw() {
        iPrevious = etMemContextS_2;
        etMemContextS_2 = aiContext;
    }
    ~MemoryContextScope() throw() {
        etMemContextS_2 = iPrevious;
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
            BSTSmartPointer_operator_assign_BSXAudio2GameSound_2(&spStreamState, &apToCopy->spStreamState);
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
