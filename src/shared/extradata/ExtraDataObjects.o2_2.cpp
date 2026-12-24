// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <type_traits>
#include "MemoryManager.h"
#include <string.h>
#include <float.h>
#include <intrin.h>

// @f4 0x1400d8bb0
namespace ns_BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_Clear

// @f4 0x1400d8be0
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Clear

// @f4 0x1400d8c10
namespace ns_BSTArray_Clear_ExtraDataObjects {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ExtraDataObjects

// @f4 0x1400d8c40
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_Clear {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BreakableFXManager_ActiveFXArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_Clear

// @f4 0x1400d8c70
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Clear {
struct BGSRefAliasInstanceData;  // BGSRefAliasInstanceData

// BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>
struct BGSRefAliasInstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSRefAliasInstanceDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Clear

// @f4 0x1400d8ca0
namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Clear {
// BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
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
};

struct SmallArray {
    void BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Clear

// @f4 0x1400d8ce0
namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_Clear {
struct MarkerUsedData;  // MarkerUsedData

// BSTArray<MarkerUsedData, BSTArrayHeapAllocator>
struct MarkerUsedDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MarkerUsedDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_Clear

// @f4 0x1400d8d10
namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_Clear {
// BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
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
};

struct SmallArray {
    void BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_Clear

// @f4 0x1400d8d50
namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_Clear

// @f4 0x1400d8d80
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Clear {
// addr: 0x1400d8d80
// src: reasoned

extern void BSScrapArrayAllocator_Deallocate(void*);

struct Element {
    char pad[0x108];
    void* ptr;
    char pad110[8];

    ~Element() {
        if (ptr)
            ptr = 0;
    }
};

struct BSScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArray : BSScrapArrayAllocator {
    BSTArrayBase base;
};

void BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Clear(ScrapArray* array, bool deallocate) {
    if (array->data) {
        Element* e = (Element*)array->data;
        uint32_t n = array->base.size;
        for (uint32_t i = 0; i < n; ++i) {
            e[i].~Element();
        }
        if (deallocate)
            BSScrapArrayAllocator_Deallocate(array);
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Clear

// @f4 0x1400d8de0
namespace ns_BSTArray_BSTSmallArray_SubgraphHandle_2_BSTArrayHeapAllocator_Clear {
// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer
{
    unsigned char internal[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    SmallArrayBuffer Buffer;
};

// BSTSmallArray<SubgraphHandle,2> element layout.  // src: PDB 1.10.155
struct SmallSubgraphArray
{
    SmallArrayCore Core;
    unsigned char pad[8];
    unsigned int size;
    unsigned char pad2[4];
};

// BSTArray<BSTSmallArray<SubgraphHandle,2>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct SubgraphArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// BSTSmallArrayHeapAllocatorCore::Deallocate  // src: PDB 1.10.155
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
extern "C" void BSTArrayBase_dtor(void* self);
// BSTArrayHeapAllocator::Deallocate  // src: PDB 1.10.155
extern "C" void BSTArrayHeapAllocator_Deallocate(void* self);

// BSTArray<BSTSmallArray<SubgraphHandle,2>,BSTArrayHeapAllocator>::Clear  // src: PDB 1.10.155
void BSTArray_BSTSmallArray_SubgraphHandle_2_BSTArrayHeapAllocator_Clear(SubgraphArray* self, bool abFreeMemory)
{
    char* pBuffer = (char*)self->data;
    if (pBuffer != nullptr)
    {
        unsigned int iSize = self->size;
        if (iSize != 0)
        {
            unsigned __int64 i = iSize;
            do
            {
                SmallSubgraphArray* elem = (SmallSubgraphArray*)pBuffer;
                void* pData;
                if (elem->Core.uiUsingInternalBuffer != 0)
                    pData = &elem->Core.Buffer;
                else
                    pData = elem->Core.Buffer.pExternal;
                if (pData != nullptr)
                {
                    BSTSmallArrayHeapAllocatorCore_Deallocate(pBuffer);
                    *(unsigned int*)(pBuffer + 0x18) = 0;
                }
                BSTArrayBase_dtor(pBuffer + 0x18);
                pBuffer += 0x20;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(self);
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_BSTSmallArray_SubgraphHandle_2_BSTArrayHeapAllocator_Clear

// @f4 0x1400d8e80
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Clear {
struct NiPoint3;  // NiPoint3

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiPoint3Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Clear

// @f4 0x1400d8eb0
namespace ns_BSTArray_bool_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_bool_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_bool_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_bool_BSScrapArrayAllocator_Clear

// @f4 0x1400d8f00
namespace ns_BSTObjectArena_Clear_ExtraDataObjects {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage {
    QueueElem items[32];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear BSFixedString-keyed paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 32) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_ExtraDataObjects

// @f4 0x1400da050
namespace ns_BSTScatterTableKernel_GetNewEntry_ExtraDataObjects_2 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry_ExtraDataObjects_2(BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry_ExtraDataObjects_2(BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ExtraDataObjects_2

// @f4 0x1400da140
namespace ns_BGSRefAlias_HasKeyword {
class BGSKeyword;
class TBO_InstanceData;
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};
class BGSRefAlias {
public:
    bool HasKeyword(const BGSKeyword* keyword) const;
};

template <class K, class V> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class K, class V> struct BSTScatterTableTraits {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class K, class V> class BSTScatterTableKernel : BSTScatterTableTraits<K,V>, BSTScatterTableDefaultHashPolicy<K> {
protected:
    typedef BSTScatterTableEntry<K,V> Entry;
    uint32_t uiSize, uiFree, uiLastFree;
    Entry* pTerminator;

    const Entry* FindEntry(const Entry* table, unsigned hash, const K& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + ((uiSize - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }
};
template <class K, class V> class BSTDefaultScatterTable : BSTScatterTableKernel<K,V> {
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;
public:
    bool GetAt(K key, V& value) const
    {
        const unsigned hash = static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
        const Entry* entry = FindEntry(entries, hash, key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern BSTDefaultScatterTable<const BGSRefAlias*, BGSKeywordForm*> BGSRefAlias_AllKeywordDataMap_at_8;

// src: PC_PDB_2019 0x1400da140
bool BGSRefAlias::HasKeyword(const BGSKeyword* keyword) const
{
    BGSKeywordForm* keywords = 0;
    BGSRefAlias_AllKeywordDataMap_at_8.GetAt(this, keywords);
    if (keywords)
        return keywords->HasKeyword(keyword, 0);
    return false;
}
}   // namespace ns_BGSRefAlias_HasKeyword

// @f4 0x1400da1c0
namespace ns_BSTScatterTableDefaultHashPolicy_BGSMaterialType_Hash {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_BGSMaterialType_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSMaterialType_Hash

// @f4 0x1400da320
namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 8);
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1400da360
namespace ns_BSTArray_InitialReserve_ExtraDataObjects {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTSmallArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSTSmallArrayHeapAllocator<0x28> allocator;  // 00
    BSTArrayBase base;                // 30

    bool BSTArray_InitialReserve_ExtraDataObjects(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_ExtraDataObjects(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x28> > functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_ExtraDataObjects

// @f4 0x1400da3a0
namespace ns_BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_InitialReserve

// @f4 0x1400da3e0
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_IKeywordFormBase_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_IKeywordFormBase_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_InitialReserve

// @f4 0x1400da420
namespace ns_BSTArray_InitialReserve_ExtraDataObjects_2 {
// BSTArray_InitialReserve_ExtraDataObjects_2: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_ExtraDataObjects_2(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_InitialReserve_ExtraDataObjects_2(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 16);
}
}   // namespace ns_BSTArray_InitialReserve_ExtraDataObjects_2

// @f4 0x1400da460
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_FACTION_RANK_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_FACTION_RANK_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_FACTION_RANK_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 16);
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1400da4a0
namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_InitialReserve

// @f4 0x1400da4e0
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_InitialReserve {
// BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 280-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 280);
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_InitialReserve

// @f4 0x1400da520
namespace ns_BSTArray_InitialReserve_ExtraDataObjects_3 {
// BSTArray_InitialReserve_ExtraDataObjects_3: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 32-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_ExtraDataObjects_3(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_InitialReserve_ExtraDataObjects_3(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 32);
}
}   // namespace ns_BSTArray_InitialReserve_ExtraDataObjects_3

// @f4 0x1400da560
namespace ns_BSTArray_bool_BSScrapArrayAllocator_InitialReserve {
// BSTArray_bool_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 1-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_bool_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_bool_BSScrapArrayAllocator_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 1);
}
}   // namespace ns_BSTArray_bool_BSScrapArrayAllocator_InitialReserve

// @f4 0x1400da5a0
namespace ns_BSTArray_InitialSetup_ExtraDataObjects {
template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heapStorage;
        char inlineStorage[InlineBytes];
    };
    uint32_t count;
};

template <class Allocator>
class BSTArrayAllocatorFunctor
{
public:
    virtual bool Allocate(uint32_t capacity, uint32_t elementSize);
    Allocator* allocator;

    explicit BSTArrayAllocatorFunctor(Allocator* backingAllocator)
        : allocator(backingAllocator)
    {
    }
};

typedef BSTSmallArrayHeapAllocator<40> PointerArray;
typedef BSTArrayAllocatorFunctor<PointerArray> PointerArrayAllocator;
bool BSTArrayBase_InitialReserve(uint32_t* count, PointerArrayAllocator* allocator, uint32_t capacity, uint32_t elementSize);

void BSTArray_InitialSetup_ExtraDataObjects(PointerArray* array, uint32_t minimumCapacity, uint32_t count)
{
    array->count = 0;
    PointerArrayAllocator allocator(array);
    if (BSTArrayBase_InitialReserve(&array->count, &allocator, minimumCapacity > count ? minimumCapacity : count, sizeof(void*)) && count)
        array->count = count;
}
}   // namespace ns_BSTArray_InitialSetup_ExtraDataObjects

// @f4 0x1400da600
namespace ns_BSTArray_InitialSetup_ExtraDataObjects_2 {
// src: PDB 1.10.155

extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" bool BSTArrayBase_InitialReserve(void* arrBase, BSTArrayBase::IAllocatorFunctor& func, uint32_t cap, uint32_t itemSize);
extern "C" void BSTArrayBase_ctor(void* arrBase);

struct LocalFunc {
    void* vftable;
    void* allocator;
};

struct SmallArr {
    uint32_t cap;
    uint32_t unk04;
    uint64_t f08;
    uint64_t f10;
    uint32_t uiSize;
    uint32_t unk1c;
    SmallArr() : cap(0x80000000u) {
        BSTArrayBase_ctor(&uiSize);
    }
};

struct Arr {
    SmallArr* pData;
    uint32_t uiCapacity;
    uint32_t unk0c;
    uint32_t uiSize;

    bool InitialSetup(uint32_t initCap, uint32_t initSize);
};

bool Arr::InitialSetup(uint32_t initCap, uint32_t initSize) {
    uiSize = 0;
    uint32_t allocCap = (initCap > initSize) ? initCap : initSize;
    LocalFunc func;
    func.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    func.allocator = this;
    bool ok = BSTArrayBase_InitialReserve(&uiSize, *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), allocCap, sizeof(SmallArr));
    if (ok && initSize) {
        SmallArr* p = pData;
        for (uint32_t i = 0; i < initSize; ++i) {
            ::new (&p[i]) SmallArr();
        }
        uiSize = initSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_InitialSetup_ExtraDataObjects_2

// @f4 0x1400da6f0
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Insert {
struct HeapPointerArray : BSTArrayHeapAllocator {
    BSTArrayBase count;
};

struct ArrayElement {
    void* object;
    uint8_t flags;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Insert(HeapPointerArray* array, uint32_t position, const ArrayElement* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    bool ok = BSTArrayBase_InsertUninitialized(&array->count, allocator, static_cast<void**>(array->data),
                            array->capacity, position, sizeof(ArrayElement));
    if (ok) {
        ArrayElement* target = static_cast<ArrayElement*>(array->data) + position;
        if (target != 0) {
            target->object = value->object;
            target->flags = value->flags;
        }
    }
    return ok;
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Insert

// @f4 0x1400da770
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Insert {
// A BSTArray of 24-byte items laid out as the engine's arrays are.
struct Item24Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A 24-byte item of three words.
struct Item24 {
    uint64_t word0;
    uint64_t word1;
    uint64_t word2;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

bool BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Insert(Item24Array* array, uint32_t index, const Item24* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index,
                                  sizeof(Item24));
    if (inserted) {
        Item24* slot = &static_cast<Item24*>(array->allocator.data)[index];
        if (slot) {
            *slot = *item;
        }
    }
    return inserted;
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Insert

// @f4 0x1400da800
namespace ns_BSTArray_InsertUninitialized_ExtraDataObjects {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vtable
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// BSTArrayBase::InsertUninitialized (BSTArrayBase_InsertUninitialized)
extern bool __fastcall BSTArrayBase_InsertUninitialized(
    BSTArrayBase* pBase,
    BSTArrayBase::IAllocatorFunctor* pFunctor,
    void* pBuffer,
    uint32_t iAllocSize,
    uint32_t aiIndex,
    uint32_t itemSize);

// BSTArray template instantiation layout // src: PDB 1.10.155
struct BSTArray_KeywordBool {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BSTTuple<BGSKeyword const *,bool>,BSTArrayHeapAllocator>::InsertUninitialized // src: PDB 1.10.155
bool __fastcall BSTArray_InsertUninitialized_ExtraDataObjects(
    BSTArray_KeywordBool* pArray,
    uint32_t aiIndex)
{
    uint32_t iAllocSize = pArray->allocator.capacity;
    void* pBuffer = pArray->allocator.data;

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> arFunctor(&pArray->allocator);

    return BSTArrayBase_InsertUninitialized(
        &pArray->base,
        &arFunctor,
        pBuffer,
        iAllocSize,
        aiIndex,
        0x10u);
}
}   // namespace ns_BSTArray_InsertUninitialized_ExtraDataObjects

// @f4 0x1400da840
namespace ns_BSTArray_InsertUninitialized_ExtraDataObjects_2 {
extern "C" uint32_t BSTArrayBase_InsertUninitialized(
    BSTArrayBase* array,
    BSTArrayBase::IAllocatorFunctor& allocator,
    void* data,
    uint32_t capacity,
    uint32_t index,
    uint32_t itemSize);

// src: reasoned name
uint32_t InsertUninitialized24(BSTArrayHeapAllocator* heap, uint32_t index)
{
    const uint32_t capacity = heap->capacity;
    void* const data = heap->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(heap);
    return BSTArrayBase_InsertUninitialized(reinterpret_cast<BSTArrayBase*>(heap + 1),
                         allocator, data, capacity, index, 0x18);
}
}   // namespace ns_BSTArray_InsertUninitialized_ExtraDataObjects_2

// @f4 0x1400da910
namespace ns_BSFadeNode_IsVisible {
struct Actor
{
    uint8_t unk000[0x108];
    uint64_t flags108;
    uint8_t unk110[0x1A0 - 0x110];
    float unk1A0;
};

extern bool BSFadeNode_bFadeEnabled;

// True unless flag bit 15 is clear, the global switch is on and the value at +0x1A0 is not positive.
bool BSFadeNode_IsVisible(Actor* actor)
{
    bool flagged = (actor->flags108 >> 15) & 1;
    if (flagged)
        return true;
    if (BSFadeNode_bFadeEnabled && actor->unk1A0 <= 0.0f)
        return false;
    return true;
}
}   // namespace ns_BSFadeNode_IsVisible

// @f4 0x1400da940
namespace ns_BSSimpleList_REF_ACTIVATE_DATA_ItemsInList {
struct ListEntry {
    void* data;
    ListEntry* next;
};

int BSSimpleList_REF_ACTIVATE_DATA_ItemsInList(ListEntry* entry)
{
    int count = 0;
    while (entry != nullptr)
    {
        if (entry->data != nullptr)
        {
            count++;
        }
        entry = entry->next;
    }
    return count;
}
}   // namespace ns_BSSimpleList_REF_ACTIVATE_DATA_ItemsInList

// @f4 0x1400da960
namespace ns_BSSimpleList_TESObjectREFR_ItemsInList {
struct ListEntry {
    void* data;
    ListEntry* next;
};

int BSSimpleList_TESObjectREFR_ItemsInList(ListEntry* entry)
{
    int count = 0;
    while (entry != nullptr)
    {
        if (entry->data != nullptr)
        {
            count++;
        }
        entry = entry->next;
    }
    return count;
}
}   // namespace ns_BSSimpleList_TESObjectREFR_ItemsInList

// @f4 0x1400da980
namespace ns_BGSLoadGameBuffer_LoadData_NiColorA_u_int {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_NiColorA_u_int(void* apArg1, void* apArg2, void* apArg3)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apArg2, apArg3, 4);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_NiColorA_u_int

// @f4 0x1400da990
namespace ns_BGSLoadGameBuffer_LoadData_int64_u_int {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_int64_u_int(void* apArg1, void* apArg2, void* apArg3)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apArg2, apArg3, 8);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_int64_u_int

// @f4 0x1400da9a0
namespace ns_BGSLoadGameBuffer_LoadData_u_int64_u_int {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_u_int64_u_int(void* apArg1, void* apArg2, void* apArg3)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apArg2, apArg3, 8);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_u_int64_u_int

// @f4 0x1400da9b0
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_MoveItems {
struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBGSKeywordBoolArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400da9e0
namespace ns_BSTArray_MoveItems_ExtraDataObjects {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>) */);
}
}   // namespace ns_BSTArray_MoveItems_ExtraDataObjects

// @f4 0x1400daa10
namespace ns_BSTArray_MoveItems_ExtraDataObjects_2 {
struct BSTTupleBSFixedStringBSFixedString;  // BSTTuple<BSFixedString,BSFixedString>

// BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSTArrayHeapAllocator>
struct BSTTupleBSFixedStringBSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBSFixedStringBSFixedStringArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<BSFixedString,BSFixedString>) */);
}
}   // namespace ns_BSTArray_MoveItems_ExtraDataObjects_2

// @f4 0x1400daa40
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_MoveItems {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BreakableFXManager_ActiveFXArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(BreakableFXManager::ActiveFX) */);
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400daa70
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_MoveItems {
struct BGSRefAliasInstanceData;  // BGSRefAliasInstanceData

// BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>
struct BGSRefAliasInstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSRefAliasInstanceDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(BGSRefAliasInstanceData) */);
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400daaa0
namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_MoveItems {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ExtraGuardedRefData_GuardInfoArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
}
}   // namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400daad0
namespace ns_BSTArray_MoveItems_ExtraDataObjects_3 {
struct ExtraLinkedRef_LinkedRef;  // ExtraLinkedRef::LinkedRef

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>
struct ExtraLinkedRef_LinkedRefArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void ExtraLinkedRef_LinkedRefArraySmall16::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, 16  /* sizeof(ExtraLinkedRef::LinkedRef) */);
}
}   // namespace ns_BSTArray_MoveItems_ExtraDataObjects_3

// @f4 0x1400dab10
namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_MoveItems {
struct MarkerUsedData;  // MarkerUsedData

// BSTArray<MarkerUsedData, BSTArrayHeapAllocator>
struct MarkerUsedDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void MarkerUsedDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 12  /* sizeof(MarkerUsedData) */);
}
}   // namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400dab40
namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_MoveItems {
struct AITimeStamp;  // AITimeStamp

// BSTArray<AITimeStamp, BSTArrayHeapAllocator>
struct AITimeStampArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void AITimeStampArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(AITimeStamp) */);
}
}   // namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400dab80
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSMaterialType_BSTSmallArray_BSMagicShaderParticles_5 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSMaterialType_BSTSmallArray_BSMagicShaderParticles_5()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSMaterialType_BSTSmallArray_BSMagicShaderParticles_5

// @f4 0x1400dab90
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSActionData {
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSActionData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSActionData

// @f4 0x1400daba0
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_PageEnd {
void* BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x1400dabb0
namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_PageEndT(Obj* self) { return (Obj*)((char*)self + 0xe00); }
}   // namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1400dabc0
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_PageEndT {
void* BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1400dabd0
namespace ns_BSResource_EntryBucketQueue_Push_ExtraDataObjects {
struct Entry
{
    uint64_t data[3];
};

struct Object
{
    Entry entries[2];
    volatile uint32_t uiStep;
};

extern "C" void BSResource_EntryQueue_Push_BGSProcedureHeadtrack(Entry*, void*);

void BSResource_EntryBucketQueue_Push_ExtraDataObjects(Object* obj, void* apEntry, uint32_t auiStepDelay)
{
    uint32_t uiBucket = auiStepDelay;
    uiBucket += obj->uiStep;
    uiBucket &= 1;
    BSResource_EntryQueue_Push_BGSProcedureHeadtrack(&obj->entries[uiBucket], apEntry);
}
}   // namespace ns_BSResource_EntryBucketQueue_Push_ExtraDataObjects

// @f4 0x1400dabf0
namespace ns_BGSRefAlias_QAliasOverridePackageData {
// Looks up a pointer key in a global hash map and returns its value, or 0 when absent.

struct HashEntry
{
    unsigned long long key;
    unsigned long long value;
    HashEntry* next;
};

struct HashMap
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry* eolPtr;
    unsigned long long unk20;
    HashEntry* entries;

    HashEntry* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap BGSRefAlias_AllOverridePacksMap;

unsigned long long BGSRefAlias_QAliasOverridePackageData(unsigned long long key)
{
    unsigned long long value = 0;
    BGSRefAlias_AllOverridePacksMap.GetAt(key, value);
    return value;
}
}   // namespace ns_BGSRefAlias_QAliasOverridePackageData

// @f4 0x1400dac50
namespace ns_BGSRefAlias_QAliasPackageArray {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value;
    HashEntry* next;
};

struct HashMap
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry* eolPtr;
    unsigned long long unk20;
    HashEntry* entries;

    HashEntry* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap BGSRefAlias_AllPackageArraysMap;

unsigned long long BGSRefAlias_QAliasPackageArray(unsigned long long key)
{
    unsigned long long value = 0;
    BGSRefAlias_AllPackageArraysMap.GetAt(key, value);
    return value;
}
}   // namespace ns_BGSRefAlias_QAliasPackageArray

// @f4 0x1400dacb0
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_QAllocSize {
struct UnknownRecord
{
    __int64 unk00;
    int unk08;
};
int BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1400dacc0
namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_QAllocSize {
unsigned int BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_QAllocSize

// @f4 0x1400dacd0
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_QAllocSize {
unsigned int BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_QAllocSize

// @f4 0x1400dace0
namespace ns_BSTArray_QAllocSize_ExtraDataObjects {
struct UnknownRecord
{
    __int64 unk00;
    int unk08;
};
int BSTArray_QAllocSize_ExtraDataObjects(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_BSTArray_QAllocSize_ExtraDataObjects

// @f4 0x1400dacf0
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_QAllocSize {
struct UnknownRecord
{
    __int64 unk00;
    int unk08;
};
int BSTArray_BSFixedString_BSTArrayHeapAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1400dad00
namespace ns_BSTSmallArrayHeapAllocator_40_QAllocSize {
unsigned int BSTSmallArrayHeapAllocator_40_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_40_QAllocSize

// @f4 0x1400dad10
namespace ns_BSTSmallArrayHeapAllocator_112_QAllocSize {
unsigned int BSTSmallArrayHeapAllocator_112_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_112_QAllocSize

// @f4 0x1400dad20
namespace ns_TESRace_QBehaviorGraph {
// src: reasoned — dispatches a virtual operation on the indexed embedded task.
void DispatchIndexedEmbeddedTask(void* owner, int32_t index)
{
    void* task = static_cast<uint8_t*>(owner) + 0x2E8 + static_cast<int64_t>(index) * 0x30;
    typedef void (*TaskMethod)(void* task);
    TaskMethod* methods = *static_cast<TaskMethod**>(task);
    methods[7](task);
}
}   // namespace ns_TESRace_QBehaviorGraph

// @f4 0x1400dad40
namespace ns_BSTSmallArrayHeapAllocator_40_QBuffer {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_40_QBuffer();
};

void* Cls::BSTSmallArrayHeapAllocator_40_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_40_QBuffer

// @f4 0x1400dad60
namespace ns_BSTHashMapBase_QContainsKey_BGSMaterialType {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BGSMaterialType(void*);

void BSTHashMapBase_QContainsKey_BGSMaterialType(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BGSMaterialType(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BGSMaterialType

// @f4 0x1400dad70
namespace ns_BSTScatterTableKernel_QContainsKey_ExtraDataObjects {
struct PointerEntry
{
    const void* key;
    void* value;
    PointerEntry* next;
};

struct PointerTable
{
    uint32_t availableCount;
    uint32_t capacity;
    PointerEntry* entries;
    PointerEntry* chainEnd;
};

bool BSTScatterTableKernel_QContainsKey_ExtraDataObjects(const PointerTable* table, PointerEntry* entries, uint32_t hash, const void* const* key)
{
    PointerEntry* found = 0;
    if (entries)
    {
        const size_t index = size_t(table->capacity - 1) & size_t(hash);
        PointerEntry* entry = entries + index;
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
            } while (entry && entry != table->chainEnd);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_ExtraDataObjects

// @f4 0x1400dade0
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BGSMaterialType {
// CRC32 of a 64-bit value.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& crc, uint64_t data, uint32_t seed);

struct ScatterEntry
{
    uint64_t key;
    void* value;
    ScatterEntry* next;
};

// Scatter table keyed by a 64-bit value: capacity at +4, end-of-chain sentinel at +0x10, entries at +0x20.
struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    void* allocator;
    ScatterEntry* entries;

    bool BSTScatterTableBase_QContainsKeyImpl_BGSMaterialType(const uint64_t& key) const;
};

// Returns whether the table holds an entry for the key.
bool ScatterTable::BSTScatterTableBase_QContainsKeyImpl_BGSMaterialType(const uint64_t& key) const
{
    uint32_t crc;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, key, 0);
    ScatterEntry* found = 0;
    if (entries)
    {
        ScatterEntry* entry = &entries[crc & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BGSMaterialType

// @f4 0x1400daec0
namespace ns_BSFixedString_QEmpty {
extern "C" int BSFixedString_QLength();
bool BSFixedString_QEmpty() { return BSFixedString_QLength() == 0; }
}   // namespace ns_BSFixedString_QEmpty

// @f4 0x1400daee0
namespace ns_BSFixedStringCS_QEmpty {
extern "C" int BSFixedStringCS_QLength();
bool BSFixedStringCS_QEmpty() { return BSFixedStringCS_QLength() == 0; }
}   // namespace ns_BSFixedStringCS_QEmpty

// @f4 0x1400db360
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_ExtraDataObjects {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_ExtraDataObjects_3(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_ExtraDataObjects(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_ExtraDataObjects_3(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ExtraDataObjects
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400db470
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_ExtraDataObjects_2 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_ExtraDataObjects_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_ExtraDataObjects_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_ExtraDataObjects_4(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ExtraDataObjects_2
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400db5c0
namespace ns_BSResource_EntryDBBase_Release_ExtraDataObjects {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSProcedureHeadtrack(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BGSProcedureHeadtrack(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + 1U;
        Buckets[s & 1U].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[1216];
    BucketQueue Queue;

    void Release(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x1400db5c0
void EntryDBBase::Release(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
        Queue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_Release_ExtraDataObjects

// @f4 0x1400db650
namespace ns_BSResource_RHandleType_Release_ExtraDataObjects {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSProcedureHeadtrack(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BGSProcedureHeadtrack(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (2U - 1U);
        Buckets[s & (2U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[1248];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_22;

// src: PC_PDB_2019 0x1400db650
void ReleaseHandle(EntryNode* apEntry) {
    if (apEntry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_22;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_ExtraDataObjects

// @f4 0x1400db6a0
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Remove {
void BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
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
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Remove

// @f4 0x1400db7e0
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_Remove {
void BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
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
                                  array->elements.size - first - count, 40);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_Remove

// @f4 0x1400db840
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Remove {
struct Buf {
    void* data;
    uint8_t unknown8[8];
    int count;
};

void BSTArrayBase_MoveItems(int* count, void* data, int start, int end, int remaining, int elemSize);

// Erases len elements starting at start, compacting the buffer or clearing it when fully consumed.
void BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Remove(Buf* buf, int start, int len)
{
    if (len == buf->count) {
        if (buf->data)
            buf->count = 0;
        return;
    }
    BSTArrayBase_MoveItems(&buf->count, buf->data, start, start + len, buf->count - start - len, 0x18);
    buf->count -= len;
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Remove

// @f4 0x1400db8a0
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_Remove {
void BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_Remove

// @f4 0x1400db900
namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Remove {
// src: reasoned name; removes a range of 16-byte elements from an array with inline storage.
void RemoveInlineArrayRange(void* array, uint32_t index, uint32_t count)
{
    unsigned char* storage = static_cast<unsigned char*>(array);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(storage + 0x18);

    if (count == base->size) {
        void* items = (*reinterpret_cast<uint32_t*>(storage) & 0x80000000u)
            ? static_cast<void*>(storage + 8)
            : *reinterpret_cast<void**>(storage + 8);
        if (items)
            base->size = 0;
        return;
    }

    uint32_t remaining = base->size - index - count;
    void* items = (*reinterpret_cast<uint32_t*>(storage) & 0x80000000u)
        ? static_cast<void*>(storage + 8)
        : *reinterpret_cast<void**>(storage + 8);
    base->MoveItems(items, index, index + count, remaining, 16);
    base->size -= count;
}
}   // namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Remove

// @f4 0x1400db980
namespace ns_BSSimpleList_SayOnceTopicInfos_RemoveAll {
struct ListNode
{
    void* value;
    ListNode* next;
};

struct OwnedList
{
    ListNode* tail;
    ListNode* head;
};

void BSSimpleList_SayOnceTopicInfos_scalar_deleting_dtor(ListNode* node, uint32_t deleting);

void BSSimpleList_SayOnceTopicInfos_RemoveAll(OwnedList* list, void (*destroy)(ListNode*, void*), void* context)
{
    if (list->head)
    {
        do
        {
            ListNode* next = list->head->next;
            list->head->next = 0;
            if (destroy)
                destroy(list->head, context);
            else if (list->head)
                BSSimpleList_SayOnceTopicInfos_scalar_deleting_dtor(list->head, 1);
            list->head = next;
        } while (list->head);
    }
    list->tail = 0;
}
}   // namespace ns_BSSimpleList_SayOnceTopicInfos_RemoveAll

// @f4 0x1400dba10
namespace ns_BSTArray_RemoveAt_BSTArrayIterator_BSTTuple_BSFixedString_BSFixedString {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator Erase(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_Remove_ExtraDataObjects(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::Erase(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    BSTArray_Remove_ExtraDataObjects(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveAt_BSTArrayIterator_BSTTuple_BSFixedString_BSFixedString

// @f4 0x1400dba80
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveAt {
struct BSMagicShaderParticles;

// BreakableFXManager::ActiveFX.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveFX
{
    BSMagicShaderParticles* pBreakableParticles;  // 0x00
    const void* pMaterialType;                    // 0x08
    unsigned __int64 ullExpireTime;               // 0x10
    unsigned __int64 ullStopTime;                 // 0x18
    bool bStopped;                                // 0x20
};

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct FXArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// BSTArrayIterator<BreakableFXManager::ActiveFX>.  src: PDB 1.10.155
struct FXIterator
{
    const ActiveFX* pCurrent;
};

// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::RemoveAt.  src: PDB 1.10.155
// Removes the element at the iterator and returns an iterator to the element that took its place.
FXIterator* BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveAt(FXArray* array, FXIterator* result, volatile ActiveFX* where)
{
    __int64 index = ((const char*)where->pBreakableParticles - (const char*)array->data) / 40;
    uint32_t iSize = array->size;
    if (iSize == 1)
    {
        if (array->data)
            array->size = 0;
    }
    else
    {
        array->MoveItems(array->data, (uint32_t)index, (uint32_t)index + 1u, iSize - (uint32_t)index - 1u, 40u);
        --array->size;
    }
    if (array->size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (const ActiveFX*)((const char*)array->data + 40 * (uint64_t)(uint32_t)index);
    return result;
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1400dbb40
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveAt {
struct ColorValue {
    uint32_t a; // +0x0
    uint32_t b; // +0x4
    uint32_t c; // +0x8
    uint32_t d; // +0xc
    uint32_t e; // +0x10
    uint32_t f; // +0x14
};

struct VoltIter {
    __int64 volatile ptr; // +0x0
};

struct Iter {
    ColorValue* ptr; // +0x0
    Iter(ColorValue* p) : ptr(p) {}
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Iter BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveAt(const VoltIter& it);
};

Iter NodeArray::BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveAt(const VoltIter& it)
{
    uint32_t index = (uint32_t)(((__int64)it.ptr - (__int64)data) / (__int64)sizeof(ColorValue));
    if (size == 1) {
        if (data) size = 0;
    } else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(ColorValue));
        --size;
    }
    return Iter(size == 0 ? 0 : (ColorValue*)data + index);
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1400dbc00
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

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

Iterator PointerArray::BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1400dbca0
namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_RemoveAt {
struct LinkedRef
{
    uint64_t unk00;
    uint64_t unk08;
};

struct BSTArrayIterator
{
    explicit BSTArrayIterator(LinkedRef* p) : ptr(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    LinkedRef* ptr;
};

struct SmallArray
{
    uint32_t flags;
    uint32_t pad04;
    LinkedRef* heapData;
    uint64_t inlineSlot1;
    BSTArrayBase base;

    LinkedRef* Data()
    {
        if (flags & 0x80000000)
            return (LinkedRef*)&heapData;
        return heapData;
    }
    BSTArrayIterator BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_RemoveAt(BSTArrayIterator aWhere);
};

void BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Remove(SmallArray* self, uint32_t index, uint32_t count);

BSTArrayIterator SmallArray::BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_RemoveAt(BSTArrayIterator aWhere)
{
    BSTArrayIterator where(aWhere);
    uint32_t index = (uint32_t)(where.ptr - Data());
    BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Remove(this, index, 1);
    if (base.size == 0)
        return BSTArrayIterator(0);
    return BSTArrayIterator(Data() + index);
}
}   // namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_RemoveAt

// @f4 0x1400dbd30
namespace ns_BSTArray_RemoveFast_ExtraDataObjects {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_ExtraDataObjects(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::BSTArray_RemoveFast_ExtraDataObjects(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>) */);
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_ExtraDataObjects

// @f4 0x1400dbd90
namespace ns_BSTArray_RemoveFast_BSTArrayIterator_BSTTuple_BSFixedString_BSFixedString {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator BSTArray_RemoveFast_BSTArrayIterator_BSTTuple_BSFixedString_BSFixedString(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_RemoveFast_ExtraDataObjects_2(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::BSTArray_RemoveFast_BSTArrayIterator_BSTTuple_BSFixedString_BSFixedString(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    BSTArray_RemoveFast_ExtraDataObjects_2(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTArrayIterator_BSTTuple_BSFixedString_BSFixedString

// @f4 0x1400dbe00
namespace ns_BSTArray_RemoveFast_ExtraDataObjects_2 {
// One of the two reference-counted members an element owns.
// src: reasoned name
struct Member {
    void* pointer;    // +0
    ~Member();
};

extern "C" void BSFixedString_dtor(Member* member);

Member::~Member()
{
    BSFixedString_dtor(this);
}

// One 0x10-byte element: two smart pointers destroyed in reverse order.
// src: reasoned name
struct Element {
    Member first;     // +0x00
    Member second;    // +0x08
};

// The array: data at +0x00, capacity at +0x08, size at +0x10.
// src: reasoned name
struct Array {
    void*         data;       // +0x00
    uint32_t      capacity;   // +0x08
    uint32_t      pad0c;
    BSTArrayBase  base;       // +0x10
};

// Erases `count` elements starting at `first`, compacting the tail.
// src: reasoned name
void BSTArray_RemoveFast_ExtraDataObjects_2(Array* self, uint32_t first, uint32_t count)
{
    uint32_t tail = self->base.size - first - count;
    uint32_t move = count;
    if (tail < count)
        move = tail;

    Element* element = &((Element*)self->data)[first];
    for (uint32_t i = 0; i < count; ++i)
        element[i].~Element();

    self->base.MoveItems(self->data, first, self->base.size - move, move, sizeof(Element));
    self->base.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_ExtraDataObjects_2

// @f4 0x1400dbec0
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BreakableFXManager_ActiveFX {
typedef std::aligned_storage<40, 8>::type ArrayEntry;

class EntryIterator
{
public:
    ArrayEntry* position;

    explicit EntryIterator(ArrayEntry* position) : position(position) {}
    EntryIterator(const EntryIterator& other) : position(other.position) {}
};

void BSTArrayBase_MoveItems(uint32_t* count, ArrayEntry* entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t entrySize);

struct EntryArray
{
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t growBy;
    uint32_t count;

    uint32_t IndexOf(EntryIterator position) const
    {
        return static_cast<uint32_t>(position.position - entries);
    }

    EntryIterator BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BreakableFXManager_ActiveFX(const EntryIterator& position);
};

EntryIterator EntryArray::BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BreakableFXManager_ActiveFX(const EntryIterator& position)
{
    const uint32_t index = IndexOf(position);
    const uint32_t following = count - index - 1;
    const uint32_t replacementCount = following < 1 ? following : 1;
    BSTArrayBase_MoveItems(&count, entries, index, count - replacementCount, replacementCount, sizeof(*entries));
    if (!--count)
    {
        return EntryIterator(0);
    }
    return EntryIterator(entries + index);
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BreakableFXManager_ActiveFX

// @f4 0x1400dbf70
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_u_int_u_int {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BreakableFXManager_ActiveFXArray::BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 40  /* sizeof(BreakableFXManager::ActiveFX) */);
    size -= count;
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_RemoveFast_u_int_u_int

// @f4 0x1400dbfd0
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BGSRefAliasInstanceData {
struct Elem {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Iter {
    Elem* ptr;
    Iter(Elem* p) : ptr(p) {}
};

class ElemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Elem* begin() const { return empty() ? 0 : (Elem*)data; }
    Iter erase(const Iter& it);
};

Iter ElemArray::erase(const Iter& it)
{
    uint32_t index = (uint32_t)(it.ptr - (Elem*)data);
    uint32_t count = 1;
    uint32_t tail = size - index - count;
    uint32_t moveCount = tail < count ? tail : count;
    for (Elem* p = (Elem*)data + index, *e = p + count; p != e; ++p) {
        p->~Elem();
    }
    MoveItems(data, index, size - moveCount, moveCount, sizeof(Elem));
    size -= count;
    return Iter(empty() ? 0 : (Elem*)data + index);
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BGSRefAliasInstanceData

// @f4 0x1400dc090
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveFast_u_int_u_int {
struct BGSRefAliasInstanceData;  // BGSRefAliasInstanceData

// BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>
struct BGSRefAliasInstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSRefAliasInstanceDataArray::BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 24  /* sizeof(BGSRefAliasInstanceData) */);
    size -= count;
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_RemoveFast_u_int_u_int

// @f4 0x1400dc0f0
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_ExtraFollower_FollowerInfo {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_ExtraFollower_FollowerInfo(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_ExtraFollower_FollowerInfo(Iterator pos)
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
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_ExtraFollower_FollowerInfo

// @f4 0x1400dc180
namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_RemoveFast {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void ExtraGuardedRefData_GuardInfoArray::BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
    size -= count;
}
}   // namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1400dc1e0
namespace ns_BSTArray_RemoveFast_BSTArrayIterator_ExtraLinkedRef_LinkedRef {
class TESObjectREFR;
class BGSKeyword;
class ExtraLinkedRef {
public:
    struct LinkedRef {
        BGSKeyword* keyword;
        TESObjectREFR* ref;
    };
};
template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>> LinkArray;
typedef BSTArrayIterator<ExtraLinkedRef::LinkedRef> LinkIterator;

template<>
// src: PC_PDB_2019 0x1400dc1e0
LinkIterator LinkArray::RemoveFast(LinkIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(ExtraLinkedRef::LinkedRef));
    --size;
    return LinkIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTArrayIterator_ExtraLinkedRef_LinkedRef

// @f4 0x1400dc2a0
namespace ns_BSTArray_RemoveFast_ExtraDataObjects_3 {
// A 16-byte element.
struct Item {
    uint64_t unk00;
    uint64_t unk08;
};

// Storage that keeps one element inside itself and moves to the heap when it grows past it.
// src: modding community (BSTSmallArrayHeapAllocator layout)
struct SmallArrayStorage {
    Item* GetData() { return local ? reinterpret_cast<Item*>(&storage) : storage.heap; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union Storage {
        Item* heap;
        uint64_t inlineItem[2];
    } storage;
};

// Small array of the elements.
struct ItemSmallArray : SmallArrayStorage, BSTArrayBase {
    void BSTArray_RemoveFast_ExtraDataObjects_3(uint32_t index, uint32_t count);
};

// Removes count elements at an index without keeping the order: the gap is filled with elements from the end.
void ItemSmallArray::BSTArray_RemoveFast_ExtraDataObjects_3(uint32_t index, uint32_t count)
{
    uint32_t after = size - index - count;
    uint32_t moved = after < count ? after : count;
    uint32_t source = size - moved;
    MoveItems(GetData(), index, source, moved, sizeof(Item));
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_ExtraDataObjects_3

// @f4 0x1400dc300
namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_MarkerUsedData_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 12);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1400dc360
namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_RemoveFast {
struct AITimeStamp;  // AITimeStamp

// BSTArray<AITimeStamp, BSTArrayHeapAllocator>
struct AITimeStampArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_AITimeStamp_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void AITimeStampArray::BSTArray_AITimeStamp_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 4  /* sizeof(AITimeStamp) */);
    size -= count;
}
}   // namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1400dc3c0
namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveHead(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveHead

// @f4 0x1400dc450
namespace ns_BSSimpleList_SayOnceTopicInfos_RemoveHead {
// BSSimpleList_SayOnceTopicInfos_RemoveHead: removes the first item of a simple list whose head node is kept in place: the second node's item and
// link move into the head, and that node is handed to the given deleter (with its context) or, without one, destroyed
// (BSSimpleList_SayOnceTopicInfos_dtor) and its memory returned to the heap. An empty list just clears the head's item. The list and its
// nodes are private stand-ins in own words; MemoryManager::Deallocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_SayOnceTopicInfos_dtor(ListNode* node);   // the node's destructor

struct SimpleList
{
    void BSSimpleList_SayOnceTopicInfos_RemoveHead(NodeDeleter deleter, void* context);

    ListNode head;
};

void SimpleList::BSSimpleList_SayOnceTopicInfos_RemoveHead(NodeDeleter deleter, void* context)
{
    ListNode* second = head.next;
    if (second)
    {
        head.next = second->next;
        head.item = second->item;
        second->next = 0;
        if (deleter)
        {
            deleter(second, context);
        }
        else
        {
            BSSimpleList_SayOnceTopicInfos_dtor(second);
            GetMemoryManager().Deallocate(second, false);
        }
    }
    else
    {
        head.item = 0;
    }
}
}   // namespace ns_BSSimpleList_SayOnceTopicInfos_RemoveHead

// @f4 0x1400dc4d0
namespace ns_BSTObjectArena_RemoveHeadPage_ExtraDataObjects {
// The page allocator of an object arena: pages from the game heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaHeapAlloc {
public:
    // BSTObjectArenaHeapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void Deallocate(void* block);
};

// A stand-in for BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier> (24 bytes, read from the page size).  src: reasoned
struct BSTTupleBSTTupleBSFixedStringBoolSubgraphIdentifierItem {
    uint8_t bytes[0x18];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleBSTTupleBSFixedStringBoolSubgraphIdentifierItem, BSTObjectArenaHeapAlloc, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_ExtraDataObjects

// @f4 0x1400dc640
namespace ns_BGSSaveGameBuffer_SaveData_NiColorA_u_int_u_int {
// addr: 0x1400dc640
// src: reasoned name -- save buffer raw write of a 16 byte block

struct Vec4
{
    float x, y, z, w;
};

struct Layout
{
    uint8_t pad[8];
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t position;
};

class BGSSaveGameBuffer : public Layout
{
public:
    void SaveDataEndian(const void* data, uint32_t size, uint32_t type, uint32_t meta);
    void SaveData16(const void* data, uint32_t size, uint32_t meta);
    void Put(Vec4 value, uint32_t size)
    {
        uint32_t next = position + size;
        if (next > capacity)
            ExpandBuffer(next);
        *reinterpret_cast<Vec4*>(buffer + position) = value;
        position = next;
    }

protected:
    void ExpandBuffer(uint32_t newSize);
};

void BGSSaveGameBuffer::SaveData16(const void* data, uint32_t size, uint32_t meta)
{
    if (size == 16)
    {
        Put(*static_cast<const Vec4*>(data), size);
    }
    else
    {
        SaveDataEndian(data, size, 4, meta);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_NiColorA_u_int_u_int

// @f4 0x1400dc6b0
namespace ns_BGSSaveGameBuffer_SaveData_int64_u_int_u_int {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* buffer, uint32_t requiredSize);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* buffer, const void* source, uint32_t sourceSize,
                             uint32_t valueSize, uint32_t flags);

// src: reasoned name from the eight-byte append and size conversion paths.
void AppendEightByteValue(void* buffer, const void* source, uint32_t sourceSize, uint32_t flags)
{
    if (sourceSize == 8) {
        const uint64_t value = *static_cast<const uint64_t*>(source);
        uint8_t* const fields = static_cast<uint8_t*>(buffer);
        uint32_t& size = *reinterpret_cast<uint32_t*>(fields + 0x14);
        const uint32_t newSize = size + sourceSize;

        if (newSize > *reinterpret_cast<const uint32_t*>(fields + 0x10)) {
            BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
        }

        uint8_t* const data = *reinterpret_cast<uint8_t**>(fields + 0x08);
        *reinterpret_cast<uint64_t*>(data + size) = value;
        size = newSize;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(buffer, source, sourceSize, 8, flags);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_int64_u_int_u_int

// @f4 0x1400dc720
namespace ns_BGSSaveGameBuffer_SaveData_u_int64_u_int_u_int {
struct ByteBuffer {
    void* allocator;
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;

    void BGSSaveGameBuffer_ExpandBuffer(uint32_t requiredSize);
    void BGSSaveGameBuffer_SaveDataEndian(const void* source, uint32_t length, uint32_t alignment, uint32_t mode);
    void BGSSaveGameBuffer_SaveData_u_int64_u_int_u_int(const void* source, uint32_t length, uint32_t mode);
};

void ByteBuffer::BGSSaveGameBuffer_SaveData_u_int64_u_int_u_int(const void* source, uint32_t length, uint32_t mode) {
    if (length == sizeof(uint64_t)) {
        uint64_t value;
        memcpy(&value, source, sizeof(value));
        const uint32_t nextSize = size + length;
        if (nextSize > capacity)
            BGSSaveGameBuffer_ExpandBuffer(nextSize);
        memcpy(data + size, &value, sizeof(value));
        size = nextSize;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(source, length, sizeof(uint64_t), mode);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_u_int64_u_int_u_int

// @f4 0x1400dc7a0
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_SetAllocSize {
extern "C" bool BSTArrayBase_SetAllocSize(
    BSTArrayBase* array,
    BSTArrayBase::IAllocatorFunctor& allocator,
    uint32_t capacity,
    uint32_t minimumCapacity,
    uint32_t itemSize);

// src: reasoned name
bool Reserve16ByteArrayStorage(BSTArrayHeapAllocator* storage, uint32_t minimumCapacity)
{
    const uint32_t capacity = storage->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(storage);
    return BSTArrayBase_SetAllocSize(
        reinterpret_cast<BSTArrayBase*>(storage + 1),
        allocator, capacity, minimumCapacity, 16);
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1400dc7e0
namespace ns_BSTArray_SetAllocSize_ExtraDataObjects {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>) */);
}
}   // namespace ns_BSTArray_SetAllocSize_ExtraDataObjects

// @f4 0x1400dc820
namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_SetAllocSize {
struct SubGraphData;  // SubGraphData

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>
struct SubGraphDataArraySmall112 : BSTSmallArrayHeapAllocator<112>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void SubGraphDataArraySmall112::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 112  /* sizeof(SubGraphData) */);
}
}   // namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_SetAllocSize

// @f4 0x1400dc860
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_SetAllocSize {
struct SubgraphHandle;  // SubgraphHandle

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>
struct SubgraphHandleArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void SubgraphHandleArraySmall8::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 8  /* sizeof(SubgraphHandle) */);
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_SetAllocSize

// @f4 0x1400dc8a0
namespace ns_BSTArray_SetAllocSize_ExtraDataObjects_2 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_SetAllocSize_ExtraDataObjects_2

// @f4 0x1400dc8e0
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_SetAllocSize {
struct BSFixedString;  // BSFixedString
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSFixedStringArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 8  /* sizeof(BSFixedString) */);
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1400dc940
namespace ns_BSTScatterTableKernel_SetAt_ExtraDataObjects_3 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_ExtraDataObjects(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_ExtraDataObjects_3(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ExtraDataObjects(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ExtraDataObjects_3

// @f4 0x1400dca90
namespace ns_BSTScatterTableKernel_SetAt_ExtraDataObjects_4 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_ExtraDataObjects_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_ExtraDataObjects_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ExtraDataObjects_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ExtraDataObjects_4

// @f4 0x1400dcbe0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSMaterialType_BSTSmallArray_BSMagicShaderParticles_5 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_ExtraDataObjects(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_ExtraDataObjects(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSMaterialType_BSTSmallArray_BSMagicShaderParticles_5(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_ExtraDataObjects(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_ExtraDataObjects(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSMaterialType_BSTSmallArray_BSMagicShaderParticles_5

// @f4 0x1400dcc70
namespace ns_BSTScatterTableBase_SetAtImpl_ExtraDataObjects_3 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_ExtraDataObjects_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_ExtraDataObjects_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_ExtraDataObjects_3(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_ExtraDataObjects_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_ExtraDataObjects_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ExtraDataObjects_3

// @f4 0x1400dce00
namespace ns_BSPathingSpline_SetKeys_BSPathingSplineKey_BSPathingSplineKey_bool {
struct Arg2;
struct Arg1;

struct Memberc_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0xc];
	Memberc_Arg2 kc;
};

struct Memberc_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xc];
	Memberc_Arg1 kc;
};

void BSPathingSpline_SetKeys_NiPoint3_NiPoint3_NiPoint3_NiPoint3_bool(unsigned __int64, Arg1*, void*, Arg2*, void*, unsigned char);

void BSPathingSpline_SetKeys_BSPathingSplineKey_BSPathingSplineKey_bool(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2, unsigned char auiArg3)
{
	BSPathingSpline_SetKeys_NiPoint3_NiPoint3_NiPoint3_NiPoint3_bool(auiArg0, apArg1, &apArg1->kc, apArg2, &apArg2->kc, (unsigned char)auiArg3);
}
}   // namespace ns_BSPathingSpline_SetKeys_BSPathingSplineKey_BSPathingSplineKey_bool

// @f4 0x1400dce30
namespace ns_BSPathingSpline_SetKeys_NiPoint3_NiPoint3_NiPoint3_NiPoint3_bool {
struct CurveVector {
    float x, y, z;
    float PlanarLengthSquared() const { return x * x + y * y; }

    CurveVector() {}
    CurveVector(float a, float b, float c) : x(a), y(b), z(c) {}
    CurveVector(const CurveVector& other) : x(other.x), y(other.y), z(other.z) {}

    CurveVector& operator=(const CurveVector& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    CurveVector& operator+=(const CurveVector& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    CurveVector& operator-=(const CurveVector& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    CurveVector operator*(float scale) const {
        return CurveVector(scale * x, scale * y, scale * z);
    }
};

struct HermiteSegment {
    CurveVector cubic, quadratic, linear, origin, displacement;
    float inversePlanarLengthSquared;
};

void BSPathingSpline_SetKeys_NiPoint3_NiPoint3_NiPoint3_NiPoint3_bool(HermiteSegment& segment, const CurveVector& start, const CurveVector& startTangent,
                   const CurveVector& end, const CurveVector& endTangent, bool disableProjection)
{
    segment.cubic = start * 2.0f;
    segment.cubic += end * -2.0f;
    segment.cubic += startTangent * 1.0f;
    segment.cubic += endTangent * 1.0f;
    segment.quadratic = start * -3.0f;
    segment.quadratic += end * 3.0f;
    segment.quadratic += startTangent * -2.0f;
    segment.quadratic += endTangent * -1.0f;
    segment.linear = startTangent;
    segment.origin = start;
    segment.displacement = end;
    segment.displacement -= start;

    if (disableProjection) {
        segment.inversePlanarLengthSquared = FLT_MAX;
        return;
    }
    const float lengthSquared = segment.displacement.PlanarLengthSquared();
    if (lengthSquared > 0.001f)
        segment.inversePlanarLengthSquared = 1.0f / lengthSquared;
    else
        segment.inversePlanarLengthSquared = FLT_MAX;
}
}   // namespace ns_BSPathingSpline_SetKeys_NiPoint3_NiPoint3_NiPoint3_NiPoint3_bool

// @f4 0x1400dd160
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize {
struct IntegerArray
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void Clear()
    {
        if (entries)
            count = 0;
    }

    bool BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(uint32_t requested);
};

bool BSTArrayHeapAllocator_Allocate(IntegerArray* array, uint32_t capacity, uint32_t stride);
bool BSTArrayHeapAllocator_Reallocate(IntegerArray* array, uint32_t capacity, uint32_t count,
                   uint32_t insertAt, uint32_t insertCount, uint32_t stride);

bool IntegerArray::BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(uint32_t requested)
{
    bool success = true;
    if (requested == 0)
    {
        Clear();
    }
    else if (requested == count)
    {
        success = requested == count;
    }
    else if (requested > capacity)
    {
        success = capacity == 0
            ? BSTArrayHeapAllocator_Allocate(this, requested, sizeof(*entries))
            : BSTArrayHeapAllocator_Reallocate(this, requested, count, 0, 0, sizeof(*entries));
    }

    if (success)
        count = requested;
    return success;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize

// @f4 0x1400dd1f0
namespace ns_BSTArray_float_BSTArrayHeapAllocator_SetSize {
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<float, BSTArrayHeapAllocator>
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool FloatArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 4  /* sizeof(float) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 4  /* sizeof(float) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_SetSize

// @f4 0x1400dd280
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_SetSize {
struct BGSKeyword;  // BGSKeyword
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSKeyword*, BSScrapArrayAllocator>
struct BGSKeywordPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSKeywordPtrArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(BGSKeyword*));
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(BGSKeyword*));
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_SetSize

// @f4 0x1400dd310
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BGSKeyword_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_SetSize

// @f4 0x1400dd3a0
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_SetSize {
struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSKeywordBoolArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_SetSize

// @f4 0x1400dd430
namespace ns_BSTArray_SetSize_ExtraDataObjects {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    void DestructItems(uint32_t index, uint32_t count);
};

typedef BSTTuple<BSFixedString, BSFixedString> StringPair;

// src: PC_PDB_2019 0x1400dd430
template <>
bool BSTArray<StringPair, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            StringPair* it = (StringPair*)data;
            uint32_t n = size;
            if (n) {
                size_t i = n;
                do {
                    it->~StringPair();
                    ++it;
                } while (--i);
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(StringPair));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(StringPair));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_SetSize_ExtraDataObjects

// @f4 0x1400dd530
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_SetSize {
class TESQuest;
class BGSRefAlias;
class TESPackage;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray;

struct BGSRefAliasInstanceData
{
    ~BGSRefAliasInstanceData() {}

    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<TESPackage*, BSTArrayHeapAllocator>* pInstancedPackagesA;
};

void BSTArray_ConstructDefaultItems_ExtraDataObjects_2(void* apArray, unsigned int auiStart, unsigned int auiCount);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItems = static_cast<T*>(data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }

    void Clear()
    {
        if (data != 0)
        {
            DestructItems(0, size);
            size = 0;
        }
    }

    bool SetSize(unsigned int aiNewSize);
};

// src: PC_PDB_2019 0x1400dd530
template <>
bool BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool bSuccess = true;
    if (aiNewSize == 0)
    {
        Clear();
    }
    else if (aiNewSize == size)
    {
        bSuccess = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                bSuccess = Allocate(aiNewSize, sizeof(BGSRefAliasInstanceData));
            else
                bSuccess = Reallocate(aiNewSize, size, 0, 0, sizeof(BGSRefAliasInstanceData));

            if (bSuccess)
                BSTArray_ConstructDefaultItems_ExtraDataObjects_2(this, size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            BSTArray_ConstructDefaultItems_ExtraDataObjects_2(this, size, aiNewSize - size);
        }
    }

    if (bSuccess)
        size = aiNewSize;

    return bSuccess;
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_SetSize

// @f4 0x1400dd5d0
namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_SetSize {
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange(uint64_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint64_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, a_newSize, sizeof(uint64_t));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, a_newSize, size, 0, 0, sizeof(uint64_t));
        }
        if (ok) {
            ConstructRange(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_SetSize

// @f4 0x1400dd6c0
namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_SetSize {
extern "C" {
bool __fastcall BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize, uint32_t localBytes);
bool __fastcall BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize, uint32_t localBytes);
void __fastcall BSTArray_ConstructDefaultItems_ExtraDataObjects_4(void* arr, uint32_t start, uint32_t count);
}

struct Arr {
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        uint8_t localBuf[0x10];
        void* heapData;
    };
    uint32_t uiSize;

    void* GetData() { return local ? static_cast<void*>(localBuf) : heapData; }


    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x1400dd6c0
bool Arr::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (GetData()) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTSmallArrayHeapAllocatorCore_Allocate(this, auiNewSize, 0x10, 0x10);
            } else {
                bResult = BSTSmallArrayHeapAllocatorCore_Reallocate(this, auiNewSize, uiSize, 0, 0, 0x10, 0x10);
            }
            if (bResult) {
                BSTArray_ConstructDefaultItems_ExtraDataObjects_4(this, uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            BSTArray_ConstructDefaultItems_ExtraDataObjects_4(this, uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_SetSize

// @f4 0x1400dd780
namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_SetSize {
namespace bst_ss {

struct SmallAlloc {
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union {
        void* heapData;
        uint64_t inlineData[14];
    };
    __forceinline void* Data() {
        return (capacityAndFlags & 0x80000000u) ? static_cast<void*>(inlineData) : heapData;
    }
    __forceinline uint32_t Capacity() const {
        return capacityAndFlags & 0x7FFFFFFFu;
    }
};

struct Arr {
    SmallAlloc alloc;
    BSTArrayBase base;
};

} // namespace bst_ss

extern "C" bool BSTSmallArrayHeapAllocatorCore_Allocate(bst_ss::SmallAlloc* alloc, uint32_t count, uint32_t itemSize, uint32_t inlineBytes);
extern "C" bool BSTSmallArrayHeapAllocatorCore_Reallocate(bst_ss::SmallAlloc* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t inlineBytes);
extern "C" void BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems(bst_ss::Arr* self, uint32_t startIdx, uint32_t count);
extern "C" void BSTArray_ConstructDefaultItems_ExtraDataObjects_5(bst_ss::Arr* self, uint32_t startIdx, uint32_t count);

extern "C" bool BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_SetSize(bst_ss::Arr* self, uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (self->alloc.Data()) {
            BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems(self, 0, self->base.size);
            self->base.size = 0;
        }
    } else if (newSize == self->base.size) {
        ok = true;
    } else {
        uint32_t oldSize = self->base.size;
        uint32_t cap = self->alloc.Capacity();
        if (newSize > cap) {
            if (cap == 0) {
                ok = BSTSmallArrayHeapAllocatorCore_Allocate(&self->alloc, newSize, 112, 112);
            } else {
                ok = BSTSmallArrayHeapAllocatorCore_Reallocate(&self->alloc, newSize, oldSize, 0, 0, 112, 112);
            }
            if (ok) {
                BSTArray_ConstructDefaultItems_ExtraDataObjects_5(self, self->base.size, newSize - self->base.size);
            }
        } else if (newSize < oldSize) {
            BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems(self, newSize, oldSize - newSize);
        } else {
            BSTArray_ConstructDefaultItems_ExtraDataObjects_5(self, oldSize, newSize - oldSize);
        }
    }
    if (ok) {
        self->base.size = newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_SetSize

// @f4 0x1400dd860
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_SetSize {
// src: PC_PDB_2019 0x1400dd860

struct SubgraphHandle {
    uint64_t uiHandle;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(unsigned int auiCount, unsigned int auiItemSize, unsigned int auiAlignment);
    bool Reallocate(unsigned int auiMinCount, unsigned int auiFrontCount, unsigned int auiShiftCount,
                    unsigned int auiBackCount, unsigned int auiItemSize, unsigned int auiAlignment);

    // The block: the inline buffer while the flag bit is set, else the heap pointer.
    void* QBuffer() { return (uiCapacityAndFlags & 0x80000000) ? (void*)&pHeap : pHeap; }

    uint32_t uiCapacityAndFlags;
    void* pHeap;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructDefaultItems(unsigned int auiStart, unsigned int auiCount);
};

// Resizes the array, growing the block when needed and default-constructing new items.
template <>
bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8> >::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (QBuffer())
            size = 0;
    } else {
        unsigned int uiOldSize = size;
        if (aiNewSize == uiOldSize) {
            bResult = true;
        } else {
            unsigned int uiCapacity = uiCapacityAndFlags & 0x7fffffff;
            if (aiNewSize > uiCapacity) {
                if (uiCapacity == 0)
                    bResult = Allocate(aiNewSize, 8, 8);
                else
                    bResult = Reallocate(aiNewSize, uiOldSize, 0, 0, 8, 8);
                if (!bResult)
                    goto done;
                ConstructDefaultItems(size, aiNewSize - size);
            } else if (aiNewSize >= uiOldSize) {
                ConstructDefaultItems(uiOldSize, aiNewSize - uiOldSize);
            }
        }
    }
    size = aiNewSize;
done:
    return bResult;
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_SetSize

// @f4 0x1400dd920
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_SetSize {
struct StringHandle;
struct StringArray
{
    StringHandle* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;
};

void BSFixedString_dtor(StringHandle* handle);
bool BSTArrayHeapAllocator_Allocate(StringArray* array, uint32_t capacity, uint32_t stride);
bool BSTArrayHeapAllocator_Reallocate(StringArray* array, uint32_t capacity, uint32_t used,
                  uint32_t alignment, uint32_t allocationFlags, uint32_t stride);
void BSTArray_BSFixedString_BSTArrayHeapAllocator_DestructItems(StringArray* array, uint32_t start, uint32_t count);
void BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructDefaultItems(StringArray* array, uint32_t start, uint32_t count);

struct StringHandle
{
    void* entry;
};

bool BSTArray_BSFixedString_BSTArrayHeapAllocator_SetSize(StringArray* array, uint32_t requestedSize)
{
    bool success = true;
    if (requestedSize == 0)
    {
        StringHandle* entry = array->entries;
        if (entry)
        {
            const uint32_t size = array->size;
            if (size)
            {
                size_t remaining = size;
                do
                {
                    BSFixedString_dtor(entry);
                    ++entry;
                } while (--remaining);
            }
            array->size = 0;
        }
    }
    else
    {
        const uint32_t size = array->size;
        if (requestedSize == size)
        {
            success = requestedSize == size;
        }
        else
        {
            const uint32_t capacity = array->capacity;
            if (requestedSize > capacity)
            {
                success = capacity == 0
                    ? BSTArrayHeapAllocator_Allocate(array, requestedSize, sizeof(StringHandle))
                    : BSTArrayHeapAllocator_Reallocate(array, requestedSize, size, 0, 0, sizeof(StringHandle));
                if (!success)
                    goto finish;
                BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructDefaultItems(array, array->size, requestedSize - array->size);
            }
            else if (requestedSize < size)
            {
                BSTArray_BSFixedString_BSTArrayHeapAllocator_DestructItems(array, requestedSize, size - requestedSize);
            }
            else
            {
                BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructDefaultItems(array, size, requestedSize - size);
            }
        }
    }
    array->size = requestedSize;

finish:
    return success;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_SetSize

// @f4 0x1400dda10
namespace ns_BSTArray_bool_BSScrapArrayAllocator_SetSize {
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<bool, BSScrapArrayAllocator>
struct BoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BoolArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, 1  /* sizeof(bool) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, 1  /* sizeof(bool) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_bool_BSScrapArrayAllocator_SetSize

// @f4 0x1400ddb50
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Swap {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Swap(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Swap

// @f4 0x1400ddb90
namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Swap {
struct Element
{
    uint64_t a;
    uint64_t b;
};

void BSTArrayInternal_SwapElements(void* a, void* b, void* temp, uint64_t size);

struct SmallArray
{
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    uint32_t pad04;
    union
    {
        Element* external;
        Element internal;
    };                                  // 0x08

    Element* GetData() { return isLocal ? &internal : external; }

    void BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Swap(uint32_t first, uint32_t second);
};

void SmallArray::BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Swap(uint32_t first, uint32_t second)
{
    Element temp;
    BSTArrayInternal_SwapElements(GetData() + first, GetData() + second, &temp, sizeof(Element));
}
}   // namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_Swap

// @f4 0x1400ddbe0
namespace ns_BSTArrayInternal_SwapItems_BSTTuple_BGSKeyword_bool_16_Swap {
struct Record
{
    uint8_t unknown000[0x10];
};

void BSTArrayInternal_SwapElements(void* object, void* source, Record* record, uint32_t size);

void BSTArrayInternal_SwapItems_BSTTuple_BGSKeyword_bool_16_Swap(void* object, void* source)
{
    Record record;
    BSTArrayInternal_SwapElements(object, source, &record, sizeof(record));
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSTTuple_BGSKeyword_bool_16_Swap

// @f4 0x1400ddc00
namespace ns_BSTArrayInternal_SwapItems_ExtraLinkedRef_LinkedRef_16_Swap {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_ExtraLinkedRef_LinkedRef_16_Swap(void* apA, void* apB)
{
	char acBuffer[16];
	BSTArrayInternal_SwapElements(apA, apB, acBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_ExtraLinkedRef_LinkedRef_16_Swap

// @f4 0x1400ddd10
namespace ns_hkArrayBase_hknpBodyId_clearAndDeallocate {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// class key unknown (no RTTI)
struct hknpBodyId {
    uint8_t data[0x4];  // src: reasoned (the size the code uses)
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hknpBodyId>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hknpBodyId)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hknpBodyId_clearAndDeallocate

// @f4 0x1400ddd70
namespace ns_hkArrayBase_hknpBodyId_pushBack {
extern "C" void hkArrayUtil_reserveMore(void* allocator, void* array, int32_t elementSize);

// src: reasoned name
void AppendHavokArrayDword(void* array, void* allocator, const uint32_t* value)
{
    unsigned char* storage = static_cast<unsigned char*>(array);
    int32_t& size = *reinterpret_cast<int32_t*>(storage + 8);
    const int32_t capacity = *reinterpret_cast<const int32_t*>(storage + 12) & 0x3fffffff;

    if (size == capacity)
        hkArrayUtil_reserveMore(allocator, array, sizeof(*value));

    uint32_t* destination = *reinterpret_cast<uint32_t**>(storage) + size;
    if (destination)
        *destination = *value;

    ++size;
}
}   // namespace ns_hkArrayBase_hknpBodyId_pushBack

// @f4 0x1400de070
namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_begin_ExtraDataObjects {
struct StorageBlock
{
    uint8_t data[0xe00];
    StorageBlock* next;
};

struct Cursor
{
    const uint8_t* position;
    const StorageBlock* block;

    explicit Cursor(const uint8_t* end) : position(end), block(0) {}
    Cursor(const uint8_t* start, const StorageBlock* storage) : position(storage ? start : 0), block(storage) {}
};

struct SegmentedStorage
{
    void* allocator;
    StorageBlock* firstBlock;
    StorageBlock* writeBlock;
    StorageBlock* lastBlock;
    size_t size;
    uint8_t* end;
    uint8_t* begin;

    Cursor BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_begin_ExtraDataObjects() const;
};


inline const uint8_t* EndPosition(const StorageBlock* lastBlock, const uint8_t* position)
{
    if (lastBlock && position >= lastBlock->data + sizeof(lastBlock->data) && lastBlock->next)
        position = lastBlock->next->data;
    return position;
}

Cursor SegmentedStorage::BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_begin_ExtraDataObjects() const
{
    return begin == end ? Cursor(EndPosition(lastBlock, end)) : Cursor(begin, firstBlock);
}
}   // namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_begin_ExtraDataObjects

// @f4 0x1400de0e0
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_begin_ExtraDataObjects {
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
Cursor* BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_begin_ExtraDataObjects(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_begin_ExtraDataObjects

// @f4 0x1400de170
namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hknpBodyId_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1400de610
namespace ns_hknpWorld_getMotion {
// addr: 0x1400de610
// src: reasoned name -- read-locked motion lookup by motion id

struct Motion {
    char pad[0x80];
};

struct MotionId {
    int32_t value;
};

struct ThreadSafetyCheck {
    char pad[1];
};

extern "C" {
void hknpThreadSafetyCheck_acquireReadAccess(ThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseReadAccess(ThreadSafetyCheck* check) throw();
}

struct ReadAccessGuard {
    ThreadSafetyCheck& check;

    ReadAccessGuard(ThreadSafetyCheck& c) : check(c)
    {
        hknpThreadSafetyCheck_acquireReadAccess(&check);
    }

    ~ReadAccessGuard()
    {
        hknpThreadSafetyCheck_releaseReadAccess(&check);
    }

private:
    ReadAccessGuard& operator=(const ReadAccessGuard&);
};

struct World {
    char pad000[0xe0];
    Motion* motions;
    char pad0e8[0x690 - 0xe8];
    mutable ThreadSafetyCheck safetyCheck;

    const Motion& hknpWorld_getMotion(MotionId id) const;
};

const Motion& World::hknpWorld_getMotion(MotionId id) const
{
    ReadAccessGuard guard(safetyCheck);
    return motions[id.value];
}
}   // namespace ns_hknpWorld_getMotion

// @f4 0x1400de700
namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_pushBack {
struct ArrayAllocator;
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct ValueArray
{
    uint32_t* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(ArrayAllocator* allocator, ValueArray* array, uint32_t elementSize);

void hkArray_hknpBodyId_hkContainerHeapAllocator_pushBack(ValueArray* array, const uint32_t& value)
{
    if (array->size == static_cast<int32_t>(array->capacityAndFlags & 0x3fffffffu))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(value));

    new (array->entries + array->size) uint32_t(value);
    ++array->size;
}
}   // namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_pushBack

// @f4 0x1429a6130
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataObjects {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataObjects();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataObjects() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataObjects);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataObjects

// @f4 0x1429a6160
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ExtraDataObjects {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ExtraDataObjects(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ExtraDataObjects

// @f4 0x1429a6170
namespace ns_init_ExtraLargeRefOwnerCells_Lock {
extern uint32_t ExtraLargeRefOwnerCells_Lock_uiLockCount;

void init_ExtraLargeRefOwnerCells_Lock()
{
    ExtraLargeRefOwnerCells_Lock_uiLockCount = 0;
}
}   // namespace ns_init_ExtraLargeRefOwnerCells_Lock

// @f4 0x1429a6180
namespace ns_init_ExtraPromotedRef_Lock {
extern uint32_t ExtraPromotedRef_Lock_uiLockCount;

void init_ExtraPromotedRef_Lock()
{
    ExtraPromotedRef_Lock_uiLockCount = 0;
}
}   // namespace ns_init_ExtraPromotedRef_Lock

// @f4 0x1429a6190
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects

// @f4 0x1429a61a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_2();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_2()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_2

// @f4 0x1429a61b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_3();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_3()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_3

// @f4 0x1429a61c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_4();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_4()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_4

// @f4 0x1429a61d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_5();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_5()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_5

// @f4 0x1429a61e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_6();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_6()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_6

// @f4 0x1429a61f0
namespace ns_init_BreakableFXManager_ActiveBreakableFXA {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char BreakableFXManager_ActiveBreakableFXA[];
extern unsigned char BreakableFXManager_ActiveBreakableFXA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BreakableFXManager_ActiveBreakableFXA();

void init_BreakableFXManager_ActiveBreakableFXA()
{
    BSTArrayHeapAllocator_ctor(BreakableFXManager_ActiveBreakableFXA);
    BSTArrayBase_ctor(BreakableFXManager_ActiveBreakableFXA_iSize);
    atexit_atonexit(atexit_BreakableFXManager_ActiveBreakableFXA);
}
}   // namespace ns_init_BreakableFXManager_ActiveBreakableFXA

// @f4 0x1429a6220
namespace ns_init_BreakableFXManager_ActiveFXLock {
void atexit_BreakableFXManager_ActiveFXLock();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BreakableFXManager_ActiveFXLock()
{
    return atexit_atonexit(atexit_BreakableFXManager_ActiveFXLock);
}
}   // namespace ns_init_BreakableFXManager_ActiveFXLock

// @f4 0x1429a6230
namespace ns_init_DEG_15_ExtraDataObjects {
extern float DEG_1_ExtraDataObjects;
extern float DEG_15_ExtraDataObjects;

// Derives one global setting from another at startup.
void init_DEG_15_ExtraDataObjects()
{
    DEG_15_ExtraDataObjects = DEG_1_ExtraDataObjects * 15.0f;
}
}   // namespace ns_init_DEG_15_ExtraDataObjects

// @f4 0x1429a6250
namespace ns_init_DEG_180_ExtraDataObjects {
extern float DEG_1_ExtraDataObjects;
extern float DEG_180_ExtraDataObjects;

// Derives one global setting from another at startup.
void init_DEG_180_ExtraDataObjects()
{
    DEG_180_ExtraDataObjects = DEG_1_ExtraDataObjects * 180.0f;
}
}   // namespace ns_init_DEG_180_ExtraDataObjects

// @f4 0x1429a6270
namespace ns_init_DEG_1_ExtraDataObjects {
extern float DEG_TO_RAD_ExtraDataObjects;
extern float DEG_1_ExtraDataObjects;

void init_DEG_1_ExtraDataObjects()
{
    DEG_1_ExtraDataObjects = DEG_TO_RAD_ExtraDataObjects;
}
}   // namespace ns_init_DEG_1_ExtraDataObjects

// @f4 0x1429a6290
namespace ns_init_DEG_90_ExtraDataObjects {
extern float DEG_1_ExtraDataObjects;
extern float DEG_90_ExtraDataObjects;

// Derives one global setting from another at startup.
void init_DEG_90_ExtraDataObjects()
{
    DEG_90_ExtraDataObjects = DEG_1_ExtraDataObjects * 90.0f;
}
}   // namespace ns_init_DEG_90_ExtraDataObjects

// @f4 0x1429a62b0
namespace ns_init_ExtraObjectBreakableNS_DestructionNodeNameSC {
struct BSFixedString;
extern BSFixedString DestructionNodeNameSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_ExtraObjectBreakableNS_DestructionNodeNameSC();
int atexit_atonexit(void (*function)());

// Builds the global "DestructionNode" string and schedules its release.  src: STRING "DestructionNode"
int init_ExtraObjectBreakableNS_DestructionNodeNameSC()
{
    BSFixedString_ctor_char(&DestructionNodeNameSC, "DestructionNode");
    return atexit_atonexit(atexit_ExtraObjectBreakableNS_DestructionNodeNameSC);
}
}   // namespace ns_init_ExtraObjectBreakableNS_DestructionNodeNameSC

// @f4 0x1429a62e0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ExtraDataObjects {
extern unsigned char EmptyIdentifierSC_ExtraDataObjects[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ExtraDataObjects()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_ExtraDataObjects, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ExtraDataObjects

// @f4 0x1429a62f0
namespace ns_init_BreakableFXManager_LoadedBreakableFXMap {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);

// Registers the table's teardown routine.  src: traced callee
extern "C" void atexit_atonexit(void* routine);
extern "C" char atexit_BreakableFXManager_LoadedBreakableFXMap[];

// The shared table counters and its bucket array.  src: reasoned name
extern "C" uint32_t BreakableFXManager_LoadedBreakableFXMap_uiSize;
extern "C" uint32_t BreakableFXManager_LoadedBreakableFXMap_uiFree;
extern "C" uint32_t BreakableFXManager_LoadedBreakableFXMap_uiLastFree;
extern "C" void* BreakableFXManager_LoadedBreakableFXMap_pTable;

// One hash bucket: a key, the stored value and the chain link.  src: reasoned name
struct Bucket {
    uint32_t key;      // +0x00
    uint32_t pad04;    // +0x04
    uint64_t value;    // +0x08
    Bucket* next;      // +0x10
};

// Initialises the shared hash table: picks the bucket count, publishes it and
// clears every bucket's chain link.  src: reasoned name
void init_BreakableFXManager_LoadedBreakableFXMap()
{
    // Grow the bucket count to 0x100, stopping early when the shift budget
    // runs out.  src: reasoned name
    uint32_t count = 1;
    uint32_t remaining = 0x1f;
    for (;;) {
        uint32_t stopped = remaining--;
        if (stopped == 0)
            break;
        count += count;
        if (count < 0x100)
            continue;
        break;
    }

    BreakableFXManager_LoadedBreakableFXMap_uiSize = count;
    BreakableFXManager_LoadedBreakableFXMap_uiFree = count;
    BreakableFXManager_LoadedBreakableFXMap_uiLastFree = count;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Bucket* buckets = static_cast<Bucket*>(
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(count * sizeof(Bucket), 0, false));
    BreakableFXManager_LoadedBreakableFXMap_pTable = buckets;

    if (buckets != NULL) {
        uint32_t left = BreakableFXManager_LoadedBreakableFXMap_uiSize;
        if (left != 0) {
            Bucket* bucket = buckets;
            do {
                bucket->next = NULL;
                ++bucket;
            } while (--left);
        }
    }

    atexit_atonexit(atexit_BreakableFXManager_LoadedBreakableFXMap);
}
}   // namespace ns_init_BreakableFXManager_LoadedBreakableFXMap

// @f4 0x1429a63a0
namespace ns_init_fAttachedArrowAgeMax {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fAttachedArrowAgeMax_2;
void SettingDestructor_fAttachedArrowAgeMax();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fAttachedArrowAgeMax"
void InitGameSetting_fAttachedArrowAgeMax()
{
    GameSettingCollection::Register(&fAttachedArrowAgeMax_2, 30.0f);
    atexit_atonexit(SettingDestructor_fAttachedArrowAgeMax);
}
}   // namespace ns_init_fAttachedArrowAgeMax

// @f4 0x1429a6410
namespace ns_init_bhkConvert_fBS2HkScaleSC_ExtraDataObjects {
extern float fHk2BSScaleSC_ExtraDataObjects;
extern float fBS2HkScaleSC_ExtraDataObjects;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_ExtraDataObjects()
{
    fBS2HkScaleSC_ExtraDataObjects = 1.0f / fHk2BSScaleSC_ExtraDataObjects;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ExtraDataObjects

// @f4 0x1429a6430
namespace ns_init_BreakableFXManager_fBreakableFXExpireTimeSec {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting BreakableFXManager_fBreakableFXExpireTimeSec;
void DestroyINISetting_fBreakableFXExpireTimeSec_Breakables();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBreakableFXExpireTimeSec:Breakables"
void InitINISetting_fBreakableFXExpireTimeSec_Breakables()
{
    INISettingCollection::Register(&BreakableFXManager_fBreakableFXExpireTimeSec, 2.5f);
    atexit_atonexit(DestroyINISetting_fBreakableFXExpireTimeSec_Breakables);
}
}   // namespace ns_init_BreakableFXManager_fBreakableFXExpireTimeSec

// @f4 0x1429a64a0
namespace ns_init_BreakableFXManager_fBreakableFXStopTimeSec {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting BreakableFXManager_fBreakableFXStopTimeSec;
void DestroyINISetting_fBreakableFXStopTimeSec_Breakables();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBreakableFXStopTimeSec:Breakables"
void InitINISetting_fBreakableFXStopTimeSec_Breakables()
{
    INISettingCollection::Register(&BreakableFXManager_fBreakableFXStopTimeSec, 1.0f);
    atexit_atonexit(DestroyINISetting_fBreakableFXStopTimeSec_Breakables);
}
}   // namespace ns_init_BreakableFXManager_fBreakableFXStopTimeSec

// @f4 0x1429a6a50
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ExtraDataObjects {
extern float DEG_15_ExtraDataObjects;
extern float fMaxAngleToConsiderForwardC_ExtraDataObjects;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ExtraDataObjects()
{
    fMaxAngleToConsiderForwardC_ExtraDataObjects = DEG_15_ExtraDataObjects;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ExtraDataObjects

// @f4 0x1429a6a70
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataObjects {
extern float DEG_15_ExtraDataObjects;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataObjects;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataObjects()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataObjects = DEG_15_ExtraDataObjects;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataObjects

// @f4 0x1429a6b00
namespace ns_init_Movement_Constants_fSmallAngleS_ExtraDataObjects {
extern float DEG_1_ExtraDataObjects;
extern float fSmallAngleS_ExtraDataObjects;

void init_Movement_Constants_fSmallAngleS_ExtraDataObjects()
{
    fSmallAngleS_ExtraDataObjects = DEG_1_ExtraDataObjects;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ExtraDataObjects

// @f4 0x1429a6b20
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ExtraDataObjects {
extern float DEG_1_ExtraDataObjects;
extern float fSmallAngleSpeedS_ExtraDataObjects;

void init_Movement_Constants_fSmallAngleSpeedS_ExtraDataObjects()
{
    fSmallAngleSpeedS_ExtraDataObjects = DEG_1_ExtraDataObjects;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ExtraDataObjects

// @f4 0x1429a7680
namespace ns_init_bhkConvert_vBS2HkScaleSC_ExtraDataObjects {
extern "C" float fBS2HkScaleSC_ExtraDataObjects;
extern "C" float vBS2HkScaleSC_ExtraDataObjects;
extern "C" float vBS2HkScaleSC_m128_f32_1_ExtraDataObjects;
extern "C" float vBS2HkScaleSC_m128_f32_2_ExtraDataObjects;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_ExtraDataObjects()
{
    float v = fBS2HkScaleSC_ExtraDataObjects;
    vBS2HkScaleSC_ExtraDataObjects = v;
    vBS2HkScaleSC_m128_f32_1_ExtraDataObjects = v;
    vBS2HkScaleSC_m128_f32_2_ExtraDataObjects = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ExtraDataObjects

// @f4 0x1429a76b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_ExtraDataObjects {
extern "C" float fHk2BSScaleSC_ExtraDataObjects;
extern "C" float vHk2BSScaleSC_ExtraDataObjects;
extern "C" float vHk2BSScaleSC_m128_f32_1_ExtraDataObjects;
extern "C" float vHk2BSScaleSC_m128_f32_2_ExtraDataObjects;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_ExtraDataObjects()
{
    float v = fHk2BSScaleSC_ExtraDataObjects;
    vHk2BSScaleSC_ExtraDataObjects = v;
    vHk2BSScaleSC_m128_f32_1_ExtraDataObjects = v;
    vHk2BSScaleSC_m128_f32_2_ExtraDataObjects = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ExtraDataObjects

// @f4 0x142b544a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataObjects {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataObjects

// @f4 0x142b54500
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects

// @f4 0x142b54510
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_2

// @f4 0x142b54520
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_3

// @f4 0x142b54530
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_4

// @f4 0x142b54540
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_5

// @f4 0x142b54550
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ExtraDataObjects_6

// @f4 0x142b54560
namespace ns_atexit_BreakableFXManager_ActiveBreakableFXA {
// Global array storage and its element count.
extern "C" {
extern BSTArrayHeapAllocator BreakableFXManager_ActiveBreakableFXA;
extern uint32_t BreakableFXManager_ActiveBreakableFXA_iSize;
void BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t, uint32_t count);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
}

// Tears down the global array and frees its block.
void atexit_BreakableFXManager_ActiveBreakableFXA()
{
    if (BreakableFXManager_ActiveBreakableFXA.data)
    {
        BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_DestructItems(&BreakableFXManager_ActiveBreakableFXA, 0, BreakableFXManager_ActiveBreakableFXA_iSize);
        BreakableFXManager_ActiveBreakableFXA.Deallocate();
        BreakableFXManager_ActiveBreakableFXA_iSize = 0;
    }
    BSTArrayBase_dtor(&BreakableFXManager_ActiveBreakableFXA_iSize);
    BSTArrayHeapAllocator_dtor(&BreakableFXManager_ActiveBreakableFXA);
}
}   // namespace ns_atexit_BreakableFXManager_ActiveBreakableFXA

// @f4 0x142b545c0
namespace ns_atexit_BreakableFXManager_ActiveFXLock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BreakableFXManager_ActiveFXLock()
{
}
}   // namespace ns_atexit_BreakableFXManager_ActiveFXLock

// @f4 0x142b545d0
namespace ns_atexit_ExtraObjectBreakableNS_DestructionNodeNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DestructionNodeNameSC;
void BSFixedString_dtor(void *object);

void atexit_ExtraObjectBreakableNS_DestructionNodeNameSC() { BSFixedString_dtor(&DestructionNodeNameSC); }
}   // namespace ns_atexit_ExtraObjectBreakableNS_DestructionNodeNameSC

// @f4 0x142b545e0
namespace ns_atexit_BreakableFXManager_LoadedBreakableFXMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BreakableFXManager_LoadedBreakableFXMap_at_8;
void BSTScatterTableBase_dtor_ExtraDataObjects(void *object);

void atexit_BreakableFXManager_LoadedBreakableFXMap() { BSTScatterTableBase_dtor_ExtraDataObjects(&BreakableFXManager_LoadedBreakableFXMap_at_8); }
}   // namespace ns_atexit_BreakableFXManager_LoadedBreakableFXMap

// @f4 0x142b545f0
namespace ns_atexit_anonymous_namespace_TextPairParserFunc_operator_TokenTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_TextPairParserFunc_operator_TokenTag;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_TextPairParserFunc_operator_TokenTag() { BSFixedString_dtor(&anonymous_namespace_TextPairParserFunc_operator_TokenTag); }
}   // namespace ns_atexit_anonymous_namespace_TextPairParserFunc_operator_TokenTag

// @f4 0x142b54600
namespace ns_atexit_fAttachedArrowAgeMax {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct LoggerStub
{
    virtual void v0();
    virtual void v1();
    virtual void AddSetting(void *setting);
};
extern "C" LoggerStub *SettingT_GameSettingCollection_pCollection;

// src: STRING "fAttachedArrowAgeMax" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fAttachedArrowAgeMax_2;

void SettingDestructor_fAttachedArrowAgeMax()
{
    fAttachedArrowAgeMax_2 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->AddSetting(&fAttachedArrowAgeMax_2);

    Setting_dtor(&fAttachedArrowAgeMax_2);
}
}   // namespace ns_atexit_fAttachedArrowAgeMax

// @f4 0x142b54640
namespace ns_atexit_BreakableFXManager_fBreakableFXExpireTimeSec {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fBreakableFXExpireTimeSec:Breakables".
extern SettingT<INISettingCollection> BreakableFXManager_fBreakableFXExpireTimeSec;

// Exit-time destructor of the INI setting "fBreakableFXExpireTimeSec:Breakables".  src: STRING "fBreakableFXExpireTimeSec:Breakables" (the setting's key)
void DestroyINISetting_fBreakableFXExpireTimeSec_Breakables()
{
    BreakableFXManager_fBreakableFXExpireTimeSec.~SettingT();
}
}   // namespace ns_atexit_BreakableFXManager_fBreakableFXExpireTimeSec

// @f4 0x142b54680
namespace ns_atexit_BreakableFXManager_fBreakableFXStopTimeSec {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fBreakableFXStopTimeSec:Breakables".
extern SettingT<INISettingCollection> BreakableFXManager_fBreakableFXStopTimeSec;

// Exit-time destructor of the INI setting "fBreakableFXStopTimeSec:Breakables".  src: STRING "fBreakableFXStopTimeSec:Breakables" (the setting's key)
void DestroyINISetting_fBreakableFXStopTimeSec_Breakables()
{
    BreakableFXManager_fBreakableFXStopTimeSec.~SettingT();
}
}   // namespace ns_atexit_BreakableFXManager_fBreakableFXStopTimeSec

// @f4 0x142b55180
namespace ns_atexit_ExtraObjectBreakable_DamageBodyHealth_supportNodeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char supportNodeName;
void BSFixedString_dtor(void *object);

void atexit_ExtraObjectBreakable_DamageBodyHealth_supportNodeName() { BSFixedString_dtor(&supportNodeName); }
}   // namespace ns_atexit_ExtraObjectBreakable_DamageBodyHealth_supportNodeName
