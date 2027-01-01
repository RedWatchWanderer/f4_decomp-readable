// Functions of bsaudio/BSAudioManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <math.h>
#include "NiPoint3.h"
#include "types/BSAudio.h"

// @f4 0x141ae0280  bsaudio/BSAudioManager.cpp:958
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSFixedString: the interned string and its out-of-line members)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* QString() const;

    void* pData;
};

extern unsigned int BSFixedString_QEmptyString_local_static_guard;      // guard of the shared empty string
extern BSFixedString BSFixedString_QEmptyString_empty;     // the shared empty string
void atexit_BSFixedString_QEmptyString_empty();                   // destroys the shared empty string at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ID: the hashed file, extension and directory)
    struct ID
    {
        ID(const char* apPath);

        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore: the allocated size and whether the local buffer is in use)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        bLocal = 1;
    }

    void* QBuffer() { return bLocal ? cLocal : pHeap; }

    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

namespace BSAudioMonitor
{
    class Request;
}

class BSGameSound;

// src: PC_PDB_2019 (BSISoundDescriptor)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    // The sound a descriptor resolves to.  src: PC_PDB_2019 (BSISoundDescriptor::Resolution, 88 bytes)
    struct Resolution
    {
        Resolution() : File(QEmptyString().QString()), uiSourceID(0), uiAlternateID(0), uiFlags(0), pPlayback(0), pOutput(0), pCategory(0) {}

        BSResource::ID File;                                                                   // 0x00
        unsigned int uiSourceID;                                                               // 0x0c
        unsigned int uiAlternateID;                                                               // 0x10
        unsigned int uiFlags;                                                                 // 0x14
        void* pPlayback;                                                                        // 0x18
        void* pOutput;                                                                        // 0x20
        void* pCategory;                                                                        // 0x28
        BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> > MonitorsA;          // 0x30
    };

    virtual ~BSISoundDescriptor();

    bool Resolve(Resolution& arResolution, float afDistance, ExtraResolutionData* apData) const { return DoResolve(arResolution, afDistance, apData); }

protected:
    virtual bool DoResolve(Resolution& arResolution, float afDistance, ExtraResolutionData* apData) const;   // slot 1
};

// src: PC_PDB_2019 (BSGameSound: its flags at 0x94 and its descriptor's ID at 0x9c)
class BSGameSound
{
public:
    virtual ~BSGameSound();

    void GetEmitterPosition(NiPoint3& arPosition) const;
    void CalcInitialFrequency();
    void Stop(bool abImmediate);
    void UpdateAfterResolve() { DoUpdateAfterResolve(); }

protected:
    virtual void Unknown08();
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
    virtual void DoUpdateAfterResolve();   // slot 14

public:
    char cData08[0x8c];
    unsigned int uiSoundTypeFlags;          // 0x94
    char uiStateFlags[0x4];
    unsigned int uiSourceID;   // 0x9c
};


extern BSAudio* tPlatformInstanceS;   // BSAudio::_tPlatformInstanceS, the platform audio

void ApplyResolutionToGameSound_BSGameSound_BSISoundDescriptor(BSGameSound* apSound, const BSISoundDescriptor::Resolution& arResolution);   // (anon)::ApplyResolutionToGameSound

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace
{
// The functor BSAudioManager::ProcessMessage passes to the sound map: it resolves the playing sounds of a descriptor
// again, for their distance from the listener, and stops the ones that no longer resolve.
// src: PC_PDB_2019 (`anonymous namespace'::SourceInvalidator)
class SourceInvalidator
{
public:
    BSContainer::ForEachResult operator()(const unsigned int&, BSGameSound* apSound) const;

    const BSISoundDescriptor& rDescriptor;
    unsigned int uiDescriptorID;
};

// src: PC_PDB_2019 0x141ae0280
BSContainer::ForEachResult SourceInvalidator::operator()(const unsigned int&, BSGameSound* apSound) const
{
    if (apSound && apSound->uiSourceID == uiDescriptorID)
    {
        NiPoint3 kemitterPos;
        apSound->GetEmitterPosition(kemitterPos);
        const NiPoint3& rListener = tPlatformInstanceS->GetListenerPosition();
        const float fDX = kemitterPos.x - rListener.x;
        const float fDY = kemitterPos.y - rListener.y;
        const float fDZ = kemitterPos.z - rListener.z;
        const float fDistance = sqrtf(fDX * fDX + fDY * fDY + fDZ * fDZ);
        BSISoundDescriptor::Resolution res;
        if (rDescriptor.Resolve(res, fDistance, 0))
        {
            ApplyResolutionToGameSound_BSGameSound_BSISoundDescriptor(apSound, res);
            apSound->CalcInitialFrequency();
            apSound->UpdateAfterResolve();
        }
        else
        {
            apSound->uiSoundTypeFlags |= 0x10;
            apSound->Stop(false);
        }
    }
    return BSContainer::Continue;
}
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
