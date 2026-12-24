// Functions of shared/animation/BGSSynchronizedAnimationManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "BSSpinLock.h"
#include <string.h>
#include <emmintrin.h>

// @f4 0x140812330
namespace ns_BGSSynchronizedAnimationManager_Revert {
struct BSReadWriteLock {
    uint64_t unk00;
    uint64_t unk08;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();

struct BSReadLocker {
    BSReadLocker(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSReadLocker()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
    BSReadWriteLock* lock;
};

class BGSSynchronizedAnimationInstance {
public:
    void Revert() throw();
};

template <class T>
struct BSTArrayIterator {
    T* pCurr;
};

template <class T, class Allocator>
class BSTArray_140812330 : public Allocator, public BSTArrayBase
{
public:
    T* begin() { T* r = 0; if (size) r = (T*)data; return r; }
    T* end() { T* r = 0; if (size) r = (T*)data + size; return r; }
};

class BGSSynchronizedAnimationManager {
public:
    void Revert();
    void ProcessesScenes() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSTArray_140812330<BGSSynchronizedAnimationInstance*, BSTArrayHeapAllocator> CurrentSynchAnimA;
    BSReadWriteLock SynchAnimALock;
    int AtomicSyncLock;
    uint32_t unk3C;
    uint64_t InternalsLock;
};

// src: PC_PDB_2019 0x140812330
void BGSSynchronizedAnimationManager::Revert()
{
    {
        BSReadLocker locker(&SynchAnimALock);
        BSTArrayIterator<BGSSynchronizedAnimationInstance*> it = { CurrentSynchAnimA.begin() };
        BGSSynchronizedAnimationInstance** last = CurrentSynchAnimA.end();
        for (; it.pCurr != last; ++it.pCurr)
            (*it.pCurr)->Revert();
    }
    ProcessesScenes();
}
}   // namespace ns_BGSSynchronizedAnimationManager_Revert

// @f4 0x1408123b0
namespace ns_BGSSynchronizedAnimationManager_SceneEventData_ctor_NiTransform_u_int_BSFixedString {
void BSFixedString_ctor_BSFixedString(BSFixedString* result, const BSFixedString& source);

class NiPoint4
{
public:
    __m128 m_pt;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

namespace BGSSynchronizedAnimationManager
{
struct SceneEventData
{
    SceneEventData(const NiTransform& arOffset, unsigned int auiLinkCRC, const BSFixedString& arBehaviorGraphName);

    NiTransform Offset;
    unsigned int uiLinkCRC;
    BSFixedString BehaviorGraphName;
};

// src: PC_PDB_2019 0x1408123b0
SceneEventData::SceneEventData(const NiTransform& arOffset, unsigned int auiLinkCRC, const BSFixedString& arBehaviorGraphName)
{
    __m128 value = _mm_load_ps((const float*)&arOffset.m_Rotate.m_pEntry[0]);
    _mm_store_ps((float*)&Offset.m_Rotate.m_pEntry[0], value);
    value = _mm_load_ps((const float*)&arOffset.m_Rotate.m_pEntry[1]);
    _mm_store_ps((float*)&Offset.m_Rotate.m_pEntry[1], value);
    value = _mm_load_ps((const float*)&arOffset.m_Rotate.m_pEntry[2]);
    _mm_store_ps((float*)&Offset.m_Rotate.m_pEntry[2], value);
    Offset.m_fScale = 1.0f;
    value = _mm_load_ps((const float*)&arOffset.m_Translate);
    _mm_store_ps((float*)&Offset.m_Translate, value);
    uiLinkCRC = auiLinkCRC;
    BSFixedString_ctor_BSFixedString(&BehaviorGraphName, arBehaviorGraphName);
}
}
}   // namespace ns_BGSSynchronizedAnimationManager_SceneEventData_ctor_NiTransform_u_int_BSFixedString

// @f4 0x140812400
namespace ns_BGSSynchronizedAnimationManager_SceneEventData_ctor_void {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString&);
    ~BSFixedString();

private:
    const char* data;
};

class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(rows[0].m128_f32, _mm_load_ps(other.rows[0].m128_f32));
        _mm_store_ps(rows[1].m128_f32, _mm_load_ps(other.rows[1].m128_f32));
        _mm_store_ps(rows[2].m128_f32, _mm_load_ps(other.rows[2].m128_f32));
    }

    __m128 rows[3];
};

class NiTransform
{
public:
    NiTransform(const NiTransform& other) : rotation(other.rotation), scale(1.0f)
    {
        // Translation and scale share the last SIMD lane group.
        _mm_store_ps(&translation.x, _mm_load_ps(&other.translation.x));
    }

    NiMatrix3 rotation;
    NiPoint3 translation;
    float scale;
};

extern const NiTransform NiTransform_IDENTITY; // NiTransform::IDENTITY.

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        SceneEventData();

        NiTransform transform;
        unsigned int eventFlags;
        BSFixedString eventName;
    };
};

// src: PDB 1.10.155
BGSSynchronizedAnimationManager::SceneEventData::SceneEventData()
    : transform(NiTransform_IDENTITY), eventFlags(0), eventName()
{}
}   // namespace ns_BGSSynchronizedAnimationManager_SceneEventData_ctor_void

// @f4 0x140812790
namespace ns_BGSSynchronizedAnimationManager_ClearAllSyncAnimData {
struct Slot {
    void* key;
    void* value;
    Slot* next;
};

void BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData(Slot* slot, void** value);
void BSTScatterTableKernel_NoOpFunctor_u_int_SyncData(Slot* slot, void** value);

extern uint32_t SyncAnimData_uiSize;
extern uint32_t SyncAnimData_uiFree;
extern uint32_t SyncAnimData_uiLastFree;
extern Slot* SyncAnimData_pTable;
struct Table {
    uint32_t unk00;
    uint32_t count;
    uint32_t limit;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    Slot* slots;
};

extern Table SyncDataA_at_8;

void BGSSynchronizedAnimationManager_ClearAllSyncAnimData()
{
    Slot* slot = SyncAnimData_pTable;
    if (slot != nullptr)
    {
        uint32_t remaining = SyncAnimData_uiSize;
        while (remaining--)
        {
            if (slot->next != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData(slot, &slot->value);
                slot->next = nullptr;
            }
            ++slot;
        }
    }
    else
    {
        SyncAnimData_uiSize = 0;
    }
    SyncAnimData_uiFree = SyncAnimData_uiSize;
    SyncAnimData_uiLastFree = SyncAnimData_uiSize;

    slot = SyncDataA_at_8.slots;
    if (slot != nullptr)
    {
        uint32_t remaining = SyncDataA_at_8.count;
        while (remaining--)
        {
            if (slot->next != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_u_int_SyncData(slot, &slot->value);
                slot->next = nullptr;
            }
            ++slot;
        }
    }
    else
    {
        SyncDataA_at_8.count = 0;
        SyncDataA_at_8.limit = 0;
    }
    SyncDataA_at_8.limit = SyncDataA_at_8.count;
    SyncDataA_at_8.unk0c = SyncDataA_at_8.count;
}
}   // namespace ns_BGSSynchronizedAnimationManager_ClearAllSyncAnimData

// @f4 0x1408128a0
namespace ns_BGSSynchronizedAnimationManager_ProcessEvent_BGSSynchronizedAnimationManager {
struct AnimationKey {
    const char* name;
    uint32_t hash;
};

struct AnimationMap;

struct AnimationRegistry {
    char base[0x100];
    char animationMap[8];
};

struct SynchronizedAnimationManager {
    char base[0x38];
    uint32_t pendingCount;
};

extern AnimationRegistry* BSTSingletonSDMBase_pinstanceS;
extern void BSResource_ID_ctor_char(AnimationKey*, const char*);
extern void BSResource_EntryDBBase_DirectoryForEachStream_u_int_lambda_7be37b06(void*, uint32_t, AnimationKey**);

int BGSSynchronizedAnimationManager_ProcessEvent_BGSSynchronizedAnimationManager(SynchronizedAnimationManager* manager)
{
    AnimationKey key;
    BSResource_ID_ctor_char(&key, "Meshes\\AnimTextData\\SyncAnimData\\");

    AnimationKey value;
    BSResource_ID_ctor_char(&value, "DirList.txt");

    manager->pendingCount = 0;
    AnimationKey* entry = &value;
    BSResource_EntryDBBase_DirectoryForEachStream_u_int_lambda_7be37b06(BSTSingletonSDMBase_pinstanceS->animationMap, key.hash, &entry);
    return 0;
}
}   // namespace ns_BGSSynchronizedAnimationManager_ProcessEvent_BGSSynchronizedAnimationManager

// @f4 0x140812910
namespace ns_BGSSynchronizedAnimationManager_ProcessEvent_BGSSynchronizedAnimationManager_2 {
// BGSSynchronizedAnimationManager_ProcessEvent_BGSSynchronizedAnimationManager_2: 20 bytes.
// Adjustor forwarder on BGSSynchronizedAnimationManager (src: RTTI): the
// incoming pointer addresses a subobject 8 bytes into the object, so it is
// stepped back to the object start before the call. Always returns 0.

struct BGSSynchronizedAnimationManager;

void BGSSynchronizedAnimationManager_ClearAllSyncAnimData(BGSSynchronizedAnimationManager* object);

int BGSSynchronizedAnimationManager_ProcessEvent_BGSSynchronizedAnimationManager_2(BGSSynchronizedAnimationManager* object)
{
    BGSSynchronizedAnimationManager_ClearAllSyncAnimData(reinterpret_cast<BGSSynchronizedAnimationManager*>(reinterpret_cast<char*>(object) - 8));
    return 0;
}
}   // namespace ns_BGSSynchronizedAnimationManager_ProcessEvent_BGSSynchronizedAnimationManager_2

// @f4 0x1408129a0
namespace ns_SynchronizedAnimationSingleton_KillSDM {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct VirtualDestructible {
    virtual ~VirtualDestructible();
};

extern LazyResult* BSTSingletonSDMBase_pinstanceS_105;  // the cached result
extern void* ISynchronizedAnimationSingleton_pInstance;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// BSTSingletonSDMBase_pinstanceS_105). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void SynchronizedAnimationSingleton_KillSDM()
{
    LazyResult* result = BSTSingletonSDMBase_pinstanceS_105;
    ISynchronizedAnimationSingleton_pInstance = 0;
    if (result) {
        reinterpret_cast<VirtualDestructible*>(result)->~VirtualDestructible();
        BSTSingletonSDMBase_pinstanceS_105 = 0;
    }
}
}   // namespace ns_SynchronizedAnimationSingleton_KillSDM

// @f4 0x1408129e0
namespace ns_SynchronizedAnimationSingleton_SynchronizedAnimationCallbackImpl {
// Does nothing (an empty override or callback).
void SynchronizedAnimationSingleton_SynchronizedAnimationCallbackImpl()
{
}
}   // namespace ns_SynchronizedAnimationSingleton_SynchronizedAnimationCallbackImpl

// @f4 0x1408129f0
namespace ns_lambda_501a4118_ctor {
// Handle wrapping one pointer.
struct PointerHandle
{
    void* pointer;

    PointerHandle* lambda_501a4118_ctor(void* value);
};

// Constructor: stores the wrapped pointer.
PointerHandle* PointerHandle::lambda_501a4118_ctor(void* value)
{
    pointer = value;
    return this;
}
}   // namespace ns_lambda_501a4118_ctor

// @f4 0x140812a00
namespace ns_lambda_501a4118_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_501a4118_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_lambda_501a4118_operator_call

// @f4 0x140812a30
namespace ns_lambda_f6b294cd_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_f6b294cd_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_lambda_f6b294cd_operator_call

// @f4 0x140812c40
namespace ns_lambda_8caff1fb_operator_call {
class VisitedItem;

void BSTObjectArena_Add_BGSSynchronizedAnimationManager(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_8caff1fb_operator_call(VisitedItem* const& item)
{
    BSTObjectArena_Add_BGSSynchronizedAnimationManager(item);
    return 1;
}
}   // namespace ns_lambda_8caff1fb_operator_call

// @f4 0x140812c70
namespace ns_lambda_47fb4189_operator_call {
// src: reasoned name
struct Member {
    char unknown000[1];
};

struct Owner {
    char unknown000[0x40];
    Member member;
};

struct Item {
    char unknown000[0x10];
    char data[1];
};

void BSTScatterTableBase_SetAtImpl_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData(Member* member, Item* item, char* data);

// Hands each item and its data to the owner's member; always continues.
int lambda_47fb4189_operator_call(Owner* const* owner, Item* item)
{
    BSTScatterTableBase_SetAtImpl_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData(&(*owner)->member, item, item->data);
    return 1;
}
}   // namespace ns_lambda_47fb4189_operator_call

// @f4 0x140815010
namespace ns_Find_BGSSynchronizedAnimationManager_3 {
// 0x150-byte record with its id at +0x108.  src: reasoned layout
struct Record {
    uint8_t unk000[0x108];
    uint32_t id;
    uint8_t unk10C[0x44];
};
// Segmented array: blocks of 32 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block {
    Record items[32];
    Block* next;
};

struct SegmentIterator {
    Record* current;
    Block* block;

    SegmentIterator(Record* position, Block* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray {
    void* unk00;
    Block* readBlock;
    void* unk10;
    Block* lastBlock;
    void* unk20;
    Record* writeCursor;
    Record* readCursor;

    inline Record* Normalize(Record* position) const
    {
        Block* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (Record*)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedRecordArray_IndexOfId(SegmentedArray* array, const uint32_t* value)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    Record* end = array->Normalize(array->writeCursor);
    Record* current = it.current;
    Block* block = it.block;
    while (current != end) {
        if (current->id == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (Record*)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_BGSSynchronizedAnimationManager_3

// @f4 0x1408150e0
namespace ns_Find_BGSSynchronizedAnimationManager_4 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4InlineOrHeapFromIndex(const uint32_t* fields, const uint32_t* key, uint32_t start) {
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < fields[4] && result == UINT32_MAX; ++i) {
        const uint32_t* data = (fields[0] & 0x80000000u) ? reinterpret_cast<const uint32_t*>(fields + 2) : *reinterpret_cast<const uint32_t* const*>(fields + 2);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_BGSSynchronizedAnimationManager_4

// @f4 0x140815140
namespace ns_Find_BGSSynchronizedAnimationManager_5 {
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int Find_BGSSynchronizedAnimationManager_3(SearchArray* object, const uint32_t& target)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (object->flags & 0x80000000u)
            entries = object->localEntries;
        else
            entries = object->heapEntries;
        if (entries[i] == target)
            found = (int)i;
    }
    return found;
}
}   // namespace ns_Find_BGSSynchronizedAnimationManager_5

// @f4 0x1408151a0
namespace ns_BSTObjectArena_ForEach_lambda_47fb4189 {
// addr: 0x1408151a0
// src: PC_PDB_2019 0x1408151a0
// src: reasoned layout from the arena and scatter table usage

namespace BSContainer {
enum ForEachResult {
    kContinue = 0,
    kStop = 1
};
}

class BSFixedString {
public:
    const char* data;
};

namespace BGSSynchronizedAnimationManager {
struct SceneEventData {
    char _data[0x50];
};
}

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    char _pad08[8];
    T2 second;
};

struct BSTObjectArenaHeapAlignAlloc16 {
};

struct SceneEventFunctor;

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        char data[0xC00];
        Page* next;
    };

    Page* pHead;        // 00
    Page** ppTail;      // 08
    Page* pCurr;        // 10
    Page* pAvail;       // 18
    char* pCurrAddPos;  // 20
    char* pCurrHeadPos; // 28
    unsigned int Size;  // 30
    unsigned int _pad34;

    BSContainer::ForEachResult BSTObjectArena_ForEach_lambda_47fb4189(SceneEventFunctor& aFunctor) const;
};

bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_3(void* aTable, void* aEntry, unsigned int aHash, BSFixedString const& aKey, BGSSynchronizedAnimationManager::SceneEventData& aValue, void* aPrev);
void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_3(void* aTable);

namespace BSCRC32 {
void GenerateCRC(unsigned int& aResult, unsigned __int64 aValue, unsigned int aSeed);
}

static inline unsigned int SceneEventHash(BSFixedString const& aKey)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)aKey.data, 0);
    return hash;
}

struct BSTScatterTableDefaultKVStorage {
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {
};

template <class Traits>
class BSTScatterTableKernel {
public:
    char _pad00[0x20];
    BSTScatterTableEntry<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData&, BSTScatterTableDefaultKVStorage>* pEntries; // 20

    struct NoOpPreviousValueFunctor {
    };

    template <class Prev>
    bool SetAt(BSTScatterTableEntry<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData&, BSTScatterTableDefaultKVStorage>* aEntry, unsigned int aHash, BSFixedString const& aKey, BGSSynchronizedAnimationManager::SceneEventData& aValue, Prev& aPrev)
    {
        return BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_3(this, aEntry, aHash, aKey, aValue, &aPrev);
    }
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    void Rehash()
    {
        BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_3(this);
    }
public:
    void Insert(BSFixedString const& aKey, BGSSynchronizedAnimationManager::SceneEventData& aValue)
    {
        unsigned int hash = SceneEventHash(aKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor noOp;
        while (!this->template SetAt<typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor>(this->pEntries, hash, aKey, aValue, noOp)) {
            Rehash();
        }
    }
};

typedef BSTScatterTableTraits<
    BSFixedString,
    BGSSynchronizedAnimationManager::SceneEventData&,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<
        BSTScatterTableEntry<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData&, BSTScatterTableDefaultKVStorage>
    >,
    8
> SceneEventTraits;

typedef BSTScatterTableBase<SceneEventTraits> SceneEventTableBase;
typedef BSTScatterTableKernel<SceneEventTraits> SceneEventTableKernel;

typedef BSTObjectArena<
    BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>,
    BSTObjectArenaHeapAlignAlloc16,
    32
> SceneEventArena;

struct SceneEventFunctor {
    void* pOwner;
    bool operator()(BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>& aTuple) const
    {
        ((SceneEventTableBase*)((char*)pOwner + 0x40))->Insert(aTuple.first, aTuple.second);
        return true;
    }
};

BSContainer::ForEachResult SceneEventArena::BSTObjectArena_ForEach_lambda_47fb4189(SceneEventFunctor& aFunctor) const
{
    SceneEventArena::Page* page = pHead;
    unsigned int count = Size;
    char* pos = pCurrHeadPos;
    char* pageEnd = page->data + 0xC00;

    while (count != 0) {
        --count;
        BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>& tuple = *(BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>*)pos;
        if (!aFunctor(tuple)) {
            return (BSContainer::ForEachResult)0;
        }

        pos += 0x60;
        if (pos >= pageEnd) {
            page = page->next;
            if (page) {
                pos = (char*)page;
                pageEnd = page->data + 0xC00;
            }
        }
    }

    return (BSContainer::ForEachResult)1;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_47fb4189

// @f4 0x1408152b0
namespace ns_BSTObjectArena_ForEach_lambda_8caff1fb {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(BSFixedString const& src) throw();
    void* m_pData;
};

struct __declspec(align(16)) NiPoint4 {
    union {
        __m128 m_kValue;
        float m_afValues[4];
    };
};

struct __declspec(align(16)) NiTransform {
    NiPoint4 m_kRow0;
    NiPoint4 m_kRow1;
    NiPoint4 m_kRow2;
    NiPoint4 m_kRow3;

    NiTransform() throw() { m_kRow3.m_afValues[3] = 1.0f; }
    NiTransform(NiTransform const& src) throw()
    {
        _mm_store_ps(m_kRow0.m_afValues, _mm_load_ps(src.m_kRow0.m_afValues));
        _mm_store_ps(m_kRow1.m_afValues, _mm_load_ps(src.m_kRow1.m_afValues));
        _mm_store_ps(m_kRow2.m_afValues, _mm_load_ps(src.m_kRow2.m_afValues));
        m_kRow3.m_afValues[3] = 1.0f;
        _mm_store_ps(m_kRow3.m_afValues, _mm_load_ps(src.m_kRow3.m_afValues));
    }
};

class BGSSynchronizedAnimationManager {
public:
    struct __declspec(align(16)) SceneEventData {
        NiTransform m_kTransform;
        uint32_t m_uiUnk40;
        BSFixedString m_kName;
    };
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <int N>
struct BSTObjectArenaScrapAlignAlloc {
    void* m_pAlloc;
};

template <int N>
struct BSTObjectArenaHeapAlignAlloc {
    void* m_pAlloc;
};

struct CopySceneEventsFunctor;

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T m_kItems[N];
        Page* m_pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

private:
    void* Reserve();

    friend struct CopySceneEventsFunctor;
};

typedef BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData> SceneEvent;
typedef BSTObjectArena<SceneEvent, BSTObjectArenaScrapAlignAlloc<16>, 32> SceneEventArena;
typedef BSTObjectArena<SceneEvent, BSTObjectArenaHeapAlignAlloc<16>, 32> SceneEventHeapArena;

struct CopySceneEventsFunctor {
    SceneEventHeapArena* m_pArena;

    BSContainer::ForEachResult operator()(SceneEvent const& item) const
    {
        SceneEvent* p = static_cast<SceneEvent*>(m_pArena->Reserve());
        if (p) {
            new (p) SceneEvent(item);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1408152b0
BSContainer::ForEachResult BSTObjectArena_ForEach_lambda_8caff1fb(SceneEventArena const* self, CopySceneEventsFunctor const& aFunctor)
{
    SceneEventArena::Page* page = self->pHead;
    uint32_t count = self->Size;
    SceneEvent* item = reinterpret_cast<SceneEvent*>(self->pCurrHeadPos);
    SceneEvent* end = page->m_kItems + 32;

    if (!count) {
        return BSContainer::kContinue;
    }

    while (count--) {
        if (aFunctor(*item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
        ++item;
        if (item >= end) {
            page = page->m_pNext;
            if (!page) {
                continue;
            }
            item = reinterpret_cast<SceneEvent*>(page);
            end = reinterpret_cast<SceneEvent*>(page->m_kItems + 32);
        }
    }

    return BSContainer::kContinue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_8caff1fb

// @f4 0x140815380
namespace ns_BSTObjectArena_ForEach_lambda_f37ef498 {
void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t& auiCRC, const void* apData, uint32_t auiSize, uint32_t auiSeed);

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct SceneEventData {
    uint64_t unk00;
    uint64_t data[8];
    uint32_t hashOrId;
    uint32_t unk4C;
    uint64_t unk50;
};

struct SceneEventEntry {
    uint64_t key;
    uint64_t pad08;
    uint64_t data[8];
    uint32_t hashOrId;
    uint32_t pad54;
    uint64_t pad58;
};

struct SceneEventFunctor {
    uint32_t*& outHashes;
    int32_t& outIndex;

    BSContainer::ForEachResult operator()(const SceneEventEntry& entry) const {
        outHashes[outIndex++] = entry.hashOrId;
        BSCRC32_GenerateCRC_u_int_void_u_int_u_int(outHashes[outIndex++], entry.data, 0x40, 0);
        return BSContainer::kContinue;
    }
};

struct SceneEventArena {
    struct Page {
        SceneEventEntry items[32];
        Page* pNext;
    };

    uint64_t allocatorBase;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    BSContainer::ForEachResult BSTObjectArena_ForEach_lambda_f37ef498(const SceneEventFunctor& aFunctor) const;
};

// src: PC_PDB_2019 0x140815380
BSContainer::ForEachResult SceneEventArena::BSTObjectArena_ForEach_lambda_f37ef498(const SceneEventFunctor& aFunctor) const {
    Page* pPage = pHead;
    const SceneEventEntry* pEntry = reinterpret_cast<const SceneEventEntry*>(pCurrHeadPos);
    const SceneEventEntry* pPageEnd = pPage->items + 32;
    uint32_t remaining = Size;

    while (remaining != 0) {
        --remaining;
        if (aFunctor(*pEntry) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
        ++pEntry;
        if (pEntry >= pPageEnd) {
            pPage = pPage->pNext;
            if (pPage) {
                pEntry = pPage->items;
                pPageEnd = pPage->items + 32;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_f37ef498

// @f4 0x140815450
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS_2;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int ChangeRegistrationForTransformDelta_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager* owner, void** visitor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = ChangeRegistrationForTransformDelta_operator_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager

// @f4 0x140815570
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_BGSSynchronizedAnimationManager {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_BGSSynchronizedAnimationManager: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result {
public:
    virtual ~Result();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(Result* a_result, void* a_arg);

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_BGSSynchronizedAnimationManager(void* a_arg);
};

void Object::IAnimationGraphManagerHolder_ForEachAnimationGraph_BGSSynchronizedAnimationManager(void* a_arg)
{
    Result* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(result, a_arg);
    }
    Result* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_BGSSynchronizedAnimationManager

// @f4 0x1408155c0
namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager {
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
bool BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager

// @f4 0x140815630
namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_2 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_2

// @f4 0x1408156a0
namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_3 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_3(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_3

// @f4 0x140815710
namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_4 {
struct HashNode {
    uint64_t key;
    uint64_t unk08;
    HashNode* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t bucketMask;
    uint64_t unk08;
    HashNode* end;
    uint64_t unk18;
    HashNode* buckets;
};

void BGSSynchronizedAnimationManager_SceneEventData_operator_assign(void* out, uint64_t value);

bool BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_4(HashTable* table, HashNode* buckets, uint32_t hash, uint64_t* key, void* out)
{
    HashNode* found = nullptr;
    if (buckets != nullptr)
    {
        uint64_t index = (uint64_t)(table->bucketMask - 1) & hash;
        HashNode* node = &buckets[index];
        if (node != nullptr && node->next != nullptr)
        {
            do
            {
                if (node->key == *key)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != nullptr && node != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        BGSSynchronizedAnimationManager_SceneEventData_operator_assign(out, found->unk08);
    return any;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_4

// @f4 0x140815780
namespace ns_IsInArray_BGSSynchronizedAnimationManager {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BGSSynchronizedAnimationManager(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BGSSynchronizedAnimationManager

// @f4 0x1408157e0
namespace ns_IsInArray_BGSSynchronizedAnimationManager_2 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BGSSynchronizedAnimationManager_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BGSSynchronizedAnimationManager_2

// @f4 0x140815840
namespace ns_IsInArray_BGSSynchronizedAnimationManager_3 {
struct KeyArrayStorage
{
    const int32_t* entries;
    uint32_t capacity;
};

struct KeyCollection
{
    const void* vtable;
    KeyArrayStorage storage;
    uint32_t count;
};

bool IsInArray_BGSSynchronizedAnimationManager_3(const KeyCollection* collection, const int32_t& key)
{
    const uint32_t count = collection->count;
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t offset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* entries = reinterpret_cast<const uint8_t*>(collection->storage.entries);
            if (*reinterpret_cast<const int32_t*>(entries + offset) == key)
                foundIndex = static_cast<int32_t>(index);
            ++index;
            offset += sizeof(key);
        } while (index < count);
    }

    return foundIndex != -1;
}
}   // namespace ns_IsInArray_BGSSynchronizedAnimationManager_3

// @f4 0x1408158a0
namespace ns_IsInArray_BGSSynchronizedAnimationManager_4 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

bool IsInArray_BGSSynchronizedAnimationManager_4(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace ns_IsInArray_BGSSynchronizedAnimationManager_4

// @f4 0x140815900
namespace ns_BSTScatterTableBase_KillTable_void_u_int_SyncData_bool {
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

void BSTScatterTableBase_KillTable_void_u_int_SyncData_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_SyncData_bool

// @f4 0x1408159c0
namespace ns_BSTScatterTableBase_KillTable_void_SubgraphIdentifier_SyncData_bool {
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

void BSTScatterTableBase_KillTable_void_SubgraphIdentifier_SyncData_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace ns_BSTScatterTableBase_KillTable_void_SubgraphIdentifier_SyncData_bool

// @f4 0x140815a80
namespace ns_BSTScatterTableBase_KillTable_BGSSynchronizedAnimationManager {
struct FixedString
{
    const char* text;
};

struct HashEntry
{
    FixedString key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(FixedString* key);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

typedef void (*EntryCleanup)(const FixedString& key, void* value);

void BSTScatterTableBase_KillTable_BGSSynchronizedAnimationManager(HashTable* table, EntryCleanup cleanup, bool releaseStorage)
{
    HashEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next)
            {
                cleanup(entry->key, entry->value);
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
            ++entry;
        }
        if (releaseStorage)
        {
            HashEntry* allocation = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->nextFree = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSSynchronizedAnimationManager

// @f4 0x140815b40
namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_SyncData_bool {
struct HashTable;
struct BucketEntry;
struct BucketObject;

void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_3(HashTable*);
void BSTObjectArena_Clear_BGSSynchronizedAnimationManager(BucketObject*, uint8_t);
void MemoryManager_Deallocate(void* global, void* block, int mode);
void MemoryManager_UpdateInitState(void* global, void* flag);

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

struct BucketTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    BucketEntry* entries;
};

struct BucketEntry {
    uint64_t unk00;
    BucketObject* object;
    int64_t unk10;
};

struct BucketObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

int BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_SyncData_bool(BucketTable* self, void* unused, bool freeAll)
{
    BucketEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                BucketObject* object = entry->object;
                if (object != nullptr)
                {
                    BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_3((HashTable*)&object->unk40);
                    BSTObjectArena_Clear_BGSSynchronizedAnimationManager(object, 1);
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
                }
                entry->unk10 = 0;
            }
            ++entry;
        }
        if (freeAll)
        {
            BucketEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_SyncData_bool

// @f4 0x140815c50
namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager(HashTable* table, HashEntry* entries);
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
bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager

// @f4 0x140815dc0
namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2 {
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

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_2(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2

// @f4 0x140815f30
namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_3 {
typedef void* PtrT;
struct FixedStr { const void* pData; };
extern "C" {
void BSFixedString_ctor_BSFixedString(FixedStr* dst, const FixedStr* src);
void BGSSynchronizedAnimationManager_SceneEventData_operator_assign(void* dst, const void* src);
}
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_BGSSynchronizedAnimationManager(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const PtrT* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    PtrT value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const PtrT& newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey); value = (void*)&newValue; next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const PtrT* value);
};

// src: PC_PDB_2019 0x140815f30
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const PtrT* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BGSSynchronizedAnimationManager_SceneEventData_operator_assign(cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BGSSynchronizedAnimationManager(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BGSSynchronizedAnimationManager(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_3

// @f4 0x1408160a0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager

// @f4 0x140816130
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager_2

// @f4 0x1408161c0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager_3 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_3(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_3(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSynchronizedAnimationManager_3

// @f4 0x140816250
namespace ns_BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_VisithkbGraphFunctor_GetAnimTimeFunctor {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

extern __declspec(thread) uint32_t etMemContextS_2;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();
void** BShkbAnimationGraph_GetGraphTypeImpl(void* entry) throw();
void GetAnimTimeFunctor_operator_call(void* target, void* entry) throw();

extern void* BShkbAnimationGraph_GraphTypeName;

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

// Sets the thread's current context id for the lifetime of the scope.
struct ScopedThreadContext {
    ScopedThreadContext(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedThreadContext() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// A one-slot small array of entry pointers (inline storage while the top capacity bit is set).
struct EntrySmallArray {
    uint32_t capacity;
    union {
        void** heapData;
        void* localData[1];
    };
    BSTArrayBase count;

    void** GetData() { return (capacity & 0x80000000) ? localData : heapData; }
};

struct EntryQueue {
    char pad00[0x40];
    EntrySmallArray entries;
    char pad58[0xc8 - 0x58];
    BSSpinLock lock;
    char padD0[0x8];
    uint32_t currentIndex;
};

// src: reasoned name (passes the current queue entry to the target when it is of the expected type)
void ProcessCurrentEntry(EntryQueue* queue, void** target)
{
    ScopedThreadContext context(0x73);
    BSAutoLock guard(&queue->lock);
    uint32_t index = queue->currentIndex;
    if (index < queue->entries.count.size) {
        void** slot = &queue->entries.GetData()[index];
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            GetAnimTimeFunctor_operator_call(*target, *slot);
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_VisithkbGraphFunctor_GetAnimTimeFunctor

// @f4 0x140816370
namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_BGSSynchronizedAnimationManager {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

template <class Event>
class BSTEventSource;

class BSTransformDeltaEvent;

// A BSTArray<BSTEventSource<BSTransformDeltaEvent>*> on the heap allocator.  src: PC_PDB_2019 0x140816370
class Unknown {
public:
    // The copy constructor.  src: PC_PDB_2019 0x140816370
    Unknown* BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_BGSSynchronizedAnimationManager(const Unknown& aCopy);

    BSTEventSource<BSTransformDeltaEvent>* const* begin() const
    {
        BSTEventSource<BSTransformDeltaEvent>* const* first = nullptr;
        if (base.size) {
            first = static_cast<BSTEventSource<BSTransformDeltaEvent>* const*>(allocator.data);
        }
        return first;
    }
    BSTEventSource<BSTransformDeltaEvent>* const* end() const
    {
        BSTEventSource<BSTransformDeltaEvent>* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BSTEventSource<BSTransformDeltaEvent>* const*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(BSTEventSource<BSTransformDeltaEvent>*));
    }

    void Add(BSTEventSource<BSTransformDeltaEvent>* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSTEventSource<BSTransformDeltaEvent>*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BSTEventSource<BSTransformDeltaEvent>**>(allocator.data) + index) BSTEventSource<BSTransformDeltaEvent>*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown* Unknown::BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_BGSSynchronizedAnimationManager(const Unknown& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    BSTEventSource<BSTransformDeltaEvent>* const* item = aCopy.begin();
    BSTEventSource<BSTransformDeltaEvent>* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_BGSSynchronizedAnimationManager

// @f4 0x140816460
namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_void {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_void(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_void

// @f4 0x140816480
namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern void BSTAlignedHeapArrayAllocatorBase_ctor(void*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedArrayFor150ByteEntries(uint8_t* fields, uint32_t count) {
    BSTAlignedHeapArrayAllocatorBase_ctor(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x150);
    return fields;
}
}   // namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_ctor

// @f4 0x1408164e0
namespace ns_BSTArray_ctor_BGSSynchronizedAnimationManager {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_BGSSynchronizedAnimationManager(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_BGSSynchronizedAnimationManager

// @f4 0x140816510
namespace ns_BSTArray_ctor_BGSSynchronizedAnimationManager_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSSynchronizedAnimationManager_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSSynchronizedAnimationManager_2

// @f4 0x1408166d0
namespace ns_BSTObjectArena_ctor_BGSSynchronizedAnimationManager {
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

void* BSTObjectArena_ctor_BGSSynchronizedAnimationManager(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_BGSSynchronizedAnimationManager

// @f4 0x140816730
namespace ns_BSTObjectArena_ctor_BGSSynchronizedAnimationManager_2 {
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

void* BSTObjectArena_ctor_BGSSynchronizedAnimationManager_2(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_BGSSynchronizedAnimationManager_2

// @f4 0x140816770
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_ctor {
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

void* BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_ctor(void* apArg1)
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
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_ctor

// @f4 0x1408168c0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData {
// src: reasoned name. A BSFixedString followed by a pointer-sized value.
struct NamedValuePair {
    void* name;   // 00  BSFixedString handle
    void* value;  // 08
};

void BSFixedString_ctor_BSFixedString(NamedValuePair* string, const char* text);  // BSFixedString's constructor from text

// src: reasoned name (one instance of a pair constructor, written out as a free function). Makes the name from
// the text, stores the value and returns the pair.
NamedValuePair* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData(NamedValuePair* pair, const char* text, void* value)
{
    BSFixedString_ctor_BSFixedString(pair, text);
    pair->value = value;
    return pair;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData

// @f4 0x140816930
namespace ns_BSTScatterTableEntry_ctor_BGSSynchronizedAnimationManager {
// src: reasoned name. A name and two pointer-sized values.
struct NamedPair930 {
    void* name;    // 00
    void* first;   // 08
    void* second;  // 10
};

void BSFixedString_ctor_BSFixedString(void* name, const void* source);  // builds the name

// src: reasoned name (a constructor, written out). Builds the name from the source and keeps the two values;
// returns the object.
NamedPair930* BSTScatterTableEntry_ctor_BGSSynchronizedAnimationManager(NamedPair930* object, void* second, const void* source, void* first)
{
    BSFixedString_ctor_BSFixedString(&object->name, source);
    object->first = first;
    object->second = second;
    return object;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSSynchronizedAnimationManager

// @f4 0x140816ae0
namespace ns_BSTSmallArray_ctor_BGSSynchronizedAnimationManager {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_BGSSynchronizedAnimationManager(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_ctor_BGSSynchronizedAnimationManager

// @f4 0x140816b40
namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager {
class BSFixedString {
public:
    BSFixedString(const BSFixedString&);
    void* data;
};

// Four aligned rows. The last component is forced to 1, then the source row overwrites it.
// src: reasoned from the movaps copy and the 1.0f store.
struct __declspec(align(16)) Rows {
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
    Rows(const Rows& other);
};

Rows::Rows(const Rows& other) {
    _mm_store_ps(&row0.m128_f32[0], _mm_load_ps(&other.row0.m128_f32[0]));
    _mm_store_ps(&row1.m128_f32[0], _mm_load_ps(&other.row1.m128_f32[0]));
    _mm_store_ps(&row2.m128_f32[0], _mm_load_ps(&other.row2.m128_f32[0]));
    row3.m128_f32[3] = 1.0f;
    _mm_store_ps(&row3.m128_f32[0], _mm_load_ps(&other.row3.m128_f32[0]));
}

// Copies a keyed transform and its name. src: reasoned from the movaps copy and the string constructor.
struct __declspec(align(16)) KeyedTransform {
    uint64_t key;
    Rows rows;
    float extra;
    BSFixedString name;
    KeyedTransform(const KeyedTransform& other);
};

KeyedTransform::KeyedTransform(const KeyedTransform& other)
    : key(other.key), rows(other.rows), extra(other.extra), name(other.name) {}
}   // namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager

// @f4 0x140816ba0
namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager_2 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString&);
    ~BSFixedString();

private:
    const char* data;
};

class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(rows[0].m128_f32, _mm_load_ps(other.rows[0].m128_f32));
        _mm_store_ps(rows[1].m128_f32, _mm_load_ps(other.rows[1].m128_f32));
        _mm_store_ps(rows[2].m128_f32, _mm_load_ps(other.rows[2].m128_f32));
    }

    __m128 rows[3];
};

class NiTransform
{
public:
    NiTransform(const NiTransform& other) : rotation(other.rotation), scale(1.0f)
    {
        // Translation and scale share the last SIMD lane group.
        _mm_store_ps(&translation.x, _mm_load_ps(&other.translation.x));
    }

    NiMatrix3 rotation;
    NiPoint3 translation;
    float scale;
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        SceneEventData(const SceneEventData& other)
            : transform(other.transform), eventFlags(other.eventFlags), eventName(other.eventName)
        {}

        NiTransform transform;
        unsigned int eventFlags;
        BSFixedString eventName;
    };
};

struct SubgraphIdentifier
{
    unsigned __int64 value;
};

template <class First, class Second>
struct BSTTuple
{
    BSTTuple(const First&, const Second&);

    First first;
    Second second;
};

// src: PDB 1.10.155
template <>
BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>::BSTTuple(
    const SubgraphIdentifier& key, const BGSSynchronizedAnimationManager::SceneEventData& value)
    : first(key), second(value)
{}
}   // namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager_2

// @f4 0x140816c00
namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager_3 {
struct Object {
    uint64_t unk00;
};

struct Transform {
    uint64_t unk00;
    uint64_t unk08;
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
    uint32_t unk50;
    uint32_t unk54;
    Object name;
};

void BSFixedString_ctor_BSFixedString_2(Transform* destination, const Transform* source);
extern "C" void BSFixedString_ctor_BSFixedString(Object* destination, const Object* source);

Transform* BSTTuple_ctor_BGSSynchronizedAnimationManager(Transform* destination, const Transform* source)
{
    BSFixedString_ctor_BSFixedString_2(destination, source);
    _mm_store_ps(destination->row0.m128_f32, _mm_load_ps(source->row0.m128_f32));
    _mm_store_ps(destination->row1.m128_f32, _mm_load_ps(source->row1.m128_f32));
    _mm_store_ps(destination->row2.m128_f32, _mm_load_ps(source->row2.m128_f32));
    destination->row3.m128_f32[3] = 1.0f;
    _mm_store_ps(destination->row3.m128_f32, _mm_load_ps(source->row3.m128_f32));
    destination->unk50 = source->unk50;
    BSFixedString_ctor_BSFixedString(&destination->name, &source->name);
    return destination;
}
}   // namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager_3

// @f4 0x140816c60
namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager_4 {
struct Object {
    uint64_t unk00;
};

struct Transform {
    uint64_t unk00;
    uint64_t unk08;
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
    uint32_t unk50;
    uint32_t unk54;
    Object name;
};

void BSFixedString_ctor_BSFixedString(Transform* destination, const Transform* source);
extern "C" void BSFixedString_ctor_BSFixedString(Object* destination, const Object* source);

Transform* BSTTuple_ctor_BGSSynchronizedAnimationManager(Transform* destination, const Transform* source)
{
    BSFixedString_ctor_BSFixedString(destination, source);
    _mm_store_ps(destination->row0.m128_f32, _mm_load_ps(source->row0.m128_f32));
    _mm_store_ps(destination->row1.m128_f32, _mm_load_ps(source->row1.m128_f32));
    _mm_store_ps(destination->row2.m128_f32, _mm_load_ps(source->row2.m128_f32));
    destination->row3.m128_f32[3] = 1.0f;
    _mm_store_ps(destination->row3.m128_f32, _mm_load_ps(source->row3.m128_f32));
    destination->unk50 = source->unk50;
    BSFixedString_ctor_BSFixedString(&destination->name, &source->name);
    return destination;
}
}   // namespace ns_BSTTuple_ctor_BGSSynchronizedAnimationManager_4

// @f4 0x140816cc0
namespace ns_BSTTuple_ctor_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData {
extern "C" void BSFixedString_ctor_BSFixedString(void* dst, void* src);

struct Cls {
    uint8_t unk00[0x10];
    uint8_t m10[0x10];
    uint8_t m20[0x10];
    uint8_t m30[0x10];
    uint8_t m40[0x10];
    float f50;
    uint8_t unk54[4];
    uint8_t m58[0x48];
};

extern "C" Cls* BSTTuple_ctor_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData(Cls* self, void* a2, uint8_t* src)
{
    BSFixedString_ctor_BSFixedString(self, a2);
    __m128 x0 = _mm_load_ps(reinterpret_cast<const float*>(src));
    _mm_store_ps(reinterpret_cast<float*>(self->m10), x0);
    __m128 x1 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(self->m20), x1);
    __m128 x2 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(self->m30), x2);
    *reinterpret_cast<uint32_t*>(self->unk00 + 0x4c) = 0x3f800000U;
    __m128 x3 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(self->m40), x3);
    self->f50 = *reinterpret_cast<float*>(src + 0x40);
    BSFixedString_ctor_BSFixedString(self->m58, src + 0x48);
    return self;
}
}   // namespace ns_BSTTuple_ctor_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData

// @f4 0x140816d50
namespace ns_CharacterData_ctor_CharacterData {
// src: PC_PDB_2019 0x140816d50
// CharacterData::CharacterData(CharacterData const&) - Shared/Animation/BGSSynchronizedAnimationManager.cpp

class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);
    const char* m_data;
};

class BSTransformDeltaEvent;
template <class T> class BSTEventSource;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray(const BSTArray& rhs);
    void* m_data;
    uint32_t m_capacity;
    uint32_t m_padA;
    uint32_t m_size;
    uint32_t m_padB;
};

struct NiTransform {
    __m128 m_row0;
    __m128 m_row1;
    __m128 m_row2;
    float m_x;
    float m_y;
    float m_z;
    float m_fScale;

    NiTransform(const NiTransform& o) {
        _mm_store_ps(reinterpret_cast<float*>(&m_row0), _mm_load_ps(reinterpret_cast<const float*>(&o.m_row0)));
        _mm_store_ps(reinterpret_cast<float*>(&m_row1), _mm_load_ps(reinterpret_cast<const float*>(&o.m_row1)));
        _mm_store_ps(reinterpret_cast<float*>(&m_row2), _mm_load_ps(reinterpret_cast<const float*>(&o.m_row2)));
        m_fScale = 1.0f;
        _mm_store_ps(&m_x, _mm_load_ps(&o.m_x));
    }
    NiTransform() {}
};

struct CharacterData {
    NiTransform InitialMarkMS;
    NiTransform CurrentOffsetMS;
    NiTransform CurrentTransWS;
    NiTransform UpdateDelta;
    BSFixedString sEventName;
    uint32_t hRefr;
    uint32_t m_pad0;
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator> DeltaTransformSourceA;
    BSFixedString AnimationName;
    float LastFrameZTranslation;
    float LastFrameZDelta;
    uint32_t uiStoredCollisionGroup;
    int CharacterStateType;
    bool bMarkComputed;
    bool bLead;
    bool bAddedToScene;
    bool bRemovedEarly;
    bool bFlaggedForEarlyRemoval;
    bool bForcedTo3rdPerson;

    CharacterData(const CharacterData& that);
};

CharacterData::CharacterData(const CharacterData& that)
  : InitialMarkMS(that.InitialMarkMS),
    CurrentOffsetMS(that.CurrentOffsetMS),
    CurrentTransWS(that.CurrentTransWS),
    UpdateDelta(that.UpdateDelta),
    sEventName(that.sEventName),
    hRefr(that.hRefr),
    DeltaTransformSourceA(that.DeltaTransformSourceA),
    AnimationName(that.AnimationName),
    LastFrameZTranslation(that.LastFrameZTranslation),
    LastFrameZDelta(that.LastFrameZDelta),
    uiStoredCollisionGroup(that.uiStoredCollisionGroup),
    CharacterStateType(that.CharacterStateType),
    bMarkComputed(that.bMarkComputed),
    bLead(that.bLead),
    bAddedToScene(that.bAddedToScene),
    bRemovedEarly(that.bRemovedEarly),
    bFlaggedForEarlyRemoval(that.bFlaggedForEarlyRemoval),
    bForcedTo3rdPerson(that.bForcedTo3rdPerson)
{
}
}   // namespace ns_CharacterData_ctor_CharacterData

// @f4 0x1408170b0
namespace ns_BGSSynchronizedAnimationManager_SceneEventData_ctor_BGSSynchronizedAnimationManager_SceneEventData {
class BSFixedString_ctor_BSFixedString_
{
public:
    BSFixedString_ctor_BSFixedString_(const BSFixedString_ctor_BSFixedString_& other) throw();
    const char* data;
};

struct Record
{
    __m128 a;                               // 0x00
    __m128 b;                               // 0x10
    __m128 c;                               // 0x20
    __m128 d;                               // 0x30
    uint32_t e;                             // 0x40
    BSFixedString_ctor_BSFixedString_ name;       // 0x48
};

Record* BSFixedString_ctor_BSFixedString(BSFixedString_ctor_BSFixedString_* self, const BSFixedString_ctor_BSFixedString_* src);

Record* BGSSynchronizedAnimationManager_SceneEventData_ctor(Record* self, const Record* o)
{
    _mm_store_ps((float*)&self->a, _mm_load_ps((float*)&o->a));
    _mm_store_ps((float*)&self->b, _mm_load_ps((float*)&o->b));
    _mm_store_ps((float*)&self->c, _mm_load_ps((float*)&o->c));
    ((float*)&self->d)[3] = 1.0f;
    _mm_store_ps((float*)&self->d, _mm_load_ps((float*)&o->d));
    self->e = o->e; BSFixedString_ctor_BSFixedString(&self->name,&o->name); return self;
}
}   // namespace ns_BGSSynchronizedAnimationManager_SceneEventData_ctor_BGSSynchronizedAnimationManager_SceneEventData

// @f4 0x140817100
namespace ns_SyncData_ctor {
class BSFixedString;

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData;
};

template <class T1, class T2>
struct BSTTuple;

template <unsigned int ALIGN>
struct BSTObjectArenaHeapAlignAlloc
{
};

template <unsigned int ALIGN>
struct BSTObjectArenaScrapAlignAlloc
{
    void* pAllocator;
};

template <class T, class Alloc, unsigned int PAGE>
class BSTObjectArena : public Alloc
{
public:
    struct Page;

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct Sentinel;
extern Sentinel BSTScatterTableKernel_deadbeef_170;   // deadbeef (scatter-table end-of-list sentinel)

// BSTHashMap<BSFixedString,SceneEventData&,BSTDefaultScatterTable>
#pragma pack(push, 4)
struct HashMap
{
    HashMap() : uiSize(0), uiFreeCount(0), uiFreeOffset(0), pSentinel(&BSTScatterTableKernel_deadbeef_170), pTable(0) {}

    char pad00[0x0c];
    unsigned int uiSize;                // 0x0c
    unsigned int uiFreeCount;           // 0x10
    unsigned int uiFreeOffset;          // 0x14
    Sentinel* pSentinel;      // 0x18
    char pad20[8];
    void* pTable;                       // 0x28
};
#pragma pack(pop)

typedef BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData> SceneTuple;
typedef BSTObjectArena<SceneTuple, BSTObjectArenaScrapAlignAlloc<16>, 32> ScrapArena;
typedef BSTObjectArena<SceneTuple, BSTObjectArenaHeapAlignAlloc<16>, 32> HeapArena;

class SyncData;

// stand-ins for the two [this] lambdas passed to BSTObjectArena::ForEach (callees bound by address)
struct AddEntryFn { SyncData* pThis; };
struct BuildLookupFn { SyncData* pThis; };

void BSTObjectArena_ForEach_lambda_8caff1fb(const ScrapArena* arena, AddEntryFn* fn);
void BSTObjectArena_ForEach_lambda_47fb4189(HeapArena* arena, BuildLookupFn* fn);

class SyncData
{
public:
    SyncData(const ScrapArena& arEventToSceneDataM);

    HeapArena EventToSceneDataM;          // 0x00
    HashMap EventToSceneDataLookup;       // 0x38
    unsigned int EventToSceneCRC;                   // 0x68
};

// src: PC_PDB_2019 0x140817100
SyncData::SyncData(const ScrapArena& arEventToSceneDataM)
{
    {
        AddEntryFn addEntry = { this };
        BSTObjectArena_ForEach_lambda_8caff1fb(&arEventToSceneDataM, &addEntry);
    }
    {
        BuildLookupFn buildLookup = { this };
        BSTObjectArena_ForEach_lambda_47fb4189(&EventToSceneDataM, &buildLookup);
    }
}
}   // namespace ns_SyncData_ctor

// @f4 0x1408171b0
namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSourceBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSourceBSTransformDeltaEventPtrArray::BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1408171f0
namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_dtor {
void BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);

void BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_dtor(void* apArg1)
{
    BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(apArg1);
}
}   // namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_dtor

// @f4 0x140817220
namespace ns_BSTArray_dtor_BGSSynchronizedAnimationManager {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_dtor_BGSSynchronizedAnimationManager();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_dtor_BGSSynchronizedAnimationManager()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_BGSSynchronizedAnimationManager

// @f4 0x140817260
namespace ns_BSTArray_dtor_BGSSynchronizedAnimationManager_2 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem {
    virtual ~RefCountedItem();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_BGSSynchronizedAnimationManager_2(RefCountedItemArray* array)
{
    RefCountedItem** items = static_cast<RefCountedItem**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_BGSSynchronizedAnimationManager_2

// @f4 0x1408173d0
namespace ns_BSTObjectArena_dtor_BGSSynchronizedAnimationManager {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr { void* s; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { uint8_t pad00[0x58]; FixedStr str; };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    void* alloc; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        ScrapHeap_Deallocate(alloc, cur); head = next;
    }
    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages to the pool allocator.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~Item(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; ScrapHeap_Deallocate(alloc, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BGSSynchronizedAnimationManager

// @f4 0x140817630
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_dtor {
void BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Clear(void*, unsigned char);
void BSTObjectArenaScrapAllocBase_dtor(void*);

void BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_dtor(void* apArg1)
{
    BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Clear(apArg1, 1);
    BSTObjectArenaScrapAllocBase_dtor(apArg1);
}
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_dtor

// @f4 0x140817690
namespace ns_BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager {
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

void BSTScatterTableKernel_NoOpFunctor_u_int_SyncData(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_SyncData(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager

// @f4 0x140817750
namespace ns_BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_2 {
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

void BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_2

// @f4 0x140817810
namespace ns_BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_3 {
// One chained hash-table slot.
struct HashEntry
{
    void* key;        // 00
    void* value;      // 08
    HashEntry* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable
{
    int unk00;
    uint32_t count;    // 04
    uint32_t limit;    // 08
    uint32_t unk0C;    // 0C
    void* end;         // 10
    int unk18;
    HashEntry* buckets;  // 20
};

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData(HashEntry* entry, void* value);
void BSFixedString_dtor(HashEntry* entry);
void MemoryManager_UpdateInitState(void* global, void* flag);
void MemoryManager_Deallocate(void* global, void* block, int mode);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_3(HashTable* table)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData(entry, entry->value);
                entry->next = 0;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }
        entry = table->buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entry, 0);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_3

// @f4 0x1408179f0
namespace ns_BSTSmallArray_dtor_BGSSynchronizedAnimationManager {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTSmallArray_dtor_BGSSynchronizedAnimationManager();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTSmallArray_dtor_BGSSynchronizedAnimationManager()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_dtor_BGSSynchronizedAnimationManager

// @f4 0x140817a60
namespace ns_BSTTuple_dtor_BGSSynchronizedAnimationManager {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct MemberChain {
    char unk0[0x58];  // 0
    char part58[8];    // 58
};

void BSFixedString_dtor(void* part);  // destroys one member
void BSFixedString_dtor(MemberChain* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void BSTTuple_dtor_BGSSynchronizedAnimationManager(MemberChain* object)
{
    BSFixedString_dtor(object->part58);
    BSFixedString_dtor(object);
}
}   // namespace ns_BSTTuple_dtor_BGSSynchronizedAnimationManager

// @f4 0x140817a80
namespace ns_CharacterData_dtor {
struct HashEntry;

struct Object
{
    void* data;
};

struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct OwnerObject
{
    uint64_t unk00[32];
    Object firstString;
    uint64_t unk108;
    HeapArray array;
    Object secondString;
};
void BSFixedString_dtor(HashEntry*);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

static inline void ClearArray(HeapArray* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

void CharacterData_dtor(OwnerObject* self)
{
    BSFixedString_dtor((HashEntry*)&self->secondString);
    ClearArray(&self->array);
    BSTArrayBase_dtor(&self->array.base);
    BSTArrayHeapAllocator_dtor(&self->array.allocator);
    BSFixedString_dtor((HashEntry*)&self->firstString);
}
}   // namespace ns_CharacterData_dtor

// @f4 0x140817b20
namespace ns_SyncData_dtor {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x40];
    void* part;  // 40
};

void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_3(void* part);  // works on the part
void BSTObjectArena_Clear_BGSSynchronizedAnimationManager(Record* record, bool flag);  // the follow-up

// src: reasoned name. Works on the part at +0x40, then runs 0x140819340 with true.
void SyncData_dtor(Record* record)
{
    BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_3(&record->part);
    BSTObjectArena_Clear_BGSSynchronizedAnimationManager(record, true);
}
}   // namespace ns_SyncData_dtor

// @f4 0x140817b60
namespace ns_BSTSmartPointer_operator_assign_BGSSynchronizedAnimationInstance {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_BGSSynchronizedAnimationInstance(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_BGSSynchronizedAnimationInstance(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSSynchronizedAnimationInstance

// @f4 0x140817bd0
namespace ns_BGSSynchronizedAnimationManager_SceneEventData_operator_assign {
struct NameString {
    void BSFixedString_operator_assign_BSFixedString(const NameString& other);

    const char* data;
};

struct Channel {
    void AssignReversed(const Channel& other) {
        uint32_t newType = other.type;
        float newZ = other.z;
        float newY = other.y;
        float newX = other.x;
        type = newType;
        x = newX;
        y = newY;
        z = newZ;
    }

    void Assign(const Channel& other) {
        uint32_t newType = other.type;
        float newX = other.x;
        float newY = other.y;
        float newZ = other.z;
        type = newType;
        x = newX;
        y = newY;
        z = newZ;
    }

    uint32_t type;
    float x;
    float y;
    float z;
};

struct EffectSetting {
    EffectSetting& BGSSynchronizedAnimationManager_SceneEventData_operator_assign(const EffectSetting& other);

    Channel channels[3];
    uint32_t values[5];
    uint32_t unk44;
    NameString name;
};

// Copies the setting.
EffectSetting& EffectSetting::BGSSynchronizedAnimationManager_SceneEventData_operator_assign(const EffectSetting& other) {
    channels[0].AssignReversed(other.channels[0]);
    channels[1].Assign(other.channels[1]);
    channels[2].Assign(other.channels[2]);
    for (int i = 0; i < 5; ++i) {
        values[i] = other.values[i];
    }
    name.BSFixedString_operator_assign_BSFixedString(other.name);
    return *this;
}
}   // namespace ns_BGSSynchronizedAnimationManager_SceneEventData_operator_assign

// @f4 0x140817f70
namespace ns_BSContainer_HashMapDeleter_unsigned_int_SyncData_operator_call {
extern "C" void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_3(void* self);
extern "C" void BSTObjectArena_Clear_BGSSynchronizedAnimationManager(void* self, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" int BSContainer_HashMapDeleter_unsigned_int_SyncData_operator_call(void* a1, void* a2, void* a3)
{
    if (a3 != nullptr) {
        BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_3(reinterpret_cast<uint8_t*>(a3) + 0x40);
        BSTObjectArena_Clear_BGSSynchronizedAnimationManager(a3, true);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, a3, false);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_unsigned_int_SyncData_operator_call

// @f4 0x140817fd0
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSSynchronizedAnimationManager {
struct Info
{
    void* type;                 // 0x00
};

extern void* BShkbAnimationGraph_GraphTypeName;

Info* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int ChangeRegistrationForTransformDelta_operator_call(void* context, void* object);

// Visitor step: objects whose info has type BShkbAnimationGraph_GraphTypeName are handled by ChangeRegistrationForTransformDelta_operator_call; the walk continues otherwise.
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSSynchronizedAnimationManager(void** context, void** object)
{
    int result = 1;
    if (*object) {
        Info* info = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (info->type == BShkbAnimationGraph_GraphTypeName)
            result = ChangeRegistrationForTransformDelta_operator_call(*context, *object);
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSSynchronizedAnimationManager
