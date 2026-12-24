// Functions of bsaudio/xaudio2/BSXAudio2Audio in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"

// @f4 0x141af35f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSXAudio2Graph_GetCompatableSourceVoice {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

struct IXAudio2SourceVoice;
struct IXAudio2VoiceCallback;
struct IXAudio2Voice;
struct tWAVEFORMATEX { unsigned short wFormatTag, nChannels; };

#pragma pack(push, 1)
struct XAUDIO2_SEND_DESCRIPTOR { unsigned Flags; IXAudio2Voice* pOutputVoice; };
struct XAUDIO2_VOICE_SENDS { unsigned SendCount; XAUDIO2_SEND_DESCRIPTOR* pSends; };
#pragma pack(pop)

struct IXAudio2 {
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDeviceCount();
    virtual void GetDeviceDetails();
    virtual void Initialize();
    virtual void RegisterForCallbacks();
    virtual void UnregisterForCallbacks();
    virtual long CreateSourceVoice(IXAudio2SourceVoice**, const tWAVEFORMATEX*, unsigned, float, IXAudio2VoiceCallback*, const XAUDIO2_VOICE_SENDS*, const void*);
};
template<class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
class BSAudioMonitor {
public:
    class Request { public: float fSendLevel; unsigned short usMonitorID; unsigned short flags; };
};
template<class T, unsigned N> class BSTSmallArray {
public:
    unsigned capacity;
    union { T* heap; T local[N]; } storage;
    unsigned size;
    const T* data() const { return capacity & 0x80000000u ? storage.local : storage.heap; }
    struct Iterator {
        const T* item;
        Iterator(const T* p) : item(p) {}
        const T& operator*() const { return *item; }
        Iterator& operator++() { ++item; return *this; }
        bool operator!=(const T* end) const { return item != end; }
    };
    Iterator begin() const { if (!size) return 0; return data(); }
    const T* end() const { if (!size) return 0; return data() + size; }
};
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};
extern BSSpinLock MonitorLock_2;
class BSXAudio2Graph {
public:
    void* graphInterface;
    IXAudio2* audio;
    char graphState[0x122];
    bool monitorsEnabled;
    void BuildSendList(BSScrapArray<XAUDIO2_SEND_DESCRIPTOR>&, const BSTSmallArray<BSAudioMonitor::Request,3>&, unsigned char);
    void SetReverbSendOnVoice(IXAudio2SourceVoice*, unsigned, float, unsigned char);
    void SetMonitorSendOnVoice(IXAudio2SourceVoice*, unsigned, unsigned, float);
    IXAudio2SourceVoice* GetCompatableSourceVoice(const tWAVEFORMATEX*, const BSTSmallArray<BSAudioMonitor::Request,3>&, IXAudio2VoiceCallback*, bool, unsigned char);
};

// src: PC_PDB_2019 0x141af35f0
IXAudio2SourceVoice* BSXAudio2Graph::GetCompatableSourceVoice(const tWAVEFORMATEX* apFormat,
    const BSTSmallArray<BSAudioMonitor::Request,3>& arMonitorsA, IXAudio2VoiceCallback* apCallbackInterface,
    bool abMusicVoice, unsigned char aucDesiredReverb) {
    MemoryContext context(47);
    IXAudio2SourceVoice* presultVoice = 0;
    if (apFormat) {
        BSScrapArray<XAUDIO2_SEND_DESCRIPTOR> sendsA;
        MonitorLock_2.Lock();
        BuildSendList(sendsA, arMonitorsA, aucDesiredReverb);
        XAUDIO2_VOICE_SENDS sendList = { sendsA.size, static_cast<XAUDIO2_SEND_DESCRIPTOR*>(sendsA.data) };
        if (audio->CreateSourceVoice(&presultVoice, apFormat, 0, 2.0f, apCallbackInterface, &sendList, 0) >= 0) {
            SetReverbSendOnVoice(presultVoice, apFormat->nChannels, 0.0f, aucDesiredReverb);
            if (monitorsEnabled) {
                auto it = arMonitorsA.begin();
                const auto* end = arMonitorsA.end();
                for (; it != end; ++it) {
                    const auto& monitor = *it;
                    SetMonitorSendOnVoice(presultVoice, apFormat->nChannels, monitor.usMonitorID, monitor.fSendLevel);
                }
            }
        }
        MonitorLock_2.Unlock();
    }
    return presultVoice;
}
}   // namespace ns_BSXAudio2Graph_GetCompatableSourceVoice
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
