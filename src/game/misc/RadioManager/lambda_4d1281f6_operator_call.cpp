#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "shared/HandleManager.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableEntry.h"
#include "NiAVObject.h"
#include "shared/BSISoundOutputModel.h"
#include "shared/BSISoundCategory.h"
#include "types/BGSSoundOutput.h"
#include "types/TESFullName.h"
#include "types/BGSSoundCategory.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry {
    unsigned int flags;
    BSHandleRefObject* reference;
};
extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // An entry belongs to the handle only while both its index and age agree.
    static bool GetSmartPointer(ObjectRefHandle& handle, NiPointer<T>& pointer)
    {
        const unsigned indexMask = 0x1fffff;
        const unsigned ageMask = 0x3e00000;
        const unsigned activeMask = 0x4000000;
        if (handle.iBits) {
            unsigned int index = handle.iBits & indexMask;
            unsigned int age = handle.iBits & ageMask;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            pointer = static_cast<T*>(entry.reference);
            if (!(entry.flags & activeMask) || (entry.flags & ageMask) != age ||
                (pointer->m_uiRefCount >> 11) != index) {
                handle.iBits = 0;
                pointer = 0;
            }
        } else {
            pointer = 0;
        }
        return pointer != 0;
    }
};

namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& hash, unsigned int key, unsigned int seed);
}

template<class K> struct BSTScatterTableDefaultHashPolicy;
template<class K, class V, class Store, class Hash, class Allocator, unsigned int Alignment>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, Store> Entry;
};

template<class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;
    struct NoOpPreviousValueFunctor {};

    template<class Handler>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value, Handler& previous);

    unsigned int pad_0000;
    unsigned int size;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* terminator;
    void* allocator;
    Entry* entries;
};

template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
private:
    void Rehash();

public:
    static unsigned int Hash(const Key& key)
    {
        unsigned int result;
        BSCRC32::GenerateCRC(result, key.iBits, 0);
        return result;
    }
    void Set(const Key& key, const Value& value)
    {
        unsigned int hash = Hash(key);
        NoOpPreviousValueFunctor previous;
        while (!SetAt(entries, hash, key, value, previous))
            Rehash();
    }
};




class BSSoundHandle {
public:
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(0), eState(0) {}
    unsigned char GetSoundType_BSSoundHandle_IsValid() const;
    bool IsPlaying() const;
    bool IsPaused() const;
    bool Play();
    void SetObjectToFollow(NiAVObject* object);
    bool SetPosition(const NiPoint3& position);
    void SetOutputModel(const BSISoundOutputModel* output);
    void SetSoundCategory(const BSISoundCategory* category, unsigned short fade);

private:
    unsigned int iSoundID;
    unsigned char bAssumeSuccess;
    unsigned char eState;
};

class BSAudioManager {
public:
    void GetSyncedPlaybackSoundHandle(BSSoundHandle& output, BSSoundHandle& source, unsigned int flags);
};

extern "C" BSAudioManager* BSAudioManager_QInstance(); // BSAudioManager::QPlatformInstance
extern "C" BGSSoundCategory* BGSAudio_QPipboyRadioSoundCategory(); // Pip-Boy radio category
extern "C" BGSSoundCategory* BGSAudio_QWorldRadioSoundCategory(); // BGSAudio::QWorldRadioSoundCategory
extern "C" BGSSoundOutput* BGSAudio_QPipboyVoiceOutputModel(); // BGSAudio::QPipboyVoiceOutputModel

namespace {
struct ReceiverData {
    unsigned char pad_0000[0x38];
    ObjectRefHandle reference;
    unsigned char pad_003c[4];
    BGSSoundOutput* outputModel;
};

struct SceneChannel {
    struct Handles {
        BSSoundHandle hVoice;
        BSSoundHandle hMusic;
    };

    typedef BSTScatterTableEntry<ObjectRefHandle, Handles, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<ObjectRefHandle, Handles, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<ObjectRefHandle>, BSTScatterTableHeapAllocator<Entry>, 8> Traits;

    unsigned int sceneID;
    BSTScatterTableBase<Traits> receivers;
    ObjectRefHandle syncSource;
};

// The virtual table of TESObjectREFR up to Get3D (slot 140).
struct ReferenceVTable {
    void* reserved[140];
    NiAVObject* (*Get3D)(TESObjectREFR* reference);
};

inline void PositionSoundForReceiver(BSSoundHandle& sound, const ObjectRefHandle& receiverHandle)
{
    // Handle lookup may clear a stale handle. Leave the receiver key intact.
    ObjectRefHandle receiver = receiverHandle;
    NiPointer<TESObjectREFR> reference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(receiver, reference);
    if (reference) {
        TESObjectREFR* object = reference;
        NiAVObject* root = (*reinterpret_cast<ReferenceVTable**>(object))->Get3D(object);
        if (root)
            sound.SetObjectToFollow(root);
        else
            sound.SetPosition(object->data.Location);
    }
}
}

extern "C" ReceiverData* pPipboyReceiver; // pPipboyReceiver

// The table uses this receiver callback when synchronizing a scene.
struct lambda_4d1281f606b1a74235cff0b5d9b32cf9 {
    ReceiverData& arNewRcvrData;
    bool& bsynced;
    SceneChannel*& apChannel;

    BSContainer::ForEachResult operator()(const ObjectRefHandle& ahReceiver, SceneChannel::Handles& ahHandles) const;
};

// src: PC_PDB_2019 0x140cc5040
BSContainer::ForEachResult lambda_4d1281f606b1a74235cff0b5d9b32cf9::operator()(
    const ObjectRefHandle& ahReceiver, SceneChannel::Handles& ahHandles) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (!(ahReceiver == arNewRcvrData.reference) &&
        (ahHandles.hMusic.GetSoundType_BSSoundHandle_IsValid() || ahHandles.hVoice.GetSoundType_BSSoundHandle_IsValid())) {
        // Q14: Set the iteration result before publishing synchronization.
        result = BSContainer::kStop;
        bsynced = true;
        bool bisPipboy = &arNewRcvrData == pPipboyReceiver;
        SceneChannel::Handles newHandles;
        BGSSoundCategory* pradioCat = bisPipboy ? BGSAudio_QPipboyRadioSoundCategory() : BGSAudio_QWorldRadioSoundCategory();
        // Q14: Name the enclosing references captured by both sound updates.
        SceneChannel*& scene = apChannel;
        ReceiverData& destination = arNewRcvrData;
        auto sync = [&](BSSoundHandle& sound, BSSoundHandle& original, unsigned int flags) {
            if (original.GetSoundType_BSSoundHandle_IsValid()) {
                BSAudioManager_QInstance()->GetSyncedPlaybackSoundHandle(sound, original, flags);
                scene->syncSource = ahReceiver;
                if (!bisPipboy)
                    PositionSoundForReceiver(sound, destination.reference);
                sound.SetOutputModel(bisPipboy && flags == 0x90 ? BGSAudio_QPipboyVoiceOutputModel() : destination.outputModel);
                sound.SetSoundCategory(pradioCat, 0);
                if (original.IsPlaying() || original.IsPaused())
                    sound.Play();
            }
        };
        sync(newHandles.hMusic, ahHandles.hMusic, 0x8090);
        sync(newHandles.hVoice, ahHandles.hVoice, 0x90);
        apChannel->receivers.Set(arNewRcvrData.reference, newHandles);
    }
    return result;
}
