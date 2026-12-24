// Functions of bsaudio/BSAudioManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include <stdint.h>
#include <emmintrin.h>
#include <new>
#include "Setting.h"
#include "NiRefObject.h"
#include <atomic>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <cstdint>

// @f4 0x141ac8b60
namespace ns_BSAudioManager_SyncedPlaybackManager_GetSyncFamily {
class FormTable;
struct EntryFinder { void** result; uint32_t key; };
void BSTArray_ForEach_lambda_5c0da078(FormTable* table, EntryFinder* finder);
void* BSAudioManager_SyncedPlaybackManager_GetSyncFamily(FormTable* table, uint32_t key) {
    void* result = 0;
    FormTable* t = table;
    EntryFinder finder = { &result, key };
    BSTArray_ForEach_lambda_5c0da078(t, &finder);
    return result;
}
}   // namespace ns_BSAudioManager_SyncedPlaybackManager_GetSyncFamily

// @f4 0x141ac8ba0
namespace ns_BSAudioManager_SyncedPlaybackManager_GetSoundForID {
struct HashEntry
{
    uint32_t key;                     // 0x00
    char pad04[4];
    void* value;                      // 0x08
    HashEntry* next;        // 0x10: null when the slot is empty
};

struct Map
{
    char pad00[0x34];
    uint32_t capacity;                // 0x34: power of two
    char pad38[8];
    HashEntry* sentinel;    // 0x40
    char pad48[8];
    HashEntry* entries;     // 0x50
};

extern Map* tManagerInstanceS;
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

inline HashEntry* Find(Map* table, HashEntry* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

inline bool Get(Map* table, const uint32_t& key, void*& out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    HashEntry* found = Find(table, table->entries, hash, &key);
    if (found)
    {
        out = found->value;
        return true;
    }
    return false;
}

void* BSAudioManager_SyncedPlaybackManager_GetSoundForID(void* unused, uint32_t key)
{
    void* value = 0;
    Get(tManagerInstanceS, key, value);
    return value;
}
}   // namespace ns_BSAudioManager_SyncedPlaybackManager_GetSoundForID

// @f4 0x141ac8c30
namespace ns_BSAudioManager_SyncedPlaybackManager_PromoteNextBoss {
class BSISoundCategory;
class BSISoundOutputModel;
class BSIAudioEffectChain;

class BSGameSound {
public:
    virtual ~BSGameSound();

    // MonitorsA: BSTSmallArray<BSAudioMonitor::Request, 3> (0x08..0x2F)
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiPoint3 vBeamEnd;              // 0x30
    NiPoint3 BackupPosition;        // 0x3C
    uint32_t fileId0;               // 0x48: BSResource::ID File
    uint32_t fileId1;               // 0x4C
    uint32_t fileId2;               // 0x50
    uint32_t fileId3;               // 0x54
    void* pQueuedMessagesHead;      // 0x58: SoundMessageList QueuedMessages
    void* pQueuedMessagesTail;      // 0x60
    void* spSource;                 // 0x68: BSTSmartPointer<BSAudioDataSrcBase>
    const BSISoundCategory* pCategory;       // 0x70
    const BSISoundOutputModel* pOutputModel; // 0x78
    const BSIAudioEffectChain* pEffectChain; // 0x80
    uint64_t uiLastPositionSetTime; // 0x88
    uint32_t uiSoundID;             // 0x90
    uint32_t uiSoundTypeFlags;      // 0x94
    uint32_t uiStateFlags;          // 0x98
    uint32_t uiSourceID;            // 0x9C
    uint32_t uiAlternateID;         // 0xA0
    float fCurrentVolume;           // 0xA4
    float fDistanceToListener;      // 0xA8
    float fInitialFrequencyMult;    // 0xAC
    float fCurrentFreqModifier;     // 0xB0
    uint16_t usStaticAttenuation;   // 0xB4
    uint16_t usSystemAttenuation;   // 0xB6
    uint16_t usDistanceAttenuation; // 0xB8
    uint16_t usFaderAttenuation;    // 0xBA
    uint8_t ucFreqBase;             // 0xBC
    uint8_t ucFreqVariance;         // 0xBD
    uint8_t ucPriority;             // 0xBE
    uint8_t ucMaxDistCoeff;         // 0xBF
    uint8_t ucReverbIndex;          // 0xC0

    bool GetStateFlag(unsigned int auiBit) const {
        return ((uiStateFlags >> auiBit) & 1) != 0;
    }

    void SetStateFlag(unsigned int auiBit, bool abValue) {
        if (abValue) {
            uiStateFlags |= (1u << auiBit);
        } else {
            uiStateFlags &= ~(1u << auiBit);
        }
    }
};

template <class T, unsigned int N>
class BSTSmallArray {
public:
    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union {
        T* pHeap;
        T aLocal[N];
    };
    BSTArrayBase base;

    T* QBuffer() {
        return bLocal ? aLocal : pHeap;
    }

    T& operator[](unsigned int auiIndex) {
        return QBuffer()[auiIndex];
    }

    unsigned int QSize() const {
        return base.size;
    }
};

namespace BSTArrayInternal {

// 4-byte specialization of BSTArrayInternal::SwapItems<T, sizeof(T)>::Swap
template <class T>
void SwapFourByteItems(T* apFirst, T* apSecond)
{
    // Q14: typed pointer locals reproduce the r8/ecx register assignment in the swap
    uint32_t* pFirst = (uint32_t*)apFirst;
    uint32_t* pSecond = (uint32_t*)apSecond;
    uint32_t uiTemp = *pFirst;
    *pFirst = *pSecond;
    *pSecond = uiTemp;
}

}

namespace BSAudioManager {

class SyncedPlaybackManager {
public:
    BSTArrayHeapAllocator syncFamiliesAlloc;
    BSTArrayBase syncFamiliesBase;

private:
    BSGameSound* GetSoundForID(unsigned int auiSoundID);
    bool PromoteNextBoss(BSTSmallArray<unsigned int, 2>& arFamily, BSGameSound& arOldBoss);
};

// src: PC_PDB_2019 0x141ac8c30
bool SyncedPlaybackManager::PromoteNextBoss(BSTSmallArray<unsigned int, 2>& arFamily, BSGameSound& arOldBoss)
{
    bool bPromoted = false;
    unsigned int uiCount = arFamily.QSize();
    unsigned int uiOldBossID = arOldBoss.uiSoundID;
    unsigned int uiNewBossID = 0xFFFFFFFFu;
    unsigned int uiNewBossIndex = 0xFFFFFFFFu;

    for (unsigned int i = 0; i < uiCount && uiNewBossIndex == 0xFFFFFFFFu; ++i) {
        unsigned int uiSoundID = arFamily[i];
        if (uiSoundID != uiOldBossID) {
            BSGameSound* pSound = GetSoundForID(uiSoundID);
            if (pSound->GetStateFlag(7)) {
                uiNewBossID = pSound->uiSoundID;
                uiNewBossIndex = i;
            }
        }
    }

    if (uiNewBossIndex != 0xFFFFFFFFu) {
        bPromoted = true;
        BSTArrayInternal::SwapFourByteItems(&arFamily[uiNewBossIndex], &arFamily[0]);
        if (arOldBoss.GetStateFlag(18)) {
            BSGameSound* pNewBoss = GetSoundForID(uiNewBossID);
            arOldBoss.SetStateFlag(18, false);
            pNewBoss->SetStateFlag(18, true);
        }
    }

    return bPromoted;
}

}
}   // namespace ns_BSAudioManager_SyncedPlaybackManager_PromoteNextBoss

// @f4 0x141ac8d60
namespace ns_BSAudioManager_SyncedPlaybackManager_dtor {
// Tears down an array: every element is visited by BSTArray_ForEach_BSContainer_ArrayElementDeleter_BSTSmallArray_u_int_2 with an empty functor, the heap block is freed
// (the clear is inlined twice, once from the owner and once from the array), then the count and the allocator are
// destroyed through their placeholder destructors.
struct ElementDestroyer
{
	ElementDestroyer() {}
};

struct ArrayOwner
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase m_base;                // 10

	void Clear()
	{
		if (m_allocator.data)
		{
			m_allocator.Deallocate();
			BSTArrayBase& base = m_base;
			base.size = 0;
		}
	}

	void BSAudioManager_SyncedPlaybackManager_dtor();
};

void BSTArray_ForEach_BSContainer_ArrayElementDeleter_BSTSmallArray_u_int_2(ArrayOwner* a_array, const ElementDestroyer& a_functor);
void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator);

void ArrayOwner::BSAudioManager_SyncedPlaybackManager_dtor()
{
	BSTArray_ForEach_BSContainer_ArrayElementDeleter_BSTSmallArray_u_int_2(this, ElementDestroyer());
	Clear();
	Clear();
	BSTArrayBase_dtor(&m_base);
	BSTArrayHeapAllocator_dtor(&m_allocator);
}
}   // namespace ns_BSAudioManager_SyncedPlaybackManager_dtor

// @f4 0x141ac8dc0
namespace ns_BSAudioManager_SyncedPlaybackManager_AddToFamily {
// src: PC_PDB_2019 0x141ac8dc0

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

struct SmallArray
{
    uint32_t capacityAndFlags;
    uint8_t unk04[4];
    void* data;
    BSTArrayBase base;
};

struct Lookup
{
    SmallArray** result;
    uint32_t value;
};

struct OuterArray
{
    void* data;
    uint32_t capacity;
    uint8_t unk0c[4];
    BSTArrayBase base;
};

struct Functor
{
    void* vtable;
    void* allocator;
};

union StackSlot
{
    Lookup lookup;
    Functor functor;
};

extern "C" void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
extern "C" void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
extern "C" SmallArray* BSTSmallArray_unsigned_int_2_ctor_u_int(void* memory, uint32_t mode);
extern "C" void BSTArray_ForEach_lambda_5c0da078(OuterArray* array, Lookup* lookup);

static inline uint32_t AddUninitialized_141ac8dc0(BSTArrayBase* base, Functor& functor, void* vtable, void* allocator, uint32_t capacity, uint32_t itemSize)
{
    functor.vtable = vtable;
    functor.allocator = allocator;
    return base->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, itemSize);
}

static inline void StoreInt(SmallArray* small, uint32_t index, uint32_t value)
{
    uint32_t* data = (small->capacityAndFlags & 0x80000000)
        ? reinterpret_cast<uint32_t*>(&small->data)
        : static_cast<uint32_t*>(small->data);
    uint32_t* slot = data + index;
    if (slot)
        *slot = value;
}

static inline void StorePointer(OuterArray* array, uint32_t index, SmallArray* value)
{
    void** slot = reinterpret_cast<void**>(array->data) + index;
    if (slot)
        *slot = value;
}

void BSAudioManager_SyncedPlaybackManager_AddToFamily(OuterArray* array, uint32_t value1, uint32_t value2)
{
    uint32_t firstValue = value1;
    SmallArray* found;
    SmallArray** result = &found;
    StackSlot slot;
    slot.lookup.result = result;
    uint32_t secondValue = value2;
    OuterArray* target = array;
    slot.lookup.value = firstValue;
    found = 0;
    BSTArray_ForEach_lambda_5c0da078(array, &slot.lookup);
    SmallArray* small = found;
    uint8_t* smallVtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
    if (!small)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false);
        small = memory ? BSTSmallArray_unsigned_int_2_ctor_u_int(memory, 2) : 0;
        uint32_t capacity = small->capacityAndFlags & 0x7fffffff;
        uint32_t index = AddUninitialized_141ac8dc0(&small->base, slot.functor, smallVtable, small, capacity, 4);
        if (index != 0xffffffff)
            StoreInt(small, index, firstValue);
        uint32_t outerCapacity = target->capacity;
        uint32_t outerIndex = AddUninitialized_141ac8dc0(&target->base, slot.functor, BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, target, outerCapacity, 8);
        if (outerIndex != 0xffffffff)
            StorePointer(target, outerIndex, small);
    }
    uint32_t capacity = small->capacityAndFlags & 0x7fffffff;
    uint32_t index = AddUninitialized_141ac8dc0(&small->base, slot.functor, smallVtable, small, capacity, 4);
    if (index != 0xffffffff)
        StoreInt(small, index, secondValue);
}
}   // namespace ns_BSAudioManager_SyncedPlaybackManager_AddToFamily

// @f4 0x141ac8f50
namespace ns_BSAudioManager_SyncedPlaybackManager_Remove {
class BSGameSound {
public:
    unsigned char soundData[0x90];
    uint32_t soundID;
};

class MemoryManager {
public:
    void Deallocate(void* block, bool aligned);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* storage, uint32_t* initState);
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
    uint32_t capacity;
};

template <unsigned InlineStorageSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* heapItems;
        unsigned char inlineItems[InlineStorageSize];
    } storage;

    void* GetData() const
    {
        return (capacity & 0x80000000u) ? const_cast<unsigned char*>(storage.inlineItems) : storage.heapItems;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void RemoveFast(uint32_t index, uint32_t count)
    {
        const uint32_t remaining = size - index - count;
        const uint32_t moved = remaining < count ? remaining : count;
        const uint32_t source = size - moved;
        MoveItems(this->GetData(), index, source, moved, sizeof(T));
        size -= count;
    }
};

template <class T, unsigned InlineCapacity>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<InlineCapacity * sizeof(T)>> {
public:
    ~BSTSmallArray()
    {
        if (this->GetData()) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    static void operator delete(void* block)
    {
        MemoryManager::GetSingleton().Deallocate(block, false);
    }
};

template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        const uint32_t remaining = size - index - count;
        const uint32_t moved = remaining < count ? remaining : count;
        const uint32_t source = size - moved;
        MoveItems(data, index, source, moved, sizeof(T));
        size -= count;
    }
};

class BSAudioManager {
public:
    class SyncedPlaybackManager {
    public:
        void Remove(BSGameSound& sound);

    private:
        bool PromoteNextBoss(BSTSmallArray<uint32_t, 2>& family, BSGameSound& removedBoss);

        BSTArray<BSTSmallArray<uint32_t, 2>*, BSTArrayHeapAllocator> families;
    };
};

struct FindSyncFamily {
    BSTSmallArray<uint32_t, 2>*& result;
    uint32_t soundID;

    FindSyncFamily(BSTSmallArray<uint32_t, 2>*& result, uint32_t soundID) : result(result), soundID(soundID)
    {
        result = nullptr;
    }
};

extern "C" int BSTArray_ForEach_lambda_5c0da078(BSTArray<BSTSmallArray<uint32_t, 2>*, BSTArrayHeapAllocator>& families, FindSyncFamily& find);

// src: PC_PDB_2019 0x141ac8f50
void BSAudioManager::SyncedPlaybackManager::Remove(BSGameSound& sound)
{
    const uint32_t soundID = sound.soundID;
    BSTSmallArray<uint32_t, 2>* family;
    {
        BSTSmallArray<uint32_t, 2>* found;
        FindSyncFamily find(found, soundID);
        BSTArray_ForEach_lambda_5c0da078(families, find);
        family = found;
    }
    if (family) {
        uint32_t memberIndex = uint32_t(-1);
        int32_t i = 0;
        if (family->size) {
            do {
                if (memberIndex != uint32_t(-1)) {
                    break;
                }
                const auto* items = (family->capacity & 0x80000000u)
                                        ? family->storage.inlineItems
                                        : static_cast<const unsigned char*>(family->storage.heapItems);
                if (reinterpret_cast<const uint32_t*>(items)[i] == soundID) {
                    memberIndex = static_cast<uint32_t>(i);
                }
                ++i;
            } while (static_cast<uint32_t>(i) < family->size);
        }

        family->RemoveFast(memberIndex, 1);
        if (static_cast<const BSTArrayBase&>(*family).size == 0) {
            uint32_t familyIndex = uint32_t(-1);
            for (uint32_t i = 0; i < families.size && familyIndex == uint32_t(-1); ++i) {
                if (families[i] == family) {
                    familyIndex = i;
                }
            }

            families.RemoveFast(familyIndex, 1);
            delete family;
        } else if (memberIndex == 0) {
            PromoteNextBoss(*family, sound);
        }
    }
}
}   // namespace ns_BSAudioManager_SyncedPlaybackManager_Remove

// @f4 0x141ac9450
namespace ns_BSAudioManager_SyncedPlaybackManager_HandlePauseUnpause {
// BSAudio/BSAudioManager.cpp
// src: PC_PDB_2019 0x141ac9450

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiSeed);
}

class BSGameSound
{
public:
    virtual ~BSGameSound();

    void Pause(bool abFromCategory);
    void UnPause(bool abFromCategory);

    void* unk08;                          // 0x08: BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    NiPoint3 vBeamEnd;                    // 0x30
    NiPoint3 BackupPosition;              // 0x3c
    void* unk48;                          // 0x48: BSResource::ID File
    void* unk50;
    void* unk58;                          // 0x58: SoundMessageList QueuedMessages
    void* unk60;
    void* spSource;                       // 0x68
    const void* pCategory;                // 0x70
    const void* pOutputModel;             // 0x78
    const void* pEffectChain;             // 0x80
    unsigned __int64 uiLastPositionSetTime;   // 0x88
    unsigned int uiSoundID;               // 0x90
    unsigned int uiSoundTypeFlags;        // 0x94
    unsigned int uiStateFlags;            // 0x98
    unsigned int uiSourceID;              // 0x9c
    unsigned int uiAlternateID;           // 0xa0
    float fCurrentVolume;                 // 0xa4
    float fDistanceToListener;            // 0xa8
    float fInitialFrequencyMult;          // 0xac
    float fCurrentFreqModifier;           // 0xb0
    unsigned short usStaticAttenuation;   // 0xb4
    unsigned short usSystemAttenuation;   // 0xb6
    unsigned short usDistanceAttenuation; // 0xb8
    unsigned short usFaderAttenuation;    // 0xba
    unsigned char ucFreqBase;             // 0xbc
    unsigned char ucFreqVariance;         // 0xbd
    unsigned char ucPriority;             // 0xbe
    unsigned char ucMaxDistCoeff;         // 0xbf
    unsigned char ucReverbIndex;          // 0xc0
};

template <unsigned int T>
class BSTSmallArrayHeapAllocator;

template <>
class BSTSmallArrayHeapAllocator<8>
{
public:
    unsigned int m_uiCapacity;            // 0x00: high bit marks inline storage
    union                                 // 0x08
    {
        void* m_pvHeapData;
        unsigned char m_aucBuffer[8];
    };
};

template <class T, class T1>
class BSTArray;

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    // Q14: pointer-wrapper iterator matches the original register allocation (it in rbx, sound ID in esi, manager in rdi).
    struct iterator
    {
        T* p;
        iterator(T* apPtr) : p(apPtr) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& arOther) const { return p != arOther.p; }
    };

    T* QBuffer()
    {
        return (m_uiCapacity & 0x80000000) ? (T*)m_aucBuffer : (T*)m_pvHeapData;
    }

    bool empty() const { return size == 0; }

    iterator begin() { return iterator(empty() ? nullptr : QBuffer()); }
    iterator end() { return iterator(empty() ? nullptr : QBuffer() + size); }
};

// Closure of the GetSyncFamily search lambda passed to SyncFamilies.ForEach (0x141ad7260).
class lambda_5c0da07845efcd8ae3b243489e475e74
{
public:
    BSTSmallArray<unsigned int, 2>** ppFamily;   // 0x00
    unsigned int uiSoundID;                      // 0x08

    BSContainer::ForEachResult operator()(BSTSmallArray<unsigned int, 2>* apFamily) const;
};

template <class T, class T1>
class BSTArray : public T1, public BSTArrayBase
{
public:
    template <class Func>
    BSContainer::ForEachResult ForEach(const Func& arFunc);
};

class BSAudioManager;

extern BSAudioManager* tManagerInstanceS;   // BSAudioManager* _tManagerInstanceS

class BSAudioManager
{
public:
    static BSAudioManager* GetInstance() { return tManagerInstanceS; }

    struct ActiveSoundEntry
    {
        unsigned int uiSoundID;           // 0x00
        BSGameSound* pSound;              // 0x08
        ActiveSoundEntry* pNext;          // 0x10
    };

    struct ActiveSoundMap
    {
        unsigned int m_uiSize;            // 0x30
        unsigned int m_uiBucketCount;     // 0x34
        ActiveSoundEntry* unk38;
        ActiveSoundEntry* m_pEndEntry;    // 0x40: sentinel terminating each chain
        void* unk48;
        ActiveSoundEntry* m_pBuckets;     // 0x50

        ActiveSoundEntry* Find(unsigned int uiCRC, unsigned int auiSoundID) const
        {
            ActiveSoundEntry* pResult = nullptr;

            if (m_pBuckets)
            {
                ActiveSoundEntry* pEntry = &m_pBuckets[uiCRC & (m_uiBucketCount - 1)];
                if (pEntry && pEntry->pNext)
                {
                    do
                    {
                        if (pEntry->uiSoundID == auiSoundID)
                        {
                            pResult = pEntry;
                            break;
                        }

                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != m_pEndEntry);
                }
            }

            return pResult;
        }
    };

    class SyncedPlaybackManager
    {
    public:
        bool HandlePauseUnpause(BSGameSound& arSound, bool abPausing, bool abFromCategory);

    private:
        typedef BSTSmallArray<unsigned int, 2> SyncFamily;

        SyncFamily* GetSyncFamily(unsigned int auiSoundID)
        {
            SyncFamily* pFamily = nullptr;
            lambda_5c0da07845efcd8ae3b243489e475e74 kFind = { &pFamily, auiSoundID };
            SyncFamilies.ForEach(kFind);
            return pFamily;
        }

        BSGameSound* GetSoundForID(unsigned int auiSoundID)
        {
            BSAudioManager* pManager = BSAudioManager::GetInstance();
            BSGameSound* pSound = nullptr;
            unsigned int uiCRC;
            BSCRC32::GenerateCRC(uiCRC, auiSoundID, 0);

            BSAudioManager::ActiveSoundEntry* pEntry = pManager->m_SoundTable.Find(uiCRC, auiSoundID);
            if (pEntry)
                pSound = pEntry->pSound;

            return pSound;
        }

        BSTArray<SyncFamily*, BSTArrayHeapAllocator> SyncFamilies;   // 0x00
    };

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    ActiveSoundMap m_SoundTable;          // 0x30
};

bool BSAudioManager::SyncedPlaybackManager::HandlePauseUnpause(BSGameSound& arSound, bool abPausing, bool abFromCategory)
{
    // Q14: __restrict lets pFamily share home slot 0 ([rsp+0x60]) with uiCRC across the dereference *it.
    SyncFamily* __restrict pFamily = GetSyncFamily(arSound.uiSoundID);
    if (pFamily)
    {
        SyncFamily::iterator it = pFamily->begin();
        SyncFamily::iterator itEnd = pFamily->end();
        // Q14: explicit empty/non-empty returns keep the two separate return-true epilogues (+0x135 and +0x159).
        if (it != itEnd)
        {
            do
            {
                BSGameSound* pSound = GetSoundForID(*it);
                if (abPausing)
                    pSound->Pause(abFromCategory);
                else
                    pSound->UnPause(abFromCategory);
                ++it;
            } while (it != itEnd);
            return true;
        }
        return true;
    }

    return false;
}
}   // namespace ns_BSAudioManager_SyncedPlaybackManager_HandlePauseUnpause

// @f4 0x141ac95d0
namespace ns_BSAudioManager_SyncedPlaybackManager_HandleStop {
template <class T, unsigned int N>
class BSTSmallArray {
public:
    uint32_t uiCapacity;
    union {
        T* pHeap;
        T kLocal[N];
    };
    uint32_t uiSize;

    T* QData() { return (uiCapacity & 0x80000000) ? kLocal : pHeap; }
    T& operator[](unsigned int i) { return QData()[i]; }
};

typedef BSTSmallArray<unsigned int, 2> SyncFamily;

class BSGameSound;

struct FindFamilyFunctor {
    SyncFamily** ppFamily;
    unsigned int uiSoundID;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool ForEach(FindFamilyFunctor& arFunctor);
};

class BSGameSound {
public:
    void StopSyncedPlayback(BSGameSound* apBoss);
    void* vtbl00;
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88;
    unsigned int uiSoundID;
};

class BSAudioManager {
public:
    class SyncedPlaybackManager {
    public:
        bool HandleStop(BSGameSound& arSound);
    private:
        bool PromoteNextBoss(SyncFamily& arFamily, BSGameSound& arSound);
        BSGameSound* GetSoundForID(unsigned int auiID);
        SyncFamily* FindFamily(unsigned int auiID) {
            SyncFamily* pFamily = 0;
            FindFamilyFunctor kFunctor = { &pFamily, auiID };
            SyncFamilies.ForEach(kFunctor);
            return pFamily;
        }
        BSTArray<SyncFamily*, BSTArrayHeapAllocator> SyncFamilies;
    };
};

// src: PC_PDB_2019 0x141ac95d0
bool BSAudioManager::SyncedPlaybackManager::HandleStop(BSGameSound& arSound) {
    unsigned int uiID = arSound.uiSoundID;
    SyncFamily* pFamily = FindFamily(uiID);
    bool bResult = false;
    if (pFamily) {
        int iIndex = -1;
        for (unsigned int i = 0; i < pFamily->uiSize && iIndex == -1; ++i) {
            if ((*pFamily)[i] == uiID)
                iIndex = i;
        }
        bool bFailed = false;
        if (iIndex == 0)
            bFailed = !PromoteNextBoss(*pFamily, arSound);
        if (!bFailed) {
            arSound.StopSyncedPlayback(GetSoundForID((*pFamily)[0]));
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSAudioManager_SyncedPlaybackManager_HandleStop

// @f4 0x141ac9a70
namespace ns_BSAudioManager_QInstance {
extern void* tManagerInstanceS;

void* BSAudioManager_QInstance()
{
    return tManagerInstanceS;
}
}   // namespace ns_BSAudioManager_QInstance

// @f4 0x141ac9a80
namespace ns_BSAudioManager_QPlatformInstance {
extern void* tPlatformInstanceS;

void* BSAudioManager_QPlatformInstance()
{
    return tPlatformInstanceS;
}
}   // namespace ns_BSAudioManager_QPlatformInstance

// @f4 0x141ac9a90
namespace ns_BSAudioManager_QInitialized {
extern void* tManagerInstanceS;
extern void* tPlatformInstanceS;

bool BSAudioManager_QInitialized()
{
    if (tManagerInstanceS != 0) {
        if (tPlatformInstanceS != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSAudioManager_QInitialized

// @f4 0x141aca2e0
namespace ns_BSAudioManager_SuspendAudioThread {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct BackgroundTaskThread {
    char pad00[0x58];
    void* finishedEvent;
    char pad60;
    bool stopped;
};

struct BackgroundTaskOwner {
    char pad000[0x1a0];
    BackgroundTaskThread* thread;
};

extern char NiPoint3_ZERO_2[];
void BSAudioManager_ComposeMessage(BackgroundTaskOwner* owner, int type, void* arg0, void* arg1, void* arg2, void* arg3, void* callback);

// src: reasoned name (posts a request to the worker thread, then waits on its event)
void BackgroundTaskOwner_PostAndWait(BackgroundTaskOwner* owner)
{
    if (owner->thread && !owner->thread->stopped) {
        BSAudioManager_ComposeMessage(owner, 0x20, 0, 0, 0, 0, NiPoint3_ZERO_2);
        WaitForSingleObject(owner->thread->finishedEvent, 0xFFFFFFFF);
    }
}
}   // namespace ns_BSAudioManager_SuspendAudioThread

// @f4 0x141aca350
namespace ns_BSAudioManager_ResumeAudioThread {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);

struct Worker {
    char unk00[0x40];
    int active;        // 40
    char unk44[0xc];
    void* semaphore;   // 50
    char unk58[9];
    bool waiting;      // 61
};

struct Object {
    char unk000[0x1a0];
    Worker* worker;  // 1a0
};

// src: Windows import (ReleaseSemaphore); wakes the worker once when it is active and waiting. Name unknown.
void BSAudioManager_ResumeAudioThread(const Object* object)
{
    Worker* worker = object->worker;
    if (worker && worker->active && worker->waiting) {
        ReleaseSemaphore(worker->semaphore, 1, 0);
    }
}
}   // namespace ns_BSAudioManager_ResumeAudioThread

// @f4 0x141aca390
namespace ns_BSAudioManager_SetAudioThreadSleepTime {
// The part's setting at +0x64.  src: reasoned name
struct Part {
    char unknown000[0x64];
    uint32_t setting;
};

// An object with an optional part at +0x1a0.  src: reasoned name
struct Owner {
    char unknown000[0x1a0];
    Part* part;

    void BSAudioManager_SetAudioThreadSleepTime(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::BSAudioManager_SetAudioThreadSleepTime(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_BSAudioManager_SetAudioThreadSleepTime

// @f4 0x141aca3b0
namespace ns_BSAudioManager_GetAudioThreadSleepTime {
struct Obj {
    char m_pad_0x0[0x1a0];
    char* m_value;
};

int BSAudioManager_GetAudioThreadSleepTime(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x64) : 0; }
}   // namespace ns_BSAudioManager_GetAudioThreadSleepTime

// @f4 0x141aca530
namespace ns_BSAudioManager_GetSoundHandleByName {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x228];
    void* m228; // +0x228
};

struct Object2
{
    unsigned int m0; // +0x0
    uint8_t m4;
    uint8_t m4_hi; // +0x4
};

struct StackObj50
{
    void* m0; // +0x0
};

void BSAudioManager_GetSoundHandle(Object*, void*, void*, float, int, void*);

void BSAudioManager_GetSoundHandleByName(Object* apArg1, Object2* apArg2, void* apArg3, float apArg4, int apArg5, void* apArg6)
{
    StackObj50 tmp;
    void* value = apArg1->m228;
    tmp.m0 = 0;
    if (value != 0)
    {
        if ((((unsigned char (*)(void*, void*))value)(apArg3, &tmp)) != 0)
        {
            BSAudioManager_GetSoundHandle(apArg1, apArg2, tmp.m0, apArg4, apArg5, apArg6);
            return;
        }
    }
    apArg2->m0 = 0xffffffff;
    apArg2->m4 = 0x0; apArg2->m4_hi = 0x0;
}
}   // namespace ns_BSAudioManager_GetSoundHandleByName

// @f4 0x141aca790
namespace ns_BSAudioManager_GetSoundHandleFromResolution {
struct Request {
    uint8_t unk00[0x14];
    uint32_t type;
};

struct Task {
    uint8_t unk00[0x90];
    uint32_t id;
};

struct TaskHandle {
    uint32_t id;
    uint16_t generation;
    uint16_t unk06;
};

extern volatile long uiNextID_2;
extern uint8_t StateMapRWLock;
extern uint8_t NiPoint3_ZERO_2;

Task* GetGameSoundFromResolution(Request* request, uint32_t flags, uint32_t serial);
void SetInitialMapEntry_BSAudioManager(uint32_t id, uint32_t type, void* table, void* list);

struct TaskQueue {
    bool BSAudioManager_GetSoundHandleFromResolution(TaskHandle* handle, Request* request, uint32_t flags);
    void BSAudioManager_ComposeMessage(uint32_t message, uint32_t id, void* data, Task* task, void* extra, void* tag);

    uint8_t unk00[0x58];
    uint8_t list[8];
};

// Creates a task for the request and posts its start message.
bool TaskQueue::BSAudioManager_GetSoundHandleFromResolution(TaskHandle* handle, Request* request, uint32_t flags) {
    uint32_t serial = _InterlockedIncrement(&uiNextID_2);
    Task* task = GetGameSoundFromResolution(request, flags, serial);
    if (task) {
        SetInitialMapEntry_BSAudioManager(task->id, request->type, &StateMapRWLock, list);
        BSAudioManager_ComposeMessage(0x16, task->id, 0, task, 0, &NiPoint3_ZERO_2);
        TaskHandle result;
        result.id = task->id;
        result.generation = 0;
        *handle = result;
    }
    return task != 0;
}
}   // namespace ns_BSAudioManager_GetSoundHandleFromResolution

// @f4 0x141acab90
namespace ns_BSAudioManager_RegisterObjectOutputOverride {
class NiAVObject;              // src: PDB 1.10.155
class BSISoundOutputModel;     // src: PDB 1.10.155

// CRC of the object pointer, written to apCRC.  src: PC_PDB_2019 0x141b10830
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* apCRC, NiAVObject const* apValue, unsigned int auiSeed);

// Value functor that drops the value it replaced.  src: PC_PDB_2019
struct NoOpPreviousValueFunctor {};

// Stores aKey/aValue in the entry the hash selects.  src: PC_PDB_2019 0x141ada930
char BSTScatterTableKernel_SetAt_BSAudioManager_11(void* apKernel, void* apEntries, unsigned int auiHash,
                   NiAVObject const* const* apKey, BSISoundOutputModel const* const* apValue,
                   NoOpPreviousValueFunctor* apPreviousValueFunctor);

// Grows the entry table.  src: PC_PDB_2019 0x141ae7200
void BSTScatterTableBase_Rehash_BSAudioManager_11(void* apKernel);

// The table a scatter-table map keeps; its kernel follows the map's traits base.
class BSTScatterTableKernel {
public:
    unsigned char ucTraits;   // +0x00
    unsigned int uiSize;      // +0x04
    unsigned int uiFree;      // +0x08
    unsigned int uiLastFree;  // +0x0C
    void* pTerminator;        // +0x10
    void* pvAllocator;        // +0x18
    void* pTable;             // +0x20
};

// src: PC_PDB_2019 (BSTHashMap<Key,Value,BSTDefaultScatterTable>)
template <class Key, class Value>
class BSTHashMap {
public:
    void* pTraits;                 // +0x00
    BSTScatterTableKernel Table;   // +0x08
};

class BSGameSound;    // src: PDB 1.10.155
class BSSoundInfo;    // src: PDB 1.10.155

class BSAudioManager {
public:
    void RegisterObjectOutputOverride(NiAVObject const* apObj, BSISoundOutputModel const* apAlternateOutput);
    // src: PC_PDB_2019 0x141acab90

    int iMessageListIndex;                                     // 0x000
    int iMessageProcessingListIndex;                           // 0x004
    void* pMessages[2];                                        // 0x008
    void* pFreeMessages;                                       // 0x018
    void* pGarbageMessages;                                    // 0x020
    BSTHashMap<unsigned int, BSGameSound*> SoundMap;           // 0x028
    BSTHashMap<unsigned int, BSSoundInfo*> SoundStateMap;      // 0x058
    BSTHashMap<unsigned int, void*> MovingRefrMap;             // 0x088
    BSTHashMap<NiAVObject const*, BSISoundOutputModel const*> OutputOverrideMap;  // 0x0B8
};

// The lock the output override map is written under.  src: PC_PDB_2019 (anonymous namespace, 0x145b0d400)
extern BSSpinLock OutputOverrideLock;

void BSAudioManager::RegisterObjectOutputOverride(NiAVObject const* apObj, BSISoundOutputModel const* apAlternateOutput)
{
    if (!apObj)
        return;

    unsigned int uiCRC;
    NoOpPreviousValueFunctor previousValueFunctor;

    NiAVObject const* pObject = apObj;          // the object the hash is taken from
    OutputOverrideLock.Lock();
    BSTScatterTableKernel& table = OutputOverrideMap.Table;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&uiCRC, pObject, 0);
    unsigned int uiHash = uiCRC;                // the hash the table probes with
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_11(&table, table.pTable, uiHash, &apObj, &apAlternateOutput, &previousValueFunctor))
        BSTScatterTableBase_Rehash_BSAudioManager_11(&table);
    OutputOverrideLock.Unlock();
}
}   // namespace ns_BSAudioManager_RegisterObjectOutputOverride

// @f4 0x141acac80
namespace ns_BSAudioManager_UnRegisterObjectOutputOverride {
// Acquires the global lock.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* aLock, unsigned int aUnused);

// Computes the lookup hash into the caller's slot.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* aOut, unsigned long long aKey, bool aFlag);

// The global table lock.  src: reasoned name
extern "C" BSSpinLock OutputOverrideLock;

// One chained hash node: key, payload, next link.
// src: reasoned name
struct HashNode
{
    unsigned long long m_uiKey;  // +0x00
    void* m_pValue;              // +0x08
    HashNode* m_pNext;           // +0x10
};

// The chained hash table.
// src: reasoned name
struct HashTable
{
    char pad0[0xC4];
    unsigned int m_uiMask;       // +0xC4
    unsigned int m_uiCount;      // +0xC8
    char padCC[0x04];
    HashNode* m_pSentinel;       // +0xD0
    char padD8[0x08];
    HashNode* m_pBuckets;        // +0xE0
};

// Removes the node holding the key from the table's bucket chain.
// src: reasoned name
void BSAudioManager_UnRegisterObjectOutputOverride(HashTable* self, unsigned long long aKey)
{
    BSSpinLock_Lock(&OutputOverrideLock, 0);

    unsigned int hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, aKey, false);

    HashNode* buckets = self->m_pBuckets;
    if (buckets != NULL)
    {
        unsigned int index = hash & (self->m_uiMask - 1);
        HashNode* bucket = &buckets[index];
        if (bucket->m_pNext != NULL)
        {
            HashNode* previous = NULL;
            HashNode* node = bucket;
            do
            {
                if (node->m_uiKey == aKey)
                    goto found;
                previous = node;
                node = node->m_pNext;
            } while (node != self->m_pSentinel);
            goto unlock;

        found:

            HashNode* next = node->m_pNext;
            HashNode* sentinel = self->m_pSentinel;
            if (next == sentinel)
            {
                if (previous != NULL)
                    previous->m_pNext = sentinel;
                node->m_pNext = NULL;
            }
            else
            {
                node->m_pNext = NULL;
                memcpy_s(node, sizeof(HashNode), next, sizeof(HashNode));
                next->m_pNext = NULL;
            }
            ++self->m_uiCount;
        }
    }

unlock:
    uint32_t oldCount = OutputOverrideLock.lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0)
    {
        OutputOverrideLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&OutputOverrideLock.lockCount, newCount, oldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&OutputOverrideLock.lockCount);
    }
}
}   // namespace ns_BSAudioManager_UnRegisterObjectOutputOverride

// @f4 0x141acaee0
namespace ns_BSAudioManager_GetOPMFrequencyOverride {
struct Member {
    uint64_t value;
};
struct Owner {
    uint8_t pad00[0xf0];
    Member member;   // f0
};
void BSTScatterTableBase_GetAtImpl_BSISoundOutputModel_float(Member* member, void* const* item);

void BSAudioManager_GetOPMFrequencyOverride(Owner* owner, void* item)
{
    BSTScatterTableBase_GetAtImpl_BSISoundOutputModel_float(&owner->member, &item);
}
}   // namespace ns_BSAudioManager_GetOPMFrequencyOverride

// @f4 0x141acaf10
namespace ns_BSAudioManager_SetLocationOverride {
uint64_t BSAudioManager_ComposeMessage(uint64_t, uint32_t, uint32_t, uint32_t, uint64_t, uint64_t, uint64_t);

void BSAudioManager_SetLocationOverride(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg2 == 0) {
        return;
    }
    BSAudioManager_ComposeMessage(arg1, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x32), 0, 0, arg2, 0, arg3);
    return;
}
}   // namespace ns_BSAudioManager_SetLocationOverride

// @f4 0x141acaf50
namespace ns_BSAudioManager_ClearLocationOverride {
template <int N>
struct F4Skip {
    F4Skip<N / 2> a;
    F4Skip<N - N / 2> b;
};

template <>
struct F4Skip<1> {
    uint8_t x;
};

struct RenderCommand;

struct RenderCommandList {
    void PushBack(RenderCommand* cmd);
};

struct S141acaf50 {
    int32_t m_o0;
    F4Skip<4> s4;
    RenderCommandList* m_o8[1];
    F4Skip<0x1fc> s10;
    uint8_t m_o20c;
};

extern BSSpinLock MessageSpinLock_2;
extern uint8_t NiPoint3_ZERO_2;
RenderCommand* BSAudioManager_AcquireMessage(S141acaf50* a1, uint32_t a2, void* a3, void* a4, void* a5, uint64_t a6, void* a7);

void BSAudioManager_ClearLocationOverride(S141acaf50* a1, void* a2) {
    if (!a2) {
        return;
    }
    if (a1->m_o20c & 1) {
        MessageSpinLock_2.Lock(nullptr);
        RenderCommand* cmd = BSAudioManager_AcquireMessage(a1, 0x33, nullptr, nullptr, a2, 0, &NiPoint3_ZERO_2);
        a1->m_o8[a1->m_o0]->PushBack(cmd);
        MessageSpinLock_2.Unlock();
    }
}
}   // namespace ns_BSAudioManager_ClearLocationOverride

// @f4 0x141acb010
namespace ns_BSAudioManager_Play {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock MessageSpinLock_2;
// src: reasoned name
extern char NiPoint3_ZERO_2[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_Play(uint32_t value);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0x8 to the current target while posting is enabled.
void EventSource::BSAudioManager_Play(uint32_t value)
{
    if (flags & 1) {
        AutoLock guard(&MessageSpinLock_2);
        void* event = BSAudioManager_AcquireMessage(this, 0x8, value, 0, 0, 0, NiPoint3_ZERO_2);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace ns_BSAudioManager_Play

// @f4 0x141acb0d0
namespace ns_BSAudioManager_PlayAfter {
extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

struct RenderCommand {};
struct RenderCommandList {
    void PushBack(RenderCommand* cmd);
};

extern BSSpinLock MessageSpinLock_2;
extern uint8_t NiPoint3_ZERO_2;

struct Self {
    int32_t idx;
    uint32_t unk4;
    RenderCommandList* cmdLists[2];
    uint8_t unk18[0x20c - 0x18];
    uint8_t flags20c;
};

extern RenderCommand* BSAudioManager_AcquireMessage(Self* self, uint32_t op, uint32_t a, uint64_t t, uint64_t b, uint64_t c, void* d);

void BSAudioManager_PlayAfter(Self* self, uint32_t arg2, uint64_t arg3) {
    uint64_t now = GetTickCount64();
    uint64_t t = now + (arg3 < 10000 ? arg3 : 10000);
    if (self->flags20c & 1) {
        MessageSpinLock_2.Lock();
        RenderCommand* cmd = BSAudioManager_AcquireMessage(self, 0xc, arg2, t, 0, 0, &NiPoint3_ZERO_2);
        self->cmdLists[self->idx]->PushBack(cmd);
        MessageSpinLock_2.Unlock();
    }
}
}   // namespace ns_BSAudioManager_PlayAfter

// @f4 0x141acb1a0
namespace ns_BSAudioManager_Pause {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock MessageSpinLock_2;
// src: reasoned name
extern char NiPoint3_ZERO_2[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_Pause(uint32_t value);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0x9 to the current target while posting is enabled.
void EventSource::BSAudioManager_Pause(uint32_t value)
{
    if (flags & 1) {
        AutoLock guard(&MessageSpinLock_2);
        void* event = BSAudioManager_AcquireMessage(this, 0x9, value, 0, 0, 0, NiPoint3_ZERO_2);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace ns_BSAudioManager_Pause

// @f4 0x141acb260
namespace ns_BSAudioManager_UnPause {
struct SpinLock
{
    long ownerThread;
    long lockCount;

    void Unlock()
    {
        long count = lockCount;
        long remaining = count - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, remaining, count);
        }
        else
        {
            _InterlockedDecrement(&lockCount);
        }
    }
};

struct AttachPoint;
struct AttachRequest;
struct AttachSource;

extern SpinLock MessageSpinLock_2;  // lock guarding the attach queue
extern AttachSource NiPoint3_ZERO_2;

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinCount);
AttachRequest* BSAudioManager_AcquireMessage(void* owner, uint32_t kind, uint32_t value, uint32_t flags, uint64_t first,
                             uint64_t second, AttachSource* source);
void SoundMessageList_AddTail(AttachPoint* point, AttachRequest* request);

struct AttachOwner
{
    int32_t selectedIndex;
    uint32_t unk04;
    AttachPoint* points[0x40];
    uint32_t unk208;
    uint8_t flags;

    void BSAudioManager_UnPause(uint32_t value);
};

void AttachOwner::BSAudioManager_UnPause(uint32_t value)
{
    if (flags & 1)
    {
        BSSpinLock_Lock(&MessageSpinLock_2, 0);
        AttachRequest* request = BSAudioManager_AcquireMessage(this, 10, value, 0, 0, 0, &NiPoint3_ZERO_2);
        SoundMessageList_AddTail(points[selectedIndex], request);
        MessageSpinLock_2.Unlock();
    }
}
}   // namespace ns_BSAudioManager_UnPause

// @f4 0x141acb320
namespace ns_BSAudioManager_Stop {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock MessageSpinLock_2;
// src: reasoned name
extern char NiPoint3_ZERO_2[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_Stop(uint32_t value);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0xb to the current target while posting is enabled.
void EventSource::BSAudioManager_Stop(uint32_t value)
{
    if (flags & 1) {
        AutoLock guard(&MessageSpinLock_2);
        void* event = BSAudioManager_AcquireMessage(this, 0xb, value, 0, 0, 0, NiPoint3_ZERO_2);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace ns_BSAudioManager_Stop

// @f4 0x141acb540
namespace ns_BSAudioManager_FadeInPlay {
// src: PC_PDB_2019 0x141acb540

extern BSSpinLock MessageSpinLock_2;
extern unsigned char NiPoint3_ZERO_2;

class BSSoundMessage;
class NiAVObject;
class NiPoint3;

struct RenderCommand;
class RenderCommandList {
public:
    void PushBack(RenderCommand* cmd);
};

enum SOUND_MSG {
    SOUND_MSG_6 = 6,
    SOUND_MSG_8 = 8
};

class BSAudioManager {
protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG msg, unsigned int id, long long a3, void* a4, NiAVObject* obj, const NiPoint3& pt);
public:
    int activeIdx;
    unsigned int unk04;
    RenderCommandList* lists[2];
    unsigned char unk18[0x1F4];
    unsigned int flags20C;

    void FadeTo(unsigned int id, unsigned short a2, unsigned short vol, unsigned int a4);
    void FadeInPlay(unsigned int id, unsigned short vol);
};

void BSAudioManager::FadeInPlay(unsigned int id, unsigned short vol) {
    if (flags20C & 1) {
        MessageSpinLock_2.Lock(nullptr);
        BSSoundMessage* msg = AcquireMessage(SOUND_MSG_6, id, 0, nullptr, nullptr, *reinterpret_cast<const NiPoint3*>(&NiPoint3_ZERO_2));
        lists[activeIdx]->PushBack(reinterpret_cast<RenderCommand*>(msg));
        MessageSpinLock_2.Unlock();
    }
    if (flags20C & 1) {
        MessageSpinLock_2.Lock(nullptr);
        BSSoundMessage* msg = AcquireMessage(SOUND_MSG_8, id, 0, nullptr, nullptr, *reinterpret_cast<const NiPoint3*>(&NiPoint3_ZERO_2));
        lists[activeIdx]->PushBack(reinterpret_cast<RenderCommand*>(msg));
        MessageSpinLock_2.Unlock();
    }
    FadeTo(id, 0, vol, 0);
}
}   // namespace ns_BSAudioManager_FadeInPlay

// @f4 0x141acb680
namespace ns_BSAudioManager_IsPlaying {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForRead
    void BSReadWriteLock_UnlockRead() throw();     // UnlockRead

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

extern BSReadWriteLock StateMapRWLock;

struct Key { uint32_t hash; };
Key* BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* out, uint32_t id, int flag) throw();

struct Sound
{
    char pad[0x24];
    bool flag;      // 0x24
};

struct Entry
{
    uint32_t key;               // 0x00
    char pad04[4];
    Sound* value;     // 0x08
    Entry* next;      // 0x10
};

static Entry* Find(Entry* sentinel, uint32_t mask, Entry* table, uint32_t hash, uint32_t key)
{
    Entry* result = 0;
    if (table)
    {
        Entry* e = &table[hash & (mask - 1)];
        if (e && e->next)
        {
            do
            {
                if (e->key == key)
                {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return result;
}

class BSAudioManager
{
public:
    bool IsPlaying(unsigned int auiSoundID) const;
    uint32_t BSAudioManager_GetMultisoundMasterID() const throw();

    char pad00[0x64];
    uint32_t mask;                 // 0x64
    char pad68[8];
    Entry* sentinel;     // 0x70
    char pad78[8];
    Entry* entries;      // 0x80
};

// src: PC_PDB_2019 0x141acb680
bool BSAudioManager::IsPlaying(unsigned int auiSoundID) const
{
    uint32_t id = BSAudioManager_GetMultisoundMasterID();
    StateMapRWLock.BSReadWriteLock_LockForRead();
    Key k;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&k, id, 0);
    Entry* found = Find(sentinel, mask, entries, k.hash, id);
    bool result;
    if (found && found->value && found->value->flag)
        result = true;
    else
        result = false;
    StateMapRWLock.BSReadWriteLock_UnlockRead();
    return result;
}
}   // namespace ns_BSAudioManager_IsPlaying

// @f4 0x141acb7e0
namespace ns_BSAudioManager_GetSoundType {
struct LookupValue {
    uint8_t pad[0x1c];
    uint32_t result; // +0x1c
};

struct LookupEntry {
    uint32_t key;        // +0
    LookupValue* value;  // +8
    LookupEntry* next;   // +0x10
};

struct LookupTable {
    uint8_t pad0[0x64];
    uint32_t capacity;       // +0x64
    uint8_t pad1[4];
    LookupEntry* sentinel;   // +0x70
    uint8_t pad2[8];
    LookupEntry* entries;    // +0x80
};

struct LookupLock;
extern LookupLock StateMapRWLock;
extern uint32_t BSAudioManager_GetMultisoundMasterID(LookupTable* table);
extern void BSReadWriteLock_LockForRead(LookupLock* lock);
extern void BSReadWriteLock_UnlockRead(LookupLock* lock);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

static inline LookupEntry* Find(LookupTable* table, uint32_t key, uint32_t hash)
{
    if (table->entries) {
        LookupEntry* e = &table->entries[(uint64_t)hash & (table->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) return e;
                e = e->next;
            } while (e && e != table->sentinel);
        }
    }
    return 0;
}
static inline uint32_t FindResult(LookupTable* table, uint32_t key, uint32_t hash)
{
    LookupEntry* found = Find(table, key, hash);
    LookupValue* value = 0;
    if (found) value = found->value;
    if (value) return value->result;
    return 0;
}
uint32_t BSAudioManager_GetSoundType(LookupTable* table)
{
    uint32_t key = BSAudioManager_GetMultisoundMasterID(table);
    BSReadWriteLock_LockForRead(&StateMapRWLock);
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    uint32_t result = FindResult(table, key, hash);
    BSReadWriteLock_UnlockRead(&StateMapRWLock);
    return result;
}
}   // namespace ns_BSAudioManager_GetSoundType

// @f4 0x141acbb00
namespace ns_BSAudioManager_SetSoundCategory {
uint64_t BSAudioManager_ComposeMessage(uint64_t, uint32_t, uint32_t, uint32_t, uint64_t, uint64_t, uint64_t);

extern unsigned char NiPoint3_ZERO_2[];

void BSAudioManager_SetSoundCategory(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (arg3 == 0) {
        return;
    }
    BSAudioManager_ComposeMessage(arg1, 0x2a, static_cast<uint32_t>(arg2), static_cast<uint32_t>(static_cast<uint16_t>(arg4)), arg3, 0, reinterpret_cast<uintptr_t>(NiPoint3_ZERO_2));
    return;
}
}   // namespace ns_BSAudioManager_SetSoundCategory

// @f4 0x141acbb40
namespace ns_BSAudioManager_SetSoundOutputModel {
uint64_t BSAudioManager_ComposeMessage(uint64_t, uint32_t, uint32_t, uint32_t, uint64_t, uint64_t, uint64_t);

extern unsigned char NiPoint3_ZERO_2[];

void BSAudioManager_SetSoundOutputModel(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg3 == 0) {
        return;
    }
    BSAudioManager_ComposeMessage(arg1, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x2b), static_cast<uint32_t>(arg2), 0, arg3, 0, reinterpret_cast<uintptr_t>(NiPoint3_ZERO_2));
    return;
}
}   // namespace ns_BSAudioManager_SetSoundOutputModel

// @f4 0x141acbb80
namespace ns_BSAudioManager_SetEffectChain {
struct RenderQueue;
struct RenderCommand;

struct RenderContext
{
    int32_t activeQueue;
    RenderQueue* queues[64];
    uint32_t queuedCommandCount;
    uint32_t flags;

    void BSAudioManager_SetEffectChain(uint32_t type, const void* data);
};

extern uint32_t MessageSpinLock_2;
extern long MessageSpinLock_uiLockCount;
extern const char NiPoint3_ZERO_2[];

void BSSpinLock_Lock(uint32_t* lock, int32_t spinCount);
RenderCommand* BSAudioManager_AcquireMessage(RenderContext* context, size_t size, uint32_t type,
                             uint32_t options, const void* data, const void* userContext, const char* label);
void SoundMessageList_AddTail(RenderQueue* queue, RenderCommand* command);

inline void ReleaseQueueLock()
{
    uint32_t count = MessageSpinLock_uiLockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        MessageSpinLock_2 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&MessageSpinLock_uiLockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement(&MessageSpinLock_uiLockCount);
    }
}

void RenderContext::BSAudioManager_SetEffectChain(uint32_t type, const void* data)
{
    if (flags & 1)
    {
        BSSpinLock_Lock(&MessageSpinLock_2, 0);
        RenderCommand* command = BSAudioManager_AcquireMessage(this, 0x2c, type, 0, data, 0, NiPoint3_ZERO_2);
        SoundMessageList_AddTail(queues[activeQueue], command);
        ReleaseQueueLock();
    }
}
}   // namespace ns_BSAudioManager_SetEffectChain

// @f4 0x141acbc30
namespace ns_BSAudioManager_GetVolume {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

extern BSReadWriteLock StateMapRWLock;

struct Key { uint32_t hash; };
Key* BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* out, uint32_t id, int flag) throw();

struct Value
{
    char pad[0x14];
    float result;        // 0x14
};

struct Entry
{
    uint32_t key;               // 0x00
    char pad04[4];
    Value* value;     // 0x08
    Entry* next;      // 0x10
};

static Entry* Find(Entry* sentinel, uint32_t mask, Entry* table, uint32_t hash, uint32_t key)
{
    Entry* result = 0;
    if (table)
    {
        Entry* e = &table[hash & (mask - 1)];
        if (e && e->next)
        {
            do
            {
                if (e->key == key)
                {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return result;
}

class Owner
{
public:
    float BSAudioManager_GetVolume() throw();
    uint32_t BSAudioManager_GetMultisoundMasterID() throw();

    char pad00[0x64];
    uint32_t mask;                 // 0x64
    char pad68[8];
    Entry* sentinel;     // 0x70
    char pad78[8];
    Entry* entries;      // 0x80
};

float Owner::BSAudioManager_GetVolume() throw()
{
    uint32_t id = BSAudioManager_GetMultisoundMasterID();
    StateMapRWLock.BSReadWriteLock_LockForRead();
    Key k;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&k, id, 0);
    Entry* found = Find(sentinel, mask, entries, k.hash, id);
    float result;
    if (found && found->value)
        result = found->value->result;
    else
        result = 0.0f;
    StateMapRWLock.BSReadWriteLock_UnlockRead();
    return result;
}
}   // namespace ns_BSAudioManager_GetVolume

// @f4 0x141acbce0
namespace ns_BSAudioManager_SetVolume {
struct RenderCommand;

struct RenderCommandList {
    void PushBack(RenderCommand* cmd);
};

extern BSSpinLock MessageSpinLock_2;
extern uint8_t NiPoint3_ZERO_2;
extern RenderCommand* BSAudioManager_AcquireMessage(void* ctx, uint32_t a1, uint32_t a2, int64_t a3, uint64_t a4, uint64_t a5, void* a6);

struct Class {
    int32_t m_o00;
    uint32_t m_o04;
    RenderCommandList* m_o08[64];
    uint8_t m_o208[4];
    uint32_t m_o20c;

    void BSAudioManager_SetVolume(uint32_t arg1, float arg2);
};

void Class::BSAudioManager_SetVolume(uint32_t arg1, float arg2) {
    if ((m_o20c & 1) == 0) {
        return;
    }
    MessageSpinLock_2.Lock(0);
    int32_t ms = (int32_t)(arg2 * 1000.0f);
    RenderCommand* cmd = BSAudioManager_AcquireMessage(this, 0xd, arg1, (int64_t)ms, 0, 0, &NiPoint3_ZERO_2);
    m_o08[m_o00]->PushBack(cmd);
    MessageSpinLock_2.Unlock();
}
}   // namespace ns_BSAudioManager_SetVolume

// @f4 0x141acc160
namespace ns_BSAudioManager_SetFrequencyVariance {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t threadId);
extern "C" void* BSAudioManager_AcquireMessage(void* self, uint32_t a, uint32_t b, uint32_t c, void* d, void* e, void* f);
extern "C" void SoundMessageList_AddTail(void* a, void* b);
extern "C" BSSpinLock MessageSpinLock_2;
extern "C" volatile long MessageSpinLock_uiLockCount;
extern "C" void* NiPoint3_ZERO_2;

struct Cls {
    uint8_t unk00[0x20c];
    uint8_t flags20c;
};

extern "C" void BSAudioManager_SetFrequencyVariance(Cls* self, uint32_t a, uint8_t b)
{
    if ((self->flags20c & 1) == 0) {
        return;
    }
    BSSpinLock_Lock(&MessageSpinLock_2, 0);
    void* r = BSAudioManager_AcquireMessage(self, 0x10, a, b, nullptr, nullptr, &NiPoint3_ZERO_2);
    int32_t idx = *reinterpret_cast<int32_t*>(self);
    void* slot = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + idx * 8 + 8);
    SoundMessageList_AddTail(slot, r);
    long old = MessageSpinLock_uiLockCount;
    if (old - 1 == 0) {
        MessageSpinLock_2.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&MessageSpinLock_uiLockCount, 0, old);
    } else {
        _InterlockedDecrement(&MessageSpinLock_uiLockCount);
    }
}
}   // namespace ns_BSAudioManager_SetFrequencyVariance

// @f4 0x141acc220
namespace ns_BSAudioManager_GetDuration {
class BSReadWriteLock
{
public:
	void BSReadWriteLock_LockForRead() throw();  // lock for reading
	void BSReadWriteLock_UnlockRead() throw();  // unlock read

	uint32_t writerThread;  // 00
	uint32_t lockCount;     // 04
};

struct BSReadLockGuard
{
	explicit BSReadLockGuard(BSReadWriteLock* a_lock) : lock(a_lock) { lock->BSReadWriteLock_LockForRead(); }
	~BSReadLockGuard() { lock->BSReadWriteLock_UnlockRead(); }

	BSReadWriteLock* lock;
};

extern BSReadWriteLock StateMapRWLock;

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed) throw();  // CRC32 of the key

struct NamedObject
{
	uint64_t unk00;  // 00
	void*    data;   // 08
};

struct MapEntry
{
	uint32_t     key;    // 00
	uint32_t     pad04;  // 04
	NamedObject* value;  // 08
	MapEntry*    next;   // 10
};

struct MapIterator
{
	MapIterator(MapEntry* a_entry) : entry(a_entry) {}
	MapIterator(const MapIterator& a_rhs) : entry(a_rhs.entry) {}

	MapEntry* entry;
};

struct ObjectMap
{
	MapIterator find(uint32_t a_key) const { return MapIterator(Find(a_key)); }

	MapEntry* Find(uint32_t a_key) const
	{
		uint32_t hash;
		BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
		if (!entries)
			return 0;
		MapEntry* probe = &entries[hash & (capacity - 1)];
		if (!probe || !probe->next)
			return 0;
		do {
			if (probe->key == a_key)
				return probe;
			probe = probe->next;
		} while (probe && probe != sentinel);
		return 0;
	}

	uint32_t  unk00;     // 00
	uint32_t  capacity;  // 04
	uint32_t  unk08;     // 08
	uint32_t  unk0C;     // 0C
	MapEntry* sentinel;  // 10
	uint64_t  unk18;     // 18
	MapEntry* entries;   // 20
};

// src: reasoned - under the registry read lock, the data of the object registered for this owner's id.
struct RegisteredOwner
{
	uint32_t BSAudioManager_GetMultisoundMasterID() throw();  // registry id
	void* BSAudioManager_GetDuration();

	uint8_t   unk00[0x60];
	ObjectMap objects;  // 60
};

void* RegisteredOwner::BSAudioManager_GetDuration()
{
	uint32_t key = BSAudioManager_GetMultisoundMasterID();
	BSReadLockGuard guard(&StateMapRWLock);
	MapIterator it = objects.find(key);
	if (it.entry && it.entry->value)
		return it.entry->value->data;
	return 0;
}
}   // namespace ns_BSAudioManager_GetDuration

// @f4 0x141acc2d0
namespace ns_BSAudioManager_SetPosition {
void BSAudioManager_ComposeMessage(void* manager, unsigned int message, unsigned int id, unsigned long long a, void* b, void* c, void* d);

// src: reasoned; posts message 0x13 for the id with the pointer. Name unknown.
void BSAudioManager_SetPosition(void* manager, unsigned int id, void* pointer)
{
    BSAudioManager_ComposeMessage(manager, 0x13, id, 0, 0, 0, pointer);
}
}   // namespace ns_BSAudioManager_SetPosition

// @f4 0x141acc300
namespace ns_BSAudioManager_SetBeamEnd {
void BSAudioManager_ComposeMessage(void* manager, unsigned int message, unsigned int id, unsigned long long a, void* b, void* c, void* d);

// src: reasoned; posts message 0x14 for the id with the pointer. Name unknown.
void BSAudioManager_SetBeamEnd(void* manager, unsigned int id, void* pointer)
{
    BSAudioManager_ComposeMessage(manager, 0x14, id, 0, 0, 0, pointer);
}
}   // namespace ns_BSAudioManager_SetBeamEnd

// @f4 0x141acc330
namespace ns_BSAudioManager_SetStaticAttenuation {
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t a);
extern "C" void* BSAudioManager_AcquireMessage(void* self, uint32_t a, uint32_t b, uint32_t c, uint64_t d, uint64_t e, void* f);
extern "C" void SoundMessageList_AddTail(void* self, void* cmd);
extern "C" BSSpinLock MessageSpinLock_2;
extern "C" volatile long MessageSpinLock_uiLockCount;
extern "C" uint8_t NiPoint3_ZERO_2;

struct Cls {
    uint8_t unk00[0x20c];
    uint8_t unk20c;
};

extern "C" void BSAudioManager_SetStaticAttenuation(Cls* self, uint32_t a, uint16_t b)
{
    uint16_t count = 0x2710;
    if (b < count) {
        count = b;
    }
    if ((self->unk20c & 1) != 0) {
        BSSpinLock_Lock(&MessageSpinLock_2, 0);
        void* cmd = BSAudioManager_AcquireMessage(self, 0x15, a, count, 0, 0, &NiPoint3_ZERO_2);
        int32_t idx = *reinterpret_cast<int32_t*>(self);
        void* list = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + idx * 8 + 8);
        SoundMessageList_AddTail(list, cmd);
        long old = MessageSpinLock_uiLockCount;
        if (old - 1 == 0) {
            MessageSpinLock_2.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&MessageSpinLock_uiLockCount, 0, old);
        } else {
            _InterlockedDecrement(&MessageSpinLock_uiLockCount);
        }
    }
}
}   // namespace ns_BSAudioManager_SetStaticAttenuation

// @f4 0x141acc3f0
namespace ns_BSAudioManager_IsValid {
extern unsigned char StateMapRWLock[];
int BSAudioManager_GetMultisoundMasterID();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(__int64, int, int);
void BSReadWriteLock_LockForRead(__int64);
void BSReadWriteLock_UnlockRead(__int64);

int BSAudioManager_IsValid(__int64 a0)
{
    __int64 v1003;
    unsigned int v1008;
    __int64 v1017;
    unsigned int v1018;
    __int64 v1032;
    unsigned int v1033;
    unsigned int v1034;
    __int64 v1048;
    unsigned int v1049;
    __int64 v1050;
    int v_lh0;
    __int64 v1051;
    __int64 v1041;
    __int64 v1052;
    __int64 v1053;
    unsigned char v1054;
    __int64 v1055;
    unsigned int v1069;
    __int64 v1072;
    __int64 t6;
    __int64 t7;
    v1003 = (__int64)((__int64)(a0));
    v1008 = (int)BSAudioManager_GetMultisoundMasterID();
    v1017 = (__int64)((__int64)StateMapRWLock);
    v1018 = (unsigned int)(v1008);
    BSReadWriteLock_LockForRead((__int64)(v1017));
    v1032 = (__int64)((__int64)&v_lh0);
    v1033 = (unsigned int)((unsigned int)0);
    v1034 = (unsigned int)(v1018);
    BSCRC32_GenerateCRC_u_int_u_int_u_int((__int64)(v1032), (int)((int)(v1034)), (int)((int)(v1033)));
    v1048 = (__int64)(*(__int64*)((char*)(v1003) + 128));
    if (v1048 != (__int64)0) {
        v1049 = (unsigned int)(*(int*)((char*)(v1003) + 100));
        v1050 = (unsigned int)(v_lh0);
        v1051 = (unsigned int)(v1049 - (unsigned int)1);
        v1041 = (__int64)(v1051 & v1050);
        t6 = (__int64)(v1041 << (int)1);
        v1052 = (__int64)(v1041 + t6);
        t7 = (__int64)(v1052 << (int)3);
        v1053 = (__int64)(v1048 + t7);
        if (v1053 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1053) + 16) != (__int64)0) {
                L141acc450:;
                if ((int)*(int*)((char*)(v1053)) == (int)(v1018)) goto L141acc47f;
                v1053 = (__int64)(*(__int64*)((char*)(v1053) + 16));
                if (v1053 != (__int64)0) {
                    if (v1053 != (__int64)*(__int64*)((char*)(v1003) + 112)) goto L141acc450;
                }
            }
        }
    }
    L141acc463:;
    v1054 = (unsigned char)((unsigned char)0);
    L141acc465:;
    v1055 = (__int64)((__int64)StateMapRWLock);
    BSReadWriteLock_UnlockRead((__int64)(v1055));
    v1069 = (unsigned int)(v1054);
    return (int)((int)(v1069));
    L141acc47f:;
    if (v1053 <= (__int64)0 && v1053 >= (__int64)0) goto L141acc463;
    v1072 = (__int64)(*(__int64*)((char*)(v1053) + 8));
    if (v1072 == (__int64)0) goto L141acc463;
    if ((int)*(int*)((char*)(v1072) + 24) != (int)(v1018)) goto L141acc463;
    v1054 = (unsigned char)((unsigned char)1);
    goto L141acc465;
}
}   // namespace ns_BSAudioManager_IsValid

// @f4 0x141acc4a0
namespace ns_BSAudioManager_Release {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock MessageSpinLock_2;
// src: reasoned name
extern char NiPoint3_ZERO_2[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_Release(uint32_t value, bool option);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0x18 to the current target while posting is enabled.
void EventSource::BSAudioManager_Release(uint32_t value, bool option)
{
    if (flags & 1) {
        AutoLock guard(&MessageSpinLock_2);
        void* event = BSAudioManager_AcquireMessage(this, 0x18, value, option, 0, 0, NiPoint3_ZERO_2);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace ns_BSAudioManager_Release

// @f4 0x141acc560
namespace ns_BSAudioManager_NonForwardingRelease {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock MessageSpinLock_2;
// src: reasoned name
extern char NiPoint3_ZERO_2[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_NonForwardingRelease(uint32_t value, bool option);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0x19 to the current target while posting is enabled.
void EventSource::BSAudioManager_NonForwardingRelease(uint32_t value, bool option)
{
    if (flags & 1) {
        AutoLock guard(&MessageSpinLock_2);
        void* event = BSAudioManager_AcquireMessage(this, 0x19, value, option, 0, 0, NiPoint3_ZERO_2);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace ns_BSAudioManager_NonForwardingRelease

// @f4 0x141acc620
namespace ns_BSAudioManager_SetCompletionCallback {
extern char NiPoint3_ZERO_2[];
void BSAudioManager_ComposeMessage(unsigned __int64, unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, void*);

void BSAudioManager_SetCompletionCallback(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	BSAudioManager_ComposeMessage(auiArg0, 0x24, (unsigned int)auiArg1, auiArg3, auiArg2, 0, NiPoint3_ZERO_2);
}
}   // namespace ns_BSAudioManager_SetCompletionCallback

// @f4 0x141acc660
namespace ns_BSAudioManager_SetObjectToFollow {
struct Obj {
    int32_t idx;
    uint32_t unk04;
    void* lists[2];
    uint8_t unk18[0x1f4];
    uint32_t flags20c;
};

extern "C" {
extern BSSpinLock MessageSpinLock_2;
extern uint8_t NiPoint3_ZERO_2;
void* BSAudioManager_AcquireMessage(Obj* self, uint32_t type, uint32_t a, uint32_t b, uint64_t z, void* c, void* d);
void SoundMessageList_AddTail(void* list, void* cmd);
}

void BSAudioManager_SetObjectToFollow(Obj* self, uint32_t a, void* c) {
    if (self->flags20c & 1) {
        MessageSpinLock_2.Lock();
        void* cmd = BSAudioManager_AcquireMessage(self, 0x1c, a, 0, 0, c, &NiPoint3_ZERO_2);
        SoundMessageList_AddTail(self->lists[self->idx], cmd);
        MessageSpinLock_2.Unlock();
    }
}
}   // namespace ns_BSAudioManager_SetObjectToFollow

// @f4 0x141acc720
namespace ns_BSAudioManager_ClearFollowedObject {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock MessageSpinLock_2;
// src: reasoned name
extern char NiPoint3_ZERO_2[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_ClearFollowedObject(uint32_t value);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0x1d to the current target while posting is enabled.
void EventSource::BSAudioManager_ClearFollowedObject(uint32_t value)
{
    if (flags & 1) {
        AutoLock guard(&MessageSpinLock_2);
        void* event = BSAudioManager_AcquireMessage(this, 0x1d, value, 0, 0, 0, NiPoint3_ZERO_2);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace ns_BSAudioManager_ClearFollowedObject

// @f4 0x141acc7e0
namespace ns_BSAudioManager_FollowedObjectSwap {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();

// Holds a spin lock for the lifetime of the scope.
struct ScopedSpinLock
{
    BSSpinLock* lock;

    explicit ScopedSpinLock(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedSpinLock()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
};

extern BSSpinLock MessageSpinLock_2;
extern uint8_t NiPoint3_ZERO_2;

struct Message;
struct OutputTarget;

// Logger with one output per mode, a current mode index first and an enabled bit at 0x20c.
struct Logger
{
    int32_t mode;
    uint32_t pad04;
    OutputTarget* outputs[0x40];  // 0x08
    uint8_t pad208[4];
    uint32_t flags;               // 0x20c

    void BSAudioManager_FollowedObjectSwap(void* first, void* second);
};

Message* BSAudioManager_AcquireMessage(Logger* logger, uint32_t kind, void* arg2, void* arg3, void* first, void* second, void* context) throw();
void SoundMessageList_AddTail(OutputTarget* target, Message* message) throw();

// When enabled, formats the message under the global lock and sends it to the current output.
void Logger::BSAudioManager_FollowedObjectSwap(void* first, void* second)
{
    if (flags & 1)
    {
        ScopedSpinLock locker(&MessageSpinLock_2);
        Message* message = BSAudioManager_AcquireMessage(this, 0x1f, 0, 0, first, second, &NiPoint3_ZERO_2);
        SoundMessageList_AddTail(outputs[mode], message);
    }
}
}   // namespace ns_BSAudioManager_FollowedObjectSwap

// @f4 0x141acc8a0
namespace ns_BSAudioManager_Seek {
// The global lock word and its waiter count.  src: reasoned names
extern "C" int32_t MessageSpinLock_2;
extern "C" volatile long MessageSpinLock_uiLockCount;

// The event descriptor global placed in the stack argument.  src: reasoned name
extern "C" char NiPoint3_ZERO_2[];

// Acquires the global lock.  src: traced callee
extern "C" void BSSpinLock_Lock(void* lock, int32_t flag);

// Builds and dispatches the event.  src: traced callee
extern "C" void* BSAudioManager_AcquireMessage(void* self, int32_t kind, int32_t arg2,
                               void* arg3, void* a5, void* a6, void* a7);

// Consumes the dispatched event.  src: traced callee
extern "C" void SoundMessageList_AddTail(void* target, void* event);

// The dispatcher object.  src: reasoned name
struct Dispatcher {
    int32_t field0;        // 0x000
    uint8_t pad04[0x04];   // 0x004
    void* slots[0x40];     // 0x008
    uint8_t pad208[0x04];  // 0x208
    uint8_t flag20c;       // 0x20c
};

// Dispatches the event while the flag is set, then releases the lock.
// src: reasoned name
void BSAudioManager_Seek(Dispatcher* self, int32_t arg2, void* arg3)
{
    if ((self->flag20c & 1) == 0)
        return;

    BSSpinLock_Lock(&MessageSpinLock_2, 0);

    void* event = BSAudioManager_AcquireMessage(self, 0x25, arg2, arg3, NULL, NULL, NiPoint3_ZERO_2);
    SoundMessageList_AddTail(self->slots[self->field0], event);

    long old = MessageSpinLock_uiLockCount;
    if (old - 1 == 0) {
        MessageSpinLock_2 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&MessageSpinLock_uiLockCount, 0, old);
    } else {
        _InterlockedDecrement(&MessageSpinLock_uiLockCount);
    }
}
}   // namespace ns_BSAudioManager_Seek

// @f4 0x141acc950
namespace ns_BSAudioManager_GetPlaybackPosition {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

extern BSReadWriteLock StateMapRWLock;

struct Key { uint32_t hash; };
Key* BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* out, uint32_t id, int flag) throw();

struct Value
{
    char pad[0x20];
    uint32_t result;     // 0x20
};

struct Entry
{
    uint32_t key;               // 0x00
    char pad04[4];
    Value* value;     // 0x08
    Entry* next;      // 0x10
};

static Entry* Find(Entry* sentinel, uint32_t mask, Entry* table, uint32_t hash, uint32_t key)
{
    Entry* result = 0;
    if (table)
    {
        Entry* e = &table[hash & (mask - 1)];
        if (e && e->next)
        {
            do
            {
                if (e->key == key)
                {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return result;
}

class Owner
{
public:
    uint32_t BSAudioManager_GetPlaybackPosition() throw();
    uint32_t BSAudioManager_GetMultisoundMasterID() throw();

    char pad00[0x64];
    uint32_t mask;                 // 0x64
    char pad68[8];
    Entry* sentinel;     // 0x70
    char pad78[8];
    Entry* entries;      // 0x80
};

uint32_t Owner::BSAudioManager_GetPlaybackPosition() throw()
{
    uint32_t id = BSAudioManager_GetMultisoundMasterID();
    StateMapRWLock.BSReadWriteLock_LockForRead();
    Key k;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&k, id, 0);
    Entry* found = Find(sentinel, mask, entries, k.hash, id);
    uint32_t result;
    if (found && found->value)
        result = found->value->result;
    else
        result = 0;
    StateMapRWLock.BSReadWriteLock_UnlockRead();
    return result;
}
}   // namespace ns_BSAudioManager_GetPlaybackPosition

// @f4 0x141accac0
namespace ns_BSAudioManager_InvalidateAudioSourceID {
extern BSSpinLock MessageSpinLock_2;
extern const void* NiPoint3_ZERO_2;

typedef long volatile AtomicLong;

void BSSpinLock_Lock(BSSpinLock* lock, unsigned int pauseAttempts);
void* BSAudioManager_AcquireMessage(void* self, unsigned int size, unsigned int value, void* first, void* second, void* third, const void* data);
void SoundMessageList_AddTail(void* list, void* node);

// Appends a node to the list selected by the index at offset 0, under the global lock.
// src: reasoned from the lock pair and the list link.
class ListOwner {
public:
    int32_t index;
    void BSAudioManager_InvalidateAudioSourceID(unsigned int value);
};

void ListOwner::BSAudioManager_InvalidateAudioSourceID(unsigned int value) {
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<unsigned char*>(this) + 0x20c) & 1) == 0)
        return;

    BSSpinLock_Lock(&MessageSpinLock_2, 0);

    void* node = BSAudioManager_AcquireMessage(this, 0x28, value, 0, 0, 0, &NiPoint3_ZERO_2);
    int32_t slot = index;
    void* list = reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(this) + 8)[slot];
    SoundMessageList_AddTail(list, node);

    unsigned int count = MessageSpinLock_2.lockCount;
    if (count - 1 == 0) {
        MessageSpinLock_2.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((AtomicLong*)&MessageSpinLock_2.lockCount, 0, static_cast<long>(count));
    } else {
        _InterlockedDecrement((AtomicLong*)&MessageSpinLock_2.lockCount);
    }
}
}   // namespace ns_BSAudioManager_InvalidateAudioSourceID

// @f4 0x141accb80
namespace ns_BSAudioManager_SetPriority {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock MessageSpinLock_2;
// src: reasoned name
extern char NiPoint3_ZERO_2[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_SetPriority(uint32_t value, bool option);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0x27 to the current target while posting is enabled.
void EventSource::BSAudioManager_SetPriority(uint32_t value, bool option)
{
    if (flags & 1) {
        AutoLock guard(&MessageSpinLock_2);
        void* event = BSAudioManager_AcquireMessage(this, 0x27, value, option, 0, 0, NiPoint3_ZERO_2);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace ns_BSAudioManager_SetPriority

// @f4 0x141accd00
namespace ns_BSAudioManager_SetReverbIndex {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock MessageSpinLock_2;
// src: reasoned name
extern char NiPoint3_ZERO_2[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_SetReverbIndex(uint32_t value, bool option);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0x2d to the current target while posting is enabled.
void EventSource::BSAudioManager_SetReverbIndex(uint32_t value, bool option)
{
    if (flags & 1) {
        AutoLock guard(&MessageSpinLock_2);
        void* event = BSAudioManager_AcquireMessage(this, 0x2d, value, option, 0, 0, NiPoint3_ZERO_2);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace ns_BSAudioManager_SetReverbIndex

// @f4 0x141accdc0
namespace ns_BSAudioManager_StopMovingSounds {
extern char NiPoint3_ZERO_2[];
void BSAudioManager_ComposeMessage(unsigned __int64, unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, void*);

void BSAudioManager_StopMovingSounds(unsigned __int64 auiArg0, unsigned __int64 auiArg1, float afArg2, unsigned int auiArg3)
{
	BSAudioManager_ComposeMessage(auiArg0, 0x1e, 0, (__int64)(afArg2 * 1000.0f), (unsigned __int64)((unsigned int)auiArg3), auiArg1, NiPoint3_ZERO_2);
}
}   // namespace ns_BSAudioManager_StopMovingSounds

// @f4 0x141acce10
namespace ns_BSAudioManager_PositionListener {
void BSAudioManager_ComposeMessage(void* manager, unsigned int message, unsigned int id, unsigned long long a, void* b, void* c, void* d);

// src: reasoned; posts message 0x21 (no id) with the pointer. Name unknown.
void BSAudioManager_PositionListener(void* manager, void* pointer)
{
    BSAudioManager_ComposeMessage(manager, 0x21, 0, 0, 0, 0, pointer);
}
}   // namespace ns_BSAudioManager_PositionListener

// @f4 0x141acce40
namespace ns_BSAudioManager_OrientListener {
void BSAudioManager_ComposeMessage(void*, uint32_t, int, int, int64_t, int64_t, void*);

void BSAudioManager_OrientListener(void* object, void* object2, void* object3)
{
    BSAudioManager_ComposeMessage(object, 34, 0, 0, 0, 0, object2);
    BSAudioManager_ComposeMessage(object, 35, 0, 0, 0, 0, object3);
}
}   // namespace ns_BSAudioManager_OrientListener

// @f4 0x141acceb0
namespace ns_BSAudioManager_GetListenerPosition {
extern void* tPlatformInstanceS;
void BSAudio_GetListenerPosition(void*);

void BSAudioManager_GetListenerPosition()
{
    BSAudio_GetListenerPosition(tPlatformInstanceS);
}
}   // namespace ns_BSAudioManager_GetListenerPosition

// @f4 0x141acced0
namespace ns_BSAudioManager_GetListenerFront {
extern void* tPlatformInstanceS;
void BSAudio_GetListenerFront(void*);

void BSAudioManager_GetListenerFront()
{
    BSAudio_GetListenerFront(tPlatformInstanceS);
}
}   // namespace ns_BSAudioManager_GetListenerFront

// @f4 0x141accef0
namespace ns_BSAudioManager_GetListenerTop {
extern void* tPlatformInstanceS;
void BSAudio_GetListenerTop(void*);

void BSAudioManager_GetListenerTop()
{
    BSAudio_GetListenerTop(tPlatformInstanceS);
}
}   // namespace ns_BSAudioManager_GetListenerTop

// @f4 0x141accf70
namespace ns_BSAudioManager_GetListenerDistanceSq {
extern "C" void* tPlatformInstanceS;
extern "C" float* BSAudio_GetListenerPosition(void* self);

extern "C" float BSAudioManager_GetListenerDistanceSq(void* self, float* pos)
{
    float* origin = BSAudio_GetListenerPosition(tPlatformInstanceS);
    float dx = pos[0] - origin[0];
    float dy = pos[1] - origin[1];
    float dz = pos[2] - origin[2];
    return dx * dx + dy * dy + dz * dz;
}
}   // namespace ns_BSAudioManager_GetListenerDistanceSq

// @f4 0x141accfd0
namespace ns_BSAudioManager_ApplyReverbType {
class Type;

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
};

extern Type* tPlatformInstanceS;

void BSAudioManager_ApplyReverbType()
{
	tPlatformInstanceS->V6();
}
}   // namespace ns_BSAudioManager_ApplyReverbType

// @f4 0x141accff0
namespace ns_BSAudioManager_SetMasterVolume {
// The master-volume change notification.  src: PC_PDB_2019 type
namespace BSAudioUtil {
    struct MasterVolumeChangedEvent {
        float fVolume;   // +0x00
    };
}

// The generic event source.  src: shared BSTEventSource
template <class T>
class BSTEventSource {
public:
    void Notify(const T& aEvent);
};

// src: PC_PDB_2019 0x141accff0 (BSAudioManager)
class BSAudioManager {
public:
    void SetMasterVolume(float afNewVol);

private:
    uint8_t m_pad000[0x210];
    float fMasterVolume;   // +0x210
};

// The audio-side apply step (no arguments, this in rcx).  src: traced callee
extern "C" void BSAudioManager_VolumeChanged(BSAudioManager* self);

// The global audio notification source.  src: traced global
extern "C" BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent> MasterVolumeChangedEventSource;

// Clamps the new volume to [0, 1], stores it and notifies the audio system.
void BSAudioManager::SetMasterVolume(float afNewVol)
{
    if (afNewVol > 1.0f)
        afNewVol = 1.0f;
    if (!(afNewVol >= 0.0f))
        afNewVol = 0.0f;

    fMasterVolume = afNewVol;

    BSAudioManager_VolumeChanged(this);

    BSAudioUtil::MasterVolumeChangedEvent ev;
    ev.fVolume = afNewVol;
    MasterVolumeChangedEventSource.Notify(ev);
}
}   // namespace ns_BSAudioManager_SetMasterVolume

// @f4 0x141acd050
namespace ns_BSAudioManager_MasterVolumeChangedSinkRegistrar {
extern uint8_t MasterVolumeChangedEventSource[]; // the shared table

void BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_RegisterSink(void* table, void* item);
void BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_UnregisterSink(void* table, void* item);

// src: reasoned
struct Owner
{
    void BSAudioManager_MasterVolumeChangedSinkRegistrar(bool add, void* item);
};

// Adds the item to the shared table, or removes it.
void Owner::BSAudioManager_MasterVolumeChangedSinkRegistrar(bool add, void* item)
{
    if (add)
        BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_RegisterSink(MasterVolumeChangedEventSource, item);
    else
        BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_UnregisterSink(MasterVolumeChangedEventSource, item);
}
}   // namespace ns_BSAudioManager_MasterVolumeChangedSinkRegistrar

// @f4 0x141acd070
namespace ns_BSAudioManager_SetAudioCacheSize {
extern "C" void BSAudioManager_ClearCache(void* self);

struct BSAudioManager_SetAudioCacheSize_Struct {
    uint8_t unk000[0x200];
    uint32_t unk200;
    uint32_t unk204;
    uint32_t unk208;
    uint32_t unk20c;
};

extern "C" void BSAudioManager_SetAudioCacheSize(BSAudioManager_SetAudioCacheSize_Struct* self, uint32_t value)
{
    if (value == 0) {
        self->unk20c &= 0xFFFFFFF7;
        BSAudioManager_ClearCache(self);
    }
    uint32_t limit = self->unk204;
    self->unk200 = (value <= limit) ? value : limit;
}
}   // namespace ns_BSAudioManager_SetAudioCacheSize

// @f4 0x141acd0d0
namespace ns_BSAudioManager_SetCacheEnabled {
// src: reasoned layout: flag word at +0x20c
struct Object {
    char unk000[0x20c];
    unsigned int flags;  // 20c
};

void BSAudioManager_ClearCache(Object* object);

// src: reasoned; sets flag 8, or clears it and calls BSAudioManager_ClearCache. Name unknown.
void BSAudioManager_SetCacheEnabled(Object* object, bool set)
{
    if (set) {
        object->flags |= 8;
        return;
    }
    object->flags &= ~8u;
    BSAudioManager_ClearCache(object);
}
}   // namespace ns_BSAudioManager_SetCacheEnabled

// @f4 0x141acd0f0
namespace ns_BSAudioManager_GetCacheEnabled {
// An object with packed flags at +0x20c.  src: reasoned name
struct Flags {
    char unknown000[0x20c];
    uint32_t bits;

    uint32_t BSAudioManager_GetCacheEnabled() const;
};

// The 1-bit field at bit 3.
uint32_t Flags::BSAudioManager_GetCacheEnabled() const
{
    return (bits >> 3) & 1;
}
}   // namespace ns_BSAudioManager_GetCacheEnabled

// @f4 0x141acd110
namespace ns_BSAudioManager_ComposeMessage {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
extern "C" void* BSAudioManager_AcquireMessage(void* self, int a, uint32_t b, void* c, void* d, void* e, void* f);
extern "C" void SoundMessageList_AddTail(void* self, void* cmd);
extern "C" BSSpinLock MessageSpinLock_2;
extern "C" volatile long MessageSpinLock_uiLockCount;

struct Cls {
    uint8_t unk00[0x20c];
    uint8_t unk20c;
};

extern "C" void BSAudioManager_ComposeMessage(Cls* self, int a, uint32_t b, void* c, void* d, void* e, void* f)
{
    if ((self->unk20c & 1) != 0 || (uint32_t)(a - 1) <= 1U) {
        BSSpinLock_Lock(&MessageSpinLock_2, 0);
        void* cmd = BSAudioManager_AcquireMessage(self, a, b, c, d, e, f);
        int32_t idx = *reinterpret_cast<int32_t*>(self);
        void* list = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + idx * 8 + 8);
        SoundMessageList_AddTail(list, cmd);
        long val = MessageSpinLock_uiLockCount;
        long next = val - 1;
        if (next == 0) {
            MessageSpinLock_2.owningThread = (uint32_t)next;
            _mm_mfence();
            _InterlockedCompareExchange(&MessageSpinLock_uiLockCount, next, val);
        } else {
            _InterlockedDecrement(&MessageSpinLock_uiLockCount);
        }
    }
}
}   // namespace ns_BSAudioManager_ComposeMessage

// @f4 0x141acd450
namespace ns_BSAudioManager_IsInCache {
extern BSSpinLock CacheSpinLock_2;

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Key
{
    uint64_t Id() const { return ((uint64_t)high << 32) | low; }

    char pad00[0x48];
    uint32_t low;               // 0x48
    char pad4c[4];
    uint32_t high;              // 0x50
};

struct Node
{
    Node* next;       // 0x00
    Node* prev;       // 0x08
    Key* key;         // 0x10
};

// Circular list with a sentinel node.
struct List
{
    struct iterator
    {
        iterator(Node* n) throw() : node(n) {}
        Key* operator*() const throw() { return node->key; }
        iterator& operator++() throw() { node = node->next; return *this; }
        bool operator!=(const iterator& other) const throw() { return node != other.node; }

        Node* node;
    };

    iterator begin() const throw() { return iterator(sentinel ? sentinel->next : 0); }
    iterator end() const throw() { return iterator(sentinel); }

    Node* sentinel;
};

struct Owner
{
    char pad000[0x190];
    List list;        // 0x190
    char pad198[0x20c - 0x198];
    uint32_t flags;             // 0x20c

    bool IsX() const { return (flags >> 3) & 1; }

    bool BSAudioManager_IsInCache(uint64_t id);
};

// Under the global lock, reports whether the list holds an entry with this id.
bool Owner::BSAudioManager_IsInCache(uint64_t id)
{
    bool found = false;
    if (id && IsX())
    {
        BSAutoLock guard(&CacheSpinLock_2);
        List::iterator last = list.end();
        for (List::iterator it = list.begin(); it != last; ++it)
        {
            if (id == (*it)->Id())
            {
                found = true;
                break;
            }
        }
    }
    return found;
}
}   // namespace ns_BSAudioManager_IsInCache

// @f4 0x141acd530
namespace ns_BSAudioManager_SetSpeedOfSound {
extern BSSpinLock MessageSpinLock_2;
extern const float real_447a0000;        // 1000.0f
extern const NiPoint3 NiPoint3_ZERO_2;     // zero point

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused);   // BSSpinLock lock

struct CommandBuffer {
    void SoundMessageList_AddTail(void* command);
};

struct CommandState {
    uint32_t flags;        // 0x00 (+0x20c)
    uint32_t unk04;        // 0x04
    uint32_t unk08;        // 0x08
    float frameTime;       // 0x0C (+0x218)
};

struct CommandQueue {
    int32_t current;                // 0x00
    CommandBuffer* buffers[2];      // 0x08

    CommandState& GetState() { return *reinterpret_cast<CommandState*>(reinterpret_cast<uint8_t*>(this) + 0x20c); }
    void* BSAudioManager_AcquireMessage(uint32_t type, uint32_t flags, int64_t value, void* data, void* extra, const NiPoint3* point);
    void BSAudioManager_SetSpeedOfSound(float rate);
};

// Stores the frame time for a rate above 1000 and queues a rate command.
void CommandQueue::BSAudioManager_SetSpeedOfSound(float rate)
{
    if (rate > real_447a0000) {
        CommandState& state = GetState();
        state.frameTime = real_447a0000 / rate;
        if (state.flags & 1) {
            BSSpinLock_Lock(&MessageSpinLock_2, 0);
            void* command = BSAudioManager_AcquireMessage(0x29, 0, static_cast<int>(rate), 0, 0, &NiPoint3_ZERO_2);
            buffers[current]->SoundMessageList_AddTail(command);
            MessageSpinLock_2.Unlock();
        }
    }
}
}   // namespace ns_BSAudioManager_SetSpeedOfSound

// @f4 0x141acd610
namespace ns_BSAudioManager_OutstandingIOTasks {
extern unsigned int AudioLoadTask_uiTaskCount;
unsigned int BSAudioManager_OutstandingIOTasks()
{
    return AudioLoadTask_uiTaskCount;
}
}   // namespace ns_BSAudioManager_OutstandingIOTasks

// @f4 0x141acd8b0
namespace ns_BSAudioManager_ctor {
struct MemoryManager {
  void UpdateInitState(int *);
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
struct AudioAllocation {
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
struct MessagePool : AudioAllocation {
  void *free;
  MessagePool *FreeSoundInfoStack_ctor(unsigned);
};
extern MessagePool *pFreeSoundInfos;
struct SoundMessageList : AudioAllocation {
  void *head;
  void *tail;
  SoundMessageList() : head(0), tail(0) {}
};
struct SoundMessageStack : AudioAllocation {
  void *head;
  void *tail;
  unsigned count;
  bool active;
  SoundMessageStack() : head(0), tail(0), count(0), active(false) {}
};
extern unsigned BSTScatterTableKernel_deadbeef_348, BSTScatterTableKernel_deadbeef_349, BSTScatterTableKernel_deadbeef_350, BSTScatterTableKernel_deadbeef_351;
extern unsigned BSTScatterTableKernel_deadbeef_352, BSTScatterTableKernel_deadbeef_353, BSTScatterTableKernel_deadbeef_354;
struct SoundMap {
  unsigned long long storage;
  unsigned flags, capacity, freeCount, freeIndex;
  void *sentinel;
  void *allocator;
  void *entries;
  SoundMap(void *end)
      : capacity(0), freeCount(0), freeIndex(0), sentinel(end), entries(0) {}
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct SyncFamilies {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  SyncFamilies() {
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&count);
  }
};
struct BSFixedString {
  const char *text;
  void BSFixedString_ctor_void();
};
extern void BSAudioCallbacks_DoNothingPostProcessFunc();
struct BSAudioCallbacks {
  void *byID;
  void *byName;
  void (*postProcess)();
  BSAudioCallbacks() : byID(0), byName(0), postProcess(BSAudioCallbacks_DoNothingPostProcessFunc) {}
};
struct BSAudioInit {
  BSAudioCallbacks callbacks;
  BSFixedString systemName, missingAssetSoundFile;
  void *io;
  unsigned initialCacheSize, maxAudioCacheSize, maxSizeForCachedSound,
      audioHWThread, streamingThreshold;
  float defaultMasterVolume;
  bool runDisabled, enableAudioCache, enableAsyncLoads;
  BSAudioInit() {
    systemName.BSFixedString_ctor_void();
    missingAssetSoundFile.BSFixedString_ctor_void();
    io = 0;
    initialCacheSize = 0;
    maxAudioCacheSize = 0;
    maxSizeForCachedSound = 0;
    audioHWThread = 0;
    streamingThreshold = ~0u;
    defaultMasterVolume = 1;
    runDisabled = false;
    enableAudioCache = false;
    enableAsyncLoads = false;
  }
};
class BSAudioManager {
  int messageListIndex, messageProcessingListIndex;
  SoundMessageList *messages[2];
  SoundMessageStack *freeMessages;
  SoundMessageStack *garbageMessages;
  SoundMap soundMap, soundStateMap, movingRefrMap, outputOverrideMap,
      opmFrequencyOverrideMap, multisoundMap, locationOverrideMap;
  SyncFamilies syncManager;
  void *cachedSoundList;
  unsigned currentCacheSize, audioThreadID;
  void *updateThread;
  unsigned audioThreadSleepTime, audioHWThread;
  BSAudioInit initSettings;
  unsigned audioCacheSize, maxAudioCacheSize, maxSizeForCachedSound, stateFlags;
  float masterVolume;
  unsigned char asyncPriorityThreshold;
  float invSpeedInUnitsPerMS;
  BSAudioCallbacks audioCallbacks;

public:
  BSAudioManager();
};

// src: BSAudioManager member layout and audio initialization caller
BSAudioManager::BSAudioManager()
    : messageListIndex(0), messageProcessingListIndex(1),
      soundMap(&BSTScatterTableKernel_deadbeef_348), soundStateMap(&BSTScatterTableKernel_deadbeef_349),
      movingRefrMap(&BSTScatterTableKernel_deadbeef_350), outputOverrideMap(&BSTScatterTableKernel_deadbeef_351),
      opmFrequencyOverrideMap(&BSTScatterTableKernel_deadbeef_352), multisoundMap(&BSTScatterTableKernel_deadbeef_353),
      locationOverrideMap(&BSTScatterTableKernel_deadbeef_354), cachedSoundList(0),
      currentCacheSize(0), audioThreadID(0), updateThread(0),
      audioThreadSleepTime(1), audioHWThread(0), audioCacheSize(0),
      maxAudioCacheSize(0), maxSizeForCachedSound(0), stateFlags(0),
      masterVolume(0), asyncPriorityThreshold(64),
      invSpeedInUnitsPerMS(1.0f / 24.0f) {
  void *buffer = AudioAllocation::operator new(sizeof(MessagePool));
  pFreeSoundInfos =
      buffer ? static_cast<MessagePool *>(buffer)->FreeSoundInfoStack_ctor(256) : 0;
  for (unsigned i = 0; i < 2; ++i)
    messages[i] = new SoundMessageList;
  freeMessages = new SoundMessageStack;
  garbageMessages = new SoundMessageStack;
}
}   // namespace ns_BSAudioManager_ctor

// @f4 0x141ad0a40
namespace ns_BSAudioManager_DropOrDeferMessage {
struct Object;
struct Arg2;
struct Arg1;
struct Arg3;
struct Value4;

void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value4* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, Value4*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct Object
{
	char pad00[0x28];
	HashTable0 k28;
};
#pragma pack(pop)

struct Arg2
{
	unsigned __int64 u0;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
};

struct Arg3
{
	unsigned int u0;
};

struct Value4
{
	char pad00[0x98];
	unsigned int u98;
};

void BSGameSound_QueueMessage(unsigned __int64, Arg1*);

unsigned char BSAudioManager_DropOrDeferMessage(Object* apThis, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	apArg3->u0 = 0;
	unsigned int v0 = apArg1->u38;
	Value4* hv0;
	bool r0 = Get(apThis->k28, v0, hv0);
	if (r0)
	{
	apArg2->u0 = (unsigned __int64)hv0;
	unsigned int v1 = hv0->u98 >> 4;
	if (((unsigned char)(v1) & 1))
	{
	return 0;
	}
	apArg3->u0 = 1;
	BSGameSound_QueueMessage(apArg2->u0, apArg1);
	}
	return 1;
}
}   // namespace ns_BSAudioManager_DropOrDeferMessage

// @f4 0x141ad11a0
namespace ns_BSAudioManager_UpdateSound {
class BSGameSound
{
public:
    virtual void Unk00() {}
    virtual void Unk01() {}
    virtual void Unk02() {}
    virtual void Unk03() {}
    virtual void Unk04() {}
    virtual void Unk05() {}
    virtual void Unk06() {}
    virtual void Unk07() {}
    virtual void Unk08() {}
    virtual void Unk09() {}
    virtual bool Unk10() { return false; }
    virtual void Unk11() {}
    virtual void Unk12() {}
    virtual void Unk13() {}

    char pad08[0x98 - 8];
    unsigned int flags;
};

class BSAudioManager
{
protected:
    // src: PC_PDB_2019 0x141ad11a0
    bool UpdateSound(BSGameSound& sound);
};

extern "C" void PendingIOComplete(BSGameSound* sound, bool stop);
extern "C" void BSAudioManager_AddToCache(BSAudioManager* manager, BSGameSound* sound);
extern "C" void BSAudioManager_PostPrepareStuff(BSAudioManager* manager, BSGameSound& sound);
extern "C" bool BSGameSound_IsFinishedOneShot(const BSGameSound* sound);

struct TLSValueScope
{
    __forceinline TLSValueScope(unsigned int value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    unsigned int previous;
};

// src: PC_PDB_2019 0x141ad11a0
bool BSAudioManager::UpdateSound(BSGameSound& sound)
{
    TLSValueScope scope(0x2f);

    bool result = true;
    unsigned int flags = sound.flags;
    unsigned char bit3 = (unsigned char)(flags >> 3);
    if (!(result & (bool)(bit3 & 1))) {
        PendingIOComplete(&sound, false);
        result = false;
    } else {
        unsigned char bit2 = (unsigned char)(flags >> 2);
        if ((bit2 & 1) != 0) {
            unsigned char bit4 = (unsigned char)(flags >> 4);
            if ((bit4 & 1) == 0) {
                PendingIOComplete(&sound, true);
                BSAudioManager_AddToCache(this, &sound);
                if (sound.Unk10())
                    BSAudioManager_PostPrepareStuff(this, sound);
            } else {
                sound.Unk13();
                if (BSGameSound_IsFinishedOneShot(&sound))
                    sound.flags |= 0x400;
                unsigned int fresh = sound.flags;
                if (((unsigned char)(fresh >> 10) & 1) != 0) {
                    if ((fresh & 1) == 0) {
                        if (((unsigned char)(fresh >> 16) & 1) == 0) {
                            unsigned char bit17 = (unsigned char)(fresh >> 17);
                            result = (bit17 & 1) ? result : 0;
                        }
                    }
                }            }
        }
    }

    etMemContextS_2 = scope.previous;
    return result;
}
}   // namespace ns_BSAudioManager_UpdateSound

// @f4 0x141ad12d0
namespace ns_BSAudioManager_PostPrepareStuff {
extern "C" void SoundMessageList_SwapContents(uint64_t* a, uint64_t* b);
extern "C" void* SoundMessageList_RemoveHead(void* self);
extern "C" void SoundMessageList_dtor(void* self);
extern "C" int BSAudioManager_ProcessMessage(void* self, void* item);
extern "C" void BSAudioManager_FreeMessage(void* self, void* item);

struct Cls {
    uint8_t unk00[0x58];
    uint64_t unk58;
    uint64_t unk60;
};

extern "C" void BSAudioManager_PostPrepareStuff(Cls* self, Cls* other)
{
    uint64_t* p = &other->unk58;
    if (p[0] != 0 || p[1] != 0) {
        uint64_t pair[2];
        pair[0] = 0;
        pair[1] = 0;
        SoundMessageList_SwapContents(p, pair);
        while (pair[0] != 0 || pair[1] != 0) {
            void* item = SoundMessageList_RemoveHead(pair);
            if (BSAudioManager_ProcessMessage(self, item) == 0) {
                BSAudioManager_FreeMessage(self, item);
            }
        }
        SoundMessageList_dtor(pair);
    }
    void** vtbl = *reinterpret_cast<void***>(other);
    reinterpret_cast<void(*)(Cls*)>(vtbl[0xd])(other);
}
}   // namespace ns_BSAudioManager_PostPrepareStuff

// @f4 0x141ad1b80
namespace ns_BSAudioManager_HandleUnRegisterMovingSound {
struct RefObject
{
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct RefHolder
{
    RefObject* object;
};

struct ScatterTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct AudioManager
{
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    ScatterTable movingTable;
};

static inline void release_ref(RefObject* object)
{
    if (object != 0)
    {
        long remaining = _InterlockedDecrement(&object->refCount);
        if (remaining == 0)
            object->unk08();
    }
}

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& crc, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_6(ScatterTable* table, void* tableData, uint32_t crc, const uint32_t& key, RefObject** outputSlot);
bool NiObjectGarbage_Add(const RefHolder& holder);


// src: PC_PDB_2019 0x141ad1b80
void BSAudioManager_HandleUnRegisterMovingSound(AudioManager* manager, uint32_t auiID)
{
    ScatterTable* table = &manager->movingTable;
    uint32_t crc;
    RefObject* output = 0;
    RefHolder holder;

    BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, auiID, 0);

    RefObject** outputSlot = &output;

    if (BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_6(table, table->unk20, crc, auiID, (RefObject **)(&outputSlot)))
    {
        holder.object = output;
        if (output != 0)
            _InterlockedIncrement(&output->refCount);

        NiObjectGarbage_Add(holder);
        release_ref(holder.object);

        if (output != 0)
        {
            RefObject* previous = output;
            output = 0;
            release_ref(previous);
        }
    }

    release_ref(output);
}
}   // namespace ns_BSAudioManager_HandleUnRegisterMovingSound

// @f4 0x141ad1c60
namespace ns_BSAudioManager_HandleStopMovingSoundOnTarget {
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& arOther)
    {
        T* pObject = arOther.m_pObject;
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

class SoundMessageList;
class SoundMessageStack;
class BSGameSound;
class BSSoundInfo;

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    struct iterator
    {
        Entry* pCur;
        Entry* pEnd;

        iterator() : pCur(0), pEnd(0) {}
        explicit iterator(Entry* apEnd) : pCur(apEnd), pEnd(apEnd) {}

        void operator++()
        {
            do
            {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
        }

        bool Done() const { return pCur >= pEnd || pCur->pNext; }

        bool operator!=(const iterator& arOther) const
        {
            return pCur != arOther.pCur;
        }
    };

    iterator begin()
    {
        iterator it;
        if (pTable)
        {
            it.pCur = pTable;
            it.pEnd = pTable + uiSize;
            while (!it.Done())
                ++it.pCur;
        }
        return it;
    }

    iterator end()
    {
        iterator it;
        if (pTable)
        {
            it.pCur = pTable + uiSize;
            it.pEnd = pTable + uiSize;
        }
        return it;
    }

    uint64_t uiTraits;
    uint32_t uiAlign;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;
    Entry* pTable;
};

class BSSoundMessage
{
public:
    union
    {
        float vector3[3];
        unsigned short curve[5];
    };
    int64_t iData;
    void* pData;
    NiPointer<NiAVObject> spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

extern "C" BSContainer::ForEachResult lambda_5d82e822_operator_call(void* apFunctor, uint32_t auiKey, NiPointer<NiAVObject>& arValue);

class BSAudioManager
{
protected:
    void HandleStopMovingSoundOnTarget(BSSoundMessage* apMsg);

    int iMessageListIndex;
    int iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    SoundMessageStack* pFreeMessages;
    SoundMessageStack* pGarbageMessages;
    BSTHashMap<unsigned int, BSGameSound*> SoundMap;
    BSTHashMap<unsigned int, BSSoundInfo*> SoundStateMap;
    BSTHashMap<unsigned int, NiPointer<NiAVObject> > MovingRefrMap;
};

namespace
{
    struct StopMovingSoundFunctor
    {
        NiPointer<NiAVObject>* pTarget;
        BSAudioManager* pManager;
        uint32_t* pFadeTime;

        BSContainer::ForEachResult operator()(uint32_t auiKey, NiPointer<NiAVObject>& arValue)
        {
            return lambda_5d82e822_operator_call(this, auiKey, arValue);
        }
    };
}

// src: PC_PDB_2019 0x141ad1c60
void BSAudioManager::HandleStopMovingSoundOnTarget(BSSoundMessage* apMsg)
{
    NiPointer<NiAVObject> spTarget = apMsg->spData;
    uint32_t uiFadeTime = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apMsg->pData));
    if (spTarget)
    {
        StopMovingSoundFunctor functor;
        functor.pTarget = &spTarget;
        functor.pManager = this;
        functor.pFadeTime = &uiFadeTime;
        BSTHashMap<unsigned int, NiPointer<NiAVObject> >::iterator it = MovingRefrMap.begin();
        BSTHashMap<unsigned int, NiPointer<NiAVObject> >::iterator itEnd = MovingRefrMap.end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
        {
            eResult = functor(it.pCur->key, it.pCur->value);
        }
    }
}
}   // namespace ns_BSAudioManager_HandleStopMovingSoundOnTarget

// @f4 0x141ad1d70
namespace ns_BSAudioManager_UpdateMovingSounds {
// Inside the thread's memory context 0x2f: when the system in tPlatformInstanceS has its +8 entry, the part at +0x90 is
// told about this object (BSTScatterTableBase_ConditionalRemoveImpl_lambda_037b8cc2, object passed by reference). Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct System
{
    void* unk00;   // 00
    void* entry;   // 08
};

extern System* tPlatformInstanceS;

struct Owner;

struct Part
{
    void BSTScatterTableBase_ConditionalRemoveImpl_lambda_037b8cc2(Owner* const& owner) throw();
};

struct Owner
{
    void Run();

    char unk00[0x90];
    Part part;   // 90
};

void Owner::Run()
{
    MemoryContextScope scope(0x2f);
    if (tPlatformInstanceS->entry)
        part.BSTScatterTableBase_ConditionalRemoveImpl_lambda_037b8cc2(this);
}
}   // namespace ns_BSAudioManager_UpdateMovingSounds

// @f4 0x141ad1de0
namespace ns_BSAudioManager_DoStartPlayback {
// Stand-in for the array-like member at offset 0x178 of the owner.
struct OwnerArray {
    void* data;
    uint32_t count;
    uint32_t reserved;
};

// Stand-in for the object referenced by the field at offset 0x70 of Subject.
// The call in the target uses vtable slot 8 (offset 0x40).  src: vtable layout
struct SubObject {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual bool shouldNotify() = 0;
};

// The second argument of the target.  vtable slot 14 (offset 0x70) is invoked.
// src: call site / vtable layout
struct Subject {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void onUpdate() = 0;

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    SubObject* sub;          // +0x70
    uint64_t unk78, unk80, unk88, unk90;
    uint32_t flags;          // +0x98
    uint32_t unk9c;
    uint32_t unka0;
    float weight;            // +0xa4
};

// The owner (`this`) of the target.  src: member offset 0x178
struct Owner {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    OwnerArray entries;      // +0x178
};

// External routines, by address.
void BSGameSound_SetVolume(Subject* subject, float weight);
bool BSAudioManager_SyncedPlaybackManager_HandlePlayStart(OwnerArray* entries, Subject* subject);
void BSGameSound_CalcInitialFrequency(Subject* subject);
void BSGameSound_Play(Subject* subject);
void BSGameSound_Pause(Subject* subject, bool flag);

void BSAudioManager_DoStartPlayback(Owner* self, Subject* subject) {
    BSGameSound_SetVolume(subject, subject->weight);
    if (!BSAudioManager_SyncedPlaybackManager_HandlePlayStart(&self->entries, subject)) {
        BSGameSound_CalcInitialFrequency(subject);
        subject->onUpdate();
        BSGameSound_Play(subject);
        if (subject->sub && subject->sub->shouldNotify()) {
            BSGameSound_Pause(subject, true);
        }
    }
    subject->flags |= 0x100;
}
}   // namespace ns_BSAudioManager_DoStartPlayback

// @f4 0x141ad1e70
namespace ns_BSAudioManager_DoApplySeek {
bool BSAudioManager_SyncedPlaybackManager_HandleSeek(void* list);

class Sound {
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
    virtual void Slot15(unsigned int value);
};

struct Owner {
    char unk000[0x178];
    char list[8];  // 178
};

// src: reasoned; passes the value to slot 15 of the sound unless BSAudioManager_SyncedPlaybackManager_HandleSeek holds for the +0x178 list. Name unknown.
void BSAudioManager_DoApplySeek(Owner* owner, Sound* sound, unsigned int value)
{
    if (!BSAudioManager_SyncedPlaybackManager_HandleSeek(owner->list)) {
        sound->Slot15(value);
    }
}
}   // namespace ns_BSAudioManager_DoApplySeek

// @f4 0x141ad1f60
namespace ns_BSAudioManager_FreeMessage {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct RefCounted;

struct Flags
{
    uint32_t value : 31;
    uint32_t flag : 1;
};

extern char NullMessageC_BSAudioManager[12];
extern uint64_t NullMessageC_iData;
extern uint64_t NullMessageC_pData;
extern RefCounted* NullMessageC_spData_m_pObject;
extern uint32_t NullMessageC_uiID;

extern BSSpinLock MessageSpinLock_2;

extern Flags NullMessageC_uiMessage;

struct Settings
{
    char data[12];                  // 0x00
    char pad0c[4];
    uint64_t field10;               // 0x10
    uint64_t field18;               // 0x18
    RefCounted* object;   // 0x20
    char pad28[0x10];
    uint32_t field38;               // 0x38
    Flags flags;          // 0x3c

    void BSSoundMessage_SetSPData(RefCounted** source) throw();
    void SetDefaults()
    {
        flags.value = NullMessageC_uiMessage.value;
        flags.flag = NullMessageC_uiMessage.flag;
        field38 = NullMessageC_uiID;
        field10 = NullMessageC_iData;
        field18 = NullMessageC_pData;
        BSSoundMessage_SetSPData(&NullMessageC_spData_m_pObject);
    }
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

void SoundMessageStack_Push(void* list, Settings** settings) throw();

struct Manager
{
    char pad00[0x18];
    void* list;     // 0x18

    void BSAudioManager_FreeMessage(Settings* settings);
};

void Manager::BSAudioManager_FreeMessage(Settings* settings)
{
    ScopedMemoryContext memoryContext(0x2e);
    Settings* target = settings;
    target->SetDefaults();
    memcpy_s(target->data, sizeof(target->data), NullMessageC_BSAudioManager, sizeof(NullMessageC_BSAudioManager));
    BSSpinLock_Lock(&MessageSpinLock_2, 0);
    SoundMessageStack_Push(list, &settings);
    MessageSpinLock_2.Unlock();
}
}   // namespace ns_BSAudioManager_FreeMessage

// @f4 0x141ad3280
namespace ns_BSAudioManager_GetMultisoundMasterID {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSize);
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSMultisound
{
public:
    unsigned int QMasterID() const;
};

template <class TKey, class TValue>
class BSTScatterTable
{
public:
    struct Entry
    {
        TKey key;
        TValue value;
        Entry* pNext;
    };

    bool GetAt(const TKey& arKey, TValue& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = (pFound != 0);
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    const Entry* pSentinel;
    uint64_t unk20;
    const Entry* pEntries;
};

extern BSReadWriteLock MultisoundMapRWLock;

class BSAudioManager
{
public:
    unsigned int GetMultisoundMasterID(unsigned int auiMultisoundID) const;

    uint8_t unk00[0x118];
    BSTScatterTable<unsigned int, BSMultisound*> MultisoundMap;
};

// src: PC_PDB_2019 0x141ad3280
unsigned int BSAudioManager::GetMultisoundMasterID(unsigned int auiMultisoundID) const
{
    MultisoundMapRWLock.LockForRead();
    BSMultisound* pMultisound;
    if (MultisoundMap.GetAt(auiMultisoundID, pMultisound))
        auiMultisoundID = pMultisound->QMasterID();
    MultisoundMapRWLock.UnlockRead();
    return auiMultisoundID;
}
}   // namespace ns_BSAudioManager_GetMultisoundMasterID

// @f4 0x141ad3490
namespace ns_AudioLoadTask_ctor {
extern "C" void QueuedFile_ctor(void* self, uint32_t a, uint32_t b, uint8_t c);
extern "C" void* AudioLoadTask_vftable;
extern "C" volatile long AudioLoadTask_uiTaskCount;

struct AudioLoadTask {
    void* vtable;
    uint8_t unk08[0x58];
    void* unk60;
};

extern "C" AudioLoadTask* AudioLoadTask_ctor(AudioLoadTask* self, void* param)
{
    uint8_t* p = static_cast<uint8_t*>(param);
    uint32_t edx = 0;
    if (p[0xbe] > 0x80) {
        edx = 4;
    }
    QueuedFile_ctor(self, edx, 0, 1);
    self->unk60 = param;
    self->vtable = &AudioLoadTask_vftable;
    _InterlockedIncrement(&AudioLoadTask_uiTaskCount);
    return self;
}
}   // namespace ns_AudioLoadTask_ctor

// @f4 0x141ad3700
namespace ns_FindPendingAudioIO {
// A 64-byte entry of the registry: its owner and an identifier.
struct RegistryEntry
{
	void* owner;     // 00
	uint32_t id;     // 08
	uint32_t unk0C;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
};

// An iterator over the registry's entries.
struct EntryIterator
{
	RegistryEntry* entry;

	EntryIterator(RegistryEntry* a_entry) : entry(a_entry) {}
	~EntryIterator() {}
};

struct EntryArray
{
	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10

	bool empty() const { return base.size == 0; }
	RegistryEntry* begin() const { return empty() ? 0 : static_cast<RegistryEntry*>(allocator.data); }
	RegistryEntry* endptr() const { return empty() ? 0 : static_cast<RegistryEntry*>(allocator.data) + base.size; }
};

extern EntryArray PendingIOA;

// Finds the registry entry of an owner, or (with a non-zero id) of that id; the entry found, or the end, is left in
// a_entry.
bool FindPendingAudioIO(void* a_owner, uint32_t a_id, RegistryEntry** a_entry)
{
	bool found = false;
	*a_entry = PendingIOA.begin();
	while (!found && *a_entry != EntryIterator(PendingIOA.endptr()).entry)
	{
		RegistryEntry* entry = *a_entry;
		if (a_owner == entry->owner || (a_id && entry->id == a_id))
			found = true;
		else
			*a_entry = entry + 1;
	}
	return found;
}
}   // namespace ns_FindPendingAudioIO

// @f4 0x141ad3c30
namespace ns_ApplyResolutionToGameSound {
// src: PC_PDB_2019 0x141ad3c30

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* data;
        unsigned char inlineData[N];
    };
};

namespace BSAudioMonitor {
class Request {};
}

template <class T, class Allocator>
class BSTArray {
public:
    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& destination) const;

    unsigned char storage[40];
};

class BSISoundCategory;
class BSISoundOutputModel;

class BSISoundDescriptor {
public:
    class BSIPlaybackCharacteristics {
    public:
        virtual void Unknown0() = 0;
        virtual signed char GetFrequencyVariance() const = 0;
        virtual unsigned char GetFrequencyBase() const = 0;
        virtual unsigned char GetPriority() const = 0;
        virtual unsigned short GetStaticAttenuation() const = 0;
        virtual unsigned char GetAttenuationVariance() const = 0;
    };

    struct Resolution {
        unsigned char file[12];
        unsigned int uiSourceID;
        unsigned int uiAlternateID;
        unsigned int uiFlags;
        BSIPlaybackCharacteristics const* pPlayback;
        BSISoundOutputModel const* pOutput;
        BSISoundCategory const* pCategory;
        BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>> MonitorsA;
    };
};

class BSGameSound {
public:
    void* vtable;
    BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>> MonitorsA;
    unsigned char pad30[0x40];
    BSISoundCategory const* pCategory;
    unsigned char pad78[0x24];
    unsigned int uiSourceID;
    unsigned int uiAlternateID;
    float fCurrentVolume;
    unsigned char padA8[0xc];
    unsigned short usDistanceAttenuation;
    unsigned char padB6[7];
    unsigned char ucFreqBase;
    unsigned char ucFreqVariance;

    void SetFrequency(float value);
    void SetVolume(float value);
    void SetOutputModel(BSISoundOutputModel const* model);
};

namespace BSRandom {
unsigned int UnsignedInt(unsigned int value);
}

extern float const real_3c23d70a;
extern float const real_3f800000;
extern float const real_42c80000;

namespace {
void ApplyResolutionToGameSound(
    BSGameSound* apSound,
    BSISoundDescriptor::Resolution const& arResolution)
{
    if (!apSound)
        return;

    apSound->uiSourceID = arResolution.uiSourceID;
    apSound->uiAlternateID = arResolution.uiAlternateID;
    apSound->pCategory = arResolution.pCategory;

    if (arResolution.pPlayback) {
        apSound->ucFreqBase = arResolution.pPlayback->GetFrequencyBase();
        signed char variance = arResolution.pPlayback->GetFrequencyVariance();
        apSound->SetFrequency((float)variance * real_3c23d70a + real_3f800000);

        unsigned short attenuation = arResolution.pPlayback->GetStaticAttenuation();
        unsigned char randomRange = arResolution.pPlayback->GetAttenuationVariance();
        if (randomRange) {
            unsigned int random = BSRandom::UnsignedInt(
                (unsigned int)((float)randomRange * real_42c80000));
            unsigned int maximum = 0xffffu;
            unsigned int value = random + attenuation;
            attenuation = (unsigned short)((value < maximum) ? value : maximum);
        }
        apSound->ucFreqVariance = arResolution.pPlayback->GetPriority();
        apSound->usDistanceAttenuation = attenuation;
        apSound->SetVolume(apSound->fCurrentVolume);
    }
    apSound->SetOutputModel(arResolution.pOutput);
    arResolution.MonitorsA.CopyTo(apSound->MonitorsA);
}
}
}   // namespace ns_ApplyResolutionToGameSound

// @f4 0x141ad3d50
namespace ns_GetGameSoundFromResolution {
extern "C" void* ApplyResolutionToGameSound_BSGameSound_BSISoundDescriptor_Resolution(void* self, void* a);
extern "C" void* tPlatformInstanceS;

struct Cls {
    uint8_t unk00[0x14];
    uint32_t flags;
};

extern "C" void* GetGameSoundFromResolution(Cls* self, uint32_t edx, uint32_t r8d)
{
    void* mgr = tPlatformInstanceS;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    void* result = reinterpret_cast<void*(*)(void*, void*)>(vtbl[3])(mgr, self);
    void* rbx = result;
    if (result != nullptr) {
        uint32_t r9d = self->flags;
        if ((edx & 7) != 0) {
            r9d &= 0xfffffff8U;
        }
        if ((edx & 0x3800) != 0) {
            r9d &= 0xffffc7ffU;
        }
        r9d |= edx;
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x94) = r9d;
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x90) = r8d;
        ApplyResolutionToGameSound_BSGameSound_BSISoundDescriptor_Resolution(result, self);
        return rbx;
    }
    return nullptr;
}
}   // namespace ns_GetGameSoundFromResolution

// @f4 0x141ad3de0
namespace ns_AudioLoadForPlaybackTask_Run {
// src: reasoned 0x141ad3de0
extern __declspec(thread) int32_t etMemContextS_2;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = saved; }
    int32_t saved;
};
struct Sys_x { char pad[0x20c]; unsigned char flags; };
extern Sys_x* tManagerInstanceS;
struct Inner_x { virtual void v0(); virtual void v1(); char pad[4]; unsigned int flags; };
struct Src_x {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual bool s5();
    char pad[0x60]; Inner_x* inner;
};
namespace { class AudioLoadTask { public: virtual void r0(); char pad[0x58]; Src_x* src; }; }
class AudioLoadForPlaybackTask : public AudioLoadTask { public: virtual void Run(); };
void AudioLoadForPlaybackTask::Run() {
    MemoryContextScope scope(0x2f);
    if (tManagerInstanceS->flags & 1) {
        if (src->s5()) {
            Inner_x* i = src->inner;
            if (i && (i->flags & 0x3000000))
                i->v1();
        }
    }
    scope.Restore();
}
}   // namespace ns_AudioLoadForPlaybackTask_Run

// @f4 0x141ad3e70
namespace ns_AudioLoadForPlaybackTask_Cancel {
// The object whose active-state flags are updated.  src: reasoned name
struct Target
{
    uint8_t m_auGap00[0x98];
    uint32_t m_uiFlags98;   // 0x98
};

// The object that owns the target.  src: reasoned name
struct Owner
{
    uint8_t m_auGap00[0x60];
    Target* m_pTarget;      // 0x60
};

// The engine settings object holding the relevant feature flag.  src: reasoned name
struct Settings
{
    uint8_t m_auGap000[0x20c];
    uint8_t m_ucFlag20c;    // 0x20c
};

extern "C" Settings* tManagerInstanceS;

// Applies the target's active-state flag.  src: reasoned name
extern "C" bool BSGameSound_OpenResult(Target* target, bool active);

// src: reasoned name — clears the target's active state when the feature is on.
void AudioLoadForPlaybackTask_Cancel(Owner* self)
{
    if (self->m_pTarget != NULL && (tManagerInstanceS->m_ucFlag20c & 1) != 0)
    {
        BSGameSound_OpenResult(self->m_pTarget, false);
        self->m_pTarget->m_uiFlags98 &= ~0x800u;
        self->m_pTarget->m_uiFlags98 |= 0x400u;
    }
}
}   // namespace ns_AudioLoadForPlaybackTask_Cancel

// @f4 0x141ad40f0
namespace ns_BSAudioManagerThread_ThreadProc {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long releaseCount, long* previousCount);

// src: reasoned layout from this function: the audio manager (an update callback at +0x230)
struct AudioThreadManager {
    uint8_t unk000[0x230];
    void (*update)();   // 230
};

// src: RTTI (.?AVBSAudioManagerThread@@, a BSThread); fields from this function
struct BSAudioManagerThreadView {
    uint8_t unk00[0x50];
    void* startEvent;      // 50
    void* doneSemaphore;   // 58
    bool stop;             // 60 (1 ends the loop)
    bool unk61;            // 61
    uint8_t unk62[2];
    uint32_t interval;     // 64 (milliseconds between rounds)
};

extern AudioThreadManager* tManagerInstanceS;   // the audio manager
void BSAudioManager_ProcessMessages(AudioThreadManager* manager);   // processes queued requests
void BSSystemFileStreamer_Signal();                              // a per-round update
void BSAudioManager_ProcessSoundUpdates(AudioThreadManager* manager);   // updates playing sounds

// src: RTTI (slot 1 of BSAudioManagerThread's vtable, its thread body); the function's name is not known. Waits for
// the start signal, then runs the audio manager's update rounds until told to stop, and signals that it is done.
uint32_t BSAudioManagerThread_ThreadProc(BSAudioManagerThreadView* thread)
{
    WaitForSingleObject(thread->startEvent, 0xFFFFFFFF);
    thread->unk61 = false;
    while (thread->stop != 1) {
        BSAudioManager_ProcessMessages(tManagerInstanceS);
        Sleep(0);
        BSSystemFileStreamer_Signal();
        BSAudioManager_ProcessSoundUpdates(tManagerInstanceS);
        tManagerInstanceS->update();
        Sleep(thread->interval);
    }
    ReleaseSemaphore(thread->doneSemaphore, 1, 0);
    return 0;
}
}   // namespace ns_BSAudioManagerThread_ThreadProc

// @f4 0x141ad4340
namespace ns_lambda_3aa5bda0_operator_call {
// src: PC_PDB_2019 0x141ad4340 (declaration types; members are read and written at byte offsets)

struct Table
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;

    uint32_t size() const { return capacity - free; }
    bool empty() const { return size() == 0; }
};

struct Entry
{
    uint8_t pad00[0x10];
    Table table;
};

struct InnerVisitor
{
    uint64_t context;
    uint64_t* key;
    uint64_t* data;
    uint64_t extra;
};

void BSTScatterTableBase_ConditionalRemoveImpl_lambda_0d8edc28(Table*, InnerVisitor*);

struct Visitor
{
    uint64_t context;
    uint64_t data;
    uint64_t extra;

    uint32_t lambda_3aa5bda0_operator_call(uint64_t key, Entry** entry, bool* empty);
};

uint32_t Visitor::lambda_3aa5bda0_operator_call(uint64_t key, Entry** entry, bool* empty)
{
    *empty = true;
    if (*entry) {
        InnerVisitor inner = { context, &key, &data, extra };
        BSTScatterTableBase_ConditionalRemoveImpl_lambda_0d8edc28(&(*entry)->table, &inner);
        *empty = (*entry)->table.empty();
    }
    return 1;
}
}   // namespace ns_lambda_3aa5bda0_operator_call

// @f4 0x141ad44f0
namespace ns_lambda_971cc72a_operator_call {
// src: reasoned layout: a float at +0xa4
struct Sound {
    char unk00[0xa4];
    float volume;  // a4
};

void BSGameSound_SetVolume(void* sound, float value);

// src: reasoned; reapplies the sound +0xa4 value through BSGameSound_SetVolume; returns 1 (a visitor). Name unknown.
int lambda_971cc72a_operator_call(void* unused, Sound* sound)
{
    BSGameSound_SetVolume(sound, sound->volume);
    return 1;
}
}   // namespace ns_lambda_971cc72a_operator_call

// @f4 0x141ad4520
namespace ns_lambda_971cc72a_helper_func_cdecl {
// src: reasoned layout: a float at +0xa4
struct Sound {
    char unk00[0xa4];
    float volume;  // a4
};

void BSGameSound_SetVolume(void* sound, float value);

// src: reasoned; reapplies the sound +0xa4 value through BSGameSound_SetVolume; returns 1. Name unknown.
int lambda_971cc72a_helper_func_cdecl(Sound* sound)
{
    BSGameSound_SetVolume(sound, sound->volume);
    return 1;
}
}   // namespace ns_lambda_971cc72a_helper_func_cdecl

// @f4 0x141ad47e0
namespace ns_lambda_71e87d4c_operator_call {
extern void BSTBTreePolicy_SetAtImpl_BSGameSound_BSGameSound(uint64_t, uint64_t, uint64_t);
extern void BSGameSound_Pause(uint64_t, uint8_t);
extern void BSGameSound_UnPause(uint64_t, uint8_t);
extern uint64_t BSGameSound_IsInCategory(uint64_t, uint64_t, uint64_t);

uint64_t lambda_71e87d4c_operator_call(uint64_t *argument1,uint64_t argument2,int64_t argument3)
{
  char value1;

  if (argument3 != 0) {
    value1 = (char)BSGameSound_IsInCategory((uint64_t)(argument3), (uint64_t)(*(uint64_t *)*argument1), (uint64_t)(*(uint8_t *)argument1[1]));
    if (value1 != '\0') {
      if (*(char *)argument1[2] != '\0') {
        BSGameSound_UnPause((uint64_t)(argument3), (uint8_t)(1));
      }
      BSTBTreePolicy_SetAtImpl_BSGameSound_BSGameSound((uint64_t)(argument1[3]), (uint64_t)(&argument3), (uint64_t)(&argument3));
      if (*(char *)argument1[4] != '\0') {
        BSGameSound_Pause((uint64_t)(argument3), (uint8_t)(1));
      }
    }
  }
  return 1;
}
}   // namespace ns_lambda_71e87d4c_operator_call

// @f4 0x141ad4880
namespace ns_lambda_09be600c_operator_call {
class BSGameSound;

struct SoundListener {
    virtual void vf00();
    virtual void Update();
    uint32_t unk08;
    uint32_t uiFlags;
};

class BSGameSound {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual bool vf38();
    virtual bool vf40();
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    SoundListener* pListener;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint32_t uiFlags;
};

struct UpdateContext;
class BSAudioManager {
public:
    static int lambda_09be600c_operator_call(UpdateContext* context, uint32_t auiKey, BSGameSound* apSound);
protected:
    bool UpdateSound(BSGameSound& arSound);
};

template <class T, class A, int N> class BSTObjectArena {
public:
private:
    void* Reserve();
    friend class BSAudioManager;
};
struct BSTObjectArenaScrapAlloc;

class ChunkedQueue {
public:
    uint32_t* AddEntry();
};

struct UpdateContext {
    BSAudioManager* pManager;
    BSTObjectArena<BSGameSound*, BSTObjectArenaScrapAlloc, 32>* pUpdated;
    ChunkedQueue* pFailed;
};

// src: PC_PDB_2019 0x141ad4880
int BSAudioManager::lambda_09be600c_operator_call(UpdateContext* context, uint32_t auiKey, BSGameSound* apSound)
{
    bool bShouldUpdate = (uint8_t)~(uint8_t)apSound->uiFlags & 1;
    if (!bShouldUpdate) {
        if ((bool)((apSound->uiFlags >> 1) & 1) && apSound->vf38() && apSound->vf40()) {
            SoundListener* listener = apSound->pListener;
            if (listener && (listener->uiFlags & 0x3000000))
                listener->Update();
            bShouldUpdate = true;
        }
    }
    if (bShouldUpdate) {
        if (context->pManager->UpdateSound(*apSound)) {
            void* slot = context->pUpdated->Reserve();
            if (slot)
                *static_cast<BSGameSound**>(slot) = apSound;
        } else {
            uint32_t* slot = context->pFailed->AddEntry();
            if (slot)
                *slot = auiKey;
        }
    }
    return 1;
}
}   // namespace ns_lambda_09be600c_operator_call

// @f4 0x141ad4b60
namespace ns_lambda_1be2ce7b_operator_call {
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern unsigned char real_bf800000[];
__int64 BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve(__int64);
int BSMultisound_QMasterID(__int64);
__declspec(noalias) void BSMultisound_GetForwardingList(__int64, int, __int64);
__declspec(noalias) bool BSMultisound_Update(__int64, float);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(__int64, int, int);
void BSTArrayBase_ctor(__int64);
bool BSTArrayBase_InsertUninitialized(__int64, __int64, __int64, int, int, int);
void BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);

__forceinline bool GetAtEntry(__int64 entry, __int64& value) throw()
{
    bool valid = entry != 0;
    if (valid)
        value = *(__int64*)((char*)entry + 8);
    return valid;
}
struct U_lframe { __int64 q[6]; U_lframe() {} }; int lambda_1be2ce7b_operator_call(__int64 a0, unsigned int a1, __int64 a2)
{
    U_lframe lframe;
    __int64 v1011;
    float v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    unsigned __int64 v1016;
    __int64 v1030;
    unsigned int v1031;
    __int64 v1032;
    __int64 v1046;
    unsigned int v1051;
    unsigned int v1060;
    __int64 v1061;
    unsigned int v1062;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    __int64 v1066;
    unsigned char v1071;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    struct { __int64 rz_v; } v1084;
    unsigned int v1085;
    __int64 v1086;
    __int64 v1087;
    unsigned int v1088;
    unsigned int v1089;
    __int64 v1094;
    __int64 v1103;
    __int64 v1104;
    unsigned int v1105;
    __int64 v1106;
    __int64 v_lh0;
    __int64 v1107;
    __int64 v1108;
    __int64 v1109;

    __int64 v1111;
    unsigned int v1112;
    unsigned int v1113;
    float v1116;
    __int64 v1117;
    unsigned char v1122;
    __int64 v1135;
    __int64 v1140;
    __int64 v1151;
    __int64 v1165;
    unsigned int v1179;
    __int64 t16;
    __int64 t22;
    __int64 t23;
    unsigned char t31;
    v1011 = (unsigned int)((unsigned int)0);
    v1012 = (float)((float)(*(float*)real_bf800000));
    v1013 = (__int64)((__int64)(a0));
    v1014 = (__int64)((__int64)&lframe + (__int64)40);
    v1015 = (__int64)((__int64)(a2));
    v1016 = (unsigned int)((unsigned int)(a1));
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1011);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1011);
    *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1011));
    BSTArrayBase_ctor((__int64)(v1014));
    v1030 = (__int64)((__int64)&lframe + (__int64)16);
    v1031 = (unsigned int)(v1016);
    v1032 = (__int64)(v1015);
    BSMultisound_GetForwardingList((__int64)(v1032), (int)((int)(v1031)), (__int64)(v1030));
    v1046 = (__int64)(v1015);
    v1051 = (int)BSMultisound_QMasterID((__int64)(v1046));
    v1060 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 32));
    v1061 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
    v1062 = (unsigned int)(v1051);
    v1063 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    v1064 = (__int64)((__int64)&lframe);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1063);
    v1065 = (__int64)((__int64)&lframe + (__int64)16);
    v1066 = (__int64)((__int64)&lframe + (__int64)40);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1065);
    v1071 = (unsigned char)BSTArrayBase_InsertUninitialized((__int64)(v1066), (__int64)(v1064), (__int64)(v1061), (int)((int)(v1060)), (int)((int)(v1011)), (int)((int)4));
    v1080 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
    if (v1071 != (unsigned char)0) {
        std::atomic_signal_fence(std::memory_order_seq_cst); if (v1080 != (__int64)0) {
            *(int*)((char*)(v1080)) = (int)(v1062);
            v1080 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
        }
    }
    v1081 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 40));
    v1082 = (__int64)(v1080);
    v1083 = (__int64)(v1011);
    v1084.rz_v = (__int64)(((unsigned int)(v1081) == (unsigned int)0) ? v1011 : v1082);
    if ((unsigned int)(v1081) != (unsigned int)0) {
        std::atomic_signal_fence(std::memory_order_seq_cst); t16 = (__int64)(v1081 << (int)2);
        v1083 = (__int64)(v1080 + t16);
    }
    if (v1084.rz_v != v1083) {
        do {
            v1085 = (unsigned int)(*(int*)((char*)(v1084.rz_v)));
            v1086 = (__int64)(*(__int64*)((char*)(v1013)));
            v1087 = (__int64)((__int64)&v_lh0);
            v1088 = (unsigned int)(v1085);
            v1089 = (unsigned int)((unsigned int)0);
            BSCRC32_GenerateCRC_u_int_u_int_u_int((__int64)(v1087), (int)((int)(v1088)), (int)((int)(v1089)));
            v1103 = (__int64)(*(__int64*)((char*)(v1086) + 80));
            v1104 = (__int64)(v1011);
            if (v1103 != (__int64)0) {
                v1105 = (unsigned int)(*(int*)((char*)(v1086) + 52));
                v1106 = (unsigned int)(v_lh0);
                v1107 = (unsigned int)(v1105 - (unsigned int)1);
                v1108 = (__int64)(v1107 & v1106);
                t22 = (__int64)(v1108 << (int)1);
                v1094 = (__int64)(v1108 + t22);
                t23 = (__int64)(v1094 << (int)3);
                v1109 = (__int64)(v1103 + t23);
                if (v1109 != (__int64)0) {
                    if ((__int64)*(__int64*)((char*)(v1109) + 16) != v1104) {
                        L141ad4c95:;
                        if ((int)*(int*)((char*)(v1109)) != (int)(v1085)) {
                            v1109 = (__int64)(*(__int64*)((char*)(v1109) + 16));
                            if (v1109 == (__int64)0) goto L141ad4cad;
                            if (v1109 != (__int64)*(__int64*)((char*)(v1086) + 64)) goto L141ad4c95;
                            goto L141ad4cad;
                        }
                        v1104 = (__int64)(v1109);
                    }
                }
            }
            L141ad4cad:;
            if (GetAtEntry(v1104, v1111)) {
                v1112 = (unsigned int)(*(int*)((char*)(v1111) + 152));
                v1113 = (unsigned int)(v1112 >> (unsigned char)5);
                t31 = (unsigned char)((unsigned char)(v1113) & (unsigned char)1);
                if (t31 != (unsigned char)0) goto L141ad4cd7;
            }
            v1084.rz_v = (__int64)(v1084.rz_v + (__int64)4);
        } while (v1084.rz_v != v1083);
        goto L141ad4cdf;
        L141ad4cd7:;
        v1012 = (float)(*(float*)((char*)(v1111) + 168));
        L141ad4cdf:;
    }
    v1116 = (float)(v1012);
    v1117 = (__int64)(v1015);
    v1122 = (unsigned char)BSMultisound_Update((__int64)(v1117), (float)(v1116));
    if (v1122 == (unsigned char)0) {
        v1135 = (__int64)(*(__int64*)((char*)(v1013) + 8));
        v1140 = (__int64)BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve((__int64)(v1135));
        if (v1140 != (__int64)0) {
            *(int*)((char*)(v1140)) = (int)(v1016);
        }
    }
    if ((__int64)*(__int64*)((char*)((__int64)&lframe) + 24) != v1011) {
        v1151 = (__int64)((__int64)&lframe + (__int64)16);
        BSScrapArrayAllocator_Deallocate((__int64)(v1151));
        *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1011));
    }
    v1165 = (__int64)((__int64)&lframe + (__int64)40);
    BSTArrayBase_dtor((__int64)(v1165));
    v1179 = (unsigned int)((int)1);
    return (int)((int)(v1179));
}
}   // namespace ns_lambda_1be2ce7b_operator_call

// @f4 0x141ad4d80
namespace ns_lambda_67678690_operator_call {
// src: PC_PDB_2019 0x141ad4d80
// Removes the multisound registered for one audio id from the manager's lookup table.

struct BSMultisoundComponent {};

template <class T, class A> class BSTArray;
template <> class BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator> {
public:
    ~BSTArray();
};
typedef BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator> MultisoundArray;

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t init);
}

class MemoryManager {
    friend struct lambda_67678690c4638bbbbd354b2ca16faa40;
public:
    void Deallocate(void* block, bool release);
protected:
    static void UpdateInitState(char* context, unsigned int* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

struct MultisoundEntry {
    uint32_t handle;
    MultisoundArray* component;
    MultisoundEntry* next;
};

struct MultisoundTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t unk0c;
    MultisoundEntry* sentinel;
    char unk18[8];
    MultisoundEntry* buckets;
};

struct MultisoundManager {
    char base[0x120];
    MultisoundTable table;
};

struct lambda_67678690c4638bbbbd354b2ca16faa40 {
    MultisoundManager* manager;
    unsigned int operator()(unsigned int auiID);
};

// src: PC_PDB_2019 0x141ad4d80
unsigned int lambda_67678690c4638bbbbd354b2ca16faa40::operator()(unsigned int auiID)
{
    MultisoundTable& table = manager->table;
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, auiID, 0);

    MultisoundEntry* buckets = table.buckets;
    if (!buckets)
        return 1;

    size_t index = static_cast<size_t>(table.bucketCount - 1) & crc;
    MultisoundEntry* entry = &buckets[index];
    if (!entry->next)
        return 1;

    MultisoundEntry* prev = nullptr;
    do {
        if (entry->handle == auiID)
            goto found;
        prev = entry;
        entry = entry->next;
    } while (entry != table.sentinel);
    return 1;

found:
    MultisoundArray* component = entry->component;
    MultisoundEntry* next = entry->next;
    if (next == table.sentinel) {
        if (prev)
            prev->next = table.sentinel;
        entry->next = nullptr;
    } else {
        entry->next = nullptr;
        memcpy_s(entry, sizeof(MultisoundEntry), next, sizeof(MultisoundEntry));
        next->next = nullptr;
    }

    ++table.freeCount;
    if (component) {
        component->~MultisoundArray();
        if (MemoryManager_Instance_uiinitFence != 2u)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(component, false);
    }
    return 1;
}
}   // namespace ns_lambda_67678690_operator_call

// @f4 0x141ad4ec0
namespace ns_lambda_f892e5bf_operator_call {
// src: PDB 1.10.155 0x141ad4ec0 (function name, parameter and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class BSGameSound;
class BSISoundCategory;

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the four-byte form, the eight-byte form and the one that picks by size)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, aData, aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class BSGameSound: the members at their offsets, the flag accessors the code uses and the size, 0xc8;
// untouched ranges are gaps named by their offset)
class BSGameSound
{
public:
    bool IsPlaying() const { return (uiStateFlags >> 7) & 1; }
    bool QPositionSet() const { return (uiStateFlags >> 5) & 1; }
    bool QOwnsStream() const { return (uiStateFlags >> 18) & 1; }
    void SetOwnsStream(bool abIn)
    {
        if (abIn)
            uiStateFlags |= (1u << 18);
        else
            uiStateFlags &= ~(1u << 18);
    }
    float GetLastDistanceToListener() const { return fDistanceToListener; }
    bool IsInCategory(const BSISoundCategory* apCategory, bool abExclusive) const;
    void SetVolume(float afNewVolume);

    unsigned char unknown000[0x90];
    unsigned int uiSoundID;              // 90
    unsigned int uiSoundTypeFlags;       // 94
    unsigned int uiStateFlags;           // 98
    unsigned int uiSourceID;             // 9c
    unsigned int uiAlternateID;          // a0
    float fCurrentVolume;                // a4
    float fDistanceToListener;           // a8
    float fInitialFrequencyMult;         // ac
    float fCurrentFreqModifier;          // b0
    unsigned short usStaticAttenuation;  // b4
    unsigned short usSystemAttenuation;  // b6
    unsigned short usDistanceAttenuation;  // b8
    unsigned short usFaderAttenuation;   // ba
    unsigned char ucFreqBase;            // bc
    unsigned char ucFreqVariance;        // bd
    unsigned char ucPriority;            // be
    unsigned char ucMaxDistCoeff;        // bf
    unsigned char ucReverbIndex;         // c0
    unsigned char unknown0c1[0x7];
};

// src: PDB 1.10.155 (class BSAudioManager: the member SoundMap at its offset and the size, 0x238; the other members are one gap)
class BSAudioManager
{
public:
    unsigned char unknown000[0x28];
    BSTHashMap<unsigned int, BSGameSound*, BSTDefaultScatterTable> SoundMap;  // 28
    unsigned char unknown058[0x1e0];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BSAudioManager::UpdateMultisounds.
// src: PDB 1.10.155 (the lambda type lambda_f892e5bfafb70d9bfaa1786740dfff0c: its captures __this and fdist in order)
class lambda_f892e5bfafb70d9bfaa1786740dfff0c
{
public:
    BSContainer::ForEachResult operator()(unsigned int auiGSID) const;

    BSAudioManager* const& __this;
    float& fdist;
};

BSContainer::ForEachResult lambda_f892e5bfafb70d9bfaa1786740dfff0c::operator()(unsigned int auiGSID) const
{
    BSGameSound* pSound = 0;
    if (__this->SoundMap.GetAt(auiGSID, pSound) && pSound->QPositionSet())
    {
        fdist = pSound->GetLastDistanceToListener();
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_lambda_f892e5bf_operator_call

// @f4 0x141ad4f80
namespace ns_IsPossibleMultiMessage {
bool IsPossibleMultiMessage_SOUND_MSG(int code)
{
    bool valid = false;
    switch (code)
    {
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 18:
    case 19:
    case 20:
    case 21:
    case 24:
    case 28:
    case 29:
    case 37:
    case 38:
    case 39:
    case 42:
    case 43:
    case 44:
    case 45:
        valid = true;
        break;
    default:
        break;
    }
    return valid;
}
}   // namespace ns_IsPossibleMultiMessage

// @f4 0x141ad4ff0
namespace ns_lambda_34468085_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_34468085_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_34468085_ctor

// @f4 0x141ad5010
namespace ns_lambda_34468085_operator_call {
extern "C" void* BSAudioManager_GetFreeMessage(void* a, void* b);
extern "C" int BSAudioManager_ProcessMessage(void* self, void* ptr);
extern "C" void BSAudioManager_FreeMessage(void* self, void* ptr);

struct Cls {
    void* field00;
    void** field08;
};

struct Node {
    uint8_t unk00[0x38];
    uint32_t field38;
};

extern "C" int lambda_34468085_operator_call(Cls* self, uint32_t value)
{
    void** p = self->field08;
    Node* node = static_cast<Node*>(BSAudioManager_GetFreeMessage(self->field00, *p));
    node->field38 = value;
    if (BSAudioManager_ProcessMessage(self->field00, node) != 1) {
        BSAudioManager_FreeMessage(self->field00, node);
    }
    return 1;
}
}   // namespace ns_lambda_34468085_operator_call

// @f4 0x141ad50f0
namespace ns_lambda_523efaab_operator_call {
void BSAudioManager_HandleRegisterMovingSound(void* a, void* item, void* b);

struct Visitor {
    void** key;   // 00
    void* a;      // 08
    void* b;      // 10
};

// src: reasoned; BSAudioManager_HandleRegisterMovingSound on items whose key matches; returns 1 (keep visiting). Name unknown.
int lambda_523efaab_operator_call(const Visitor* visitor, void* item, void* const* key)
{
    if (*visitor->key == *key) {
        BSAudioManager_HandleRegisterMovingSound(visitor->a, item, visitor->b);
    }
    return 1;
}
}   // namespace ns_lambda_523efaab_operator_call

// @f4 0x141ad5120
namespace ns_lambda_9a9c7dad_operator_call {
// src: reasoned layout: a float at +0xa4
struct Sound {
    char unk00[0xa4];
    float volume;  // a4
};

void BSGameSound_SetVolume(void* sound, float value);

// src: reasoned; reapplies the sound +0xa4 value through BSGameSound_SetVolume; returns 1 (a visitor, third argument). Name unknown.
int lambda_9a9c7dad_operator_call(void* unused0, void* unused1, Sound* sound)
{
    BSGameSound_SetVolume(sound, sound->volume);
    return 1;
}
}   // namespace ns_lambda_9a9c7dad_operator_call

// @f4 0x141ad5150
namespace ns_lambda_9a9c7dad_helper_func_cdecl {
// src: reasoned layout: a float at +0xa4
struct Sound {
    char unk00[0xa4];
    float volume;  // a4
};

void BSGameSound_SetVolume(void* sound, float value);

// src: reasoned; reapplies the sound +0xa4 value through BSGameSound_SetVolume; returns 1 (a second visitor). Name unknown.
int lambda_9a9c7dad_helper_func_cdecl(void* unused, Sound* sound)
{
    BSGameSound_SetVolume(sound, sound->volume);
    return 1;
}
}   // namespace ns_lambda_9a9c7dad_helper_func_cdecl

// @f4 0x141ad51b0
namespace ns_lambda_12d2e65b_operator_call {
struct Entry { char pad[0x38]; uint32_t value; };
struct Inner { void* p; };
struct Context { Inner* inner; };
struct List { char data[8]; };
struct Obj { char data[8]; };

bool BSGameSound_IsInCategory(Obj* obj, Inner* inner, int flags);
Entry* BSAudioManager_GetFreeMessage(List* list, void* key);
int BSAudioManager_ProcessMessage(List* list, Entry* entry);
void BSAudioManager_FreeMessage(List* list, Entry* entry);

struct Owner {
    Inner** context;    // 0x00
    List* list;           // 0x08
    void** key;         // 0x10

    int lambda_12d2e65b_operator_call(uint32_t value, Obj* obj);
};

int Owner::lambda_12d2e65b_operator_call(uint32_t value, Obj* obj)
{
    if (BSGameSound_IsInCategory(obj, *context, 0))
    {
        Entry* entry = BSAudioManager_GetFreeMessage(list, *key);
        entry->value = value;
        if (BSAudioManager_ProcessMessage(list, entry) != 1)
            BSAudioManager_FreeMessage(list, entry);
    }
    return 1;
}
}   // namespace ns_lambda_12d2e65b_operator_call

// @f4 0x141ad5280
namespace ns_GetSkipsOPMOverride {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual bool Check() = 0;  // vtable +0x70
};

// An object with an optional part at +0x70.  src: reasoned name
struct Owner {
    char unknown000[0x70];
    Part* part;

    bool GetSkipsOPMOverride() const;
};

// True when there is a part and it says yes.
bool Owner::GetSkipsOPMOverride() const
{
    return part && part->Check();
}
}   // namespace ns_GetSkipsOPMOverride

// @f4 0x141ad52d0
namespace ns_lambda_5d82e822_operator_call {
struct Item
{
    char pad00[0x94];
    uint32_t flags;                 // 0x94
};

struct Entry
{
    uint32_t key;                   // 0x00
    char pad04[4];
    Item* value;          // 0x08
    Entry* next;          // 0x10: null when the slot is empty
};

struct Owner
{
    char pad00[0x34];
    uint32_t capacity;              // 0x34
    char pad38[8];
    Entry* sentinel;      // 0x40
    char pad48[8];
    Entry* entries;       // 0x50
};

struct Source
{
    void* id;
};

struct Handler
{
    Source* source;       // 0x00
    Owner* owner;         // 0x08
    uint32_t* mask;                 // 0x10

    int lambda_5d82e822_operator_call(uint32_t id, void** sender);
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed) throw();
bool BSAudioManager_SyncedPlaybackManager_HandleStop(void* list, Item* item) throw();
void BSGameSound_Stop(Item* item, uint32_t arg) throw();

static Entry* FindEntry(Owner* table, uint32_t hash, uint32_t id)
{
    Entry* result = 0;
    Entry* entries = table->entries;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == id)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

int Handler::lambda_5d82e822_operator_call(uint32_t id, void** sender)
{
    if (*sender == source->id)
    {
        Owner* table = owner;
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
        Entry* found = FindEntry(table, hash, id);
        if (found)
        {
            Item* item = found->value;
            if (item)
            {
                uint32_t m = *mask;
                if (m == 0 || (item->flags & m))
                {
                    if (!BSAudioManager_SyncedPlaybackManager_HandleStop((char*)owner + 0x178, item))
                        BSGameSound_Stop(item, 0);
                }
                uint32_t flags = item->flags;
                if (flags & 0x3000)
                    item->flags = flags | 0x10;
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_5d82e822_operator_call

// @f4 0x141ad54d0
namespace ns_lambda_5c0da078_operator_call {
struct IdArray {
    int32_t unk00;
    uint32_t unk04;
    uint32_t* unk08;
    uint32_t count;
};

struct IdSearchContext {
    IdArray** target;
    uint32_t id;
};

uint32_t lambda_5c0da078_operator_call(IdSearchContext* __restrict context, IdArray* array)
{
    uint32_t ret_p2;
    union { uint32_t found; unsigned char pad_1[4]; }; found = UINT32_MAX;
    uint32_t count = (&array->count)[0];

    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index) {
        uint32_t* items = ((&array->unk00)[0] & 0x80000000u)
            ? reinterpret_cast<uint32_t*>(&array->unk08)
            : (&array->unk08)[0];
        if (items[index] == context->id)
            found = index;
    }

    if (found == UINT32_MAX)
        { ret_p2 = 1; goto exit_p2; }

    IdArray** slot = context->target;
    found = 0;
    *slot = array;
    ret_p2 = found;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_lambda_5c0da078_operator_call

// @f4 0x141ad5560
namespace ns_lambda_1b7da973_operator_call {
// src: RTTI
class BSGameSound
{
public:
    bool QFlag(uint32_t auiBit) const { return ((uiStateFlags >> auiBit) & 1) != 0; }
    char pad00[0x90];
    uint32_t uiSoundID;
    char pad94[4];
    uint32_t uiStateFlags;
};

// src: PC_PDB_2019 BSAudioManager
class BSAudioManager
{
public:
    // src: PC_PDB_2019 BSAudioManager::SyncedPlaybackManager
    class SyncedPlaybackManager
    {
    private:
        // src: PC_PDB_2019 0x141ac8ba0
        BSGameSound* GetSoundForID(uint32_t auiSoundID);
        friend struct Lambda;
        friend bool lambda_1b7da973_operator_call(struct Lambda*, uint32_t, void*);
    };
};

struct Lambda
{
    const uint32_t* puiSkipID;
    BSAudioManager::SyncedPlaybackManager* pManager;
    uint32_t* puiResult;
};

// src: PC_PDB_2019 0x141ad5560
bool lambda_1b7da973_operator_call(Lambda* apThis, uint32_t auiSoundID, void*)
{
    bool bResult = false;
    if (auiSoundID != *apThis->puiSkipID)
    {
        BSGameSound* pSound = apThis->pManager->GetSoundForID(auiSoundID);
        if (pSound->QFlag(7))
        {
            *apThis->puiResult = pSound->uiSoundID;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_lambda_1b7da973_operator_call

// @f4 0x141ad55f0
namespace ns_BSCRC32_CRC_BSISoundCategory_BSISoundCategory_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSISoundCategory_BSISoundCategory_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSISoundCategory_BSISoundCategory_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BSISoundCategory_BSISoundCategory_u_int

// @f4 0x141ad5610
namespace ns_BSCRC32_CRC_BSISoundCategory_BSISoundCategory_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSISoundCategory_BSISoundCategory_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_BSISoundCategory_BSISoundCategory_u_int_BSIntToType_8

// @f4 0x141ad5630
namespace ns_BSCRC32_CRC_BSISoundOutputModel_BSISoundOutputModel_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSISoundOutputModel_BSISoundOutputModel_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSISoundOutputModel_BSISoundOutputModel_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BSISoundOutputModel_BSISoundOutputModel_u_int

// @f4 0x141ad5650
namespace ns_BSCRC32_CRC_BSISoundOutputModel_BSISoundOutputModel_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSISoundOutputModel_BSISoundOutputModel_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_BSISoundOutputModel_BSISoundOutputModel_u_int_BSIntToType_8

// @f4 0x141ad5670
namespace ns_BSCRC32_CRC_NiAVObject_NiAVObject_u_int_BSAudioManager {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_NiAVObject_NiAVObject_u_int_BSAudioManager: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_NiAVObject_NiAVObject_u_int_BSAudioManager(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_NiAVObject_NiAVObject_u_int_BSAudioManager

// @f4 0x141ad5690
namespace ns_BSCRC32_CRC_NiAVObject_NiAVObject_u_int_BSIntToType_8_BSAudioManager {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_NiAVObject_NiAVObject_u_int_BSIntToType_8_BSAudioManager(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_NiAVObject_NiAVObject_u_int_BSIntToType_8_BSAudioManager

// @f4 0x141ad56b0
namespace ns_BSCRC32_CRC_BSISoundCategoryUtils_FadeType_BSISoundCategoryUtils_FadeType_u_int {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC_BSISoundCategoryUtils_FadeType_BSISoundCategoryUtils_FadeType_u_int(const uint32_t* id, int flags)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, *id, flags);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_BSISoundCategoryUtils_FadeType_BSISoundCategoryUtils_FadeType_u_int

// @f4 0x141ad56d0
namespace ns_BSCRC32_CRC_BSISoundCategoryUtils_FadeType_BSISoundCategoryUtils_FadeType_u_int_BSIntToType_4 {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_BSISoundCategoryUtils_FadeType_BSISoundCategoryUtils_FadeType_u_int_BSIntToType_4(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace ns_BSCRC32_CRC_BSISoundCategoryUtils_FadeType_BSISoundCategoryUtils_FadeType_u_int_BSIntToType_4

// @f4 0x141ad56f0
namespace ns_ClearArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_ForEach_BSContainer_ArrayElementDeleter_BSTSmallArray_u_int_2(RecordArray* array, DestroyFunctor* functor);

void ClearArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator(RecordArray* array, bool freeMemory)
{
    DestroyFunctor functor;
    BSTArray_ForEach_BSContainer_ArrayElementDeleter_BSTSmallArray_u_int_2(array, &functor);
    if (array->heap.data) {
        if (freeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_ClearArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator

// @f4 0x141ad5760
namespace ns_BSTBTreePolicy_ClearEachImpl_BSAudioManager {
extern void BSTBTreePolicy_ClearNode_BSAudioManager(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BSAudioManager(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BSAudioManager(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSAudioManager

// @f4 0x141ad5830
namespace ns_BSTBTreePolicy_ClearNode_BSAudioManager {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_BSAudioManager(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_BSAudioManager(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_BSAudioManager(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSAudioManager

// @f4 0x141ad5960
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager

// @f4 0x141ad5a30
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_2 {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_2

// @f4 0x141ad5b00
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_3 {
struct HandleMapEntry
{
    uint32_t key;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t growthLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    HandleMapEntry* chainEnd;
};

struct RemovalOutput
{
    void** destination;

    void Store(void* value) const { *destination = value; }
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_3(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t& key, const RemovalOutput& output)
{
    bool removed = false;
    if (entries)
    {
        HandleMapEntry* entry = entries + ((map->capacity - 1) & hash);
        if (entry->next)
        {
            HandleMapEntry* previous = 0;
            do
            {
                if (entry->key == key)
                {
                    removed = true;
                    output.Store(entry->value);
                    HandleMapEntry* next = entry->next;
                    if (next == map->chainEnd)
                    {
                        if (previous)
                        {
                            previous->next = map->chainEnd;
                        }
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++map->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_3

// @f4 0x141ad5bd0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_4 {
extern "C" {
    void __fastcall SyncedSeekInfo_scalar_deleting_dtor(void* p, uint32_t flags);
}

struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;

    __forceinline void operator=(const SmartPtr& o) {
        RefObj* np = o.ptr;
        RefObj* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    SyncedSeekInfo_scalar_deleting_dtor(op, 1);
                }
            }
        }
    }
};

struct RmEntry {
    uint32_t key;
    uint32_t pad04;
    SmartPtr val;
    RmEntry* next;

    __forceinline void DestroyEntry() {
        RefObj* p = val.ptr;
        next = 0;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                SyncedSeekInfo_scalar_deleting_dtor(p, 1);
            }
        }
    }
};

struct OutFunctor {
    SmartPtr* outVal;
};

struct RmTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry* sentinel;

    // Removes a matching key from the scatter table, extracts its ref-counted pointer, and releases the entry.
    // src: PC_PDB_2019 0x141ad5bd0
    bool ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint32_t& key, OutFunctor& out);
};

bool RmTable::ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint32_t& key, OutFunctor& out) {
    bool removed = false;
    if (entries) {
        RmEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            RmEntry* prev = 0;
            do {
                if (cur->key == k) {
                    *out.outVal = cur->val;
                    RmEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->DestroyEntry();
                    } else {
                        cur->DestroyEntry();
                        memcpy_s(cur, sizeof(RmEntry), next, sizeof(RmEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_4

// @f4 0x141ad5d30
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_5 {
extern "C" {
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void __fastcall BSTScatterTableKernel_DestructEntry_BSAudioManager_2(void* entry);
}

struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;

    __forceinline void operator=(const SmartPtr& o) {
        RefObj* np = o.ptr;
        RefObj* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, op, false);
                }
            }
        }
    }
};

struct RmEntry {
    uint32_t key;
    uint32_t pad04;
    SmartPtr val;
    RmEntry* next;
};

struct OutFunctor {
    SmartPtr* outVal;
};

struct RmTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry* sentinel;

    // Removes a matching key from the scatter table, extracts its ref-counted value, and frees the entry.
    // src: PC_PDB_2019 0x141ad5d30
    bool ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint32_t& key, OutFunctor& out);
};

bool RmTable::ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint32_t& key, OutFunctor& out) {
    bool removed = false;
    if (entries) {
        RmEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            RmEntry* prev = 0;
            do {
                if (cur->key == k) {
                    *out.outVal = cur->val;
                    RmEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        BSTScatterTableKernel_DestructEntry_BSAudioManager_2(cur);
                    } else {
                        BSTScatterTableKernel_DestructEntry_BSAudioManager_2(cur);
                        memcpy_s(cur, sizeof(RmEntry), next, sizeof(RmEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_5

// @f4 0x141ad5e80
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_6 {
struct RefObj {
    virtual ~RefObj();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    RefObj* ptr;

    __forceinline ~NiPtr() {
        RefObj* p = ptr;
        if (p) {
            long c = _InterlockedDecrement(&p->refCount);
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

    __forceinline NiPtr& operator=(const NiPtr& o) {
        RefObj* old = ptr;
        RefObj* np = o.ptr;
        if (old != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old) {
                long c = _InterlockedDecrement(&old->refCount);
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
};

struct ScatterEntry {
    uint32_t key;
    NiPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ExtractFunctor {
    NiPtr* outValue;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, ExtractFunctor* pred);
};

// src: PC_PDB_2019 0x141ad5e80
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, ExtractFunctor* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_6

// @f4 0x141ad5fd0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_7 {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_7

// @f4 0x141ad60a0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_8 {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value[2];
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_8

// @f4 0x141ad6160
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_9 {
extern "C" {
    void SyncedSeekInfo_scalar_deleting_dtor(void* p, int flag);
}

struct Entry {
    uint32_t key;
    uint32_t pad04;
    void* val;
    Entry* next;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    Entry* sentinel;
    bool ConditionalRemoveAt(Entry* entries, uint32_t hash, const uint32_t& key, void* matchFn);
};

// Removes the first entry matching key from the bucket list and releases its ref-counted value.
// src: PC_PDB_2019 0x141ad6160
bool Table::ConditionalRemoveAt(Entry* entries, uint32_t hash, const uint32_t& key, void* matchFn) {
    (void)matchFn;
    bool removed = false;
    if (entries) {
        uint32_t mask = capacity - 1;
        Entry* cur = &entries[hash & mask];
        if (cur->next) {
            uint32_t k = key;
            Entry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    Entry* next = cur->next;
                    Entry* sentinel_val = sentinel;
                    if (next == sentinel_val) {
                        if (prev) {
                            prev->next = sentinel_val;
                        }
                        cur->next = 0;
                        void* val = cur->val;
                        if (val) {
                            long* ref = reinterpret_cast<long*>(val);
                            if (_InterlockedDecrement(ref) == 0) {
                                SyncedSeekInfo_scalar_deleting_dtor(val, 1);
                            }
                        }
                    } else {
                        cur->next = 0;
                        void* val = cur->val;
                        if (val) {
                            long* ref = reinterpret_cast<long*>(val);
                            if (_InterlockedDecrement(ref) == 0) {
                                SyncedSeekInfo_scalar_deleting_dtor(val, 1);
                            }
                        }
                        memcpy_s(cur, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_9

// @f4 0x141ad6280
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_10 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_10

// @f4 0x141ad6350
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_11 {
struct ScatterTableEntry
{
    uint64_t key;
    uint64_t value[2];
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_11

// @f4 0x141ad6410
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_003f823b {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

struct CategoryFadeDesc
{
    long refCount;
};

struct CategoryFadePtr
{
    CategoryFadeDesc* ptr;

    explicit CategoryFadePtr(CategoryFadeDesc* p) : ptr(p)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    CategoryFadePtr(const CategoryFadePtr& other) : ptr(other.ptr)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    void Release()
    {
        CategoryFadeDesc* old = ptr;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                MemoryManager::Instance().Deallocate(old, false);
            }
        }
    }
};

struct FadeTableEntry
{
    uint32_t key;
    CategoryFadePtr value;
    FadeTableEntry* next;

    FadeTableEntry& BSTScatterTableEntry_operator_assign_BSAudioManager(const FadeTableEntry& other);
};

struct ConditionalRemoveFunctor
{
    uint32_t lambda_003f823b_operator_call(uint32_t key, const CategoryFadePtr& value, bool& shouldDelete) const;
};

struct FadeScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    FadeTableEntry* sentinel;
    uint64_t pad18;
    FadeTableEntry* entries;

    struct Iterator
    {
        FadeTableEntry* current;
        FadeTableEntry* end;

        Iterator() : current(0), end(0) {}

        void SkipEmpty()
        {
            bool occupied = false;
            while (!occupied && current < end)
            {
                if (current->next)
                    occupied = true;
                else
                    ++current;
            }
        }
    };

    Iterator Begin()
    {
        Iterator it;
        if (entries)
        {
            it.current = entries;
            it.end = entries + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    FadeTableEntry* EndPtr() const
    {
        return entries ? entries + capacity : 0;
    }

    void BSTScatterTableBase_ConditionalRemoveImpl_lambda_003f823b(const ConditionalRemoveFunctor& aFunctor);
};

// src: PC_PDB_2019 0x141ad6410 (the by-reference functor sibling of 0x141ad6bc0)
void FadeScatterTable::BSTScatterTableBase_ConditionalRemoveImpl_lambda_003f823b(const ConditionalRemoveFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    FadeTableEntry* tableEnd = initial.end;
    FadeTableEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        FadeTableEntry* const& currentEntry = curr.current;
        uint32_t key = currentEntry->key;
        const CategoryFadePtr& value = currentEntry->value;
        bool bshouldDelete = false;
        result = aFunctor.lambda_003f823b_operator_call(key, value, bshouldDelete);
        if (bshouldDelete)
        {
            FadeTableEntry* entry = curr.current;
            FadeTableEntry* next = entry->next;
            if (next)
            {
                FadeTableEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    FadeTableEntry* bucket = entries + (hash & (capacity - 1));
                    if (bucket != entry)
                    {
                        while (bucket->next != entry)
                        {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toClear = entry;
                    ++entry;
                }
                else
                {
                    entry->BSTScatterTableEntry_operator_assign_BSAudioManager(*next);
                    if (next < entry)
                    {
                        ++entry;
                    }
                    toClear = next;
                }
                toClear->next = 0;
                toClear->value.Release();
                ++freeCount;
            }
            bool occupied = false;
            while (!occupied && entry < tableEnd)
            {
                if (entry->next)
                    occupied = true;
                else
                    ++entry;
            }
            curr.current = entry;
        }
        else
        {
            FadeTableEntry* entry = curr.current;
            do
            {
                ++entry;
            } while (entry < tableEnd && !entry->next);
            curr.current = entry;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_003f823b

// @f4 0x141ad65d0
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_037b8cc2 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& outHash, uint32_t key, uint32_t seed);
}

struct NiPointer {
    NiRefObject* m_pObject;

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs) {
        NiRefObject* pOld = m_pObject;
        NiRefObject* pNew = rhs.m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
};

extern "C" {
uint32_t __fastcall lambda_037b8cc2_operator_call(void* visitor, uint32_t key, NiPointer* val, bool* outErase);
}

struct ScatterEntry {
    uint32_t key;
    uint32_t pad04;
    NiPointer val;
    ScatterEntry* next;
};

struct ScatterTable {
    struct iterator {
        ScatterEntry* cur;
        ScatterEntry* end;
    };

    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;
    uint64_t pad18;
    ScatterEntry* entries;

    void VisitAndPrune(void* visitor);
};

struct ScatterEraser {
    ScatterTable::iterator* pIt;

    void EraseAndAdvance(ScatterTable* tbl, ScatterEntry* end) {
        ScatterEntry* next = pIt->cur->next;
        ScatterEntry* ret = pIt->cur;
        if (next) {
            if (next == tbl->sentinel) {
                uint32_t h;
                BSCRC32::GenerateCRC(h, pIt->cur->key, 0);
                ScatterEntry* bucket = &tbl->entries[h & (tbl->capacity - 1)];
                if (bucket != pIt->cur) {
                    while (bucket->next != pIt->cur) {
                        bucket = bucket->next;
                    }
                    bucket->next = tbl->sentinel;
                }
                next = pIt->cur;
                ret = pIt->cur + 1;
            } else {
                pIt->cur->key = next->key;
                pIt->cur->val = next->val;
                pIt->cur->next = next->next;
                if (next < pIt->cur) {
                    ret = pIt->cur + 1;
                }
            }
            NiRefObject* pVal = next->val.m_pObject;
            next->next = 0;
            if (pVal) {
                pVal->DecRefCount();
            }
            ++tbl->freeCount;
        }
        ScatterEntry* c = ret;
        bool go = true;
        while (go) {
            if (c >= end || c->next) {
                go = false;
            } else {
                ++c;
            }
        }
        pIt->cur = c;
    }
};

// src: reasoned (BSTScatterTable visit-and-prune loop over NiRefObject entries)
void ScatterTable::VisitAndPrune(void* visitor) {
    ScatterEntry* c = 0;
    ScatterEntry* end = 0;
    if (entries) {
        c = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (c >= end || c->next) {
                go = false;
            } else {
                ++c;
            }
        }
    }
    iterator it;
    it.cur = c;
    ScatterEntry* end2 = entries ? entries + capacity : 0;
    uint32_t st = 1;
    while (it.cur != end2) {
        if (st != 1) {
            break;
        }
        uint32_t k = it.cur->key;
        NiPointer* pVal = &it.cur->val;
        bool doErase = false;
        st = lambda_037b8cc2_operator_call(visitor, k, pVal, &doErase);
        if (doErase) {
            ScatterEraser eraser = { &it };
            eraser.EraseAndAdvance(this, end);
        } else {
            ScatterEntry* c2 = it.cur;
            do {
                ++c2;
            } while (c2 < end && !c2->next);
            it.cur = c2;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_037b8cc2

// @f4 0x141ad67d0
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_1c3be51a {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

class MemoryManager
{
public:
    void Deallocate(void* ptr, bool aligned);

    static void Free(void* ptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(ptr, false);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

struct CategoryFadeDesc
{
    long refCount;
};

struct CategoryFadePtr
{
    CategoryFadeDesc* ptr;

    explicit CategoryFadePtr(CategoryFadeDesc* p) : ptr(p)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    CategoryFadePtr(const CategoryFadePtr& other) : ptr(other.ptr)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    void Release()
    {
        CategoryFadeDesc* old = ptr;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                MemoryManager::Free(old);
            }
        }
    }
};

struct FadeTableEntry
{
    uint32_t key;
    CategoryFadePtr value;
    FadeTableEntry* next;

    FadeTableEntry& BSTScatterTableEntry_operator_assign_BSAudioManager_2(const FadeTableEntry& other);
};

struct ConditionalRemoveFunctor
{
    uint32_t lambda_1c3be51a_operator_call(uint32_t key, CategoryFadePtr value, bool& shouldDelete) const;
};

struct FadeScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    FadeTableEntry* sentinel;
    uint64_t pad18;
    FadeTableEntry* entries;

    struct Iterator
    {
        FadeTableEntry* current;
        FadeTableEntry* end;

        Iterator() : current(0), end(0) {}

        void SkipEmpty()
        {
            bool occupied = false;
            while (!occupied && current < end)
            {
                if (current->next)
                    occupied = true;
                else
                    ++current;
            }
        }
    };

    Iterator Begin()
    {
        Iterator it;
        if (entries)
        {
            it.current = entries;
            it.end = entries + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    FadeTableEntry* EndPtr() const
    {
        return entries ? entries + capacity : 0;
    }

    void BSTScatterTableBase_ConditionalRemoveImpl_lambda_1c3be51a(const ConditionalRemoveFunctor& aFunctor);
};

void FadeScatterTable::BSTScatterTableBase_ConditionalRemoveImpl_lambda_1c3be51a(const ConditionalRemoveFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    FadeTableEntry* tableEnd = initial.end;
    FadeTableEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        FadeTableEntry* const& currentEntry = curr.current;
        CategoryFadeDesc* fadeDesc = currentEntry->value.ptr;
        bool bshouldDelete = false;
        result = aFunctor.lambda_1c3be51a_operator_call(currentEntry->key, CategoryFadePtr(fadeDesc), bshouldDelete);
        if (bshouldDelete)
        {
            FadeTableEntry* entry = curr.current;
            FadeTableEntry* next = entry->next;
            if (next)
            {
                FadeTableEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    FadeTableEntry* bucket = entries + (hash & (capacity - 1));
                    if (bucket != entry)
                    {
                        while (bucket->next != entry)
                        {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toClear = entry;
                    ++entry;
                }
                else
                {
                    entry->BSTScatterTableEntry_operator_assign_BSAudioManager_2(*next);
                    if (next < entry)
                    {
                        ++entry;
                    }
                    toClear = next;
                }
                toClear->next = 0;
                toClear->value.Release();
                ++freeCount;
            }
            bool occupied = false;
            while (!occupied && entry < tableEnd)
            {
                if (entry->next)
                    occupied = true;
                else
                    ++entry;
            }
            curr.current = entry;
        }
        else
        {
            FadeTableEntry* entry = curr.current;
            do
            {
                ++entry;
            } while (entry < tableEnd && !entry->next);
            curr.current = entry;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_1c3be51a

// @f4 0x141ad69a0
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_3aa5bda0 {
struct BSISoundCategory;
struct Entry {
  BSISoundCategory *key;
  struct CategoryFadeEntry *value;
  Entry *next;
};
struct MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, unsigned __int64, unsigned);
extern void *BSTSmartPointer_operator_assign_BSAudioManager_3(void *, void *);
extern void BSTScatterTableBase_KillTable_BSAudioManager_5(void *, void (*)(void *, void *), bool);
extern void BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5(void *, void *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(char *, void *, bool);
struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
struct CategoryFadeEntry {
  long references;
  long pad[3];
  InnerTable table;
};
struct InnerFunctor {
  void *a;
  BSISoundCategory *const *key;
  const unsigned __int64 *b;
  void *c;
};
extern void BSTScatterTableBase_ConditionalRemoveImpl_lambda_0d8edc28(void *, const InnerFunctor &);
struct RemoveKey {
  void *a;
  unsigned __int64 b;
  void *c;
  bool operator()(BSISoundCategory *const &k0,
                  CategoryFadeEntry *const &value) const {
    BSISoundCategory *key = k0;
    if (!value)
      return true;
    InnerFunctor f = {a, &key, &b, c};
    BSTScatterTableBase_ConditionalRemoveImpl_lambda_0d8edc28(&value->table, f);
    return value->table.empty();
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct BSTScatterTableDefaultKVStorage;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class EntryType> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Alloc,
          unsigned Alignment>
struct BSTScatterTableTraits;
typedef BSTSmartPointer<CategoryFadeEntry, BSTSmartPointerIntrusiveRefCount>
    EntryPtr;
typedef BSTScatterTableEntry<BSISoundCategory *, EntryPtr,
                             BSTScatterTableDefaultKVStorage>
    TableEntry;
typedef BSTScatterTableTraits<BSISoundCategory *, EntryPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSISoundCategory *>,
                              BSTScatterTableHeapAllocator<TableEntry>, 8>
    TableTraits;
template <class Traits> class BSTScatterTableBase {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  template <class Predicate>
  void ConditionalRemoveImpl(const Predicate &aFunctor);
};
template <>
template <>
// src: PC_PDB_2019 0x141ad69a0
void BSTScatterTableBase<TableTraits>::ConditionalRemoveImpl(
    const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (pTable) {
    bound = pTable + capacity;
    first = Seek(pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = pTable ? pTable + capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      Entry *next = curr->next;
      if (next) {
        Entry *removed;
        if (next == sentinel) {
          unsigned hash;
          BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<unsigned __int64>(curr->key), 0);
          Entry *chain = pTable + (hash & (capacity - 1));
          if (chain != curr) {
            while (chain->next != curr)
              chain = chain->next;
            chain->next = sentinel;
          }
          removed = curr;
        } else {
          curr->key = next->key;
          BSTSmartPointer_operator_assign_BSAudioManager_3(&curr->value, &next->value);
          curr->next = next->next;
          removed = next;
          if (next >= curr)
            goto clearEntry;
        }
        ++following;
      clearEntry:
        removed->next = 0;
        CategoryFadeEntry *entry = removed->value;
        if (entry) {
          if (!_InterlockedDecrement(&entry->references)) {
            BSTScatterTableBase_KillTable_BSAudioManager_5(&entry->table, BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5, true);
            if (MemoryManager_Instance_uiinitFence != 2)
              MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entry, false);
          }
        }
        ++freeCount;
      }
      following = Seek(following, limit);
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_3aa5bda0

// @f4 0x141ad6bc0
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_0d8edc28 {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

class MemoryManager
{
public:
    void Deallocate(void* ptr, bool aligned);

    static void Free(void* ptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(ptr, false);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

struct CategoryFadeDesc
{
    long refCount;
};

struct CategoryFadePtr
{
    CategoryFadeDesc* ptr;

    explicit CategoryFadePtr(CategoryFadeDesc* p) : ptr(p)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    CategoryFadePtr(const CategoryFadePtr& other) : ptr(other.ptr)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    void Release()
    {
        CategoryFadeDesc* old = ptr;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                MemoryManager::Free(old);
            }
        }
    }
};

struct FadeTableEntry
{
    uint32_t key;
    CategoryFadePtr value;
    FadeTableEntry* next;

    FadeTableEntry& BSTScatterTableEntry_operator_assign_BSAudioManager_5(const FadeTableEntry& other);
};

struct ConditionalRemoveFunctor
{
    uint32_t lambda_0d8edc28_operator_call(uint32_t key, CategoryFadePtr value, bool& shouldDelete) const;
};

struct FadeScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    FadeTableEntry* sentinel;
    uint64_t pad18;
    FadeTableEntry* entries;

    struct Iterator
    {
        FadeTableEntry* current;
        FadeTableEntry* end;

        Iterator() : current(0), end(0) {}

        void SkipEmpty()
        {
            bool occupied = false;
            while (!occupied && current < end)
            {
                if (current->next)
                    occupied = true;
                else
                    ++current;
            }
        }
    };

    Iterator Begin()
    {
        Iterator it;
        if (entries)
        {
            it.current = entries;
            it.end = entries + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    FadeTableEntry* EndPtr() const
    {
        return entries ? entries + capacity : 0;
    }

    void BSTScatterTableBase_ConditionalRemoveImpl_lambda_0d8edc28(const ConditionalRemoveFunctor& aFunctor);
};

void FadeScatterTable::BSTScatterTableBase_ConditionalRemoveImpl_lambda_0d8edc28(const ConditionalRemoveFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    FadeTableEntry* tableEnd = initial.end;
    FadeTableEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        FadeTableEntry* const& currentEntry = curr.current;
        CategoryFadeDesc* fadeDesc = currentEntry->value.ptr;
        bool bshouldDelete = false;
        result = aFunctor.lambda_0d8edc28_operator_call(currentEntry->key, CategoryFadePtr(fadeDesc), bshouldDelete);
        if (bshouldDelete)
        {
            FadeTableEntry* entry = curr.current;
            FadeTableEntry* next = entry->next;
            if (next)
            {
                FadeTableEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    FadeTableEntry* bucket = entries + (hash & (capacity - 1));
                    if (bucket != entry)
                    {
                        while (bucket->next != entry)
                        {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toClear = entry;
                    ++entry;
                }
                else
                {
                    entry->BSTScatterTableEntry_operator_assign_BSAudioManager_5(*next);
                    if (next < entry)
                    {
                        ++entry;
                    }
                    toClear = next;
                }
                toClear->next = 0;
                toClear->value.Release();
                ++freeCount;
            }
            bool occupied = false;
            while (!occupied && entry < tableEnd)
            {
                if (entry->next)
                    occupied = true;
                else
                    ++entry;
            }
            curr.current = entry;
        }
        else
        {
            FadeTableEntry* entry = curr.current;
            do
            {
                ++entry;
            } while (entry < tableEnd && !entry->next);
            curr.current = entry;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_0d8edc28

// @f4 0x141ad6e60
namespace ns_Find_unsigned_int_lambda_1b7da973_BSTSmallArrayHeapAllocator_8_int {
struct IdArray {
    uint32_t flags;
    uint32_t pad04;
    union {
        uint32_t* heapData;
        uint32_t inlineData[2];
    };
    uint32_t count;
};

struct IdQuery {
    const uint32_t* currentId;
    void* lookupTable;
    uint32_t* outValue;
};

struct LookupEntry {
    uint32_t pad00[0x24];
    uint32_t value;
    uint32_t unknown94;
    uint32_t flags98;
};

LookupEntry* BSAudioManager_SyncedPlaybackManager_GetSoundForID(void* table, uint32_t id);

uint32_t Find_unsigned_int_lambda_1b7da973_BSTSmallArrayHeapAllocator_8_int(IdArray* ids, uint32_t, uint32_t start, IdQuery* query)
{
    const uint32_t count = ids->count;
    int32_t found = -1;
    for (uint32_t i = start; i < count && found == -1; ++i) {
        const uint32_t* data = (ids->flags & 0x80000000u) ? ids->inlineData : ids->heapData;
        uint32_t id = data[i];
        if (id != *query->currentId) {
            LookupEntry* entry = BSAudioManager_SyncedPlaybackManager_GetSoundForID(query->lookupTable, id);
            if ((bool)((entry->flags98 >> 7) & 1u)) {
                *query->outValue = entry->value;
                found = i;
            }
        }
    }
    return found;
}
}   // namespace ns_Find_unsigned_int_lambda_1b7da973_BSTSmallArrayHeapAllocator_8_int

// @f4 0x141ad6f00
namespace ns_Find_BSAudioManager {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSAudioManager(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSAudioManager

// @f4 0x141ad6f50
namespace ns_Find_BSAudioManager_2 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSAudioManager_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSAudioManager_2

// @f4 0x141ad6fa0
namespace ns_Find_BSAudioManager_3 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSAudioManager_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSAudioManager_3

// @f4 0x141ad6ff0
namespace ns_Find_BSAudioManager_4 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSAudioManager_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSAudioManager_4

// @f4 0x141ad7040
namespace ns_BSTArray_ForEach_BSContainer_ArrayElementDeleter_BSTSmallArray_u_int_2 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}

// BSTArrayBase::~BSTArrayBase (shared code, called by placeholder as BSTArray.h says)
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// src: PC_PDB_2019 (class and member names)
class BSTSmallArrayHeapAllocatorCore {
public:
    enum {
        kLocal = 0x80000000
    };

    void Deallocate();
    void* GetData() const { return (uiCapacity & kLocal) ? const_cast<void**>(&pHeapData) : pHeapData; }

    unsigned int uiCapacity;
    void* pHeapData;
};

// src: PC_PDB_2019 (class name)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (GetData()) {
            BSTSmallArrayHeapAllocatorCore::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }
};

// src: PC_PDB_2019 0x141ad7040
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSTSmallArray<unsigned int, 2>*, BSTArrayHeapAllocator>::ForEach(BSContainer::ArrayElementDeleter<BSTSmallArray<unsigned int, 2> >&);
}   // namespace ns_BSTArray_ForEach_BSContainer_ArrayElementDeleter_BSTSmallArray_u_int_2

// @f4 0x141ad7140
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_34468085 {
struct Manager;
struct Source;

struct Instance {
    uint8_t unk00[0x38];
    uint32_t id;
};

Instance* BSAudioManager_GetFreeMessage(Manager* manager, Source* source);
int BSAudioManager_ProcessMessage(Manager* manager, Instance* instance);
void BSAudioManager_FreeMessage(Manager* manager, Instance* instance);

struct BuildContext {
    Manager* manager;
    Source** source;
};

struct IdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t* begin() {
        uint32_t* first = 0;
        if (size) first = static_cast<uint32_t*>(data);
        return first;
    }
    uint32_t* end() {
        uint32_t* last = 0;
        if (size) last = static_cast<uint32_t*>(data) + size;
        return last;
    }
};

struct IdList {
    void* unk00;
    IdArray ids;

    int BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_34468085(BuildContext& context);
};

// Creates one instance per id and registers each that is not already handled.
int IdList::BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_34468085(BuildContext& context) {
    for (uint32_t id : ids) {
        Instance* instance = BSAudioManager_GetFreeMessage(context.manager, *context.source);
        instance->id = id;
        if (BSAudioManager_ProcessMessage(context.manager, instance) != 1) BSAudioManager_FreeMessage(context.manager, instance);
    }
    return 1;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_34468085

// @f4 0x141ad7260
namespace ns_BSTArray_ForEach_lambda_5c0da078 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// The heap or local block of a BSTSmallArray: the top bit of the first word says the local buffer is in use.
// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return bLocal ? static_cast<void*>(cLocal) : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// The buffer of an allocator, read inline.
inline void* QAllocatorBuffer(BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* QAllocatorBuffer(BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.QBuffer();
}

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(QAllocatorBuffer(*this))); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(QAllocatorBuffer(*this)) + size); }

    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QAllocatorBuffer(*this))[auiIndex]; }

    // The index of the first element equal to arItem, or -1.
    unsigned int GetItemIndex(const T& arItem)
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < GetSize() && uiIndex == (unsigned int)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>: N elements in the local buffer)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// The lambda in SyncedPlaybackManager::GetSyncFamily that finds the family holding a sound.
class lambda_5c0da07845efcd8ae3b243489e475e74
{
public:
    BSContainer::ForEachResult operator()(BSTSmallArray<unsigned int, 2>* apFamily) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apFamily->GetItemIndex(uiSoundID) != (unsigned int)-1)
        {
            rpFamily = apFamily;
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    BSTSmallArray<unsigned int, 2>*& rpFamily;
    unsigned int uiSoundID;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x141ad7260
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BSTSmallArray<unsigned int, 2>*>::ForEach<lambda_5c0da07845efcd8ae3b243489e475e74>(
    const lambda_5c0da07845efcd8ae3b243489e475e74& functor);
}   // namespace ns_BSTArray_ForEach_lambda_5c0da078

// @f4 0x141ad7350
namespace ns_BSTObjectArena_ForEach_lambda_67678690 {
typedef void (*Callback)(__int64, int, __int64, int);
extern __int64 imp_memcpy_s;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
void BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_dtor(__int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(__int64, int, int);

int BSTObjectArena_ForEach_lambda_67678690(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    unsigned int count;
    __int64 cursor;
    __int64 value;
    unsigned int value2;
    __int64 ptr2;
    __int64 value3;
    __int64 value4;
    unsigned int value5;
    __int64 ptr3;
    __int64 ptr4;
    __int64 value6;
    __int64 value7;
    __int64 ptr5;
    __int64 ptr6;
    __int64 ptr7;
    __int64 value8;
    __int64 value9;
    ptr = *(__int64*)((char*)obj + 8);
    count = *(int*)((char*)obj + 0x38);
    cursor = *(__int64*)((char*)obj + 0x30);
    value = ptr + 128;
    if (count != 0) {
        do {
            value2 = *(int*)cursor;
            ptr2 = *(__int64*)obj2;
            value3 = (__int64)&value4;
            value5 = value2;
            --count;
            ptr3 = ptr2 + 288;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(value3, value5, 0);
            ptr4 = *(__int64*)((char*)ptr3 + 0x20);
            if (ptr4 != 0) {
                value6 = ((unsigned int)*(int*)((char*)ptr3 + 4) - 1) & (__int64)(unsigned int)(int)value4;
                value7 = value6 + (value6 << 1);
                ptr5 = ptr4 + (value7 << 3);
                if (*(__int64*)((char*)ptr4 + value7 * 8 + 16) != 0) {
                    ptr6 = 0;
                    again:
                    if (*(int*)ptr5 != (int)value2) {
                        ptr6 = ptr5;
                        ptr5 = *(__int64*)((char*)ptr5 + 0x10);
                        if (ptr5 != *(__int64*)((char*)ptr3 + 0x10)) goto again;
                        goto done;
                    }
                    ptr7 = *(__int64*)((char*)ptr5 + 0x10);
                    value8 = *(__int64*)((char*)ptr3 + 0x10);
                    value9 = *(__int64*)((char*)ptr5 + 8);
                    if (ptr7 == value8) {
                        if (ptr6 != 0) {
                            *(__int64*)((char*)ptr6 + 0x10) = value8;
                        }
                        *(__int64*)((char*)ptr5 + 0x10) = 0;
                    } else {
                        *(__int64*)((char*)ptr5 + 0x10) = 0;
                        ((Callback)imp_memcpy_s)(ptr5, 24, ptr7, 24);
                        *(__int64*)((char*)ptr7 + 0x10) = 0;
                    }
                    *(int*)((char*)ptr3 + 8) += 1;
                    if (value9 != 0) {
                        BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_dtor(value9);
                        if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, value9, 0);
                    }
                }
            }
            done:
            cursor += 4;
            if ((unsigned __int64)cursor >= (unsigned __int64)value) {
                ptr = *(__int64*)((char*)ptr + 0x80);
                if (ptr != 0) {
                    cursor = ptr;
                    value = ptr + 128;
                }
            }
        } while (count != 0);
    }
    return 1;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_67678690

// @f4 0x141ad74c0
namespace ns_BSTScrapSet_BSGameSound_ForEach_lambda_971cc72a {
extern "C" int BSTBTreePolicy_IterateNode_BSAudioManager(void* self, void* arg);
extern "C" void BSGameSound_SetVolume(void* self, float value);

struct Cls {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Sub {
    uint8_t unk00[0x30];
    void* unk30;
    uint8_t unk38[0x30];
    uint32_t unk68;
};

struct Inner {
    uint8_t unk00[0xa4];
    float unk_a4;
};

extern "C" void BSTScrapSet_BSGameSound_ForEach_lambda_971cc72a(Cls* self, void* arg)
{
    Sub* sub = reinterpret_cast<Sub*>(self->unk10);
    void* argHome = arg;
    if (sub == nullptr) {
        return;
    }
    uint32_t count = sub->unk68;
    if (count == 0) {
        return;
    }
    uint8_t* base = reinterpret_cast<uint8_t*>(sub);
    uint8_t* rbx = base + 0x30;
    ptrdiff_t delta = base - rbx;
    do {
        void* rcx = *reinterpret_cast<void**>(rbx);
        if (rcx != nullptr) {
            if (BSTBTreePolicy_IterateNode_BSAudioManager(rcx, &argHome) != 1) {
                return;
            }
        }
        Inner* inner = *reinterpret_cast<Inner**>(rbx + delta);
        BSGameSound_SetVolume(inner, inner->unk_a4);
        rbx += 8;
        --count;
    } while (count != 0);
    void* rcx = *reinterpret_cast<void**>(rbx);
    if (rcx != nullptr) {
        BSTBTreePolicy_IterateNode_BSAudioManager(rcx, &argHome);
    }
}
}   // namespace ns_BSTScrapSet_BSGameSound_ForEach_lambda_971cc72a

// @f4 0x141ad7570
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_f892e5bf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace BSContainer
{
    enum ForEachResult
    {
        Continue = 1
    };
}

class Visitor
{
public:
    BSContainer::ForEachResult lambda_f892e5bf_operator_call(uint32_t value) const;
};

class BSTArray
{
public:
    BSContainer::ForEachResult ForEach(const Visitor& functor);

    uint8_t unknown000[0x8];
    uint32_t* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

BSContainer::ForEachResult BSTArray::ForEach(const Visitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor.lambda_f892e5bf_operator_call(value);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_f892e5bf

// @f4 0x141ad7600
namespace ns_BSTScatterTableBase_ForEachImpl_SoundKiller {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1,
    };
}

// src: PC_PDB_2019 (BSGameSound: its state flags at 0x98)
class BSGameSound
{
public:
    void Stop(bool abImmediate);

    char cData00[0x98];
    unsigned int uiFlagsLow : 10;   // 0x98
    unsigned int bStopped : 1;
    unsigned int bPlaying : 1;
};

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize> struct BSTScatterTableTraits;

namespace
{
    // Stops every sound in the table at once and marks it stopped.
    // src: PC_PDB_2019 (anonymous SoundKiller)
    struct SoundKiller
    {
        BSContainer::ForEachResult operator()(const unsigned int& arKey, BSGameSound* apSound) const
        {
            apSound->Stop(true);
            apSound->bStopped = 1;
            apSound->bPlaying = 0;
            return BSContainer::kContinue;
        }
    };
}

// src: PC_PDB_2019 (BSTScatterTableBase: the capacity at 0x04, the entries at 0x20; entry = key, value, next)
template <class Traits>
class BSTScatterTableBase;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
class BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, MinSize> >
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            ++pEntry;
            while (!IsValid())
                ++pEntry;
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

protected:
    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;

    uint32_t uiPad00;
    uint32_t uiCapacity;    // 0x04
    char cTableData[0x18];
    Entry* pEntries;        // 0x20
};

// Calls the functor on every entry until it asks to stop.
// src: PC_PDB_2019 0x141ad7600
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
template <class Functor>
void BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, MinSize> >::ForEachImpl(const Functor& aFunctor) const
{
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        if (aFunctor(it->kKey, it->kValue) == BSContainer::kStop)
            break;
    }
}

template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage> >, 8> >::ForEachImpl<SoundKiller>(const SoundKiller& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_SoundKiller

// @f4 0x141ad76b0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_09be600c {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int lambda_09be600c_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_lambda_09be600c(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = lambda_09be600c_operator_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_09be600c

// @f4 0x141ad7750
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_12d2e65b {
class BSISoundCategory;

class BSGameSound {
public:
    bool IsInCategory(const BSISoundCategory* category, bool flag) const;
};

class BSSoundMessage {
public:
    uint8_t pad00[0x38];
    uint32_t soundID;
};

enum PROCESS_AUDIO_MESSAGE_RESULT {
    PROCESS_AUDIO_MESSAGE_HANDLED = 1
};

struct Table;
struct Visitor;

class BSAudioManager {
    friend struct Table;
protected:
    BSSoundMessage* GetFreeMessage(BSSoundMessage* msg);
    PROCESS_AUDIO_MESSAGE_RESULT ProcessMessage(BSSoundMessage* msg);
    void FreeMessage(BSSoundMessage* msg);
};

struct Entry {
    uint32_t soundID;
    BSGameSound* sound;
    Entry* next;
};

// Q14: Single-pointer aggregate wrappers preserve original callee-saved register priority {rbx, rdi, rsi, rbp, r14, r15}.
struct EntryCursor {
    Entry* ptr;
};

struct SoundMessageRef {
    BSSoundMessage* ptr;
};

struct Visitor {
    const BSISoundCategory** pCategory;
    BSAudioManager* pAudioMgr;
    BSSoundMessage** pMsg;
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Entry* End() const {
        return entries ? entries + cap : 0;
    }

    // Iterates occupied hash-table entries, checks sound category, and processes audio messages.
    // src: PC_PDB_2019 0x141ad7750
    void ForEachImpl(Visitor* vis) const;
};

void Table::ForEachImpl(Visitor* vis) const {
    EntryCursor cur = { 0 };
    EntryCursor scanEnd = { 0 };
    if (entries) {
        cur.ptr = entries;
        scanEnd.ptr = entries + cap;
        bool searching = true;
        while (searching) {
            if (cur.ptr >= scanEnd.ptr || cur.ptr->next) {
                searching = false;
            } else {
                ++cur.ptr;
            }
        }
    }
    Entry* end = End();
    while (cur.ptr != end) {
        BSGameSound* sound = cur.ptr->sound;
        uint32_t soundID = cur.ptr->soundID;
        if (sound->IsInCategory(*vis->pCategory, false)) {
            SoundMessageRef msg = { vis->pAudioMgr->GetFreeMessage(*vis->pMsg) };
            msg.ptr->soundID = soundID;
            PROCESS_AUDIO_MESSAGE_RESULT result = vis->pAudioMgr->ProcessMessage(msg.ptr);
            if (result != PROCESS_AUDIO_MESSAGE_HANDLED) {
                vis->pAudioMgr->FreeMessage(msg.ptr);
            }
        }
        do {
            ++cur.ptr;
        } while (cur.ptr < scanEnd.ptr && !cur.ptr->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_12d2e65b

// @f4 0x141ad7830
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1be2ce7b {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int lambda_1be2ce7b_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_lambda_1be2ce7b(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = lambda_1be2ce7b_operator_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1be2ce7b

// @f4 0x141ad78d0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_71e87d4c {
class BSISoundCategory;
class BSGameSoundSet;

// src: PC_PDB_2019 (BSGameSound), the functions used here
class BSGameSound
{
public:
    bool IsInCategory(const BSISoundCategory* apCategory, bool abRecursive) const;
    void Pause(bool abFade);
    void UnPause(bool abFade);
};

// BSTBTreePolicy<BSGameSound*, BSGameSound*, BSTScrapSet<BSGameSound*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl
bool BSTBTreePolicy_SetAtImpl_BSGameSound_BSGameSound(BSGameSoundSet* apSet, BSGameSound* const& akKey, BSGameSound* const& akValue);

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage>)
struct SoundEntry
{
    unsigned int uiKey;     // 00
    BSGameSound* pValue;    // 08
    SoundEntry*  pNext;     // 10
};

// src: PC_PDB_2019 (BSTScatterTableBase<... unsigned int -> BSGameSound* ...>), the fields used here
struct SoundTable
{
    unsigned int uiPad;      // 00
    unsigned int uiSize;     // 04
    unsigned int uiFree;     // 08
    unsigned int uiLastFree; // 0c
    SoundEntry*  pTerminator;// 10
    void*        pAllocator; // 18
    SoundEntry*  pTable;     // 20
};

// The captures of the lambda in BSAudioManager.cpp that pauses or resumes the sounds of one category.
struct PauseCategoryFunctor
{
    const BSISoundCategory* const& pCategory;
    const bool& bRecursive;
    const bool& bUnPause;
    BSGameSoundSet& kSounds;
    const bool& bPause;

    void operator()(BSGameSound* apSound) const
    {
        if (apSound && apSound->IsInCategory(pCategory, bRecursive))
        {
            if (bUnPause)
                apSound->UnPause(true);
            BSTBTreePolicy_SetAtImpl_BSGameSound_BSGameSound(&kSounds, apSound, apSound);
            if (bPause)
                apSound->Pause(true);
        }
    }
};

// src: PC_PDB_2019 0x141ad78d0 (BSTScatterTableBase<...>::ForEachImpl<lambda>): calls the functor on every value.
void BSTScatterTableBase_ForEachImpl_lambda_71e87d4c(const SoundTable* apTable, const PauseCategoryFunctor& aFunctor)
{
    SoundEntry* pEntry = 0;
    SoundEntry* pTableEnd = 0;
    if (apTable->pTable)
    {
        pEntry = apTable->pTable;
        pTableEnd = apTable->pTable + apTable->uiSize;
        bool bFound = false;
        while (!bFound && pEntry < pTableEnd)
        {
            if (pEntry->pNext)
                bFound = true;
            else
                ++pEntry;
        }
    }
    SoundEntry* pEnd = apTable->pTable ? apTable->pTable + apTable->uiSize : 0;
    while (pEntry != pEnd)
    {
        aFunctor(pEntry->pValue);
        do
            ++pEntry;
        while (pEntry < pTableEnd && !pEntry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_71e87d4c

// @f4 0x141ad79c0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_523efaab {
struct Entry {
    uint32_t key;
    uint32_t padKey;
    void* val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Visitor {
    void** pTarget;
    void* f08;
    void* f10;
};
extern "C" void __fastcall BSAudioManager_HandleRegisterMovingSound(void* f08, uint32_t key, void* f10);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141ad79c0
void Traverse(Table* table, Visitor* vis) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        if (*vis->pTarget == it.cur->val) {
            BSAudioManager_HandleRegisterMovingSound(vis->f08, it.cur->key, vis->f10);
        }
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_523efaab

// @f4 0x141ad7a70
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5c281e20 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


// src: reasoned names (only the id halves at +0x48/+0x50 and the flags at +0x98 are used here)
class BSGameSound
{
public:
    char cSoundData[0x48];
    unsigned int uiIDLow;
    unsigned int uiPad4C;
    unsigned int uiIDHigh;
    char cStateData[0x44];
    unsigned int uiFlags;
};

// The lambda passed to ForEach (captures the id and the result by reference): find the first live sound with that id.
struct FindSoundByIDFunctor
{
    BSContainer::ForEachResult operator()(const unsigned int&, BSGameSound* const& arpSound) const
    {
        const unsigned __int64 uiID = (static_cast<unsigned __int64>(arpSound->uiIDHigh) << 32) | arpSound->uiIDLow;
        if (uiID == ruiID && !(arpSound->uiFlags & 1))
            rpFound = arpSound;
        return rpFound ? BSContainer::kStop : BSContainer::kContinue;
    }
    const unsigned __int64& ruiID;
    BSGameSound*& rpFound;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<FindSoundByIDFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x141ad7a70
void BSTScatterTableBase_ForEachImpl_lambda_5c281e20(const TargetTable* apTable, const FindSoundByIDFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5c281e20

// @f4 0x141ad7b20
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5d82e822 {
int lambda_5d82e822_operator_call(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int BSTScatterTableBase_ForEachImpl_lambda_5d82e822(EntryTable* table, void* context)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = lambda_5d82e822_operator_call(context, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5d82e822

// @f4 0x141ad7bc0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9a9c7dad {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A playing sound.  src: RTTI; layout src: reasoned (volume at +0xa4)
class BSGameSound {
public:
    // BSGameSound::SetVolume  // src: modding community (Buffout 4 PDB)
    void BSGameSound_SetVolume(float volume);

    uint8_t pad00[0xa4];
    float volume;
};

// A hash table: sound ids to sounds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SoundTable {
public:
    struct Entry {
        uint32_t key;
        BSGameSound* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_9a9c7dadf79dd0104f410385252f1103_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_9a9c7dad(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_9a9c7dadf79dd0104f410385252f1103_: sets each sound's volume again (its type has no name in C++).
struct ResetVolumes9a9c7dad {
    BSContainer::ForEachResult operator()(uint32_t& id, BSGameSound*& sound)
    {
        sound->BSGameSound_SetVolume(sound->volume);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void SoundTable::BSTScatterTableBase_ForEachImpl_lambda_9a9c7dad<ResetVolumes9a9c7dad>(ResetVolumes9a9c7dad& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9a9c7dad

// @f4 0x141ad7c60
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a8668243 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


// src: reasoned names (only the owner at +0x78 and the flags at +0x98 are used here)
class BSGameSound
{
public:
    char cSoundData[0x78];
    const void* pOwner;
    char cStateData[0x18];
    unsigned int uiFlags;
};

// The lambda passed to ForEach (captures the owner by reference): flag every sound of that owner.
struct FlagSoundsOfOwnerFunctor
{
    BSContainer::ForEachResult operator()(const unsigned int&, BSGameSound* const& arpSound) const
    {
        if (arpSound->pOwner == rpOwner)
            arpSound->uiFlags |= 0x8000;
        return BSContainer::kContinue;
    }
    const void* const& rpOwner;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<FlagSoundsOfOwnerFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x141ad7c60
void BSTScatterTableBase_ForEachImpl_lambda_a8668243(const TargetTable* apTable, const FlagSoundsOfOwnerFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a8668243

// @f4 0x141ad7cf0
namespace ns_BSTBTreePolicy_ForEachImpl {
struct Part;
void BSTBTreePolicy_IterateNode_BSAudioManager(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BSTBTreePolicy_ForEachImpl();
};

// Hands the part on when there is one.
void Owner::BSTBTreePolicy_ForEachImpl()
{
    if (part)
        BSTBTreePolicy_IterateNode_BSAudioManager(part);
}
}   // namespace ns_BSTBTreePolicy_ForEachImpl

// @f4 0x141ad7d00
namespace ns_BSTScatterTableBase_ForEachImpl_SourceInvalidator {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int SourceInvalidator_operator_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_SourceInvalidator(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = SourceInvalidator_operator_call(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_SourceInvalidator

// @f4 0x141ad7e00
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager {
// src: PDB 1.10.155
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSGameSound *, BSTScatterTableDefaultKVStorage,
// BSTScatterTableDefaultHashPolicy<unsigned int>,
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSGameSound *, BSTScatterTableDefaultKVStorage> >,
// 8> >::GetAt<BSGameSound *>

struct BSGameSound;

struct SoundEntry
{
  unsigned int Key;    // 0x00
  BSGameSound* Value;  // 0x08
  SoundEntry* pNext;   // 0x10
};

struct SoundTable
{
  char gap0;                // 0x00
  unsigned int uiSize;      // 0x04
  unsigned int uiFree;      // 0x08
  unsigned int uiLastFree;  // 0x0c
  SoundEntry* pTerminator;  // 0x10
};

bool BSTScatterTableKernel_GetAt_BSAudioManager(SoundTable* table, const SoundEntry* apTable, unsigned int auiHashValue,
                   const unsigned int* aKey, BSGameSound** aValue)
{
  const SoundEntry* found = nullptr;
  if (apTable != nullptr)
  {
    const SoundEntry* entry = &apTable[auiHashValue & (table->uiSize - 1)];
    if (entry != nullptr && entry->pNext != nullptr)
    {
    checkEntry:
      if (entry->Key == *aKey)
        goto foundEntry;
      entry = entry->pNext;
      if (entry == nullptr)
        goto done;
      if (entry != table->pTerminator)
        goto checkEntry;
      goto done;
    foundEntry:
      found = entry;
    }
  }
done:

  const bool result = found != nullptr;
  if (result)
    *aValue = found->Value;
  return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager

// @f4 0x141ad7e70
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_2 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSAudioManager_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_2

// @f4 0x141ad7ee0
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_3 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSAudioManager_3(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_3

// @f4 0x141ad7f50
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_4 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt_BSAudioManager_4(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_4

// @f4 0x141ad7fc0
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_5 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_BSAudioManager_5(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_5

// @f4 0x141ad8090
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_6 {
struct Entry {
    int key;
    int pad_a;
    uint64_t value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    Entry* end;
};

extern void BSTSmartPointer_operator_assign_BSAudioManager(void* destination, uint64_t* source);

// Looks up a key in a chained hash table and copies the value out when found.
bool BSTScatterTableKernel_GetAt_BSAudioManager_6(Table* table, Entry* entries, unsigned int hash, const int* key, void* destination)
{
    Entry* found = 0;
    if (entries) {
        Entry* entry = &entries[(table->size - 1) & hash];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        BSTSmartPointer_operator_assign_BSAudioManager(destination, &found->value);
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_6

// @f4 0x141ad8100
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_7 {
struct Entry {
    int key;
    int pad_a;
    uint64_t value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    Entry* end;
};

extern void BSTSmartPointer_operator_assign_BSAudioManager_2(void* destination, uint64_t* source);

// Looks up a key in a chained hash table and copies the value out when found.
bool BSTScatterTableKernel_GetAt_BSAudioManager_7(Table* table, Entry* entries, unsigned int hash, const int* key, void* destination)
{
    Entry* found = 0;
    if (entries) {
        Entry* entry = &entries[(table->size - 1) & hash];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        BSTSmartPointer_operator_assign_BSAudioManager_2(destination, &found->value);
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_7

// @f4 0x141ad8170
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_8 {
// Hash table lookup: finds a_key in the bucket chain for a_hash and, when found, copies the entry's value to a_value.
// Returns whether the key was found.

struct Value
{
	void BSTSmartPointer_operator_assign_BSAudioManager_3(const uint64_t* a_source);
};

struct HashEntry
{
	uint64_t key;     // 00
	uint64_t value;   // 08
	HashEntry* next;  // 10
};

struct HashTable
{
	bool BSTScatterTableKernel_GetAt_BSAudioManager_8(HashEntry* a_entries, uint32_t a_hash, const uint64_t* a_key, Value* a_value);

	uint32_t unk00;     // 00
	uint32_t capacity;  // 04
	uint64_t unk08;     // 08
	HashEntry* sentinel;  // 10
};

bool HashTable::BSTScatterTableKernel_GetAt_BSAudioManager_8(HashEntry* a_entries, uint32_t a_hash, const uint64_t* a_key, Value* a_value)
{
	HashEntry* found = 0;
	if (a_entries) {
		HashEntry* entry = &a_entries[a_hash & (capacity - 1)];
		if (entry && entry->next) {
			do {
				if (entry->key == *a_key) {
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != sentinel);
		}
	}
	bool result = found != 0;
	if (result)
		a_value->BSTSmartPointer_operator_assign_BSAudioManager_3(&found->value);
	return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_8

// @f4 0x141ad81e0
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_9 {
struct RefObject {
    long refCount;
};

struct Object {
    uint32_t key;
    uint32_t unk04;
    RefObject* value;
    Object* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t bucketMask;
    uint64_t unk08;
    Object* end;
    uint64_t unk18;
    Object* buckets;
};
void SyncedSeekInfo_scalar_deleting_dtor(void*,int);

bool BSTScatterTableKernel_GetAt_BSAudioManager_9(HashTable* table, Object* buckets, uint32_t hash, const uint32_t* key, RefObject** slot)
{
    Object* found = 0;
    if (buckets != 0)
    {
        uint64_t index = (uint64_t)(table->bucketMask - 1) & hash;
        Object* node = &buckets[index];
        if (node != 0 && node->next != 0)
        {
            do
            {
                if (node->key == *key)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end);
        }
    }

    bool any = found != 0;
    if (any)
    {
        RefObject* incoming = found->value;
        RefObject* previous = *slot;
        if (incoming != previous)
        {
            if (incoming != 0)
                _InterlockedIncrement(&incoming->refCount);
            *slot = incoming;
            if (previous != 0)
            {
                if (!_InterlockedDecrement(&previous->refCount))
                    SyncedSeekInfo_scalar_deleting_dtor((void*)previous, 1);
            }
        }
    }
    return any;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_9

// @f4 0x141ad8280
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_10 {
struct Entry {
    int key;
    int pad_a;
    uint64_t value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    Entry* end;
};

extern void BSTSmartPointer_operator_assign_BSAudioManager_5(void* destination, uint64_t* source);

// Looks up a key in a chained hash table and copies the value out when found.
bool BSTScatterTableKernel_GetAt_BSAudioManager_10(Table* table, Entry* entries, unsigned int hash, const int* key, void* destination)
{
    Entry* found = 0;
    if (entries) {
        Entry* entry = &entries[(table->size - 1) & hash];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        BSTSmartPointer_operator_assign_BSAudioManager_5(destination, &found->value);
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_10

// @f4 0x141ad82f0
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_11 {
struct Object {
    virtual void unk00();
    virtual void unk08();

    uint32_t field08;
};

struct HashEntry {
    uint32_t key;
    uint32_t unk04;
    Object* value;
    HashEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t mask;
    uint64_t field08;
    HashEntry* end;
    uint64_t unk18;
    HashEntry* buckets;
};

bool BSTScatterTableKernel_GetAt_BSAudioManager_11(HashTable* table, HashEntry* buckets, uint32_t hash, const uint32_t* key, Object** out)
{
    HashEntry* found = 0;
    if (buckets) {
        HashEntry* entry = &buckets[(table->mask - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        Object* incoming = found->value;
        Object* current = *out;
        if (current != incoming) {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->field08);
            *out = incoming;
            if (current && _InterlockedDecrement((long*)&current->field08) == 0)
                current->unk08();
        }
    }

    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_11

// @f4 0x141ad8400
namespace ns_BSTBTreePolicy_InsertEntry_BSAudioManager {
class BSGameSound;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BSGameSound *, BSGameSound *,
                       BSTScrapSet<BSGameSound *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    BSGameSoundScrapTree;

template <>
class BSTBTreePolicy<BSGameSound *, BSGameSound *,
                     BSTScrapSet<BSGameSound *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BSGameSound *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_BSAudioManager(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_BSAudioManager(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the BSGameSound * scrap set.
template <>
bool BSGameSoundScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight_BSAudioManager(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = NewNode();
  if (hi < Half) {
    result.AdoptNodeEntry(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.AdoptNodeEntry(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_BSAudioManager(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_BSAudioManager(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSAudioManager

// @f4 0x141ad86e0
namespace ns_BSTBTreePolicy_InsertEntry_BSAudioManager_2 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* f18;   // +0x18
};

struct A141ad86e0 {
    void* f0;
    void* f8;
};

struct S141ad86e0 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_BSAudioManager(Cls*, Node*, int*, A141ad86e0*, void*, void*, S141ad86e0*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_BSAudioManager_2(Cls* self, Node** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node* cur = *pp;
    A141ad86e0 a;
    a.f8 = 0;
    int status = 0;
    S141ad86e0 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_BSAudioManager(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSAudioManager_2

// @f4 0x141ad87c0
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSAudioManager {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BSAudioManager_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BSAudioManager(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BSAudioManager_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSAudioManager

// @f4 0x141ad8860
namespace ns_IsInArray_BSAudioManager {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent* a, const BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray& array, BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent*& key, BSTEventSinkBSAudioUtil_MasterVolumeChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSAudioManager

// @f4 0x141ad88c0
namespace ns_IsInArray_BSAudioManager_2 {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray& array, BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSAudioManager_2

// @f4 0x141ad8920
namespace ns_BSTBTreePolicy_IterateNode_BSAudioManager {
namespace BSContainer
{
	enum ForEachResult
	{
		Stop = 0,
		Continue = 1
	};
}

class BSGameSound
{
public:
	void SetVolume(float afVolume);

	float VolumeAt0xA4() const { return *(const float*)((const char*)this + 0xa4); }
};

class BSTObjectArenaScrapAlloc;

template <class T> class BSTScrapSet
{
public:
	struct Entry
	{
		T Key;
	};

	template <class F> struct SetForEachConstShimFunctor
	{
		F& rFunctor;

		BSContainer::ForEachResult operator()(const Entry& arEntry) const
		{
			rFunctor(arEntry.Key);
			return BSContainer::Continue;
		}
	};
};

template <class Key, class Value, class Entry, class Alloc, int NodeSize, int Unused> class BSTBTreePolicy
{
public:
	enum
	{
		MAX_KEYS = 6
	};

	struct Node
	{
		Entry Keys[MAX_KEYS];
		Node* Children[MAX_KEYS + 1];
		unsigned int uiCount;
	};

	// src: PC_PDB_2019 0x141ad8920
	template <class F> static BSContainer::ForEachResult IterateNode(const Node* apNode, const F& arFunctor)
	{
		const unsigned int count = apNode->uiCount;
		if (count)
		{
			Node* const* ppChild = apNode->Children;
			const Entry* pKey = apNode->Keys;
			unsigned int i = count;
			do
			{
				if (*ppChild)
				{
					const BSContainer::ForEachResult result = IterateNode(*ppChild, arFunctor);
					if (result != BSContainer::Continue)
						return result;
				}
				const BSContainer::ForEachResult result = arFunctor(*pKey);
				if (result != BSContainer::Continue)
					return result;
				++ppChild;
				++pKey;
			} while (--i);
			return *ppChild ? IterateNode(*ppChild, arFunctor) : BSContainer::Continue;
		}
		return BSContainer::Continue;
	}
};

// Brings each playing sound's volume up to date.
struct RefreshSoundVolume
{
	void operator()(BSGameSound* apSound) const { apSound->SetVolume(apSound->VolumeAt0xA4()); }
};

typedef BSTBTreePolicy<BSGameSound*, BSGameSound*, BSTScrapSet<BSGameSound*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> SoundSetPolicy;
template BSContainer::ForEachResult SoundSetPolicy::IterateNode<BSTScrapSet<BSGameSound*>::SetForEachConstShimFunctor<const RefreshSoundVolume> >(
    const SoundSetPolicy::Node* apNode, const BSTScrapSet<BSGameSound*>::SetForEachConstShimFunctor<const RefreshSoundVolume>& arFunctor);
}   // namespace ns_BSTBTreePolicy_IterateNode_BSAudioManager

// @f4 0x141ad89c0
namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSGameSound_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_u_int_BSGameSound_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSGameSound_bool

// @f4 0x141ad8a80
namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSMultisound_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_u_int_BSMultisound_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSMultisound_bool

// @f4 0x141ad8b40
namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSSoundInfo_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_u_int_BSSoundInfo_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSSoundInfo_bool

// @f4 0x141ad8c00
namespace ns_BSTScatterTableBase_KillTable_void_u_int_SndCallbackEntry_bool {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_KillTable_void_u_int_SndCallbackEntry_bool(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_SndCallbackEntry_bool

// @f4 0x141ad8cc0
namespace ns_BSTScatterTableBase_KillTable_BSAudioManager {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct RefCounted {
    volatile long refCount;
};

extern "C" void BSTScatterTableBase_KillTable_BSAudioManager(Cls* self, void (*callback)(void*, void*), uint8_t flag)
{
    Entry* entry = static_cast<Entry*>(self->unk20);
    if (entry != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    callback(entry, &entry->unk08);
                    void* ref = entry->unk08;
                    entry->unk10 = nullptr;
                    if (ref != nullptr) {
                        if (_InterlockedDecrement(&static_cast<RefCounted*>(ref)->refCount) == 0) {
                            if (MemoryManager_Instance_uiinitFence != 2) {
                                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                            }
                            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ref, false);
                        }
                    }
                }
                entry = reinterpret_cast<Entry*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            void* block = self->unk20;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSAudioManager

// @f4 0x141ad8f10
namespace ns_BSTScatterTableBase_KillTable_BSAudioManager_3 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct RefCounted {
    volatile long refCount;
};

extern "C" void BSTScatterTableBase_KillTable_BSAudioManager_3(Cls* self, void (*callback)(void*, void*), uint8_t flag)
{
    Entry* entry = static_cast<Entry*>(self->unk20);
    if (entry != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    callback(entry, &entry->unk08);
                    void* ref = entry->unk08;
                    entry->unk10 = nullptr;
                    if (ref != nullptr) {
                        if (_InterlockedDecrement(&static_cast<RefCounted*>(ref)->refCount) == 0) {
                            if (MemoryManager_Instance_uiinitFence != 2) {
                                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                            }
                            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ref, false);
                        }
                    }
                }
                entry = reinterpret_cast<Entry*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            void* block = self->unk20;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSAudioManager_3

// @f4 0x141ad9020
namespace ns_BSTScatterTableBase_KillTable_void_u_int_NiPointer_NiAVObject_bool {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern int MemoryManager_Instance_uiinitFence;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject
{
public:
	virtual ~RefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer
{
	RefObject* m_object;

	~RefPointer()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry
{
	void* m_key;                        // 00
	RefPointer m_value;       // 08
	HashMapEntry* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry* m_entries;  // 20

	void BSTScatterTableBase_KillTable_void_u_int_NiPointer_NiAVObject_bool(void (*a_visit)(HashMapEntry*, RefPointer*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap::BSTScatterTableBase_KillTable_void_u_int_NiPointer_NiAVObject_bool(void (*a_visit)(HashMapEntry*, RefPointer*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry* entries = m_entries;
			GetMemoryManager().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_NiPointer_NiAVObject_bool

// @f4 0x141ad90f0
namespace ns_BSTScatterTableBase_KillTable_BSAudioManager_4 {
extern char BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableBase_KillTable_BSAudioManager_5(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_BSAudioManager_4(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_BSAudioManager_5(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSAudioManager_4

// @f4 0x141ad9210
namespace ns_BSTScatterTableBase_KillTable_void_BSISoundOutputModel_float_bool {
struct MemoryManager;
struct TableValue;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct TableEntry {
    uint64_t key;
    TableValue* value;
    TableEntry* next;
};

typedef void (*EntryVisitor)(const uint64_t& key, TableValue*& value);

struct EntryTable {
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

static inline void ReleaseStorage(TableEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_KillTable_void_BSISoundOutputModel_float_bool(EntryTable* table, EntryVisitor visit, bool releaseStorage)
{
    TableEntry* entry = table->entries;
    if (entry) {
        for (uint32_t remaining = table->capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                visit(entry->key, entry->value);
                entry->next = 0;
            }
        }
        if (releaseStorage) {
            ReleaseStorage(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->freeHint = table->freeSlots = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSISoundOutputModel_float_bool

// @f4 0x141ad92d0
namespace ns_BSTScatterTableBase_KillTable_void_NiAVObject_BSISoundOutputModel_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_NiAVObject_BSISoundOutputModel_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_NiAVObject_BSISoundOutputModel_bool

// @f4 0x141ad9390
namespace ns_BSTScatterTableBase_KillTable_void_NiAVObject_NiPoint3_bool {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_KillTable_void_NiAVObject_NiPoint3_bool(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_NiAVObject_NiPoint3_bool

// @f4 0x141ad9450
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_BSAudio_bool {
struct SlotEntry {
    void* field_0;
    char field_8[8];
    void* payload;
};

struct SlotTable {
    char field_0[4];
    uint32_t count;
    uint32_t field_8;
    uint32_t field_c;
    char field_10[200];
    SlotEntry* entries;
};

typedef void (*SlotCallback)(SlotEntry* entry, void* data);

extern void BSFixedString_dtor(SlotEntry* entry);

void BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_BSAudio_bool(SlotTable* table, SlotCallback callback, bool release)
{
    SlotEntry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                remaining--;
                if (entry->payload != 0) {
                    callback(entry, entry->field_8);
                    entry->payload = 0;
                    BSFixedString_dtor(entry);
                }
                entry++;
            } while (remaining != 0);
        }
        if (release) {
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_8 = table->count;
    table->field_c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_BSAudio_bool

// @f4 0x141ad94f0
namespace ns_BSTScatterTableBase_KillTable_BSAudioManager_5 {
// Empties a scatter table, handing every live entry to a functor and releasing
// its value, then optionally returning the entry storage to the memory manager.
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundCategoryUtils::FadeType,
// BSTSmartPointer<CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,...>,8>::KillTable  // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];   // MemoryManager::Instance::`2'::cbuffer  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;          // MemoryManager::Instance::`2'::uiinitFence  // src: PDB 1.10.155

void MemoryManager_Deallocate(unsigned char* pool, void* pPtr, bool abFree);   // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* pool, unsigned* pInitFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155

namespace BSISoundCategoryUtils {
enum FadeType {
};
}

// Fading description stored as the table value.
struct CategoryFadeDesc {
    long uiRefCount;                    // +0x00  // src: PDB 1.10.155
};

// Intrusive-reference-counted owning pointer.
template <class T>
struct BSTSmartPointer {
    T* pPtr;                            // +0x00
};

template <class TKey, class TValue>
struct BSTScatterTableEntry {
    TKey Key;                           // +0x00
    TValue Value;                       // +0x08
    BSTScatterTableEntry<TKey, TValue>* pNext;  // +0x10
};

typedef BSTScatterTableEntry<BSISoundCategoryUtils::FadeType, BSTSmartPointer<CategoryFadeDesc> > FadeEntry;

struct FadeTable {
    unsigned int uiUnused00;            // +0x00
    unsigned int uiSize;                // +0x04
    unsigned int uiFree;                // +0x08
    unsigned int uiLastFree;            // +0x0C
    unsigned char aucUnused10[0x10];    // +0x10
    FadeEntry* pTable;                  // +0x20
};

typedef void (__fastcall *FadeFunctor)(const BSISoundCategoryUtils::FadeType* pKey,
                                       const BSTSmartPointer<CategoryFadeDesc>* pValue);

void BSTScatterTableBase_KillTable_BSAudioManager_5(FadeTable* table, FadeFunctor functor, bool abFreeMemory)
{
    FadeEntry* pEntry = table->pTable;
    if (pEntry != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pEntry)
        {
            --i;
            if (pEntry->pNext != nullptr)
            {
                functor(&pEntry->Key, &pEntry->Value);
                CategoryFadeDesc* pPtr = pEntry->Value.pPtr;
                pEntry->pNext = nullptr;
                if (pPtr != nullptr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
                {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pPtr, false);
                }
            }
        }
        if (abFreeMemory)
        {
            FadeEntry* pTable = table->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pTable, false);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSAudioManager_5

// @f4 0x141ad9600
namespace ns_BSTScatterTableBase_KillTable_lambda_081cffc0_bool {
// One chained hash-table slot.
struct Entry
{
    void* key;              // 00
    void* value;            // 08
    Entry* next;  // 10
};

// The table: bucket array at 0x20.
struct Table
{
    int unk00;
    uint32_t count;      // 04
    uint32_t limit;      // 08
    uint32_t unk0C;      // 0C
    void* end;           // 10
    int unk18;
    Entry* buckets;  // 20
};

// Owner of the values the slots point at.
struct Owner_141ad9600
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* value);
};

extern Owner_141ad9600* tPlatformInstanceS;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* global, void* flag);
void MemoryManager_Deallocate(void* global, void* block, int mode);

// Releases the value of every used slot and optionally frees the bucket array.
void BSTScatterTableBase_KillTable_lambda_081cffc0_bool(Table* table, int unused, bool freeBuckets)
{
    Entry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                tPlatformInstanceS->unk20(entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeBuckets)
        {
            entry = table->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entry, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_081cffc0_bool

// @f4 0x141ad96d0
namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BSMultisound_bool {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_dtor(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BSMultisound_bool(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_dtor(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BSMultisound_bool

// @f4 0x141ad97d0
namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BSSoundInfo_bool {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// One slot of a hash map: key, an owned block and the chain link; a slot with no link is empty.
struct BlockSlot {
    uint64_t key;
    void* block;
    BlockSlot* next;
};

struct BlockMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unk10;
    uint64_t unk18;
    BlockSlot* slots;
};

// Frees every block and empties the map; frees the slot table too when release is set.
uint32_t BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BSSoundInfo_bool(BlockMap* map, void* unused, bool release) {
    BlockSlot* slots = map->slots;
    if (slots) {
        uint32_t remaining = map->capacity;
        BlockSlot* slot = slots;
        while (remaining--) {
            if (slot->next) {
                void* block = slot->block;
                GetMemoryManager().Deallocate(block, false);
                slot->next = 0;
            }
            ++slot;
        }
        if (release) {
            BlockSlot* table = map->slots;
            GetMemoryManager().Deallocate(table, false);
            map->capacity = 0;
            map->slots = 0;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeOffset = map->capacity;
    return map->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BSSoundInfo_bool

// @f4 0x141ad98b0
namespace ns_RandomElement_BSGameSound_BSScrapArrayAllocator {
unsigned int BSRandom_UnsignedInt_u_int(unsigned int value);

struct Table {
    void* unk00;           // 00
    void** slots;          // 08
    void* unk10;           // 10
    unsigned int key;      // 18
};

// src: reasoned; the address of the slot BSRandom_UnsignedInt_u_int maps the key to. Name unknown.
void** RandomElement_BSGameSound_BSScrapArrayAllocator(const Table* table)
{
    return &table->slots[BSRandom_UnsignedInt_u_int(table->key)];
}
}   // namespace ns_RandomElement_BSGameSound_BSScrapArrayAllocator

// @f4 0x141ad98e0
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSAudioManager(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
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
bool BSTScatterTableKernel_SetAt_BSAudioManager(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAudioManager(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager

// @f4 0x141ad9a50
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_2 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSAudioManager_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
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
bool BSTScatterTableKernel_SetAt_BSAudioManager_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAudioManager_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_2

// @f4 0x141ad9bc0
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_3 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSAudioManager_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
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
bool BSTScatterTableKernel_SetAt_BSAudioManager_3(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAudioManager_3(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_3

// @f4 0x141ad9d30
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_4 {
typedef uint32_t _Key_141ad9d30;
struct _Val_141ad9d30 { uint64_t a; uint64_t b; };
struct _Entry_141ad9d30 { _Key_141ad9d30 key; uint32_t pad04; _Val_141ad9d30 val; _Entry_141ad9d30* next; };

extern "C" {
    _Entry_141ad9d30* BSTScatterTableKernel_GetNewEntry_BSAudioManager_4(void* table, _Entry_141ad9d30* entries);
    void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, _Key_141ad9d30 key, uint32_t seed);
}

static inline void FillEntry(_Entry_141ad9d30* dst, _Key_141ad9d30 key, const _Val_141ad9d30& val, _Entry_141ad9d30* nxt) {
    dst->key = key;
    dst->val = val;
    dst->next = nxt;
}

struct _Table_141ad9d30 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _Entry_141ad9d30* sentinel;

    // Inserts key-value entry into scatter table, resolving bucket collisions via free-list.
    // src: reasoned name
    bool Insert(_Entry_141ad9d30* entries, uint32_t hash, const _Key_141ad9d30& key, const _Val_141ad9d30& val);
};

bool _Table_141ad9d30::Insert(_Entry_141ad9d30* entries, uint32_t hash, const _Key_141ad9d30& key, const _Val_141ad9d30& val) {
    bool inserted = false;
    if (entries) {
        _Entry_141ad9d30* slot = &entries[(capacity - 1) & hash];
        _Key_141ad9d30 k = key;
        if (!slot->next) {
            FillEntry(slot, k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            _Entry_141ad9d30* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                _Entry_141ad9d30* spare = BSTScatterTableKernel_GetNewEntry_BSAudioManager_4(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&homeHash, slot->key, 0);
                    _Entry_141ad9d30* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FillEntry(spare, key, val, slot->next);
                        slot->next = spare;
                    } else {
                        _Entry_141ad9d30* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(_Entry_141ad9d30), slot, sizeof(_Entry_141ad9d30));
                        prev->next = spare;
                        FillEntry(slot, key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_4

// @f4 0x141ad9ed0
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_5 {
struct RefObj {
    volatile long refCount;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);

}

struct SmartPtr {
    RefObj* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint32_t key;
    SmartPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSAudioManager_5(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x141ad9ed0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAudioManager_5(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_5

// @f4 0x141ada0b0
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_6 {
struct RefObj {
    volatile long refCount;
};

struct SmartPtr;
extern "C" {
void SyncedSeekInfo_scalar_deleting_dtor(RefObj* obj, uint32_t flags);
}

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (p != old) {
            if (p) { _InterlockedIncrement(&p->refCount); }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                SyncedSeekInfo_scalar_deleting_dtor(old, 1);
            }
        }
        return *this;
    }
    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint32_t key;
    SmartPtr value;
    ScatterEntry* next;
    ScatterEntry(const uint32_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSAudioManager_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x141ada0b0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAudioManager_6(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_6

// @f4 0x141ada270
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_7 {
struct RefObj {
    volatile long refCount;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);

}

struct SmartPtr {
    RefObj* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint32_t key;
    SmartPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSAudioManager_7(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x141ada270
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAudioManager_7(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_7

// @f4 0x141ada450
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_8 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    NiRefObj* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        NiRefObj* old = ptr;
        NiRefObj* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        NiRefObj* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry {
    uint32_t key;
    NiPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSAudioManager_8(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x141ada450
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const NiPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAudioManager_8(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_8

// @f4 0x141ada620
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_9 {
struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmartPtr value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSAudioManager_9(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BSAudioManager_3(SmartPtr* dst, const SmartPtr* src);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x141ada620
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_operator_assign_BSAudioManager_3(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAudioManager_9(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_9

// @f4 0x141ada7c0
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_10 {
struct HashEntry
{
    uint64_t key;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSAudioManager_10(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool BSTScatterTableKernel_SetAt_BSAudioManager_10(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAudioManager_10(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_10

// @f4 0x141ada930
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_11 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSAudioManager_11(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSAudioManager_11(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSAudioManager_11(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAudioManager_11(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_11

// @f4 0x141adac40
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_13 {
struct RefObj {
    volatile long refCount;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);

}

struct SmartPtr {
    RefObj* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint32_t key;
    SmartPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSAudioManager_13(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x141adac40
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAudioManager_13(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_13

// @f4 0x141adae20
namespace ns_BSTBTreePolicy_SetAtImpl_BSAudioManager {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BSAudioManager(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_BSAudioManager(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSAudioManager(a, b, c, d, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BSAudioManager

// @f4 0x141adae40
namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSAudioManager(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSAudioManager(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSAudioManager(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BSAudioManager(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager

// @f4 0x141adaed0
namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_2 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSAudioManager_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSAudioManager_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSAudioManager_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BSAudioManager_2(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_2

// @f4 0x141adaf60
namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_3 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSAudioManager_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSAudioManager_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSAudioManager_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BSAudioManager_3(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_3

// @f4 0x141adaff0
namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_4 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSAudioManager_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSAudioManager_4(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSAudioManager_4(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_4(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BSAudioManager_4(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_4

// @f4 0x141adb080
namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_5 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSAudioManager_5(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSAudioManager_5(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSAudioManager_5(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_5(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BSAudioManager_5(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_5

// @f4 0x141adb110
namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_6 {
struct SharedObject;

struct SharedObjectRef
{
    SharedObject* object;
};

struct FormEntry
{
    uint32_t id;
    SharedObjectRef value;
    FormEntry* next;
};

struct FormTable;

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t id, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSAudioManager_6(FormTable* table, FormEntry* storage, uint32_t hash,
                   const uint32_t& id, const SharedObjectRef& value, bool* inserted);
void BSTScatterTableBase_Rehash_BSAudioManager_6(FormTable* table);

struct FormTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    FormEntry* chainEnd;
    void* allocator;
    FormEntry* entries;

    void BSTScatterTableBase_SetAtImpl_BSAudioManager_6(const uint32_t& id, const SharedObjectRef& value, bool* inserted);
};

void FormTable::BSTScatterTableBase_SetAtImpl_BSAudioManager_6(const uint32_t& id, const SharedObjectRef& value, bool* inserted)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hashOutput, id, 0);
    const uint32_t hash = hashOutput;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_6(this, entries, hash, id, value, inserted))
        BSTScatterTableBase_Rehash_BSAudioManager_6(this);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_6

// @f4 0x141adb1a0
namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_7 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSAudioManager_7(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSAudioManager_7(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSAudioManager_7(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_7(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BSAudioManager_7(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_7

// @f4 0x141adb230
namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_8 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSAudioManager_8(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSAudioManager_8(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSAudioManager_8(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_8(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BSAudioManager_8(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_8

// @f4 0x141adb2c0
namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_9 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSAudioManager_9(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSAudioManager_9(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSAudioManager_9(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_9(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSAudioManager_9(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_9

// @f4 0x141adb350
namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_10 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSAudioManager_10(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSAudioManager_10(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSAudioManager_10(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_10(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSAudioManager_10(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_10

// @f4 0x141adb3e0
namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_11 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSAudioManager_11(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSAudioManager_11(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSAudioManager_11(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_11(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSAudioManager_11(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_11

// @f4 0x141adb470
namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_12 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSAudioManager_12(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSAudioManager_12(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSAudioManager_12(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_12(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSAudioManager_12(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_12

// @f4 0x141adb500
namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_13 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSAudioManager_13(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSAudioManager_13(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSAudioManager_13(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_13(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BSAudioManager_13(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_13

// @f4 0x141adb5b0
namespace ns_BSScrapArray_BSGameSound_ctor {
class BSGameSound;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSGameSound*>: a BSTArray<BSGameSound*, BSScrapArrayAllocator>.
class BSGameSoundPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSGameSoundPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSGameSoundPtrScrapArray* BSGameSoundPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSGameSound*));
    return this;
}
}   // namespace ns_BSScrapArray_BSGameSound_ctor

// @f4 0x141adb620
namespace ns_BSScrapArray_BSISoundDescriptor_Resolution_ctor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BSISoundDescriptor_Resolution_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BSISoundDescriptor_Resolution_ctor

// @f4 0x141adb650
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_ctor_u_int {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor4ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x4);
    return fields;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_ctor_u_int

// @f4 0x141adb6b0
namespace ns_BSTArray_ctor_BSAudioManager {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSAudioManager: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSAudioManager(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSAudioManager

// @f4 0x141adb6d0
namespace ns_BSTArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator_ctor

// @f4 0x141adb6f0
namespace ns_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_ctor_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32 {
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable;
extern uint8_t BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];

void BSTArrayBase_ctor(void*);
bool BSTArrayBase_InitialReserve(void*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t) throw();
uint32_t BSTArrayBase_AddUninitialized(void*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);

struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[24];
    BSTArrayBase m28;
};

struct Object2
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x18];
    uint32_t m28;
};

struct FunctorStorage
{
    void* vtable;
    Object* allocator;
};

Object* BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_ctor(Object* apArg1, Object2* apArg2)
{
    FunctorStorage functor;
    apArg1->m0 = 0x80000000;
    BSTArrayBase_ctor(&apArg1->m28);
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
    functor.allocator = apArg1;
    BSTArrayBase_InitialReserve(&apArg1->m28, *(BSTArrayBase::IAllocatorFunctor*)&functor, apArg2->m28, 8);
    uint32_t count;
    count = apArg2->m28;
    void* __restrict first;
    if (count == 0)
    {
        first = 0;
    }
    else
    {
        if (0 != (apArg2->m0 & 0x80000000))
        {
            first = (uint8_t*)apArg2 + 8;
        }
        else
        {
            first = *(void**)((uint8_t*)apArg2 + 8);
        }
    }
    void* last;
    last = 0;
    if (0 != count)
    {
        void* src = apArg2;
        if (!((apArg2->m0 & 0x80000000) == 0)) {
            src = (uint8_t*)apArg2 + 8;
        } else {
            src = *(void**)((uint8_t*)apArg2 + 8);
        }
        last = (uint8_t*)src + (uint64_t)count * 8;
    }
    if (first != last)
    {
        void* cur = first;
        do
        {
            uint32_t newCount = apArg1->m0 & 0x7fffffff;
            functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
            functor.allocator = apArg1;
            uint32_t index = BSTArrayBase_AddUninitialized(&apArg1->m28, *(BSTArrayBase::IAllocatorFunctor*)&functor, newCount, 8);
            functor.vtable = &BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff)
            {
                void* destBase = &apArg1->m8;
                if ((0x80000000 & apArg1->m0) != 0)
                {
                    destBase = &apArg1->m8;
                }
                else
                {
                    destBase = *(void**)((uint8_t*)apArg1 + 8);
                }
                void* dest;
                dest = (uint8_t*)destBase + (uint64_t)index * 8;
                if (dest != 0)
                {
                    *(void**)dest = *(void**)cur;
                }
            }
            cur = (uint8_t*)cur + 8;
        } while (last != cur);
    }
    return apArg1;
}
}   // namespace ns_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_ctor_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32

// @f4 0x141adb810
namespace ns_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_ctor_u_int {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor8ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x28);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x8);
    return fields;
}
}   // namespace ns_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_ctor_u_int

// @f4 0x141adb870
namespace ns_BSTArray_BSGameSound_BSScrapArrayAllocator_ctor {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* arrayBase);

void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* BSTArray_BSGameSound_BSScrapArrayAllocator_ctor(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace ns_BSTArray_BSGameSound_BSScrapArrayAllocator_ctor

// @f4 0x141adb8e0
namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor40ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x40);
    return fields;
}
}   // namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_ctor

// @f4 0x141adb940
namespace ns_BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_ctor

// @f4 0x141adba30
namespace ns_BSTBTree_ctor_BSAudioManager {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BSAudioManager(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BSAudioManager

// @f4 0x141adba80
namespace ns_BSTBTreePolicy_ctor_BSAudioManager {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BSAudioManager(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSAudioManager

// @f4 0x141adbc70
namespace ns_BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_ctor {
// BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_ctor();

    Lock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_ctor

// @f4 0x141adbfc0
namespace ns_BSTHashMapBase_ctor_BSAudioManager {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BSAudioManager(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_BSAudioManager

// @f4 0x141adc130
namespace ns_BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_ctor {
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

void* BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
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
}   // namespace ns_BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x141adcae0
namespace ns_BSTScrapSet_BSGameSound_ctor {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_BSGameSound_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_BSGameSound_ctor

// @f4 0x141adcb40
namespace ns_BSTSmallArray_unsigned_int_2_ctor_u_int {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor4ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x4);
    return fields;
}
}   // namespace ns_BSTSmallArray_unsigned_int_2_ctor_u_int

// @f4 0x141adcba0
namespace ns_BSTSmallArray_BSGameSound_4_ctor_BSTSmallArray_BSGameSound_4 {
void BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_ctor(void* apThis);

void* BSTSmallArray_BSGameSound_4_ctor(void* apThis)
{
	BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSTSmallArray_BSGameSound_4_ctor_BSTSmallArray_BSGameSound_4

// @f4 0x141adcbc0
namespace ns_BSTSmallArray_BSGameSound_4_ctor_u_int {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor8ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x28);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x8);
    return fields;
}
}   // namespace ns_BSTSmallArray_BSGameSound_4_ctor_u_int

// @f4 0x141adcde0
namespace ns_AudioLoadForPlaybackTask_ctor {
extern "C" void QueuedFile_ctor(void* self, uint32_t a, uint32_t b, uint8_t c);
extern "C" void* AudioLoadTask_vftable;
extern "C" void* AudioLoadForPlaybackTask_vftable;
extern "C" volatile long AudioLoadTask_uiTaskCount;

struct AudioLoadForPlaybackTask {
    void* vtable;
    uint8_t unk08[0x58];
    void* field60;
};

extern "C" AudioLoadForPlaybackTask* AudioLoadForPlaybackTask_ctor(AudioLoadForPlaybackTask* self, void* arg)
{
    uint32_t edx = 0;
    uint32_t eax = 4;
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(arg) + 0xbe) > 0x80) {
        edx = eax;
    }
    QueuedFile_ctor(self, edx, 0, 1);
    self->field60 = arg;
    self->vtable = &AudioLoadTask_vftable;
    _InterlockedIncrement(&AudioLoadTask_uiTaskCount);
    self->vtable = &AudioLoadForPlaybackTask_vftable;
    return self;
}
}   // namespace ns_AudioLoadForPlaybackTask_ctor

// @f4 0x141adce40
namespace ns_AudioLoadToCacheTask_ctor {
extern const unsigned char AudioLoadTask_vftable[];
extern const unsigned char AudioLoadToCacheTask_vftable[];
extern unsigned AudioLoadTask_uiTaskCount;

extern "C" void QueuedFile_ctor(void* queuedFile, int priority, void* source, bool blocking);

// src: PDB 1.10.155
struct BSGameSound
{
    char pad[0xbe];
    unsigned char ucPriority;
};

// src: PDB 1.10.155
struct AudioLoadToCacheTask
{
    void* vftable;
    char pad[0x58];
    BSGameSound* pSound;
};

// AudioLoadToCacheTask::AudioLoadToCacheTask  // src: PDB 1.10.155
AudioLoadToCacheTask* AudioLoadToCacheTask_ctor(AudioLoadToCacheTask* thisTask, BSGameSound* apSound)
{
    int priority = 0;
    if (apSound->ucPriority > 0x80)
        priority = 4;
    QueuedFile_ctor(thisTask, priority, nullptr, true);
    thisTask->pSound = apSound;
    thisTask->vftable = (void*)AudioLoadTask_vftable;
    _InterlockedIncrement((long*)&AudioLoadTask_uiTaskCount);
    thisTask->vftable = (void*)AudioLoadToCacheTask_vftable;
    return thisTask;
}
}   // namespace ns_AudioLoadToCacheTask_ctor

// @f4 0x141adcea0
namespace ns_BSAudioManagerThread_ctor {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attributes, long initialCount, long maximumCount,
                                                                  const char* name);

// The engine's thread wrapper.  src: RTTI
class BSThread {
public:
    // BSThread::BSThread  // src: PC_PDB_2019 0x141b15980
    BSThread();
    virtual ~BSThread();
    uint8_t pad008[0x48];  // src: reasoned (the base's fields)
};

// A Windows semaphore, created empty with a count of one.  src: PC_PDB_2019 (class name); body src: reasoned
class BSSemaphore {
public:
    BSSemaphore() : semaphore(CreateSemaphoreA(0, 0, 1, 0)) {}
    void* semaphore;
};

// The thread that runs the audio manager.  src: RTTI; fields src: PC_PDB_2019
class BSAudioManagerThread : public BSThread {
public:
    // src: PC_PDB_2019 0x141adcea0
    BSAudioManagerThread();

    BSSemaphore SuspendSema;
    BSSemaphore SuspendedSema;
    bool bExit;
    bool bSuspended;
    unsigned int iSleepTime;
};

BSAudioManagerThread::BSAudioManagerThread() : bExit(false), bSuspended(true), iSleepTime(1)
{
}
}   // namespace ns_BSAudioManagerThread_ctor

// @f4 0x141adcf00
namespace ns_BSNullImplAudio_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void BSAudio_ctor(ConstructedObject* object);

extern const char BSNullImplAudio_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSNullImplAudio_ctor(ConstructedObject* object)
{
    BSAudio_ctor(object);
    object->vtable = &BSNullImplAudio_vftable;
    return object;
}
}   // namespace ns_BSNullImplAudio_ctor

// @f4 0x141add1d0
namespace ns_FreeSoundInfoStack_ctor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* apState, unsigned int auiSize, unsigned int auiAlignment, bool abAligned);
void MemoryManager_UpdateInitState(void* apState, unsigned int* apuiInitFence);

// One entry of the free sound info stack.  // src: PDB 1.10.155
struct BSSoundInfo
{
    BSSoundInfo* pNext;
    uint64_t uiDuration;
    float fFrequency;
    float fVolume;
    unsigned int iID;
    unsigned int uiSoundType;
    unsigned int uiPlaybackPositionMS;
    bool bIsPlaying;
    bool bIsPaused;
};

// FreeSoundInfoStack constructor: pushes auiInitialSize zeroed entries.  // src: PDB 1.10.155
struct FreeSoundInfoStack
{
    BSSoundInfo* pTop;
};

FreeSoundInfoStack* FreeSoundInfoStack_ctor(FreeSoundInfoStack* apThis, unsigned int auiInitialSize)
{
    apThis->pTop = nullptr;
    if (auiInitialSize != 0)
    {
        uint64_t remaining = auiInitialSize;
        do
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            BSSoundInfo* pAllocated =
                (BSSoundInfo*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(BSSoundInfo), 0, false);
            BSSoundInfo* pInfo;
            if (pAllocated != nullptr)
            {
                pAllocated->pNext = nullptr;
                pAllocated->uiDuration = 0;
                pAllocated->fFrequency = 0.0f;
                pAllocated->fVolume = 0.0f;
                pAllocated->iID = 0;
                pAllocated->uiSoundType = 0;
                pAllocated->uiPlaybackPositionMS = 0;
                pAllocated->bIsPlaying = false;
                pAllocated->bIsPaused = false;
                pInfo = pAllocated;
            }
            else
            {
                pInfo = nullptr;
            }

            pInfo->iID = 0;
            pInfo->pNext = apThis->pTop;
            apThis->pTop = pInfo;
        } while (--remaining != 0);
    }
    return apThis;
}
}   // namespace ns_FreeSoundInfoStack_ctor

// @f4 0x141add320
namespace ns_PendingAudioIO_ctor_PendingAudioIO {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Arg1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
};

void BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_ctor(void*, void*);

Object* PendingAudioIO_ctor_PendingAudioIO(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_ctor(&apThis->k10, &apArg1->k10);
	return apThis;
}
}   // namespace ns_PendingAudioIO_ctor_PendingAudioIO

// @f4 0x141add350
namespace ns_PendingAudioIO_ctor_u_int64_u_int {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c[4];
    uint8_t unk10[0x28];
    uint8_t unk38[0x28];
};

struct Functor {
    void* vtable;
    void* allocator;
};

extern "C" Cls* PendingAudioIO_ctor_u_int64_u_int(Cls* self, void* allocator, uint32_t count)
{
    uint8_t* rbx = self->unk10;
    self->unk00 = allocator;
    self->unk08 = count;
    *reinterpret_cast<uint32_t*>(rbx) = 0x80000000U;
    BSTArrayBase_ctor(rbx + 0x28);
    Functor functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
    functor.allocator = rbx;
    BSTArrayBase_InitialReserve(rbx + 0x28, &functor, 4, 8);
    return self;
}
}   // namespace ns_PendingAudioIO_ctor_u_int64_u_int

// @f4 0x141add420
namespace ns_BSAudioManager_SyncedPlaybackManager_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSAudioManager_SyncedPlaybackManager_ctor: construct the array allocator and base, then return it.
void* BSAudioManager_SyncedPlaybackManager_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSAudioManager_SyncedPlaybackManager_ctor

// @f4 0x141add4c0
namespace ns_VolumeFadeDesc_ctor {
namespace {

// src: PC_PDB_2019 0x141add4c0
struct VolumeFadeDesc
{
    uint32_t uiRefCount;      // 0x00
    uint32_t uiFlags;         // 0x04
    uint64_t uiElapsedMS;     // 0x08
    float fStartVolume;       // 0x10
    float fTargetVolume;      // 0x14
    float fEndVolume;         // 0x18
    uint32_t uiFadeEndMS;     // 0x1c
    uint32_t uiDuckEndMS;     // 0x20
    uint32_t uiReturnEndMS;   // 0x24

    VolumeFadeDesc(
        float afStartVolume,
        float afTargetVolume,
        unsigned short ausFadeDurMS,
        unsigned short ausDuckDurMS,
        unsigned short ausReturnDurMS,
        float afEndVolume);
};

VolumeFadeDesc::VolumeFadeDesc(
    float afStartVolume,
    float afTargetVolume,
    unsigned short ausFadeDurMS,
    unsigned short ausDuckDurMS,
    unsigned short ausReturnDurMS,
    float afEndVolume)
{
    fStartVolume = afStartVolume;
    uiRefCount = 0;
    uiElapsedMS = 0;
    uiDuckEndMS = 0;
    uiReturnEndMS = 0;
    fTargetVolume = afTargetVolume;
    fEndVolume = afStartVolume;
    uiFadeEndMS = ausFadeDurMS;

    if (ausDuckDurMS != 0)
    {
        unsigned int uiDuckEnd = ausFadeDurMS + ausDuckDurMS;
        unsigned int uiReturnEnd;
        if (ausReturnDurMS != 0)
            uiReturnEnd = uiDuckEnd + ausReturnDurMS;
        else
            uiReturnEnd = uiDuckEnd + ausFadeDurMS;
        uiDuckEndMS = uiDuckEnd;
        uiReturnEndMS = uiReturnEnd;
        if (afEndVolume >= 0.0f)
            fEndVolume = afEndVolume;
    }
}

} // namespace
}   // namespace ns_VolumeFadeDesc_ctor

// @f4 0x141add530
namespace ns_BSScrapArray_BSGameSound_dtor {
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

    void BSScrapArray_BSGameSound_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSGameSound_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSGameSound_dtor

// @f4 0x141add570
namespace ns_BSTArray_dtor_BSAudioManager {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSAudioManager();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray::BSTArray_dtor_BSAudioManager()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSAudioManager

// @f4 0x141add5b0
namespace ns_BSTArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator_dtor {
struct BSTSmallArrayUint2;  // BSTSmallArray<uint,2>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTSmallArray<uint,2>*, BSTArrayHeapAllocator>
struct BSTSmallArrayUint2PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTSmallArrayUint2PtrArray::BSTArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator_dtor

// @f4 0x141add5f0
namespace ns_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_dtor {
// BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_dtor

// @f4 0x141add630
namespace ns_BSTArray_BSGameSound_BSScrapArrayAllocator_dtor {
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

    void BSTArray_BSGameSound_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSGameSound_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSGameSound_BSScrapArrayAllocator_dtor

// @f4 0x141add660
namespace ns_BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_dtor {
// src: PC_PDB_2019 0x141add660
// BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::~BSTArray() (BSAudio/BSAudioManager.cpp): destroys the
// components (each frees its small array), frees the heap block, then the BSTArrayBase and BSTArrayHeapAllocator
// parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSMultisoundComponent, reduced)
struct BSMultisoundComponent
{
    char unk00[0x30];
    BSTSmallArray<void*, 3> SoundsA;   // 30
    char unk58[0x68 - 0x58];
};

template class BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_dtor

// @f4 0x141add700
namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_dtor {
// src: PC_PDB_2019 0x141add700
// BSTArray<(anonymous)::PendingAudioIO, BSTArrayHeapAllocator>::~BSTArray() (BSAudio/BSAudioManager.cpp): destroys
// the pending requests (each frees its small array), frees the heap block, then the BSTArrayBase and
// BSTArrayHeapAllocator parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// A pending audio load (anonymous namespace in the original; reduced).
struct PendingAudioIO141add700
{
    char unk00[0x10];
    BSTSmallArray<void*, 4> CallbacksA;   // 10
};

template class BSTArray<PendingAudioIO141add700, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_dtor

// @f4 0x141add7a0
namespace ns_BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_dtor {
// src: PC_PDB_2019 0x141add7a0
// BSTArray<BSISoundDescriptor::Resolution, BSScrapArrayAllocator>::~BSTArray() (BSAudio/BSAudioManager.cpp): destroys
// the resolutions (each frees its small array), frees the scrap storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class BSISoundDescriptor
{
public:
    // src: PC_PDB_2019 (BSISoundDescriptor::Resolution, reduced)
    struct Resolution
    {
        char unk00[0x30];
        BSTSmallArray<void*, 3> OutputsA;   // 30
    };
};

template class BSTArray<BSISoundDescriptor::Resolution, BSScrapArrayAllocator>;
}   // namespace ns_BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_dtor

// @f4 0x141add8c0
namespace ns_BSTBTreePolicy_dtor_BSAudioManager {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_BSAudioManager(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_BSAudioManager();
};

void Tree::BSTBTreePolicy_dtor_BSAudioManager() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_BSAudioManager(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_BSAudioManager(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_BSAudioManager

// @f4 0x141adda50
namespace ns_BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_dtor {
extern void BSTArrayBase_dtor(BSTArrayBase* base) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

struct HeapArray {
    ~HeapArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ArrayOwner {
public:
    ~ArrayOwner() throw();

    void* unk00;
    HeapArray first;
    HeapArray second;
    HeapArray third;
};

// src: reasoned name (destroys the three member arrays)
ArrayOwner::~ArrayOwner() throw()
{
}
}   // namespace ns_BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_dtor

// @f4 0x141addd70
namespace ns_BSTList_BSGameSound_BSTListHeapAllocator_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTList_BSGameSound_BSTListHeapAllocator_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_BSGameSound_BSTListHeapAllocator_dtor(void* apArg1)
{
    BSTList_BSGameSound_BSTListHeapAllocator_Clear(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_BSTList_BSGameSound_BSTListHeapAllocator_dtor

// @f4 0x141adddf0
namespace ns_BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_dtor {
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
void BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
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
}   // namespace ns_BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x141addff0
namespace ns_BSTScatterTableBase_dtor_BSAudioManager {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_u_int_BSGameSound(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSAudioManager(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BSGameSound(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSAudioManager

// @f4 0x141ade0b0
namespace ns_BSTScatterTableBase_dtor_BSAudioManager_2 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_u_int_BSMultisound(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSAudioManager_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BSMultisound(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSAudioManager_2

// @f4 0x141ade170
namespace ns_BSTScatterTableBase_dtor_BSAudioManager_3 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_u_int_BSSoundInfo(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSAudioManager_3(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BSSoundInfo(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSAudioManager_3

// @f4 0x141ade230
namespace ns_BSTScatterTableBase_dtor_BSAudioManager_4 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_u_int_SndCallbackEntry(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_BSAudioManager_4(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_u_int_SndCallbackEntry(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSAudioManager_4

// @f4 0x141ade320
namespace ns_BSTScatterTableBase_dtor_BSAudioManager_5 {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj
{
public:
    virtual ~RefObj();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry
{
    void* key;
    RefObj* value;
    Entry* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry* pTable;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_u_int_NiPointer_NiAVObject(Entry* apEntry, RefObj** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor_BSAudioManager_5(Table* apThis)
{
    if (apThis->pTable)
    {
        Entry* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_u_int_NiPointer_NiAVObject(pEntry, &pEntry->value);
                RefObj* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSAudioManager_5

// @f4 0x141ade400
namespace ns_BSTScatterTableBase_dtor_BSAudioManager_6 {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct TableSize
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct ScatterTable
{
    uint32_t allocatorFlags;
    TableSize size;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BSISoundOutputModel_float(void** key, void** value);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(Entry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_dtor_BSAudioManager_6(ScatterTable* table)
{
    Entry* entry = table->entries;
    const uint64_t emptySize = 0;
    if (entry)
    {
        uint32_t remaining = table->size.capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BSISoundOutputModel_float(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeEntries(table->entries);
        memcpy(&table->size, &emptySize, sizeof(table->size));
        table->entries = 0;
    }
    else
    {
        memcpy(&table->size, &emptySize, sizeof(table->size));
    }
    table->nextFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSAudioManager_6

// @f4 0x141ade4c0
namespace ns_BSTScatterTableBase_dtor_BSAudioManager_7 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSISoundOutputModel(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSAudioManager_7(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSISoundOutputModel(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSAudioManager_7

// @f4 0x141ade580
namespace ns_BSTScatterTableBase_dtor_BSAudioManager_8 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_NiAVObject_NiPoint3(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_BSAudioManager_8(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_NiAVObject_NiPoint3(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSAudioManager_8

// @f4 0x141ade640
namespace ns_BSTScatterTableBase_dtor_BSAudioManager_9 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_BSAudio(Entry* entry, uint64_t* out);

struct Map {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[25];
    Entry* items;

    void BSTScatterTableBase_dtor_BSAudioManager_9();
};

void Map::BSTScatterTableBase_dtor_BSAudioManager_9() {
    Entry* cur = items;
    if (cur != nullptr) {
        uint32_t n = count;
        if (n != 0) {
            do {
                --n;
                if (cur->ptr10 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_BSAudio(cur, &cur->unk08);
                    cur->ptr10 = nullptr;
                    cur->key.~BSFixedString();
                }
                ++cur;
            } while (n != 0);
        }
        count = 0;
        unk08 = 0;
        items = nullptr;
        unk0c = 0;
    } else {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSAudioManager_9

// @f4 0x141ade730
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSAudioManager {
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" int32_t MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct BSTScatterTableDefaultKVStorage_dtor_TESObjectREFR_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_BSAudioManager(BSTScatterTableDefaultKVStorage_dtor_TESObjectREFR_Struct* self)
{
    long* refCount = self->refCount;
    if (refCount != nullptr)
    {
        if (_InterlockedDecrement(refCount) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, refCount, false);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSAudioManager

// @f4 0x141ade7a0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSAudioManager_2 {
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" int32_t MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct BSTScatterTableDefaultKVStorage_dtor_TESObjectREFR_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_BSAudioManager_2(BSTScatterTableDefaultKVStorage_dtor_TESObjectREFR_Struct* self)
{
    long* refCount = self->refCount;
    if (refCount != nullptr)
    {
        if (_InterlockedDecrement(refCount) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, refCount, false);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSAudioManager_2

// @f4 0x141ade810
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSAudioManager_3 {
// src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// Iterates the container at +0x10, running the given hook on each element.
// src: reasoned name
extern "C" void BSTScatterTableBase_KillTable_BSAudioManager_5(void* container, void (*hook)(void*), bool flag);
extern "C" void BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5(void* element);

// A reference-counted object; the count is the first word.  src: reasoned name
struct TrackedObject {
    volatile long refCount;  // +0x00
    char pad04[0x0c];
};

// The object holding an optional tracked instance.  src: reasoned name
struct TrackedHolder {
    char pad00[0x08];
    TrackedObject* tracked;  // +0x08
};

// Releases the tracked instance and destroys it when the last reference goes away.
void BSTScatterTableDefaultKVStorage_dtor_BSAudioManager_3(TrackedHolder* self)
{
    TrackedObject* tracked = self->tracked;
    if (tracked == NULL)
        return;

    long count = _InterlockedDecrement(&tracked->refCount);
    if (count != 0)
        return;

    BSTScatterTableBase_KillTable_BSAudioManager_5((char*)tracked + 0x10, BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5, true);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(tracked, false);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSAudioManager_3

// @f4 0x141ade880
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSAudioManager_4 {
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" int32_t MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct BSTScatterTableDefaultKVStorage_dtor_TESObjectREFR_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_BSAudioManager_4(BSTScatterTableDefaultKVStorage_dtor_TESObjectREFR_Struct* self)
{
    long* refCount = self->refCount;
    if (refCount != nullptr)
    {
        if (_InterlockedDecrement(refCount) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, refCount, false);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSAudioManager_4

// @f4 0x141ade910
namespace ns_BSTScatterTableEntry_dtor_BSAudioManager {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

void BSTScatterTableEntry_dtor_BSAudioManager(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(object, false);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSAudioManager

// @f4 0x141ade9a0
namespace ns_BSTScatterTableEntry_dtor_BSAudioManager_2 {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Reference-counted block whose count is the first word.
struct RefCountedBlock {
    long refCount;
};

// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* block;
    void* field_10;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void BSTScatterTableEntry_dtor_BSAudioManager_2(ReferenceHolder* holder)
{
    RefCountedBlock* block = holder->block;
    holder->field_10 = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSAudioManager_2

// @f4 0x141adea20
namespace ns_BSTScatterTableEntry_dtor_BSAudioManager_3 {
// Releases a reference to a shared hash map block and frees it when the last reference goes away.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct SharedMap;

typedef void (*SharedMapVisitor)(void* entry, void* value);

void BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5(void* entry, void* value);
void BSTScatterTableBase_KillTable_BSAudioManager_5(SharedMap* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMap {
    uint64_t unk00;
};

struct SharedMapBlock {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap map;
};

struct SharedMapHandle {
    uint64_t unk00;
    SharedMapBlock* block;
    uint64_t cursor;
};

void BSTScatterTableEntry_dtor_BSAudioManager_3(SharedMapHandle* handle)
{
    SharedMapBlock* block = handle->block;
    handle->cursor = 0;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        BSTScatterTableBase_KillTable_BSAudioManager_5(&block->map, BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5, true);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSAudioManager_3

// @f4 0x141adead0
namespace ns_BSTScatterTableEntry_dtor_BSAudioManager_4 {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Reference-counted block whose count is the first word.
struct RefCountedBlock {
    long refCount;
};

// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* block;
    void* field_10;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void BSTScatterTableEntry_dtor_BSAudioManager_4(ReferenceHolder* holder)
{
    RefCountedBlock* block = holder->block;
    holder->field_10 = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSAudioManager_4

// @f4 0x141adec40
namespace ns_BSTScatterTableKernel_dtor_BSAudioManager {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_BSAudioManager()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_BSAudioManager

// @f4 0x141adec50
namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_2 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_BSAudioManager_2()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_2

// @f4 0x141adec60
namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_3 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_BSAudioManager_3()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_3

// @f4 0x141adec70
namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_4 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_BSAudioManager_4()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_4

// @f4 0x141adec80
namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_5 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_BSAudioManager_5()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_5

// @f4 0x141adec90
namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_6 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_BSAudioManager_6()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_6

// @f4 0x141adeca0
namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_7 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_BSAudioManager_7()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_7

// @f4 0x141adecb0
namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_8 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_BSAudioManager_8()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_8

// @f4 0x141adecc0
namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_9 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_BSAudioManager_9()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_9

// @f4 0x141adecd0
namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_10 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_BSAudioManager_10()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_BSAudioManager_10

// @f4 0x141adece0
namespace ns_BSTScrapSet_BSGameSound_dtor {
// src: PC_PDB_2019 0x141adece0
class BSGameSound;
struct BSTObjectArenaScrapAlloc;

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, bool AllowDuplicates>
class BSTBTreePolicy
{
public:
    ~BSTBTreePolicy();
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
    ~BSTScrapSet();

private:
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, false> tree;
};

// src: PC_PDB_2019 0x141adece0
template <>
BSTScrapSet<BSGameSound*>::~BSTScrapSet()
{
}
}   // namespace ns_BSTScrapSet_BSGameSound_dtor

// @f4 0x141adecf0
namespace ns_BSTSingletonImplicit_dtor {
// Does nothing (an empty override or callback).
void BSTSingletonImplicit_dtor()
{
}
}   // namespace ns_BSTSingletonImplicit_dtor

// @f4 0x141aded00
namespace ns_BSTSmallArray_BSGameSound_4_dtor {
// Stand-in for the array base; its destructor is BSTArrayBase_dtor.
struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class SmallAllocator
{
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();       // frees the block

    uint32_t capacity;                  // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[0x20];
    };                                  // 0x08
};

class SmallArray : public SmallAllocator
{
public:
    void BSTSmallArray_BSGameSound_4_dtor();

    ~SmallArray() throw()
    {
        void* data = (capacity & 0x80000000) ? (void*)local : heap;
        if (data)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate();
            base.size = 0;
        }
    }

    BSTArrayBase_dtor_ base;    // 0x28
};

void SmallArray::BSTSmallArray_BSGameSound_4_dtor()
{
    this->SmallArray::~SmallArray();
}
}   // namespace ns_BSTSmallArray_BSGameSound_4_dtor

// @f4 0x141aded40
namespace ns_BSTSmartPointer_dtor_BSAudioManager {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void BSTSmartPointer_dtor_BSAudioManager(void** self)
{
    long* ptr = reinterpret_cast<long*>(*self);
    if (ptr != nullptr) {
        if (_InterlockedDecrement(ptr) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
        }
    }
}
}   // namespace ns_BSTSmartPointer_dtor_BSAudioManager

// @f4 0x141aded90
namespace ns_BSTSmartPointer_CategoryFadeDesc_BSTSmartPointerIntrusiveRefCount_dtor {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void BSTSmartPointer_CategoryFadeDesc_BSTSmartPointerIntrusiveRefCount_dtor(void** self)
{
    long* ptr = reinterpret_cast<long*>(*self);
    if (ptr != nullptr) {
        if (_InterlockedDecrement(ptr) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
        }
    }
}
}   // namespace ns_BSTSmartPointer_CategoryFadeDesc_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x141adede0
namespace ns_BSTSmartPointer_CategoryFadeEntry_BSTSmartPointerIntrusiveRefCount_dtor {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5_address[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_BSAudioManager_5(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_CategoryFadeEntry_BSTSmartPointerIntrusiveRefCount_dtor(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_BSAudioManager_5(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5_address, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_CategoryFadeEntry_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x141adee60
namespace ns_BSTSmartPointer_VolumeFadeDesc_BSTSmartPointerIntrusiveRefCount_dtor {
struct SharedBuffer
{
    volatile long references;
};

struct BufferHandle
{
    SharedBuffer* buffer;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTSmartPointer_VolumeFadeDesc_BSTSmartPointerIntrusiveRefCount_dtor(BufferHandle* handle)
{
    SharedBuffer* buffer = handle->buffer;
    if (buffer && !_InterlockedDecrement(&buffer->references)) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
    }
}
}   // namespace ns_BSTSmartPointer_VolumeFadeDesc_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x141adef30
namespace ns_BSAudioManagerThread_dtor {
extern "C" void* BSAudioManagerThread_vftable;
extern "C" void* imp_CloseHandle;
extern "C" void BSThread_dtor(void* self);

struct BSAudioManagerThread {
    void* vtable;
    uint8_t unk08[0x48];
    void* handle50;
    void* handle58;
    uint8_t unk60;
};

extern "C" void BSAudioManagerThread_dtor(BSAudioManagerThread* self)
{
    self->unk60 = 1;
    self->vtable = &BSAudioManagerThread_vftable;
    reinterpret_cast<void(__stdcall*)(void*)>(imp_CloseHandle)(self->handle58);
    reinterpret_cast<void(__stdcall*)(void*)>(imp_CloseHandle)(self->handle50);
    BSThread_dtor(self);
}
}   // namespace ns_BSAudioManagerThread_dtor

// @f4 0x141adef80
namespace ns_BSMultisoundComponent_dtor {
struct SmallArrayAllocator
{
    uint32_t capacity;          // 0x00: high bit set = items stored inline
    uint32_t pad04;
    union
    {
        void* heap;             // 0x08
        char local[0x18];
    } storage;

    void* Data() { return (capacity & 0x80000000) ? (void*)storage.local : storage.heap; }
};

struct SmallArray
{
    SmallArrayAllocator allocator;   // 0x00
    BSTArrayBase base;                         // 0x20
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayAllocator* allocator);   // small-array allocator Deallocate
void BSTArrayBase_dtor(BSTArrayBase* base);                         // BSTArrayBase destructor (BSTArray.h)

struct Owner
{
    ~Owner();

    char pad00[0x30];
    SmallArray items;   // 0x30
};

// Destroys the small array: frees its storage when it has any, then runs the base destructor.
Owner::~Owner()
{
    SmallArray* array = &items;
    if (array->allocator.Data())
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&array->allocator);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace ns_BSMultisoundComponent_dtor

// @f4 0x141adefd0
namespace ns_BSSoundMessage_dtor {
struct Counted {
    virtual void Dtor0();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder_BSSoundMessage_dtor {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Counted* object;
};

void NiObjectGarbage_Add(Counted** slot);

void BSSoundMessage_dtor(Holder_BSSoundMessage_dtor* self)
{
    if (self->object) {
        Counted* held = self->object;
        _InterlockedIncrement((long*)&held->refCount);
        NiObjectGarbage_Add(&held);
        Counted* tmp = held;
        if (tmp) {
            if (_InterlockedDecrement((long*)&tmp->refCount) == 0)
                tmp->DeleteThis();
        }
        Counted* old = self->object;
        if (old) {
            self->object = 0;
            uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
            if (remaining == 0)
                old->DeleteThis();
        }
    }
    Counted* last = self->object;
    if (last) {
        uint32_t remaining = _InterlockedDecrement((long*)&last->refCount);
        if (remaining == 0)
            last->DeleteThis();
    }
}
}   // namespace ns_BSSoundMessage_dtor

// @f4 0x141adf120
namespace ns_FreeSoundInfoStack_dtor {
struct FreeSoundInfoStack;
struct Object2;

struct FreeSoundInfoStack
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object2* FreeSoundInfoStack_dtor(FreeSoundInfoStack* apThis)
{
    void* value = apThis->m0;
    Object2* cur = (Object2*)value;
    void* cur2 = value;
    while (cur != 0)
    {
        apThis->m0 = cur->m0;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, cur2, 0);
        cur = (Object2*)apThis->m0;
        cur2 = apThis->m0;
    }
    return cur;
}
}   // namespace ns_FreeSoundInfoStack_dtor

// @f4 0x141adf1e0
namespace ns_PendingAudioIO_dtor {
struct Array;
void BSTSmallArrayHeapAllocatorCore_Deallocate(Array* array); // free
void BSTArrayBase_dtor(void* member);           // reset

// A small array: storage inline while bit 31 of the header is set.
struct Array
{
    void* Data() { return (header & 0x80000000) ? (void*)&heap : heap; }

    void Clear()
    {
        if (Data())
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
    }

    uint32_t header; // 0x00
    void*    heap;   // 0x08
    uint8_t  unk10[0x18];
    uint32_t count;  // 0x28
};

struct Object
{
    void PendingAudioIO_dtor();

    uint8_t         unk00[0x10];
    Array array; // 0x10
};

void Object::PendingAudioIO_dtor()
{
    array.Clear();
}
}   // namespace ns_PendingAudioIO_dtor

// @f4 0x141adf220
namespace ns_SyncedSeekInfo_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void SyncedSeekInfo_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace ns_SyncedSeekInfo_dtor

// @f4 0x141adf2a0
namespace ns_BSTScatterTableEntry_operator_assign_BSAudioManager {
struct ReferenceBlock
{
    volatile long references;
};

struct SharedBuffer
{
    ReferenceBlock* block;

    void Assign(const SharedBuffer& other);
};

struct BufferView
{
    uint32_t count;
    SharedBuffer buffer;
    void* data;
};

struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void SharedBuffer::Assign(const SharedBuffer& other)
{
    ReferenceBlock* incoming = other.block;
    ReferenceBlock* previous = block;
    if (incoming != previous)
    {
        if (incoming)
            _InterlockedIncrement(&incoming->references);
        block = incoming;
        if (previous && !_InterlockedDecrement(&previous->references))
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, false);
        }
    }
}

BufferView* BSTScatterTableEntry_operator_assign_BSAudioManager(BufferView* view, const BufferView* other)
{
    view->count = other->count;
    view->buffer.Assign(other->buffer);
    view->data = other->data;
    return view;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BSAudioManager

// @f4 0x141adf330
namespace ns_BSTScatterTableEntry_operator_assign_BSAudioManager_2 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* status);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct SharedAllocation
{
    volatile long references;
};

struct AllocationRef
{
    SharedAllocation* allocation;

    void Assign(SharedAllocation* replacement)
    {
        SharedAllocation* previous = allocation;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            allocation = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, false);
            }
        }
    }
};

struct SharedBuffer
{
    uint32_t size;
    AllocationRef owner;
    void* data;

    SharedBuffer& BSTScatterTableEntry_operator_assign_BSAudioManager_2(const SharedBuffer& source);
};

SharedBuffer& SharedBuffer::BSTScatterTableEntry_operator_assign_BSAudioManager_2(const SharedBuffer& source)
{
    size = source.size;
    owner.Assign(source.owner.allocation);
    data = source.data;
    return *this;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BSAudioManager_2

// @f4 0x141adf3c0
namespace ns_BSTScatterTableEntry_operator_assign_BSAudioManager_3 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// A 32-bit value, a reference-counted pointer at +8 and a pointer-sized value at +0x10; BSTScatterTableEntry_operator_assign_BSAudioManager_3 is its copy
// assignment: the first value, the pointer as a counted assignment written out (new reference taken before the old
// one is dropped), then the last value; returns *this.
struct ValuePointerValuedf3c0
{
	unsigned int           m_first;   // 00
	NiPointer<NiRefObject> m_object;  // 08
	void*                  m_last;    // 10

	ValuePointerValuedf3c0& BSTScatterTableEntry_operator_assign_BSAudioManager_3(const ValuePointerValuedf3c0& a_source);
};

ValuePointerValuedf3c0& ValuePointerValuedf3c0::BSTScatterTableEntry_operator_assign_BSAudioManager_3(const ValuePointerValuedf3c0& a_source)
{
	m_first = a_source.m_first;
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_source.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_last = a_source.m_last;
	return *this;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BSAudioManager_3

// @f4 0x141adf420
namespace ns_BSTScatterTableEntry_operator_assign_BSAudioManager_4 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSTSmartPointer_operator_assign_BSAudioManager_3(uint64_t* destination, uint64_t* source);

Object* BSTScatterTableEntry_operator_assign_BSAudioManager_4(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    BSTSmartPointer_operator_assign_BSAudioManager_3(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BSAudioManager_4

// @f4 0x141adf460
namespace ns_BSTScatterTableEntry_operator_assign_BSAudioManager_5 {
// BSTScatterTableEntry_operator_assign_BSAudioManager_5: assigns one record to another, member by member: a 32-bit value, a counted pointer (the new block
// gains a reference first; a block that loses its last reference goes back to the heap) and a 64-bit value. The record,
// the pointer and the block are private stand-ins (the count at +0; fields that are only copied are named by offset);
// MemoryManager::Deallocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct CountedBlock
{
    long refCount;
};

class CountedPointer
{
public:
    CountedPointer& operator=(const CountedPointer& other)
    {
        CountedBlock* ptr = other._ptr;
        CountedBlock* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                GetMemoryManager().Deallocate(old, false);
        }
        return *this;
    }

    CountedBlock* _ptr;
};

struct SharedRecord
{
    SharedRecord& BSTScatterTableEntry_operator_assign_BSAudioManager_5(const SharedRecord& other);

    uint32_t unknown000;
    CountedPointer pointer;
    uint64_t unknown010;
};

SharedRecord& SharedRecord::BSTScatterTableEntry_operator_assign_BSAudioManager_5(const SharedRecord& other)
{
    unknown000 = other.unknown000;
    pointer = other.pointer;
    unknown010 = other.unknown010;
    return *this;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BSAudioManager_5

// @f4 0x141adf4f0
namespace ns_BSTSmartPointer_operator_assign_BSAudioManager {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    RefCounted* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

Reference* BSTSmartPointer_operator_assign_BSAudioManager(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(oldObject, false);
            }
        }
    }
    return reference;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSAudioManager

// @f4 0x141adf560
namespace ns_BSTSmartPointer_operator_assign_BSAudioManager_2 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    RefCounted* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

Reference* BSTSmartPointer_operator_assign_BSAudioManager_2(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(oldObject, false);
            }
        }
    }
    return reference;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSAudioManager_2

// @f4 0x141adf5d0
namespace ns_BSTSmartPointer_operator_assign_CategoryFadeDesc {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

extern "C" void** BSTSmartPointer_operator_assign_CategoryFadeDesc(void** self, RefCounted* ptr)
{
    RefCounted* old = reinterpret_cast<RefCounted*>(*self);
    if (ptr != old) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        *self = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_CategoryFadeDesc

// @f4 0x141adf640
namespace ns_BSTSmartPointer_operator_assign_BSAudioManager_3 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_BSAudioManager_5(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_BSAudioManager_3(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_BSAudioManager_5(previous->payload, &BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSAudioManager_3

// @f4 0x141adf6c0
namespace ns_BSTSmartPointer_operator_assign_CategoryFadeEntry {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);


struct SharedPayload;
struct SharedContents
{
    volatile long references;
    uint32_t flags;
    void* allocator;

    SharedPayload* GetPayload()
    {
        return reinterpret_cast<SharedPayload*>(this + 1);
    }
};

struct SharedPointer
{
    SharedContents* contents;
};

void BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5(void* element);
void BSTScatterTableBase_KillTable_BSAudioManager_5(SharedPayload* payload, void (*destroyElement)(void*), bool releaseStorage);

SharedPointer* BSTSmartPointer_operator_assign_CategoryFadeEntry(SharedPointer* pointer, SharedContents* replacement)
{
    SharedContents* previous = pointer->contents;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        pointer->contents = replacement;
        if (previous && !_InterlockedDecrement(&previous->references))
        {
            BSTScatterTableBase_KillTable_BSAudioManager_5(previous->GetPayload(), BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, false);
        }
    }
    return pointer;
}
}   // namespace ns_BSTSmartPointer_operator_assign_CategoryFadeEntry

// @f4 0x141adf740
namespace ns_BSTSmartPointer_operator_assign_BSAudioManager_4 {
struct RefObject
{
    long refCount;
};

struct RefPointer
{
    RefObject* pointer;
};

void SyncedSeekInfo_scalar_deleting_dtor(RefObject* object, int decrement);

RefPointer* BSTSmartPointer_operator_assign_BSAudioManager_4(RefPointer* target, RefPointer* source)
{
    RefObject* newPointer = source->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                SyncedSeekInfo_scalar_deleting_dtor(oldPointer, 1);
        }
    }
    return target;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSAudioManager_4

// @f4 0x141adf780
namespace ns_BSTSmartPointer_operator_assign_SyncedSeekInfo {
void SyncedSeekInfo_scalar_deleting_dtor(void* obj, int mode);

struct RefPtr {
    void* target;
};

RefPtr* BSTSmartPointer_operator_assign_SyncedSeekInfo(RefPtr* self, void* rdx)
{
    void* rcx = self->target;
    if (rdx != rcx) {
        if (rdx != 0) {
            _InterlockedIncrement((long*)rdx);
        }
        self->target = rdx;
        if (rcx != 0) {
            if (_InterlockedDecrement((long*)rcx) == 0) {
                SyncedSeekInfo_scalar_deleting_dtor(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_SyncedSeekInfo

// @f4 0x141adf7c0
namespace ns_BSTSmartPointer_operator_assign_BSAudioManager_5 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    RefCounted* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

Reference* BSTSmartPointer_operator_assign_BSAudioManager_5(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(oldObject, false);
            }
        }
    }
    return reference;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSAudioManager_5

// @f4 0x141adf830
namespace ns_BSTSmartPointer_operator_assign_VolumeFadeDesc {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

extern "C" void** BSTSmartPointer_operator_assign_VolumeFadeDesc(void** self, RefCounted* ptr)
{
    RefCounted* old = reinterpret_cast<RefCounted*>(*self);
    if (ptr != old) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        *self = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_VolumeFadeDesc

// @f4 0x141adf8b0
namespace ns_BSAudioInit_operator_assign {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x8];
};

struct Member20_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Arg1 k18;
	Member20_Arg1 k20;
	unsigned __int64 u28;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned char u48;
	unsigned char u49;
	unsigned char u4a;
};

struct Member18_Object
{
	char data[0x8];
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Object k18;
	Member20_Object k20;
	unsigned __int64 u28;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned char u48;
	unsigned char u49;
	unsigned char u4a;
};

void BSFixedString_operator_assign_BSFixedString(void*, void*);

Object* BSAudioInit_operator_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	BSFixedString_operator_assign_BSFixedString(&apThis->k18, &apArg1->k18);
	BSFixedString_operator_assign_BSFixedString(&apThis->k20, &apArg1->k20);
	apThis->u28 = apArg1->u28;
	apThis->u30 = apArg1->u30;
	apThis->u34 = apArg1->u34;
	apThis->u38 = apArg1->u38;
	apThis->u3c = apArg1->u3c;
	apThis->u40 = apArg1->u40;
	apThis->u44 = apArg1->u44;
	apThis->u48 = (unsigned char)apArg1->u48;
	apThis->u49 = (unsigned char)apArg1->u49;
	apThis->u4a = (unsigned char)apArg1->u4a;
	return apThis;
}
}   // namespace ns_BSAudioInit_operator_assign

// @f4 0x141adf940
namespace ns_BSSoundMessage_operator_assign {
struct Flags {
    uint32_t low31 : 31;
    uint32_t high : 1;
};

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t field10;
    uint64_t field18;
    uint64_t sub20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t field38;
    Flags field3c;
};

void BSSoundMessage_SetSPData(Node* self, uint64_t* sub);

Node* BSSoundMessage_operator_assign(Node* self, Node* other)
{
    self->field3c.low31 = other->field3c.low31;
    self->field3c.high = other->field3c.high;
    self->field38 = other->field38;
    self->field10 = other->field10;
    self->field18 = other->field18;
    BSSoundMessage_SetSPData(self, &other->sub20);
    memcpy_s(self, 12, other, 12);
    return self;
}
}   // namespace ns_BSSoundMessage_operator_assign

// @f4 0x141adff60
namespace ns_BSContainer_ArrayElementDeleter_operator_call_BSTSmallArray_u_int_2 {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint32_t unk10;
};

extern "C" int BSContainer_ArrayElementDeleter_operator_call_BSTSmallArray_u_int_2(void* self, Cls* obj)
{
    if (obj != nullptr) {
        void* rax;
        if (obj->flags & 0x80000000U) {
            rax = &obj->data;
        } else {
            rax = obj->data;
        }
        if (rax != nullptr) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(obj);
            obj->unk10 = 0;
        }
        BSTArrayBase_dtor(&obj->unk10);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
    }
    return 1;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_operator_call_BSTSmallArray_u_int_2

// @f4 0x141ae0000
namespace ns_BSContainer_HashMapDeleter_unsigned_int_BSMultisound_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_dtor(void*, void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_HashMapDeleter_unsigned_int_BSMultisound_operator_call(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_dtor(apArg3, apArg2, apArg3);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg3, 0);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_unsigned_int_BSMultisound_operator_call

// @f4 0x141ae0050
namespace ns_BSContainer_HashMapDeleter_unsigned_int_BSSoundInfo_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*, void*);

int BSContainer_HashMapDeleter_unsigned_int_BSSoundInfo_operator_call(void* apArg1, void* apArg2, void* apArg3)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence, apArg3);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg3, 0);
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_unsigned_int_BSSoundInfo_operator_call

// @f4 0x141ae00a0
namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_971cc72a_operator_call {
// src: reasoned layout: a float at +0xa4
struct Sound {
    char unk00[0xa4];
    float volume;  // a4
};

void BSGameSound_SetVolume(Sound* sound, float value);

// src: reasoned; reapplies the +0xa4 value of the sound the argument points to; returns 1. Name unknown.
int BSTScrapSet_SetForEachConstShimFunctor_lambda_971cc72a_operator_call(void* unused, Sound** sound)
{
    BSGameSound_SetVolume(*sound, (*sound)->volume);
    return 1;
}
}   // namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_971cc72a_operator_call

// @f4 0x141ae00f0
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSAudioManager {
// A reference-counted object; the count is the first word of the block.
// src: reasoned name
struct RefCountedObject
{
    long m_lRefCount;   // 0x00
};

// A holder whose first field points at the destination slot.  src: reasoned name
struct SlotHolder
{
    RefCountedObject** m_ppSlot;   // 0x00
};

// The holder whose first field is the new object.  src: reasoned name
struct SourceHolder
{
    RefCountedObject* m_pValue;    // 0x00
};

// Destroys an object whose count reached zero.  src: reasoned name
extern "C" void SyncedSeekInfo_scalar_deleting_dtor(RefCountedObject* object, int flags);

// src: reasoned name — assigns the source object into the destination slot with
// the intrusive reference-count protocol.
bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSAudioManager(SlotHolder* dst, void* unused, SourceHolder* src)
{
    RefCountedObject** slot = dst->m_ppSlot;
    RefCountedObject* pNew = src->m_pValue;
    RefCountedObject* pOld = *slot;
    if (pNew != pOld)
    {
        if (pNew != NULL)
            _InterlockedIncrement(&pNew->m_lRefCount);
        *slot = pNew;
        if (pOld != NULL)
        {
            if (_InterlockedDecrement(&pOld->m_lRefCount) == 0)
                SyncedSeekInfo_scalar_deleting_dtor(pOld, 1);
        }
    }
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSAudioManager

// @f4 0x141ae0130
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSAudioManager_2 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    RefCounted** unk00;
};

extern "C" bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSAudioManager_2(Cls* self, void* a2, RefCounted** a3)
{
    RefCounted** rdx = self->unk00;
    RefCounted* rax = *a3;
    RefCounted* rbx = *rdx;
    if (rax != rbx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        *rdx = rax;
        if (rbx != nullptr) {
            long old = _InterlockedExchangeAdd(&rbx->refCount, -1);
            if (old - 1 == 0) {
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
            }
        }
    }
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSAudioManager_2

// @f4 0x141ae01a0
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_u_int_NiPointer_NiAVObject {
struct RefCountedObject {
    virtual void unk00();
    virtual void Release();

    long refCount;
};

struct RefHandle {
    RefCountedObject* object;
};

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_u_int_NiPointer_NiAVObject(RefHandle** handle, void* unused, RefCountedObject** source)
{
    RefHandle* holder = *handle;
    RefCountedObject* incoming = *source;
    RefCountedObject* current = holder->object;

    if (current != incoming) {
        if (incoming != 0) {
            _InterlockedIncrement(&incoming->refCount);
        }
        holder->object = incoming;
        if (current != 0) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->Release();
            }
        }
    }
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_u_int_NiPointer_NiAVObject

// @f4 0x141ae0240
namespace ns_SoundKiller_operator_call {
extern "C" void BSGameSound_Stop(void* obj, bool flag);

struct Obj { uint8_t g[0x98]; volatile uint32_t m_uField98; };

int SoundKiller_operator_call(void* self, void* a2, Obj* a3)
{
    BSGameSound_Stop(a3, true);
    uint32_t v = a3->m_uField98;
    v = (v & ~0x800u) | 0x400u;
    a3->m_uField98 = v;
    return 1;
}
}   // namespace ns_SoundKiller_operator_call

// @f4 0x141ae0430
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager

// @f4 0x141ae0480
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_2(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_2

// @f4 0x141ae04d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_3 {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_3(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_3

// @f4 0x141ae0520
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_4 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_4(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apObject, 0);
    }
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_4

// @f4 0x141ae0570
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_5 {
// A reference-counted block whose count is the first dword.  src: reasoned name
struct RefCountedBlock {
    volatile long refCount;  // +0x00
};

// The object holding the block and a slot cleared on destruction.
// src: reasoned name
struct RefOwner {
    char pad00[8];              // +0x00
    RefCountedBlock* block;     // +0x08
    void* cleared;              // +0x10
};

// The engine memory manager and its one-time-init state.  src: reasoned name
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int32_t* state);

// Releases a block through the manager.  src: symbol
// (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
extern "C" void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

// Releases the referenced block and frees the owner when requested.
// src: reasoned name
RefOwner* DestroyRefOwner(RefOwner* self, uint32_t flags)
{
    RefCountedBlock* block = self->block;
    self->cleared = NULL;

    if (block != NULL) {
        if (_InterlockedDecrement(&block->refCount) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
        }
    }

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }

    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_5

// @f4 0x141ae0610
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_6 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void SyncedSeekInfo_scalar_deleting_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_5(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        void* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m0) == 0)
        {
            SyncedSeekInfo_scalar_deleting_dtor(value, 1);
        }
    }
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_6

// @f4 0x141ae0690
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_7 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* heap, int32_t* initState);
void MemoryManager_Deallocate(void* heap, void* block, int32_t zero);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_6(void* self, int flags) {
    void** fields = static_cast<void**>(self);
    long* ref = static_cast<long*>(fields[1]);

    fields[2] = NULL;
    if (ref != NULL && _InterlockedDecrement(ref) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ref, 0);
    }

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_7

// @f4 0x141ae0730
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_8 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_7(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_8

// @f4 0x141ae07a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_9 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableEntry_dtor_BSAudioManager_3(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_8(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_BSAudioManager_3(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_9

// @f4 0x141ae0850
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_11 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_9(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_11

// @f4 0x141ae08a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_12 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_10(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apObject, 0);
    }
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_12

// @f4 0x141ae08f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_13 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_11(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_13

// @f4 0x141ae0950
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_14 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

Object* BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_12(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m8;
    apArg1->m10 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAudioManager_14

// @f4 0x141ae09f0
namespace ns_BSTSmallArray_unsigned_int_2_scalar_deleting_dtor {
struct OwnedObject;

struct InnerArray
{
    uint32_t size;
    uint32_t unk04;
    void* data;
};

struct DataOwner
{
    uint32_t flags;
    uint32_t unk04;
    void* data;
    InnerArray array;
};

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void BSTSmallArrayHeapAllocatorCore_Deallocate(DataOwner*);
void BSTArrayBase_dtor(InnerArray*);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

DataOwner* BSTSmallArray_unsigned_int_2_scalar_deleting_dtor(DataOwner* object, uint32_t flags)
{
    void* data = (object->flags & 0x80000000u) ? (void*)&object->data : object->data;
    if (data != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->array.size = 0;
    }
    BSTArrayBase_dtor(&object->array);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((uint64_t*)(reinterpret_cast<uint8_t*>(&MemoryManager_Instance_cbuffer)), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((uint64_t*)(reinterpret_cast<uint8_t*>(&MemoryManager_Instance_cbuffer)), (OwnedObject*)object, false);
    }

    return object;
}
}   // namespace ns_BSTSmallArray_unsigned_int_2_scalar_deleting_dtor

// @f4 0x141ae0a70
namespace ns_AudioLoadForPlaybackTask_scalar_deleting_dtor {
// A queued audio load task; only its vtable slot is touched here.  src: RTTI
struct AudioLoadTask
{
    void* m_pVtable;  // +0x00
};

extern "C" unsigned char AudioLoadTask_vftable[];   // ??_7AudioLoadTask@?A0xc58fb183@@6B@
extern "C" volatile long AudioLoadTask_uiTaskCount;     // live task count
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];

extern "C" void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* heap, void* p, bool aFlag);
extern "C" void QueuedFile_dtor(AudioLoadTask* self);

// Scalar deleting destructor: publishes the task's vtable, drops the live-task
// count, runs the teardown and, when flag bit 0 is set, frees the task.
// src: RTTI (??_7AudioLoadTask@@6B@) + reasoned name
AudioLoadTask* AudioLoadTask_Delete(AudioLoadTask* self, uint32_t aFlags)
{
    *(void**)self = AudioLoadTask_vftable;
    _InterlockedDecrement(&AudioLoadTask_uiTaskCount);
    QueuedFile_dtor(self);
    if (aFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_AudioLoadForPlaybackTask_scalar_deleting_dtor

// @f4 0x141ae0ae0
namespace ns_AudioLoadTask_scalar_deleting_dtor {
extern "C" void QueuedFile_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* AudioLoadTask_vftable;
extern "C" volatile long AudioLoadTask_uiTaskCount;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct AudioLoadTask {
    void* vtable;
};

extern "C" void* AudioLoadTask_scalar_deleting_dtor(AudioLoadTask* self, uint32_t flags)
{
    self->vtable = &AudioLoadTask_vftable;
    _InterlockedDecrement(&AudioLoadTask_uiTaskCount);
    QueuedFile_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_AudioLoadTask_scalar_deleting_dtor

// @f4 0x141ae0b50
namespace ns_AudioLoadToCacheTask_scalar_deleting_dtor {
extern "C" void QueuedFile_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* AudioLoadTask_vftable;
extern "C" volatile long AudioLoadTask_uiTaskCount;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct AudioLoadTask {
    void* vtable;
};

extern "C" void* AudioLoadToCacheTask_scalar_deleting_dtor(AudioLoadTask* self, uint32_t flags)
{
    self->vtable = &AudioLoadTask_vftable;
    _InterlockedDecrement(&AudioLoadTask_uiTaskCount);
    QueuedFile_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_AudioLoadToCacheTask_scalar_deleting_dtor

// @f4 0x141ae0bc0
namespace ns_BSAudioManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSAudioManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSAudioManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSAudioManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BSAudioManager_scalar_deleting_dtor

// @f4 0x141ae0c20
namespace ns_BSAudioManagerThread_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
    void* m58; // +0x58
    unsigned char m60; // +0x60
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSAudioManagerThread_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* BSAudioManagerThread_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m60 = 1;
    apArg1->m0 = BSAudioManagerThread_vftable;
    CloseHandle(apArg1->m58);
    CloseHandle(apArg1->m50);
    BSThread_dtor(apArg1);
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
}   // namespace ns_BSAudioManagerThread_scalar_deleting_dtor

// @f4 0x141ae0ca0
namespace ns_BSMultisound_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSMultisound_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_dtor(apArg1, apArg2);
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
}   // namespace ns_BSMultisound_scalar_deleting_dtor

// @f4 0x141ae0d00
namespace ns_BSMultisoundComponent_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSTArrayBase_dtor(uint32_t* count) throw();

struct InlineArrayStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapEntries;
        void* inlineEntries[3];
    };

    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();

    void* Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineEntries : heapEntries;
    }
};

struct EntryValues
{
    InlineArrayStorage storage;
    uint32_t count;

    __forceinline ~EntryValues() throw()
    {
        if (storage.Data())
        {
            storage.BSTSmallArrayHeapAllocatorCore_Deallocate();
            count = 0;
        }
        BSTArrayBase_dtor(&count);
    }
};

struct TableEntry
{
    uint64_t payload[6];
    EntryValues values;

    TableEntry* BSMultisoundComponent_scalar_deleting_dtor(uint32_t flags);
};

TableEntry* TableEntry::BSMultisoundComponent_scalar_deleting_dtor(uint32_t flags)
{
    values.EntryValues::~EntryValues();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSMultisoundComponent_scalar_deleting_dtor

// @f4 0x141ae0d90
namespace ns_BSNullImplAudio_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSNullImplAudio;

void BSAudio_dtor(BSNullImplAudio* object);  // BSNullImplAudio's destructor

// src: RTTI (slot 0 of BSNullImplAudio's vtable, .?AVBSNullImplAudio@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSNullImplAudio* object, unsigned int flags)
{
    BSAudio_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSNullImplAudio_scalar_deleting_dtor

// @f4 0x141ae0df0
namespace ns_CategoryChangeCrossfade_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CategoryChangeCrossfade_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_CategoryChangeCrossfade_scalar_deleting_dtor

// @f4 0x141ae0e40
namespace ns_CategoryFadeDesc_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CategoryFadeDesc_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_CategoryFadeDesc_scalar_deleting_dtor

// @f4 0x141ae0e90
namespace ns_CategoryFadeEntry_scalar_deleting_dtor {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5(void* member);
void BSTScatterTableBase_KillTable_BSAudioManager_5(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* CategoryFadeEntry_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_BSAudioManager_5(object->members, BSTScatterTableKernel_NoOpFunctor_BSAudioManager_5, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_CategoryFadeEntry_scalar_deleting_dtor

// @f4 0x141ae0f00
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSAudioManager {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_BSAudioManager(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSAudioManager

// @f4 0x141ae0f50
namespace ns_FreeSoundInfoStack_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void FreeSoundInfoStack_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FreeSoundInfoStack_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    FreeSoundInfoStack_dtor(apArg1, apArg2);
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
}   // namespace ns_FreeSoundInfoStack_scalar_deleting_dtor

// @f4 0x141ae0fb0
namespace ns_PendingAudioIO_scalar_deleting_dtor {
// The scalar deleting destructor of the anonymous-namespace PendingAudioIO record
// (BSAudio/BSAudioManager.cpp): destroys the small array of pending entries, then frees
// the record through the engine's memory manager when bit 0 of the flags is set.

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSTArrayBase_dtor(uint32_t* count) throw();

struct PendingEntryStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapEntries;
        void* inlineEntries[4];
    };

    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();

    void* Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineEntries : heapEntries;
    }
};

struct PendingEntries
{
    PendingEntryStorage storage;
    uint32_t count;

    __forceinline ~PendingEntries() throw()
    {
        if (storage.Data())
        {
            storage.BSTSmallArrayHeapAllocatorCore_Deallocate();
            count = 0;
        }
        BSTArrayBase_dtor(&count);
    }
};

struct PendingAudioIORecord
{
    uint64_t header[2];
    PendingEntries entries;

    PendingAudioIORecord* PendingAudioIO_scalar_deleting_dtor(uint32_t flags);
};

// src: PC_PDB_2019 0x141ae0fb0
PendingAudioIORecord* PendingAudioIORecord::PendingAudioIO_scalar_deleting_dtor(uint32_t flags)
{
    entries.PendingEntries::~PendingEntries();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_PendingAudioIO_scalar_deleting_dtor

// @f4 0x141ae1040
namespace ns_SoundMessageList_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void SoundMessageList_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* SoundMessageList_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    SoundMessageList_dtor(apArg1, apArg2);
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
}   // namespace ns_SoundMessageList_scalar_deleting_dtor

// @f4 0x141ae10a0
namespace ns_SoundMessageStack_scalar_deleting_dtor {
// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct Object
{
    void* SoundMessageStack_scalar_deleting_dtor(uint32_t flags);
};

void SoundMessageStack_dtor(Object* object); // the destructor proper

// The deleting destructor (vtable slot 0), written out by hand.
void* Object::SoundMessageStack_scalar_deleting_dtor(uint32_t flags)
{
    SoundMessageStack_dtor(this);
    if (flags & 1)
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    return this;
}
}   // namespace ns_SoundMessageStack_scalar_deleting_dtor

// @f4 0x141ae1100
namespace ns_SyncedSeekInfo_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class BSTArray_141ae1100 : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~BSTArray_141ae1100() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder
{
public:
    void* SyncedSeekInfo_scalar_deleting_dtor(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* unknown00;                    // 0x00
    BSTArray_141ae1100<void*> items;    // 0x08
};

void* Holder::SyncedSeekInfo_scalar_deleting_dtor(uint32_t flags)
{
    this->Holder::~Holder();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_SyncedSeekInfo_scalar_deleting_dtor

// @f4 0x141ae1190
namespace ns_VolumeFadeDesc_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* VolumeFadeDesc_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_VolumeFadeDesc_scalar_deleting_dtor

// @f4 0x141ae1230
namespace ns_BSTArray_Add_BSTEventSink_BSAudioUtil_MasterVolumeChangedEvent {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray::Add(BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent**>(data)[index]) BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_BSAudioUtil_MasterVolumeChangedEvent

// @f4 0x141ae1290
namespace ns_BSTArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator_Add {
struct BSTSmallArrayUint2;  // BSTSmallArray<uint,2>

// BSTArray<BSTSmallArray<uint,2>*, BSTArrayHeapAllocator>
struct BSTSmallArrayUint2PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTSmallArrayUint2* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTSmallArrayUint2PtrArray::Add(BSTSmallArrayUint2* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTSmallArrayUint2*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTSmallArrayUint2**>(data)[index]) BSTSmallArrayUint2*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator_Add

// @f4 0x141ae12f0
namespace ns_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to four pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_Add(SmallPointerArray* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace ns_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_Add

// @f4 0x141ae1370
namespace ns_BSTArray_BSGameSound_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BSGameSound_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace ns_BSTArray_BSGameSound_BSScrapArrayAllocator_Add

// @f4 0x141ae13d0
namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_Add {
// `vftable' of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
// `vftable' of BSTArrayBase::IAllocatorFunctor  // src: PDB 1.10.155
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTArray<BSGameSound *,BSTSmallArrayHeapAllocator<32> > (48 bytes)  // src: PDB 1.10.155
struct SoundList
{
    unsigned char storage[48];
};

namespace {

// PendingAudioIO (64 bytes)  // src: PDB 1.10.155
struct PendingAudioIO
{
    uint64_t uiHash;     // +0x00
    uint32_t uiSource;   // +0x08
    uint32_t reserved;   // +0x0c
    SoundList WaitingA;  // +0x10
};

}  // namespace

// BSTArray<T,Allocator>  // src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray
{
public:
    uint32_t Add(T&& aValue);

    T* pBuffer;           // +0x00
    uint32_t iAllocSize;  // +0x08
    uint32_t pad;         // +0x0c
    BSTArrayBase base;    // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    void* allocator;
};

// BSTArray<BSGameSound *,BSTSmallArrayHeapAllocator<32> > copy constructor  // src: PDB 1.10.155
void BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_ctor(void* destination, const void* source);

// BSTArray<PendingAudioIO,BSTArrayHeapAllocator>::Add  // src: PC_PDB_2019 0x141ae13d0
template <class T, class Allocator>
uint32_t BSTArray<T, Allocator>::Add(T&& aValue)
{
    uint32_t allocSize = iAllocSize;
    HeapAllocatorFunctor arFunctor;
    arFunctor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    arFunctor.allocator = this;
    uint32_t index = base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), allocSize, sizeof(T));
    arFunctor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;
    T* element = &pBuffer[index];
    if (element != nullptr)
    {
        element->uiHash = aValue.uiHash;
        element->uiSource = aValue.uiSource;
        BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_ctor(&element->WaitingA, &aValue.WaitingA);
    }
    return index;
}

template class BSTArray<PendingAudioIO, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_Add

// @f4 0x141ae1460
namespace ns_BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_Add {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x141ae14d0
namespace ns_BSTList_BSGameSound_BSTListHeapAllocator_AddFront {
// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager& Instance();
    void* Allocate(size_t size, unsigned int alignment, bool alignmentRequired);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 0x1400048a0
inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// src: PC_PDB_2019 0x141ae14d0
class BSGameSound;
class BSTListHeapAllocator {
protected:
    static void* Allocate(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

// src: reasoned names for the two links and stored value
template <class T>
class BSTListNode {
public:
    BSTListNode* next;
    BSTListNode* previous;
    T value;
};

// src: PC_PDB_2019 0x141ae14d0
template <class T, class Allocator>
class BSTList : private Allocator {
public:
    bool AddFront(const T& aValue);

private:
    bool CreateList()
    {
        sentinel = static_cast<BSTListNode<T>*>(Allocator::Allocate(sizeof(BSTListNode<T>)));
        if (sentinel) {
            sentinel->next = sentinel;
            sentinel->previous = sentinel;
        }
        return sentinel != nullptr;
    }

    BSTListNode<T>* sentinel;  // src: reasoned name for the circular list anchor
};

// src: PC_PDB_2019 0x141ae14d0
template <>
bool BSTList<BSGameSound*, BSTListHeapAllocator>::AddFront(BSGameSound* const& aValue)
{
    bool inserted = false;
    if (sentinel || CreateList()) {
        BSTListNode<BSGameSound*>* node =
            static_cast<BSTListNode<BSGameSound*>*>(Allocate(sizeof(BSTListNode<BSGameSound*>)));
        if (node) {
            new (&node->value) BSGameSound*(aValue);
            node->previous = sentinel;
            node->next = sentinel->next;
            sentinel->next->previous = node;
            sentinel->next = node;
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTList_BSGameSound_BSTListHeapAllocator_AddFront

// @f4 0x141ae15c0
namespace ns_BSTArray_AddUninitialized_BSAudioManager {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSAudioManager

// @f4 0x141ae1600
namespace ns_BSTArray_AddUninitialized_BSAudioManager_2 {
struct BSTSmallArrayUint2;  // BSTSmallArray<uint,2>

// BSTArray<BSTSmallArray<uint,2>*, BSTArrayHeapAllocator>
struct BSTSmallArrayUint2PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmallArrayUint2PtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTSmallArrayUint2*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSAudioManager_2

// @f4 0x141ae1640
namespace ns_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
public:
    uint32_t BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_AddUninitialized

// @f4 0x141ae1680
namespace ns_BSTArray_BSGameSound_BSScrapArrayAllocator_AddUninitialized {
struct BSGameSound;  // BSGameSound
class ScrapHeap;

// BSTArray<BSGameSound*, BSScrapArrayAllocator>
struct BSGameSoundPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSGameSoundPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSGameSound*));
}
}   // namespace ns_BSTArray_BSGameSound_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141ae16c0
namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_AddUninitialized {
struct Anonymous_namespace_PendingAudioIO;  // `anonymous_namespace'::PendingAudioIO

// BSTArray<`anonymous_namespace'::PendingAudioIO, BSTArrayHeapAllocator>
struct Anonymous_namespace_PendingAudioIOArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_PendingAudioIOArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(`anonymous_namespace'::PendingAudioIO) */);
}
}   // namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141ae1700
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSAudioManager {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSAudioManager(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSAudioManager

// @f4 0x141ae17a0
namespace ns_BSTListHeapAllocator_BSGameSound_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_BSGameSound_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_BSTListHeapAllocator_BSGameSound_Allocate

// @f4 0x141ae17e0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSAudioManager(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager

// @f4 0x141ae1830
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSAudioManager_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_2

// @f4 0x141ae1880
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_3 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSAudioManager_3(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_3

// @f4 0x141ae18d0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_4 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSAudioManager_4(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_4

// @f4 0x141ae1920
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_5 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSAudioManager_5(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_5

// @f4 0x141ae1970
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_6 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSAudioManager_6(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_6

// @f4 0x141ae19c0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_7 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSAudioManager_7(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_7

// @f4 0x141ae1a10
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_8 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSAudioManager_8(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_8

// @f4 0x141ae1a60
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_9 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSAudioManager_9(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_9

// @f4 0x141ae1ab0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSAudioManager_10(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_10

// @f4 0x141ae1b00
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_11 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSAudioManager_11(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_11

// @f4 0x141ae1b50
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_12 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSAudioManager_12(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_12

// @f4 0x141ae1ba0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_13 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSAudioManager_13(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAudioManager_13

// @f4 0x141ae1c30
namespace ns_BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_Begin_void {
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
Cursor* BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_Begin_void(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_Begin_void

// @f4 0x141ae1ee0
namespace ns_VolumeFadeDesc_CalcCurrentVolume {
// VolumeFadeDesc_CalcCurrentVolume: piecewise-linear interpolation over an index; src: unknown original name, accepted placeholder.
struct InterpState {
    uint64_t reserved0;
    uint64_t index;
    float startValue;
    float midValue;
    float endValue;
    uint32_t firstCount;
    uint32_t secondStart;
    uint32_t secondEnd;
};
static inline float lerp3(float a, float b, float t) { return a + (b - a) * t; }
float VolumeFadeDesc_CalcCurrentVolume(const InterpState* s)
{
    float mid = s->midValue;
    if (s->index < s->firstCount)
        return lerp3(s->startValue, mid, (float)s->index / (float)s->firstCount);
    if (s->secondStart != 0 && s->index > s->secondStart) {
        if (s->index < s->secondEnd)
            return lerp3(s->midValue, s->endValue, ((float)s->index - (float)s->secondStart) / ((float)s->secondEnd - (float)s->secondStart));
        return s->endValue;
    }
    return mid;
}
}   // namespace ns_VolumeFadeDesc_CalcCurrentVolume

// @f4 0x141ae1f90
namespace ns_SndCallbackEntry_Call {
// src: reasoned layout: a callback and its context
struct Callback {
    void (*function)(void* context);  // 00
    void* context;                    // 08
};

// src: reasoned; calls the callback with its context when it is set. Name unknown.
void SndCallbackEntry_Call(const Callback* callback)
{
    if (callback->function) {
        callback->function(callback->context);
    }
}
}   // namespace ns_SndCallbackEntry_Call

// @f4 0x141ae1fb0
namespace ns_BSTArray_Clear_BSAudioManager {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSAudioManager

// @f4 0x141ae1fe0
namespace ns_BSTArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator_Clear {
struct BSTSmallArrayUint2;  // BSTSmallArray<uint,2>

// BSTArray<BSTSmallArray<uint,2>*, BSTArrayHeapAllocator>
struct BSTSmallArrayUint2PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTSmallArrayUint2PtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator_Clear

// @f4 0x141ae2010
namespace ns_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_Clear {
// BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray {
    void BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_Clear

// @f4 0x141ae2050
namespace ns_BSTArray_BSGameSound_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSGameSound_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSGameSound_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSGameSound_BSScrapArrayAllocator_Clear

// @f4 0x141ae2080
namespace ns_BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_Clear {
// src: PC_PDB_2019 0x141ae2080
// void BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::Clear(bool abFreeMemory) (BSAudio/BSAudioManager.cpp):
// destroys the components (each frees its small array) and, when asked, frees the heap block.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSMultisoundComponent, reduced)
struct BSMultisoundComponent
{
    char unk00[0x30];
    BSTSmallArray<void*, 3> SoundsA;   // 30
    char unk58[0x68 - 0x58];
};

template void BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::Clear(bool abFreeMemory);
}   // namespace ns_BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_Clear

// @f4 0x141ae2120
namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_Clear {
struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class SmallAllocator
{
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();       // frees the block

    uint32_t capacity;                  // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[0x20];
    };                                  // 0x08
};

class SmallArray : public SmallAllocator
{
public:
    ~SmallArray() throw()
    {
        void* data = (capacity & 0x80000000) ? (void*)local : heap;
        if (data)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate();
            base.size = 0;
        }
    }

    BSTArrayBase_dtor_ base;    // 0x28
};

struct Element
{
    char pad00[0x10];
    SmallArray array;         // 0x10
};

struct ElementArray
{
    void BSTArray_PendingAudioIO_BSTArrayHeapAllocator_Clear(bool freeMemory);

    BSTArrayHeapAllocator allocator;    // 0x00
    uint32_t size;                      // 0x10
};

void ElementArray::BSTArray_PendingAudioIO_BSTArrayHeapAllocator_Clear(bool freeMemory)
{
    Element* elements = (Element*)allocator.data;
    if (elements)
    {
        uint32_t count = size;
        if (count != 0)
        {
            uint64_t n = count;
            do { elements->array.~SmallArray(); ++elements; --n; } while (n != 0);
        }
        if (freeMemory)
            allocator.Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_Clear

// @f4 0x141ae2260
namespace ns_BSTList_BSGameSound_BSTListHeapAllocator_Clear {
struct ListNode
{
    ListNode* next;
    ListNode* previous;
};

struct IntrusiveList
{
    ListNode* sentinel;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void BSTList_BSGameSound_BSTListHeapAllocator_Clear(IntrusiveList* list)
{
    if (list->sentinel)
    {
        for (ListNode* node = list->sentinel->next; node != list->sentinel;)
        {
            ListNode* next = node->next;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
            node = next;
        }
        list->sentinel->previous = list->sentinel;
        list->sentinel->next = list->sentinel;
    }
}
}   // namespace ns_BSTList_BSGameSound_BSTListHeapAllocator_Clear

// @f4 0x141ae22e0
namespace ns_BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_Clear {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x141ae2450
namespace ns_BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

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

void SlotPool::BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock)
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
}   // namespace ns_BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x141ae24e0
namespace ns_BSTBTreePolicy_ClearImpl_BSAudioManager {
extern void BSTBTreePolicy_ClearNode_BSAudioManager(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BSAudioManager(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BSAudioManager(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSAudioManager

// @f4 0x141ae27b0
namespace ns_BSTCreateFactoryManager_BSFixedString_BSAudio_4_Create {
class BSFixedString;
class FactoryManager;

class FactoryCreator
{
public:
    virtual ~FactoryCreator();
    virtual void* Create();
};

FactoryManager* BSTSingletonImplicit_QInstance_BSAudioManager();
FactoryCreator* BSTFactoryManager_GetFactory_BSAudioManager(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_BSAudioManager(BSTSingletonImplicit_QInstance_BSAudioManager(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_BSFixedString_BSAudio_4_Create

// @f4 0x141ae27f0
namespace ns_BSTList_BSGameSound_BSTListHeapAllocator_CreateList {
// One node of the list: the forward and backward links plus its item.
// src: reasoned name
struct ListNode
{
    ListNode* next;  // 0x00
    ListNode* prev;  // 0x08
    void* item;      // 0x10
};

// A list that owns a self-linked sentinel node.  src: reasoned name
struct LinkedList
{
    ListNode* head;  // 0x00

    bool Init();
};

extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);
extern "C" void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, uint32_t flags);

// Allocates a block from the engine heap (the debug check reports an unexpected
// heap state first).  src: reasoned name
inline void* AllocBlock(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

// Allocates the sentinel node and links it to itself.
// src: reasoned name
bool LinkedList::Init()
{
    ListNode* node = (ListNode*)AllocBlock(sizeof(ListNode));
    this->head = node;
    if (node)
    {
        node->next = node;
        this->head->prev = this->head;
    }
    return this->head != 0;
}
}   // namespace ns_BSTList_BSGameSound_BSTListHeapAllocator_CreateList

// @f4 0x141ae2850
namespace ns_BSAudio_CreateMonitor {
class BSNullImplAudio;

int BSAudio_CreateMonitor(const BSNullImplAudio*)
{
    return 0;
}
}   // namespace ns_BSAudio_CreateMonitor

// @f4 0x141ae2860
namespace ns_BSTList_BSGameSound_BSTListHeapAllocator_CreateNode {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct Capture
{
    void* target;
};

struct CaptureStorage
{
    void* dispatch;
    void* allocator;
    Capture capture;
};

struct CaptureFactory
{
    CaptureStorage* BSTList_BSGameSound_BSTListHeapAllocator_CreateNode(const Capture& source);
};

CaptureStorage* CaptureFactory::BSTList_BSGameSound_BSTListHeapAllocator_CreateNode(const Capture& source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CaptureStorage* storage = static_cast<CaptureStorage*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CaptureStorage), 0, false));
    if (storage)
    {
        Capture* capture = &storage->capture;
        if (capture)
            *capture = source;
    }
    return storage;
}
}   // namespace ns_BSTList_BSGameSound_BSTListHeapAllocator_CreateNode

// @f4 0x141ae28c0
namespace ns_BSTListHeapAllocator_BSGameSound_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_BSGameSound_Deallocate(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTListHeapAllocator_BSGameSound_Deallocate

// @f4 0x141ae2900
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSAudioManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSAudioManager(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSAudioManager

// @f4 0x141ae2940
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSAudioManager_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSAudioManager_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSAudioManager_2

// @f4 0x141ae2980
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSAudioManager_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSAudioManager_3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSAudioManager_3
