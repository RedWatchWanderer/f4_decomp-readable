// Functions of shared/tesforms/gameplay/BGSSoundCategorySnapshot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "Setting.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/IFormFactory.h"
#include "shared/MapEntry.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "types/BGSSoundCategory.h"
#include "enums/BSContainer.h"
#include "enums/OBJECT_CATEGORY_TYPE.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

// @f4 0x1402d8df0  shared/tesforms/gameplay/BGSSoundCategorySnapshot.cpp:29
namespace ns_BGSSoundCategorySnapshot_ctor {
template <class Key, class Value> struct BSTHashMapTraits {};
struct BSTScatterTableDefaultKVStorage {};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class Key, class Value> struct BSTScatterTableTraits {};
class TESFile;
class TESFileArray;



class TESForm : public BaseFormComponent {
public:
    TESForm();
    virtual ~TESForm();
    virtual bool Load(TESFile* file);
    virtual void InitItemImpl();

protected:
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : uiSize(0), uiFree(0), uiLastFree(0), terminator(endEntry) {}
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage>* endEntry)
        : BSTDefaultScatterTable<Key, Value>(endEntry) {}
};

class BGSSoundCategorySnapshot : public TESForm {
public:
    BGSSoundCategorySnapshot();
    virtual ~BGSSoundCategorySnapshot();
    virtual bool Load(TESFile* file);
    virtual void InitItemImpl();

private:
    enum { FORM_TYPE = 0x98 };
    BSTHashMap<BGSSoundCategory*, float> CategoryMultM;
    uint8_t ucPriority;
};

extern "C" const BSTScatterTableEntry<BGSSoundCategory*, float, BSTScatterTableDefaultKVStorage> BSTScatterTableKernel_deadbeef_BGSSoundCategory;

// src: PC_PDB_2019 0x1402d8df0
BGSSoundCategorySnapshot::BGSSoundCategorySnapshot() : CategoryMultM(&BSTScatterTableKernel_deadbeef_BGSSoundCategory), ucPriority(50) {
    static_assert(sizeof(BGSSoundCategorySnapshot) == 0x58, "sound category snapshot layout");
    cFormType = FORM_TYPE;
}
}   // namespace ns_BGSSoundCategorySnapshot_ctor

// @f4 0x1402d8e40  shared/tesforms/gameplay/BGSSoundCategorySnapshot.cpp:39
namespace ns_BGSSoundCategorySnapshot_ctor_uchar {
extern char BGSSoundCategorySnapshot_vftable;
extern char BSTScatterTableKernel_deadbeef_BGSSoundCategory;

void TESForm_ctor(void* object);

struct BGSSoundCategorySnapshot {
    void* vtable;
    int unk08;
    int unk0c;
    int iFormFlags;
    int iFormID;
    short sInGameFormFlags;
    unsigned char cFormType;
    char unk1b;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int CategoryMultM_uiSize;
    int CategoryMultM_uiFree;
    int CategoryMultM_uiLastFree;
    void* CategoryMultM_pTerminator;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    volatile unsigned char ucPriority;
};

// Initializes a sound category snapshot from a byte value.
BGSSoundCategorySnapshot* BGSSoundCategorySnapshot_ctor(BGSSoundCategorySnapshot* obj, unsigned char aucPriority) {
    TESForm_ctor(obj);
    obj->vtable = &BGSSoundCategorySnapshot_vftable;
    obj->CategoryMultM_uiSize = 0;
    obj->CategoryMultM_uiFree = 0;
    obj->CategoryMultM_pTerminator = &BSTScatterTableKernel_deadbeef_BGSSoundCategory;
    obj->CategoryMultM_uiLastFree = 0;
    obj->unk48 = 0;
    obj->unk4c = 0;
    unsigned char* flag = &obj->cFormType;
    unsigned char clamped = aucPriority > 100 ? 100 : aucPriority;
    *flag = 0x98;
    obj->ucPriority = clamped;
    return obj;
}
}   // namespace ns_BGSSoundCategorySnapshot_ctor_uchar

// @f4 0x1402d8ea0  shared/tesforms/gameplay/BGSSoundCategorySnapshot.cpp:49
namespace ns_BGSSoundCategorySnapshot_dtor {
extern const void* const BGSSoundCategorySnapshot_vftable[];
extern void BSTScatterTableBase_dtor_BGSSoundCategory_float(void*);
extern void TESForm_dtor(void*);

// src: REASONED uses the class dispatch identified by RTTI, then destroys the member and base in order.
void DestroyBGSSoundCategorySnapshot(uint8_t* object) {
    *reinterpret_cast<const void* const**>(object) = BGSSoundCategorySnapshot_vftable;
    BSTScatterTableBase_dtor_BGSSoundCategory_float(object + 0x28);
    TESForm_dtor(object);
}
}   // namespace ns_BGSSoundCategorySnapshot_dtor

// @f4 0x1402d8ed0  shared/tesforms/gameplay/BGSSoundCategorySnapshot.cpp:141
namespace ns_BGSSoundCategorySnapshot_GetCategoryMult {
// src: RTTI (class key)
class BGSSoundCategory;

// The value returned when the snapshot has no entry.  src: reasoned (a constant the game keeps in its data)

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the sound-category-to-multiplier hash table.  src: reasoned (key, value, next: 24 bytes)
struct BSTScatterTableEntry_BGSSoundCategory_ptr_float {
    const BGSSoundCategory* Key;
    float Value;
    BSTScatterTableEntry_BGSSoundCategory_ptr_float* pNext;
};

// A hash table from sound category to multiplier.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct BSTHashMap_BGSSoundCategory_ptr_float_BSTDefaultScatterTable {
    BSTScatterTableEntry_BGSSoundCategory_ptr_float* Find(const BGSSoundCategory* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!pTable) {
            return 0;
        }
        BSTScatterTableEntry_BGSSoundCategory_ptr_float* entry = &pTable[hash & (uiSize - 1)];
        if (!entry || !entry->pNext) {
            return 0;
        }
        while (entry && entry->Key != key) {
            entry = entry->pNext;
            if (entry && entry == pTerminator) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_BGSSoundCategory_ptr_float* pTerminator;
    uint64_t pad20;
    BSTScatterTableEntry_BGSSoundCategory_ptr_float* pTable;
};

// A saved set of sound category volumes.  src: RTTI
class BGSSoundCategorySnapshot {
public:
    float GetCategoryMult(BGSSoundCategory* category) const;

    uint8_t pad000[0x20];
    BSTHashMap_BGSSoundCategory_ptr_float_BSTDefaultScatterTable CategoryMultM;  // src: reasoned (the table at +0x20)
};

// The volume multiplier this snapshot gives a sound category, or the default.  src: modding community (Buffout 4 PDB)
float BGSSoundCategorySnapshot::GetCategoryMult(BGSSoundCategory* apCategory) const
{
    float result = 1.0f;
    BSTScatterTableEntry_BGSSoundCategory_ptr_float* entry = CategoryMultM.Find(apCategory);
    if (entry) {
        result = entry->Value;
    }
    return result;
}
}   // namespace ns_BGSSoundCategorySnapshot_GetCategoryMult

// @f4 0x1402d9330  shared/tesforms/gameplay/BGSSoundCategorySnapshot.cpp:112
namespace ns_BGSSoundCategorySnapshot_InitItemImpl {
struct BGSSoundCategory;

struct BSTScatterTableEntry_BGSSoundCategory_ptr_float {
  BGSSoundCategory* Key;
  float Value;
  BSTScatterTableEntry_BGSSoundCategory_ptr_float* pNext;
};

template <typename T>
inline void SwapValue(T& x, T& y) {
  T tmp = x;
  x = y;
  y = tmp;
}

struct SoundCategoryTable {
  uint32_t field00;
  uint32_t capacity;
  uint32_t freeCount;
  uint32_t freeList;
  uint64_t eolPtr;
  uint64_t allocatorField;
  BSTScatterTableEntry_BGSSoundCategory_ptr_float* entries;
};

struct SoundCategoryMapHeader {
  uint64_t pad00;
};

struct SoundCategoryMap : SoundCategoryMapHeader, SoundCategoryTable {
  void Swap(SoundCategoryMap* other) {
    SoundCategoryTable* a = this;
    SoundCategoryTable* b = other;
    SwapValue(a->capacity, b->capacity);
    SwapValue(a->freeCount, b->freeCount);
    SwapValue(a->freeList, b->freeList);
    SwapValue(a->eolPtr, b->eolPtr);
    SwapValue(a->entries, b->entries);
  }

};

struct BGSSoundCategorySnapshot;

struct InitItemLambda {
  BGSSoundCategorySnapshot* __this;
  uint32_t* uitempID;
  SoundCategoryMap* initMap;
};

struct BGSSoundCategorySnapshot {
  char pad00[8];
  uint32_t iFormFlags;
  char pad14[0xC];
  SoundCategoryMap CategoryMultM;
  virtual void InitItemImpl();
};

// Callees by address (placeholder names).
void BSTScatterTableBase_ctor_BGSSoundCategory(SoundCategoryTable* table, uint32_t initialCapacity) throw();
void BSTScatterTableBase_dtor_BGSSoundCategory_float(SoundCategoryTable* table) throw();
uint32_t BGSSoundCategorySnapshot_lambda_98ab8720_operator_call(InitItemLambda* fn, BGSSoundCategory* category, float multiplier) throw();
void TESForm_SetInitialized(BGSSoundCategorySnapshot* form, bool set) throw();

// src: PC_PDB_2019 0x1402d9330
void BGSSoundCategorySnapshot::InitItemImpl() {
  bool done = ((iFormFlags >> 3) & 1) != 0;
  if (done)
    return;
  uint32_t uitempID = 0;
  SoundCategoryMap initMap;
  BSTScatterTableBase_ctor_BGSSoundCategory(&initMap, CategoryMultM.capacity - CategoryMultM.freeCount);
  InitItemLambda fn = {this, &uitempID, &initMap};
  BSTScatterTableEntry_BGSSoundCategory_ptr_float* it = 0;
  BSTScatterTableEntry_BGSSoundCategory_ptr_float* last = 0;
  if (CategoryMultM.entries) {
    last = CategoryMultM.entries + CategoryMultM.capacity;
    it = CategoryMultM.entries;
    for (;;) {
      bool stop = it >= last || it->pNext;
      if (stop)
        break;
      ++it;
    }
  }
  BSTScatterTableEntry_BGSSoundCategory_ptr_float* end;
  if (CategoryMultM.entries)
    end = CategoryMultM.entries + CategoryMultM.capacity;
  else
    end = 0;
  uint32_t keepGoing = 1;
  while (it != end && keepGoing == 1) {
    keepGoing = BGSSoundCategorySnapshot_lambda_98ab8720_operator_call(&fn, it->Key, it->Value);
    do { ++it; } while (it < last && !it->pNext);
  }
  CategoryMultM.Swap(&initMap);
  TESForm_SetInitialized(this, true);
  BSTScatterTableBase_dtor_BGSSoundCategory_float(&initMap);
}
}   // namespace ns_BGSSoundCategorySnapshot_InitItemImpl

// @f4 0x1402d94b0  shared/tesforms/gameplay/BGSSoundCategorySnapshot.cpp:133
namespace ns_BGSSoundCategorySnapshot_ClearData {
// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

// The object that embeds the table.  src: reasoned name
struct BGSSoundCategorySnapshot
{
    uint64_t unk00;                 // 0x00
    uint64_t SourceFiles;                 // 0x08
    uint64_t unk10;                 // 0x10
    uint64_t unk18;                 // 0x18
    uint64_t unk20;                 // 0x20
    HashMap table;        // 0x28
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_float(MapEntry* entry, uint64_t* value);
void MemoryManager_UpdateInitState(void* global, int* flag);
void MemoryManager_Deallocate(void* global, void* block, bool mode);

void BGSSoundCategorySnapshot_ClearData(BGSSoundCategorySnapshot* owner)
{
    MapEntry* entry = owner->table.buckets;
    if (entry != 0) {
        for (uint32_t remaining = owner->table.count; remaining-- != 0;) {
            if (entry->next != 0) {
                BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_float(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        entry = owner->table.buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
        owner->table.count = 0;
        owner->table.unk08 = 0;
        owner->table.buckets = 0;
        owner->table.unk0c = 0;
    } else {
        owner->table.count = 0;
        owner->table.unk08 = 0;
        owner->table.unk0c = 0;
    }
}
}   // namespace ns_BGSSoundCategorySnapshot_ClearData

// @f4 0x1402d9650  shared/tesforms/gameplay/BGSSoundCategorySnapshot.cpp:118
namespace ns_BGSSoundCategorySnapshot_lambda_98ab8720_operator_call {
class TESFile;
class TESForm;
class BGSSoundCategory;

TESFile* TESForm_GetFile(TESForm* form, int index);
void TESForm_AddCompileIndex(uint32_t* formId, TESFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);
void* RTDynamicCast(void* object, int offset, void* fromRtti, void* toRtti, int isReference);
void BSCRC32_GenerateCRC_uint64(uint32_t* crc, uint64_t data, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSoundCategory_float_NoOpPreviousValueFunctor(void* table, void* entries, uint32_t hash, uint64_t* key, float* value, uint16_t* result);
void BSTScatterTableBase_Rehash_BGSSoundCategory_float(void* table);

extern "C" char TESForm_RTTI_Type_Descriptor;
extern "C" char BGSSoundCategory_RTTI_Type_Descriptor;

struct Table
{
    char pad00[0x20];
    void* pTable;
};

struct Context
{
    char pad00[8];
    Table table;
};

struct Binding
{
    TESForm* __this;
    uint32_t* uitempID;
    Context* initMap;

    int BGSSoundCategorySnapshot_lambda_98ab8720_operator_call(uint64_t value, float amount);
};

// src: PC_PDB_2019 0x1402d9650
int Binding::BGSSoundCategorySnapshot_lambda_98ab8720_operator_call(uint64_t apCategory, float afMultiplier)
{
    TESForm* owner = __this;
    uint32_t* id = uitempID;
    BGSSoundCategory* category = (BGSSoundCategory*)apCategory;
    uint32_t formId = (uint32_t)apCategory;
    *id = formId;
    if (formId != 0 && owner)
    {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        category = (BGSSoundCategory*)RTDynamicCast(
            TESForm_GetFormByNumericID(*id), 0, &TESForm_RTTI_Type_Descriptor, &BGSSoundCategory_RTTI_Type_Descriptor, 0);
        apCategory = (uint64_t)category;
        if (!category)
            return BSContainer::Continue;
    }
    Table* table = &initMap->table;
    uint16_t result;
    uint32_t hashValue;
    BSCRC32_GenerateCRC_uint64(&hashValue, (uint64_t)category, 0);
    uint32_t hash = hashValue;
    if (!BSTScatterTableKernel_SetAt_BGSSoundCategory_float_NoOpPreviousValueFunctor(table, table->pTable, hash, &apCategory, &afMultiplier, &result))
    {
        do
        {
            BSTScatterTableBase_Rehash_BGSSoundCategory_float(table);
        } while (!BSTScatterTableKernel_SetAt_BGSSoundCategory_float_NoOpPreviousValueFunctor(table, table->pTable, hash, &apCategory, &afMultiplier, &result));
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSSoundCategorySnapshot_lambda_98ab8720_operator_call

// @f4 0x1402d9780  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSSoundCategory_BGSSoundCategorySnapshot: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSSoundCategory_BGSSoundCategorySnapshot(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x1402d97a0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSSoundCategory_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BGSSoundCategory_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BGSSoundCategory_BSIntToType

// @f4 0x1402d97d0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_98ab8720 {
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


// A sound category.  src: RTTI
class BGSSoundCategory;

// A hash table: sound categories to volumes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BSTScatterTableBase {
public:
    struct Entry {
        BGSSoundCategory* Key;
        float Value;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_98ab87200f8649546c6d225ac662a3d2_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_98ab8720(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

// _lambda_98ab87200f8649546c6d225ac662a3d2_: the work done on each category (its type has no name in C++).
struct Work98ab8720 {
    // _lambda_98ab87200f8649546c6d225ac662a3d2_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BGSSoundCategorySnapshot_lambda_98ab8720_operator_call(BGSSoundCategory* key, float value);

    BSContainer::ForEachResult operator()(BGSSoundCategory*& key, float& value) { return BGSSoundCategorySnapshot_lambda_98ab8720_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_lambda_98ab8720<Work98ab8720>(Work98ab8720& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->Key, entry->Value);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_98ab8720

// @f4 0x1402d98d0  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_BGSSoundCategorySnapshot {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct BSStreamer_ScrapStreamer
{
    void* BufferA;          // 0x00
    uint32_t uiSize;     // 0x08
    uint8_t* pLoc;      // 0x10: read cursor
    uint16_t usVersion;        // 0x18

    template <class T>
    void Read(T* out)
    {
        for (uint32_t i = 0; i < sizeof(T); ++i)
            reinterpret_cast<uint8_t*>(out)[i] = *pLoc++;
    }
};

BSStreamer_ScrapStreamer* BSStreamer_ScrapAllocator_Allocate(BSStreamer_ScrapStreamer* self) throw();
void BSStreamer_ScrapAllocator_Free(BSStreamer_ScrapStreamer* self) throw();

class BGSSoundKeywordMapping
{
public:
    struct ReverbMapTESFileHelper
    {
        uint32_t uiReverbClass;
        uint32_t uiDescriptorFormID;
    };
};

class TESFile
{
public:
    bool GetChunkData(void* buffer, uint32_t size) throw();

    template <class T>
    bool GetChunkDataStructStream(T& aStruct);

    char pad00[0x2b0];
    uint16_t m_currentform_sFormVersion;            // 0x2b0
    uint16_t pad2b2[3];
    uint32_t m_actualChunkSize;     // 0x2b8
};

// src: PC_PDB_2019 0x1402d98d0
template <class T>
bool TESFile::GetChunkDataStructStream(T& aStruct)
{
    BSStreamer_ScrapStreamer buffer;
    buffer.uiSize = m_actualChunkSize;
    BSStreamer_ScrapAllocator_Allocate(&buffer);
    buffer.pLoc = static_cast<uint8_t*>(buffer.BufferA);
    buffer.usVersion = m_currentform_sFormVersion;
    bool bres = GetChunkData(buffer.BufferA, buffer.uiSize);
    if (bres) {
        buffer.Read(&aStruct.uiReverbClass);
        buffer.Read(&aStruct.uiDescriptorFormID);
    }
    BSStreamer_ScrapAllocator_Free(&buffer);
    return bres;
}

template bool TESFile::GetChunkDataStructStream<BGSSoundKeywordMapping::ReverbMapTESFileHelper>(BGSSoundKeywordMapping::ReverbMapTESFileHelper&);
}   // namespace ns_TESFile_GetChunkDataStructStream_BGSSoundCategorySnapshot

// @f4 0x1402d99c0  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSSoundCategory_DEFINED")
namespace ns_TESForm_InitItemTT_BGSSoundCategory {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSSoundCategory_DEFINED
#define F4_FORM_REFERENCE_BGSSoundCategory_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSSoundCategory(FormReference<BGSSoundCategory>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool bresult = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSSoundCategory*>(form);
        bresult = apData.form != 0;
    }
    return bresult;
}
}   // namespace ns_TESForm_InitItemTT_BGSSoundCategory
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSSoundCategory_DEFINED")

// @f4 0x1402d9a40  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BGSSoundCategory*, float>::TableBase::KillTable(void (&)(BGSSoundCategory* const&, const float&), bool);

// @f4 0x1402d9b00  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BGSSoundCategory*, float>::TableKernel::SetAt(BSTDefaultScatterTable<BGSSoundCategory*, float>::TableEntry*, unsigned int, BGSSoundCategory* const&, const float&, BSTDefaultScatterTable<BGSSoundCategory*, float>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1402d9c70  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_BGSSoundCategory_float(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSSoundCategory_float_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);
template bool BSTDefaultScatterTable<BGSSoundCategory*, float>::TableBase::SetAtImpl(BGSSoundCategory* const&, const float&, BSTDefaultScatterTable<BGSSoundCategory*, float>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1402d9d10  bscore/BSTScatterTable.h:1679
template BSTDefaultScatterTable<BGSSoundCategory*, float>::BSTDefaultScatterTable(unsigned int);

// @f4 0x1402d9d50  bscore/bsthashmap.h:455
void BSTScatterTableBase_ctor_BGSSoundCategory(void*);
template BSTHashMap<BGSSoundCategory*, float>::BSTHashMap(unsigned int);

// @f4 0x1402d9d90  bscore/bsthashmap.h:153
template BSTHashMapBase<BSTHashMapTraits<BGSSoundCategory*, float, BSTDefaultScatterTable<BGSSoundCategory*, float>>>::BSTHashMapBase(unsigned int);

// @f4 0x1402d9dd0  bscore/BSTScatterTable.h:1593
void BSTScatterTableBase_ctor_BGSSoundCategory(void* apThis);
template BSTScatterTable<BGSSoundCategory*, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);

// @f4 0x1402d9e10  bscore/BSTScatterTable.h:1012
template BSTScatterTableBase<BSTDefaultScatterTable<BGSSoundCategory*, float>::TableTraits>::BSTScatterTableBase(unsigned int);

// @f4 0x1402d9fd0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSSoundCategorySnapshot_152_ctor {
class BGSSoundCategorySnapshot;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(152, this);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundCategorySnapshot_152_ctor

// @f4 0x1402da000  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSSoundCategorySnapshot_152_121_8_ctor {
// ConcreteObjectFormFactory_BGSSoundCategorySnapshot_152_121_8_ctor: constructs a ConcreteObjectFormFactory<BGSSoundCategorySnapshot, 152, 121, 8>.
// The constructor stores the form-creation input at +8, installs the ConcreteFormFactory base
// vftable, registers the factory in the global form-type table through IFormFactory_RegisterFormFactory(0x98, this),
// and finally installs the ConcreteObjectFormFactory vftable.
// src: RTTI - the executable's vftable symbols name the class and its arguments.

class BGSSoundCategorySnapshot;

void IFormFactory_RegisterFormFactory(unsigned char formType, void* factory);  // registers a factory by form-type id

template <class T, unsigned char formType>
class ConcreteFormFactory
{
public:
    void* unk08;  // form-creation input
    ConcreteFormFactory(void* a) : unk08(a) { IFormFactory_RegisterFormFactory(formType, this); }
    virtual void vm00();
};

template <class T, unsigned char formType, unsigned char unkA, unsigned char unkB>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, formType>
{
public:
    ConcreteObjectFormFactory(void* a) : ConcreteFormFactory<T, formType>(a) {}
    virtual void vm00();
};

ConcreteObjectFormFactory<BGSSoundCategorySnapshot, 152, 121, 8> ConcreteObjectFormFactory_BGSSoundCategorySnapshot_152_121_8_ctor(void* apName)
{
    return ConcreteObjectFormFactory<BGSSoundCategorySnapshot, 152, 121, 8>(apName);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundCategorySnapshot_152_121_8_ctor

// @f4 0x1402da0b0  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BGSSoundCategory*, float>::TableBase::~BSTScatterTableBase();

// @f4 0x1402da1b0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSSoundCategorySnapshot_152_dtor {
class BGSSoundCategorySnapshot;


// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(152);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundCategorySnapshot_152_dtor

// @f4 0x1402da260  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSSoundCategory_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSSoundCategory.
BGSSoundCategory* TESForm_DefaultFormIDResolver_BGSSoundCategory_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSSoundCategory*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSSoundCategory_operator_call

// @f4 0x1402da290
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundCategory_float {
struct BSTScatterTableEntry_BGSSoundCategory_ptr_float { uint8_t unknown0[0x10]; void* pNext; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);

// Clears the slot and optionally returns the object to the cache.
BSTScatterTableEntry_BGSSoundCategory_ptr_float* BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundCategory_float(BSTScatterTableEntry_BGSSoundCategory_ptr_float* self, int flag)
{
    self->pNext = 0;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundCategory_float

// @f4 0x1402da2e0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSSoundCategorySnapshot_152_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundCategorySnapshot;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSSoundCategorySnapshot, 152>* ConcreteFormFactory_BGSSoundCategorySnapshot_152_scalar_deleting_dtor(ConcreteFormFactory<BGSSoundCategorySnapshot, 152>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundCategorySnapshot_152_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402da350
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSSoundCategorySnapshot {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundCategorySnapshot;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSSoundCategorySnapshot, 152>* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSSoundCategorySnapshot(ConcreteFormFactory<BGSSoundCategorySnapshot, 152>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSSoundCategorySnapshot
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402da3c0
namespace ns_BGSSoundCategorySnapshot_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BGSSoundCategorySnapshot_vftable[];
void BSTScatterTableBase_dtor_BGSSoundCategory_float(void* ptr);
void TESForm_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BGSSoundCategorySnapshot_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = BGSSoundCategorySnapshot_vftable;
    BSTScatterTableBase_dtor_BGSSoundCategory_float(reinterpret_cast<uint8_t*>(self) + 40);
    TESForm_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BGSSoundCategorySnapshot_scalar_deleting_dtor

// @f4 0x1402da430  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BGSSoundCategory*, float, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory*, float, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x1402da510  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSSoundCategorySnapshot_152_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*) throw();

class TESFileArray;
class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    TESFileArray* SourceFiles;
    unsigned iFormFlags;
    unsigned iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

extern const unsigned char BSTScatterTableKernel_deadbeef_BGSSoundCategory[];

template<class Key, class Value>
class BSTHashMap {
    struct Entry;
    unsigned char reserved[12];
    unsigned capacity;
    unsigned freeCount;
    unsigned good;
    const Entry* sentinel;
    struct HeapAllocator {
        size_t reserved;
        Entry* entries;
        HeapAllocator() : entries(0) {}
    } allocator;
public:
    BSTHashMap() : capacity(0), freeCount(0), good(0),
        sentinel(reinterpret_cast<const Entry*>(BSTScatterTableKernel_deadbeef_BGSSoundCategory)) {}
};

class BGSSoundCategory;
class BGSSoundCategorySnapshot : public TESForm {
    BSTHashMap<BGSSoundCategory*, float> categoryMult;
    signed char priority;
public:
    BGSSoundCategorySnapshot() : priority(50) { cFormType = 152; }
    virtual ~BGSSoundCategorySnapshot();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x1402da510
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::Create();
}   // namespace ns_ConcreteFormFactory_BGSSoundCategorySnapshot_152_Create

// @f4 0x1402da5a0  bscore/BSTScatterTable.h:1666
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory*, float, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSSoundCategory*, float, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1402da630  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BGSSoundCategory*, float>::TableEntry* BSTDefaultScatterTable<BGSSoundCategory*, float>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSSoundCategory*, float>::TableEntry*, unsigned int, BGSSoundCategory* const&) const;

// @f4 0x1402da690  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<BGSSoundCategory*, float>::TableBase::GetAtImpl(BGSSoundCategory* const&, float&) const;

// @f4 0x1402da730  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSSoundCategorySnapshot_152_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundCategorySnapshot factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundCategorySnapshotFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(SCSN_ID);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundCategorySnapshot_152_GetFormID

// @f4 0x1402da740  shared/formcomponents/TESForm.h:215
void* ConcreteFormFactory_BGSSoundCategorySnapshot_152_GetFormName(void** block)
{
    return block[1];
}

// @f4 0x1402da750  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BGSSoundCategory*, float>::TableEntry* BSTDefaultScatterTable<BGSSoundCategory*, float>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BGSSoundCategory*, float>::TableEntry*);

// @f4 0x1402da7b0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSSoundCategorySnapshot {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundCategorySnapshot factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundCategorySnapshotFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(CATEGORY_AUDIO);
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSSoundCategorySnapshot

// @f4 0x1402da7c0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_GetObjectName_BGSSoundCategorySnapshot {
struct ConcreteObjectFormFactory_BGSSoundCategorySnapshot_152_121_8 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteObjectFormFactory_GetObjectName_BGSSoundCategorySnapshot(ConcreteObjectFormFactory_BGSSoundCategorySnapshot_152_121_8* self) {
    return self->pName;
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectName_BGSSoundCategorySnapshot

// @f4 0x1402da7d0  shared/formcomponents/TESForm.h:234
// src: PDB 1.10.155 name ConcreteObjectFormFactory::GetObjectType.
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSSoundCategorySnapshot factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE ConcreteObjectFormFactory_BGSSoundCategorySnapshot_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x79);
}

// @f4 0x1402da7e0  bscore/BSTScatterTable.h:171
template BSTDefaultScatterTable<BGSSoundCategory*, float>::TableEntry* BSTDefaultScatterTable<BGSSoundCategory*, float>::TableKernel::GetOccupied(BSTDefaultScatterTable<BGSSoundCategory*, float>::TableEntry*, const BSTDefaultScatterTable<BGSSoundCategory*, float>::TableEntry*);

// @f4 0x1402da800  bscore/BSTScatterTable.h:1634
template unsigned int BSTScatterTableDefaultHashPolicy<BGSSoundCategory*>::Hash(BGSSoundCategory* const&) const;

// @f4 0x1402da890  bscore/BSTScatterTable.h:148
void BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_float()
{
}
template void BSTDefaultScatterTable<BGSSoundCategory*, float>::TableKernel::NoOpFunctor(BGSSoundCategory* const&, const float&);

// @f4 0x1402da8a0  shared/tesforms/gameplay/BGSSoundCategorySnapshot.h:88
// Reads the 32-bit value the argument points to.
int BGSSoundCategorySnapshot_CategoryMapTESFileHelper_QCategoryAsForm(int* value) {
    return *value;
}

// @f4 0x1402da8b0  bscore/BSTScatterTable.h:1615
template BGSSoundCategory* const& BSTScatterTableDefaultKVStorage<BGSSoundCategory*, float>::QKey() const;

// @f4 0x1402da8c0  bscore/BSTScatterTable.h:77
template BGSSoundCategory* const& BSTScatterTableEntry<BGSSoundCategory*, float, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x1402da8d0  bscore/bsthashmap.h:309
template unsigned int BSTHashMap<BGSSoundCategory*, float>::MapBase::QSize() const;

// @f4 0x1402da8e0  bscore/BSTScatterTable.h:1243
template unsigned int BSTDefaultScatterTable<BGSSoundCategory*, float>::TableBase::QSizeImpl() const;

// @f4 0x1402da8f0  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BGSSoundCategory*, float>::TableEntry* BSTDefaultScatterTable<BGSSoundCategory*, float>::TableKernel::QTerminatorAddr();

// @f4 0x1402da900  bscore/BSTScatterTable.h:1616
template const float& BSTScatterTableDefaultKVStorage<BGSSoundCategory*, float>::QValue() const;

// @f4 0x1402da910  bscore/BSTScatterTable.h:78
template const float& BSTScatterTableEntry<BGSSoundCategory*, float, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x1402da920  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
template void BSTDefaultScatterTable<BGSSoundCategory*, float>::TableBase::Rehash();

// @f4 0x1402daa70  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundCategory_float(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSoundCategory_float_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(hash) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), entry, sizeof(*entry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSoundCategory_float(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = phead->next;
                phead->next = freeEntry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
                pcoll->next = freeEntry;
                memcpy_s(phead, sizeof(*phead), entry, sizeof(*entry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
template bool BSTDefaultScatterTable<BGSSoundCategory*, float>::TableKernel::SetAt(BSTDefaultScatterTable<BGSSoundCategory*, float>::TableEntry*, unsigned int, BSTDefaultScatterTable<BGSSoundCategory*, float>::TableEntry*);

// @f4 0x1402dabc0  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BGSSoundCategory*, float>::TableBase::SetAtImpl(BGSSoundCategory* const&, const float&);

// @f4 0x1429c0d30  shared/tesforms/gameplay/BGSSoundCategorySnapshot.cpp:22
extern void* sSoundCategorySnapshotFactory;
extern void* ConcreteObjectFormFactory_BGSSoundCategorySnapshot_152_121_8_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sSoundCategorySnapshotFactory();
int atexit_atonexit(void (*apFunc)());

void init_sSoundCategorySnapshotFactory()
{
	IFormFactory_RegisterFormFactory(0x98, &sSoundCategorySnapshotFactory);
	sSoundCategorySnapshotFactory = ConcreteObjectFormFactory_BGSSoundCategorySnapshot_152_121_8_vftable;
	atexit_atonexit(atexit_sSoundCategorySnapshotFactory);
}
