// Functions of bsaudio/BSAudioManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"

// @f4 0x141aca190
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSAudioManager_Shutdown {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern __declspec(thread) int32_t etMemContextS_2; // current allocation context of this thread

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }
    void Leave() { etMemContextS_2 = previous; }
};

// The block of a small array: the items live inside the object until they outgrow it.
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        void* heapItems;
        void* localItems[4];
    };
};

template <class T>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~BSTSmallArray() { Clear(); }

    T* Items() { return static_cast<T*>(isLocal ? static_cast<void*>(localItems) : heapItems); }

    void Clear()
    {
        if (Items()) {
            Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void DestructItems(uint32_t first, uint32_t count)
    {
        T* items = static_cast<T*>(data) + first;
        for (uint32_t index = 0; index < count; ++index) {
            items[index].~T();
        }
    }

    void Clear()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
};

class BSGameSound;

// The sounds waiting on one loading request.
struct PendingSoundRequest {
    uint64_t requestKey;
    uint64_t requestData;
    BSTSmallArray<BSGameSound*> sounds;
};

extern int32_t AudioLoadTask_uiTaskCount;                         // audio requests still being served
extern BSTArray<PendingSoundRequest> PendingIOA;   // requests waiting for their sounds

class SoundMessageList {
public:
    void Clear();
};

class SoundMessageStack {
public:
    void Clear();
};

class BSAudioManagerThread {
public:
    virtual ~BSAudioManagerThread();
};

// A hash map's table header.
struct SoundHashMap {
    uint64_t hashPolicy;
    uint32_t reserved;
    uint32_t tableSize;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    uint64_t allocatorPad;
    void* entries;
};

struct SyncedPlaybackManager {
    void* families;
    uint32_t familyCapacity;
    uint32_t familyCount;
    uint64_t lock;
};

class BSAudioManager {
public:
    void Shutdown();

    int32_t iMessageListIndex;
    int32_t iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    SoundMessageStack* pFreeMessages;
    SoundMessageStack* pGarbageMessages;
    SoundHashMap SoundMap;
    SoundHashMap SoundStateMap;
    SoundHashMap MovingRefrMap;
    SoundHashMap OutputOverrideMap;
    SoundHashMap OPMFrequencyOverrideMap;
    SoundHashMap MultisoundMap;
    SoundHashMap LocationOverrideMap;
    SyncedPlaybackManager SyncManager;
    void* CachedSoundList;
    uint32_t uiCurrentCacheSize;
    uint32_t uiAudioThreadID;
    BSAudioManagerThread* pUpdateThread;
    uint32_t uiAudioThreadSleepTime;
    uint32_t uiAudioHWThread;
    uint64_t InitSettings[10];
    uint32_t uiAudioCacheSize;
    uint32_t uiMaxAudioCacheSize;
    uint32_t uiMaxSizeForCachedSound;
    uint32_t uiStateFlags;

protected:
    void StopAudioThread();
};

// Stops the audio system: waits for requests in flight, drops the pending ones, stops and frees the update
// thread and empties the message queues.
// src: PC_PDB_2019 0x141aca190
void BSAudioManager::Shutdown()
{
    AllocationContextScope scope;
    scope.Enter(0x2e);

    uiStateFlags &= ~1u;
    while (AudioLoadTask_uiTaskCount != 0) {
        Sleep(1);
    }
    PendingIOA.Clear();

    StopAudioThread();
    delete pUpdateThread;
    pUpdateThread = 0;

    for (uint32_t index = 0; index < 2; ++index) {
        pMessages[index]->Clear();
    }
    pFreeMessages->Clear();
    pGarbageMessages->Clear();

    scope.Leave();
}
}   // namespace ns_BSAudioManager_Shutdown
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141acd290
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSAudioManager_PrecacheDescriptor {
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
extern const char string_2[];      // ""
void atexit_BSFixedString_QEmptyString_empty();                   // destroys the shared empty string at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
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

    void* QBuffer() { return bLocal ? static_cast<void*>(cLocal) : pHeap; }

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
        Resolution() : kID(QEmptyString().QString()), uiValue0C(0), uiValue10(0), uiFlags(0), pData18(0), pData20(0), pData28(0) {}

        BSResource::ID kID;                                                                   // 0x00
        unsigned int uiValue0C;                                                               // 0x0c
        unsigned int uiValue10;                                                               // 0x10
        unsigned int uiFlags;                                                                 // 0x14
        void* pData18;                                                                        // 0x18
        void* pData20;                                                                        // 0x20
        void* pData28;                                                                        // 0x28
        BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> > kRequests;          // 0x30
    };

    virtual ~BSISoundDescriptor();

    bool Resolve(Resolution& arResolution, float afDistance, ExtraResolutionData* apData) const { return DoResolve(arResolution, afDistance, apData); }

protected:
    virtual bool DoResolve(Resolution& arResolution, float afDistance, ExtraResolutionData* apData) const;   // slot 1
};

// src: PC_PDB_2019 (BSGameSound: its handle ID at 0x90 and flags at 0x94)
class BSGameSound
{
public:
    char cData00[0x90];
    unsigned int uiID;      // 0x90
    unsigned int uiFlags;   // 0x94
};

// src: PC_PDB_2019 (BSAudio: the platform audio; slots 3 and 4 make and free a game sound)
class BSAudio
{
public:
    virtual ~BSAudio();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual BSGameSound* CreateSound(const BSISoundDescriptor::Resolution& arResolution);   // slot 3
    virtual void DestroySound(BSGameSound* apSound);                                       // slot 4
};

extern BSAudio* tPlatformInstanceS;   // BSAudio::_tPlatformInstanceS, the platform audio
extern long uiNextID_2;       // uiNextID, the last sound ID handed out

void ApplyResolutionToGameSound_BSGameSound_BSISoundDescriptor_Resolution(BSGameSound* apSound, const BSISoundDescriptor::Resolution& arResolution);   // (anon)::ApplyResolutionToGameSound

// src: PC_PDB_2019 (BSAudioManager)
class BSAudioManager
{
public:
    void PrecacheDescriptor(const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData);

protected:
    bool Precache(BSGameSound* apSound);
};

// Resolves the descriptor at the distance and precaches the sound it resolves to.
// src: PC_PDB_2019 0x141acd290
void BSAudioManager::PrecacheDescriptor(const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData)
{
    BSISoundDescriptor::Resolution res;
    if (arDescriptor.Resolve(res, afDistance, apData))
    {
        const unsigned int uiID = _InterlockedIncrement(&uiNextID_2);
        BSGameSound* pSound = tPlatformInstanceS->CreateSound(res);
        if (pSound)
        {
            unsigned int uiFlags = res.uiFlags;
            if (auiUsageFlags & 7)
                uiFlags &= ~7u;
            if (auiUsageFlags & 0x3800)
                uiFlags &= ~0x3800u;
            pSound->uiID = uiID;
            pSound->uiFlags = uiFlags | auiUsageFlags;
            ApplyResolutionToGameSound_BSGameSound_BSISoundDescriptor_Resolution(pSound, res);
            if (!Precache(pSound))
                tPlatformInstanceS->DestroySound(pSound);
        }
    }
}
}   // namespace ns_BSAudioManager_PrecacheDescriptor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141ad1380
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSAudioManager_DeleteSound {
#define BSTARRAY_SPECIAL_MEMBERS

class BSSoundMessage;
class SoundMessageList {
public:
    BSSoundMessage *head;
    BSSoundMessage *tail;
    bool IsEmpty() const;
    BSSoundMessage *RemoveHead();
};
class BSGameSound {
public:
    char state[0x58];
    SoundMessageList QueuedMessages;
    char outputState[0x30];
    unsigned uiStateFlags;
};
class SoundReleaser {
public:
    virtual ~SoundReleaser();
    virtual void Init();
    virtual void Update();
    virtual void Shutdown();
    virtual void Release(BSGameSound *);
};
extern SoundReleaser *tPlatformInstanceS;
class NiAVObject : public NiRefObject {};
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(T *p) : ptr(p) {
        if (p)
            p->IncRefCount();
    }
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        T *old = ptr;
        if (old) {
            ptr = 0;
            old->DecRefCount();
        }
    }
};
class NiObjectGarbage {
public:
    static bool Add(const NiPointer<NiRefObject> &);
};
extern __declspec(thread) unsigned etMemContextS_2;
struct AudioContext {
    unsigned previous;
    AudioContext() : previous(etMemContextS_2) { etMemContextS_2 = 46; }
    ~AudioContext() { etMemContextS_2 = previous; }
};
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned &, unsigned, unsigned);
static __forceinline unsigned Hash(unsigned key) {
    unsigned crc;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, key, 0);
    return crc;
}
template <class T> struct Entry {
    unsigned key;
    T value;
    Entry *next;
};
template <class T> struct TableKernel {
    unsigned state, capacity, freeCount, freeIndex;
    Entry<T> *sentinel;
    void *allocator;
    Entry<T> *entries;
    __forceinline bool Remove(const unsigned &key, T *value) {
        unsigned crc = Hash(key);
        if (!entries)
            return false;
        Entry<T> *p = &entries[size_t(capacity - 1) & crc];
        if (!p->next)
            return false;
        Entry<T> *previous = 0;
        do {
            if (p->key == key) {
                if (value)
                    *value = p->value;
                Entry<T> *next = p->next;
                if (next == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    p->next = 0;
                } else {
                    p->next = 0;
                    memcpy_s(p, sizeof(*p), next, sizeof(*p));
                    next->next = 0;
                }
                ++freeCount;
                return true;
            }
            previous = p;
            p = p->next;
        } while (p != sentinel);
        return false;
    }
    __forceinline bool Find(unsigned key, Entry<T> *&result) {
        unsigned crc = Hash(key);
        result = 0;
        if (entries) {
            Entry<T> *p = &entries[size_t(capacity - 1) & crc];
            if (p && p->next) {
                do {
                    if (p->key == key) {
                        result = p;
                        return true;
                    }
                    p = p->next;
                } while (p && p != sentinel);
            }
        }
        return false;
    }
    bool Get(unsigned key, T &out) {
        Entry<T> *item;
        Find(key, item);
        bool found = item != 0;
        if (found)
            out = item->value;
        return found;
    }
};
template <class T> struct SoundMapTable {
    void *allocator;
    TableKernel<T> kernel;
};
struct Callback {
    void (*function)(void *, bool);
    void *context;
};
extern SoundMapTable<Callback> CallBackMap_2;
struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() {}
};
struct KeyIterator : BSTArrayIteratorBase {
    unsigned *current;
    KeyIterator(unsigned *p) : current(p) {}
    KeyIterator(const KeyIterator &r) : current(r.current) {}
    unsigned &operator*() const { return *current; }
    KeyIterator &operator++() {
        ++current;
        return *this;
    }
};
struct SoundKeys : BSTArray<unsigned, BSTArrayHeapAllocator> {
    ~SoundKeys() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
struct SyncedSeekInfo {
    long refCount;
    SoundKeys keys;
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
template <class T> struct ExtractValue {
    T &value;
    ExtractValue(T &v) : value(v) {}
};
struct SeekPtr {
    SyncedSeekInfo *ptr;
    SeekPtr() : ptr(0) {}
    ~SeekPtr() {
        SyncedSeekInfo *old = ptr;
        if (old && !_InterlockedDecrement(&old->refCount))
            delete old;
    }
};
extern TableKernel<SeekPtr> SyncedSeeksM_at_8;
// Both removals pass the table, entries and extraction functor by address.
extern bool BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_4(void *, void *, unsigned, const unsigned &, void *);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_6(void *, void *, unsigned, const unsigned &, void *);
// The receiver is the embedded playback manager at the start of SyncManager.
extern void BSAudioManager_SyncedPlaybackManager_Remove(void *, BSGameSound &);
class BSAudioManager {
    char messageState[0x28];
    SoundMapTable<BSGameSound *> SoundMap;
    char SoundStateMap[48];
    SoundMapTable<NiPointer<NiAVObject>> MovingRefrMap;
    char outputMaps[192];
    char SyncManager[24];

public:
    void Release(unsigned, bool);

protected:
    void FreeMessage(BSSoundMessage *);
    void DeleteSound(unsigned);
};
// src: PC_PDB_2019 0x141ad1380
void BSAudioManager::DeleteSound(unsigned auiSoundKey) {
    AudioContext context;
    const size_t lookupKey = auiSoundKey;
    BSGameSound *plookup;
    if (!SoundMap.kernel.Remove(static_cast<unsigned>(lookupKey), &plookup))
        return;
    const unsigned soundID = static_cast<unsigned>(lookupKey);
    Callback finished;
    if (CallBackMap_2.kernel.Get(soundID, finished)) {
        if (finished.function)
            finished.function(finished.context, (plookup->uiStateFlags & 8) != 0);
        CallBackMap_2.kernel.Remove(soundID, 0);
    }
    BSAudioManager_SyncedPlaybackManager_Remove(SyncManager, *plookup);
    SeekPtr info;
    unsigned hash = Hash(soundID);
    ExtractValue<SeekPtr> extract(info);
    if (BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_4(&SyncedSeeksM_at_8, SyncedSeeksM_at_8.entries, hash, auiSoundKey, &extract)) {
        const SoundKeys &keys = info.ptr->keys;
        unsigned n = keys.size;
        unsigned *start = 0;
        if (n)
            start = static_cast<unsigned *>(keys.data);
        KeyIterator it(start);
        unsigned *end;
        if (!n)
            end = 0;
        else
            end = static_cast<unsigned *>(keys.data) + n;
        for (; it.current != end; ++it)
            Release(*it, true);
    }
    NiPointer<NiAVObject> spobj;
    TableKernel<NiPointer<NiAVObject>> &moving = MovingRefrMap.kernel;
    unsigned movingHash = Hash(soundID);
    ExtractValue<NiPointer<NiAVObject>> extractObject(spobj);
    if (BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_6(&moving, moving.entries, movingHash, auiSoundKey, &extractObject)) {
        NiObjectGarbage::Add(NiPointer<NiRefObject>(spobj.ptr));
        spobj.reset();
    }
    SoundMessageList &list = plookup->QueuedMessages;
    if (list.head || list.tail)
        while (!list.IsEmpty())
            FreeMessage(list.RemoveHead());
    tPlatformInstanceS->Release(plookup);
}
}   // namespace ns_BSAudioManager_DeleteSound
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141ad8dd0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTScatterTableBase_KillTable_BSAudioManager_2 {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pPtr;
};

namespace
{
    // Only the parts this function touches: the ref count and one array (element type unknown, guess).
    class SyncedSeekInfo : public BSIntrusiveRefCounted
    {
    public:
        static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

        BSTArray<uint32_t, BSTArrayHeapAllocator> SeekA;   // name guessed
    };
}

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};

template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* memory) const
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;                       // +04
    unsigned int uiFree;                       // +08
    unsigned int uiLastFree;                   // +0C
    typename Traits::entry_type* pTerminator;  // +10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    typename Traits::entry_type* pTable;      // +20

    template <class Functor> void KillTable(Functor& aFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x141ad8dd0
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeMemory)
{
    typedef typename Traits::entry_type Entry;
    Entry* entry = pTable;
    if (entry)
    {
        unsigned remaining = this->uiSize;
        while (remaining--)
        {
            if (entry->pNext)
            {
                aFunctor(entry->key, entry->value);
                entry->pNext = 0;
                entry->~Entry();
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            this->Deallocate(pTable);
            this->uiSize = 0;
            pTable = 0;
        }
    }
    else
        this->uiSize = 0;
    this->uiFree = this->uiSize;
    this->uiLastFree = this->uiSize;
}

typedef BSTSmartPointer<SyncedSeekInfo, BSTSmartPointerIntrusiveRefCount> SeekInfoPointer;
typedef BSTScatterTableEntry<unsigned int, SeekInfoPointer, BSTScatterTableDefaultKVStorage> SeekEntry;
typedef BSTScatterTableTraits<unsigned int, SeekInfoPointer, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<SeekEntry>, 8> SeekTraits;
typedef void SeekFunction(const unsigned int&, const SeekInfoPointer&);
template void BSTScatterTableBase<SeekTraits>::KillTable<SeekFunction>(SeekFunction&, bool);
}   // namespace ns_BSTScatterTableBase_KillTable_BSAudioManager_2
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
