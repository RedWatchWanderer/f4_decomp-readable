// Functions of shared/tesforms/gameplay/BGSMusicPaletteTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <windows.h>
#include "MemoryManager.h"

// @f4 0x1404b8000
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_DestructItems

// @f4 0x1404b8010
namespace ns_BSIMusicTrack_DoClearDucking {
// Does nothing (an empty override or callback).
void BSIMusicTrack_DoClearDucking()
{
}
}   // namespace ns_BSIMusicTrack_DoClearDucking

// @f4 0x1404b8020
namespace ns_BSIMusicTrack_DoSetDuckingAttenuation {
// Does nothing (an empty override or callback).
void BSIMusicTrack_DoSetDuckingAttenuation()
{
}
}   // namespace ns_BSIMusicTrack_DoSetDuckingAttenuation

// @f4 0x1404b8030
namespace ns_BSIMusicTrack_Finish {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void BSIMusicTrack_Finish(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace ns_BSIMusicTrack_Finish

// @f4 0x1404b8040
namespace ns_BGSMusicPaletteTrack_GetDurationImpl {
// Base music track.  src: RTTI
class BGSMusicTrack {
public:
    virtual ~BGSMusicTrack();

    uint32_t state; // 0x08
    void* owner; // 0x10
};

// An array of music track pointers.  src: RTTI
struct BGSMusicTrackArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A palette music track.  src: RTTI
class BGSMusicPaletteTrack : public BGSMusicTrack {
public:
    float GetDuration();

    BGSMusicTrackArray tracks0; // 0x18
    BGSMusicTrackArray tracks1; // 0x30
    BGSMusicTrackArray tracks2; // 0x48
    uint32_t trackIndex0; // 0x60
    uint32_t trackIndex1; // 0x64
    uint32_t trackIndex2; // 0x68
    float duration; // 0x6c
};

// Total playing time of the track, in seconds.  src: reasoned name
float BGSMusicPaletteTrack::GetDuration()
{
    return duration;
}
}   // namespace ns_BGSMusicPaletteTrack_GetDurationImpl

// @f4 0x1404b8050
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_GetIndex {
int64_t BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_GetIndex

// @f4 0x1404b8060
namespace ns_BSIMusicTrack_GetMusicStatus {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1404b8060 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSIMusicTrack_GetMusicStatus(Owner_1404b8060* p) { return p->value; }
}   // namespace ns_BSIMusicTrack_GetMusicStatus

// @f4 0x1404b8070
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSMusicPaletteTrack {
// BSTScatterTableEntry<uint, IBSTCreator<BSIMusicTrack>*>: one slot of the hash table.
struct UintIBSTCreatorBSIMusicTrackEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSIMusicTrackEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<BSIMusicTrack>*: the counts of a hash table.
struct UintIBSTCreatorBSIMusicTrackEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSIMusicTrackEntry* BSTScatterTableKernel_GetNewEntry_BGSMusicPaletteTrack(UintIBSTCreatorBSIMusicTrackEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorBSIMusicTrackEntry* UintIBSTCreatorBSIMusicTrackEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSMusicPaletteTrack(UintIBSTCreatorBSIMusicTrackEntry* entries)
{
    UintIBSTCreatorBSIMusicTrackEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSMusicPaletteTrack

// @f4 0x1404b80e0
namespace ns_BGSMusicPaletteTrack_GetType {
extern int uiPaletteClassKey;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int BGSMusicPaletteTrack_GetType()
{
    if (uiPaletteClassKey == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&uiPaletteClassKey, "BGSMusicPaletteTrack", 0, 0);
    }
    return uiPaletteClassKey;
}
}   // namespace ns_BGSMusicPaletteTrack_GetType

// @f4 0x1404b8170
namespace ns_BSIMusicTrack_IsFinished {
// Reasoned: whether the kind (virtual 0x40) is 4.
class BSIMusicTrack_IsFinished_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool BSIMusicTrack_IsFinished();
};

bool BSIMusicTrack_IsFinished_Object::BSIMusicTrack_IsFinished()
{
    return GetKind() == 4;
}
}   // namespace ns_BSIMusicTrack_IsFinished

// @f4 0x1404b8190
namespace ns_BSIMusicTrack_IsFinishing {
// Reasoned: whether the kind (virtual 0x40) is 3.
class BSIMusicTrack_IsFinishing_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool BSIMusicTrack_IsFinishing();
};

bool BSIMusicTrack_IsFinishing_Object::BSIMusicTrack_IsFinishing()
{
    return GetKind() == 3;
}
}   // namespace ns_BSIMusicTrack_IsFinishing

// @f4 0x1404b81b0
namespace ns_BSIMusicTrack_IsPaused {
// Reasoned: whether the kind (virtual 0x40) is 2.
class BSIMusicTrack_IsPaused_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool BSIMusicTrack_IsPaused();
};

bool BSIMusicTrack_IsPaused_Object::BSIMusicTrack_IsPaused()
{
    return GetKind() == 2;
}
}   // namespace ns_BSIMusicTrack_IsPaused

// @f4 0x1404b81d0
namespace ns_BSIMusicTrack_IsPlaying {
// Reasoned: whether the kind (virtual 0x40) is 1.
class BSIMusicTrack_IsPlaying_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool BSIMusicTrack_IsPlaying();
};

bool BSIMusicTrack_IsPlaying_Object::BSIMusicTrack_IsPlaying()
{
    return GetKind() == 1;
}
}   // namespace ns_BSIMusicTrack_IsPlaying

// @f4 0x1404b81f0
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_MoveItems {
struct BSIMusicTrack;  // BSIMusicTrack

// BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>
struct BSIMusicTrackPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSIMusicTrackPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSIMusicTrack*));
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_MoveItems

// @f4 0x1404b8220
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_IBSTCreator_BSIMusicTrack {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_IBSTCreator_BSIMusicTrack()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_IBSTCreator_BSIMusicTrack

// @f4 0x1404b8230
namespace ns_BSIMusicTrack_Pause {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};


void BSIMusicTrack_Pause(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s3();
    return;
}
}   // namespace ns_BSIMusicTrack_Pause

// @f4 0x1404b8240
namespace ns_BSIMusicTrack_Play {
// src: PC_PDB_2019 0x1404b8240
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    void Play();

protected:
    // src: reasoned from the virtual slot used by Play
    virtual void UnknownVirtual01();
    virtual void PlayImpl();

    enum MUSIC_STATUS : int;
    MUSIC_STATUS eTrackStatus;
};

// src: PC_PDB_2019 0x1404b8240
void BSIMusicTrack::Play()
{
    PlayImpl();
}
}   // namespace ns_BSIMusicTrack_Play

// @f4 0x1404b8250
namespace ns_BSTSingletonImplicit_QInstance_BGSMusicPaletteTrack {
// src: PC_PDB_2019 0x1404b8250
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSIMusicTrack>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSIMusicTrack;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_106;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_106), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSIMusicTrack>, 8, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_10;
extern uint32_t BSTSingletonImplicit_local_static_guard_14;
extern FactoryInstance BSTSingletonImplicit_instance_10;
void atexit_BSTSingletonImplicit_instance_BGSMusicPaletteTrack();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_10;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_10, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_10;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_14 & 1))
    {
        BSTSingletonImplicit_local_static_guard_14 |= 1;
        new (&BSTSingletonImplicit_instance_10) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_BGSMusicPaletteTrack);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_10 = 2;
    }
    return BSTSingletonImplicit_instance_10;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_BGSMusicPaletteTrack

// @f4 0x1404b8380
namespace ns_BSTFactoryManager_RegisterFactory_u_int_IBSTCreator_BSIMusicTrack {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_u_int_IBSTCreator_BSIMusicTrack(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSIMusicTrack(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_u_int_IBSTCreator_BSIMusicTrack(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSIMusicTrack(&member, first, &second);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_u_int_IBSTCreator_BSIMusicTrack

// @f4 0x1404b83a0
namespace ns_BSTScatterTableBase_Rehash_BGSMusicPaletteTrack {
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_BGSMusicPaletteTrack(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x8;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0xd8) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack_2(self, *reinterpret_cast<void**>(base + 0xd8), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSMusicPaletteTrack

// @f4 0x1404b8450
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_Remove {
void BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_Remove

// @f4 0x1404b84b0
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1404b8550
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BSIMusicTrack {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BSIMusicTrack(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BSIMusicTrack(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BSIMusicTrack

// @f4 0x1404b85e0
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_u_int_u_int {
struct BSIMusicTrack;  // BSIMusicTrack

// BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>
struct BSIMusicTrackPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSIMusicTrackPtrArray::BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSIMusicTrack*));
    size -= count;
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_u_int_u_int

// @f4 0x1404b8650
namespace ns_BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack_2 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSMusicPaletteTrack(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSMusicPaletteTrack(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack_2

// @f4 0x1404b87a0
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSIMusicTrack {
// Retry helper: builds a key from a value, then asks the owner object to
// accept the key, advancing it once per attempt until it is accepted.

struct Unk1402cd100 {
    uint8_t pad[0xd8];
    void* field_d8;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t value, uint32_t arg);
extern bool BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack(Unk1402cd100* self, void* field, uint32_t key, uint32_t* value, void* extra,
                          void* result);
extern void BSTScatterTableBase_Rehash_BGSMusicPaletteTrack(Unk1402cd100* self);

void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSIMusicTrack(Unk1402cd100* self, uint32_t* value, void* extra)
{
    uint32_t key;
    uint8_t result;

    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *value, 0);
    uint32_t id = key;
    if (!BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack(self, self->field_d8, id, value, extra, &result)) {
        do {
            BSTScatterTableBase_Rehash_BGSMusicPaletteTrack(self);
        } while (!BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack(self, self->field_d8, id, value, extra, &result));
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSIMusicTrack
