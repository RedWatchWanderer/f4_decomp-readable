// Functions of game/savegame/BGSSaveLoadFormIDMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "NewOverloads.h"
#include <type_traits>
#include <utility>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/TESDataHandler.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"

// @f4 0x140cdaf60  game/savegame/BGSSaveLoadFormIDMap.cpp:17
namespace ns_BGSSaveLoadFormIDMap_ctor {
extern uint8_t BSTScatterTableKernel_deadbeef[];

#pragma pack(push, 4)
// A 0x30-byte slot (the same layout as the single-slot objects of this family).
struct Slot
{
    void Init()
    {
        unk0C = 0;
        unk14 = 0;
        unk28 = 0;
        unk18 = BSTScatterTableKernel_deadbeef;
    }

    uint8_t  unk00[0xc];
    uint64_t unk0C; // 0x0c
    uint32_t unk14; // 0x14
    void*    unk18; // 0x18
    uint8_t  unk20[8];
    uint64_t unk28; // 0x28
};
#pragma pack(pop)

struct BGSSaveLoadFormIDMap;
void BGSSaveLoadFormIDMap_AddFormID(BGSSaveLoadFormIDMap* object, int flags);

struct BGSSaveLoadFormIDMap
{
    BGSSaveLoadFormIDMap* BGSSaveLoadFormIDMap_ctor(); // constructor

    Slot slots[2]; // 0x00
    uint32_t       iCurrentIndex;    // 0x60
};

BGSSaveLoadFormIDMap* BGSSaveLoadFormIDMap::BGSSaveLoadFormIDMap_ctor()
{
    slots[0].Init();
    slots[1].Init();
    iCurrentIndex = 0;
    BGSSaveLoadFormIDMap_AddFormID(this, 0);
    return this;
}
}   // namespace ns_BGSSaveLoadFormIDMap_ctor

// @f4 0x140cdafb0  game/savegame/BGSSaveLoadFormIDMap.cpp:22
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x8 and +0x38.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    First first;
    char unknown009[0x2f];
    Second second;

    void BGSSaveLoadFormIDMap_dtor();
};

void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(Second* second);
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(First* first);

// Tears the members down, last first.
void Owner::BGSSaveLoadFormIDMap_dtor()
{
    BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(&second);
    BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(&first);
}

// @f4 0x140cdafe0  game/savegame/BGSSaveLoadFormIDMap.cpp:36
namespace ns_BGSSaveLoadFormIDMap_Clear {
template <class Key> struct BSTScatterTableDefaultHashPolicy;

template <class Key, class Value, class Storage> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int Minimum>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits> class BSTScatterTableKernel {
public:
    static void NoOpFunctor(const typename Traits::KeyType& key, const typename Traits::ValueType& value);
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::Entry Entry;

    typedef void (*ClearVisitor)(const typename Traits::KeyType&, const typename Traits::ValueType&);

    void Clear(ClearVisitor visit, bool release)
    {
        Entry* entry = entries;
        if (entry) {
            for (unsigned int remaining = capacity; remaining-- != 0;) {
                if (entry->next) {
                    visit(entry->key, entry->value);
                    entry->next = nullptr;
                }
                ++entry;
            }
            if (release) {
                Entry* releasedEntries = entries;
                ourFree(releasedEntries);
                capacity = 0;
                entries = nullptr;
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        nextFree = capacity;
    }

private:
    unsigned int precedingCapacity;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    const Entry* endOfChain;
    unsigned char allocatorState[8];
    Entry* entries;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<
    unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> >,
    8> > FormIDTable;

class BGSSaveLoadFormIDMap {
public:
    void Clear();
    unsigned int AddFormID(unsigned int formID);

private:
    char precedingFormIDToIndex[8];
    FormIDTable formIDToIndex;
    char precedingIndexToFormID[8];
    FormIDTable indexToFormID;
    unsigned int iCurrentIndex;
};

// src: PC_PDB_2019 0x140cdafe0
void BGSSaveLoadFormIDMap::Clear()
{
    formIDToIndex.Clear(FormIDTable::NoOpFunctor, true);
    indexToFormID.Clear(FormIDTable::NoOpFunctor, true);
    iCurrentIndex = 0;
    AddFormID(0);
}
}   // namespace ns_BGSSaveLoadFormIDMap_Clear

// @f4 0x140cdb110  game/savegame/BGSSaveLoadFormIDMap.cpp:31
extern "C" void BSTScatterTableBase_KillTable_BGSAnimationSubGraphDataSingleton(void* self, void* fn, uint8_t flag);
extern "C" void BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(void);

extern "C" void BGSSaveLoadFormIDMap_ClearMaps(void* self, uint8_t abFreeMemory)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_KillTable_BGSAnimationSubGraphDataSingleton(p + 8, &BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton, abFreeMemory);
    BSTScatterTableBase_KillTable_BGSAnimationSubGraphDataSingleton(p + 0x38, &BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton, abFreeMemory);
}

// @f4 0x140cdb160  game/savegame/BGSSaveLoadFormIDMap.cpp:46
namespace ns_BGSSaveLoadFormIDMap_AddFormID {
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern bool TESDataHandler_IsFormIDCreated(TESDataHandler *self, unsigned aiFormID);
extern void BSCRC32_GenerateCRC_2(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);
extern void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(void *self);
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class Storage> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef H HashPolicy;
  typedef A Allocator;
  typedef K Key;
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
extern void *BSTScatterTableKernel_GetNewEntry_BGSAnimationSubGraphDataSingleton(void *self, void *apTable);
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicy {
public:
  typedef typename Traits::Entry Entry;
  typedef typename Traits::Key Key;
  typedef typename Traits::Value Value;
  unsigned uiSize, uiFree, uiLastFree;
  Entry *pTerminator;

  struct NoOpPreviousValueFunctor {
    void operator()(const Value &) const {}
  };
  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const Key &key, const Value &value,
               Previous &previous)
  {
      bool result = false;
      if (table)
      {
          Entry* head = table + (hash & (uiSize - 1));
          if (!head->next)
          {
              Entry* const next = pTerminator;
              head->key = key;
              head->value = value;
              head->next = next;
              --uiFree;
              result = true;
          }
          else
          {
              Entry* entry = head;
              do
              {
                  if (entry->key == key)
                  {
                      previous(entry->value);
                      entry->value = value;
                      result = true;
                  }
                  else
                  {
                      entry = entry->next;
                  }
              } while (!result && entry != pTerminator);
              if (!result)
              {
                  entry = static_cast<Entry *>(BSTScatterTableKernel_GetNewEntry_BGSAnimationSubGraphDataSingleton(this, table));
                  if (entry)
                  {
                      unsigned residentHash;
                      BSCRC32_GenerateCRC_2(residentHash, head->key, 0);
                      Entry* home = table + (residentHash & (uiSize - 1));
                      if (head == home)
                      {
                          // the slot holds the head of this key's own chain: the new entry becomes its second
                          Entry* const next = head->next;
                          entry->key = key;
                          entry->value = value;
                          entry->next = next;
                          head->next = entry;
                      }
                      else
                      {
                          // the slot holds an entry of another chain: that one moves to the free slot
                          while (home->next != head)
                              home = home->next;
                          memcpy_s(entry, sizeof(Entry), head, sizeof(Entry));
                          home->next = entry;
                          Entry* const next = pTerminator;
                          head->key = key;
                          head->value = value;
                          head->next = next;
                      }
                      result = true;
                  }
              }
          }
      }
      return result;
  }
  const Entry *GetAt(const Entry *table, unsigned hash, const Key &key) const {
    const Entry *found = 0;
    if (table) {
      const Entry *entry = table + (hash & (this->uiSize - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != this->pTerminator);
      }
    }
    return found;
  }
};
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>,
                            public Traits::Allocator {
  typedef typename Traits::Entry Entry;

public:
  Entry *pTable;
  bool GetAtImpl(const typename Traits::Key &key,
                 typename Traits::Value &value) const {
    unsigned raw;
    BSCRC32_GenerateCRC_2(raw, key, 0);
    const typename Traits::Entry *found = this->GetAt(this->pTable, raw, key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
class BSTHashMap {
public:
  typedef BSTScatterTableEntry<unsigned, unsigned,
                               BSTScatterTableDefaultKVStorage>
      Entry;
  typedef BSTScatterTableTraits<unsigned, unsigned,
                                BSTScatterTableDefaultKVStorage,
                                BSTScatterTableDefaultHashPolicy<unsigned>,
                                BSTScatterTableHeapAllocator<Entry>, 8>
      Traits;
  typedef BSTScatterTableBase<Traits> Kernel;
  void *policy;
  Kernel kernel;
  typedef Kernel::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

  bool GetAt(const unsigned &key, unsigned &value) const {
    return kernel.GetAtImpl(key, value);
  }
};
class BGSSaveLoadFormIDMap {
  BSTHashMap FormIDToIndexMap, IndexToFormIDMap;
  unsigned iCurrentIndex;

public:
  unsigned AddFormID(unsigned aiFormID);
};

// src: PC_PDB_2019 0x140cdb160
unsigned BGSSaveLoadFormIDMap::AddFormID(unsigned aiFormID) {
  if (TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, aiFormID))
    return aiFormID;
  unsigned iindex;
  if (!FormIDToIndexMap.GetAt(aiFormID, iindex)) {
    iindex = iCurrentIndex++;
    {
      BSTHashMap::NoOpPreviousValueFunctor previous;
      unsigned crc;
      BSCRC32_GenerateCRC_2(crc, aiFormID, 0);
      unsigned hash = crc;
      BSTHashMap::Kernel *map = &FormIDToIndexMap.kernel;
      while (!map->SetAt(map->pTable, hash, aiFormID, iindex, previous))
        BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(map);
    }
    {
      BSTHashMap::NoOpPreviousValueFunctor previous;
      unsigned crc;
      BSCRC32_GenerateCRC_2(crc, iindex, 0);
      unsigned hash = crc;
      BSTHashMap::Kernel *map = &IndexToFormIDMap.kernel;
      while (!map->SetAt(map->pTable, hash, iindex, aiFormID, previous))
        BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(map);
    }
  }
  return iindex;
}
}   // namespace ns_BGSSaveLoadFormIDMap_AddFormID

// @f4 0x140cdb310  game/savegame/BGSSaveLoadFormIDMap.cpp:67
namespace ns_BGSSaveLoadFormIDMap_GetFormID {
struct BGSSaveLoadFormIDMap;

void BSCRC32_GenerateCRC_2(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int Key;
	unsigned int value;
	HashEntry0* pNext;
};

struct BSTHashMap_unsigned_int_unsigned_int_BSTDefaultScatterTable
{
	char pad00[0xc];
	unsigned int uiSize;
	char pad10[0x8];
	HashEntry0* pTerminator;
	char pad20[0x8];
	HashEntry0* pTable;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(BSTHashMap_unsigned_int_unsigned_int_BSTDefaultScatterTable& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_2(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.pTable)
	{
		HashEntry0* entry = &aTable.pTable[hash & (aTable.uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->pNext;
			} while (entry && entry != aTable.pTerminator);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(BSTHashMap_unsigned_int_unsigned_int_BSTDefaultScatterTable& aTable, const unsigned int& arKey, unsigned int& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct BGSSaveLoadFormIDMap
{
	char pad00[0x30];
	BSTHashMap_unsigned_int_unsigned_int_BSTDefaultScatterTable IndexToFormIDMap;
    unsigned int GetFormID(unsigned int auiArg1);
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_TESDataHandler;
unsigned char TESDataHandler_IsFormIDCreated(unsigned __int64);

unsigned int BGSSaveLoadFormIDMap::GetFormID(unsigned int aiFormIDIndex)
{
	unsigned char formIDCreated = TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler);
	if (formIDCreated)
	{
	return aiFormIDIndex;
	}
	unsigned int hv0;
	bool r1 = Get(IndexToFormIDMap, aiFormIDIndex, hv0);
	if (r1)
	{
	return hv0;
	}
	return 0;
}
}   // namespace ns_BGSSaveLoadFormIDMap_GetFormID

// @f4 0x140cdb3e0  game/savegame/BGSSaveLoadFormIDMap.cpp:96
namespace ns_BGSSaveLoadFormIDMap_Save {
struct DataHandler;
struct BGSSaveLoadFile;

extern DataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
bool TESDataHandler_IsFormIDCreated(DataHandler* handler, uint32_t formId);
void SaveGameDataToFileFunction(BGSSaveLoadFile* writer, const void* data, uint32_t bytes);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct BSTScatterTableEntry_unsigned_int_unsigned_int
{
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pNext;
};

struct BGSSaveLoadFormIDMap
{
    std::aligned_storage<0x38, 8>::type saveState;
    uint32_t allocatorFlags;
    uint32_t IndexToFormIDMap_uiSize;
    uint32_t IndexToFormIDMap_uiFree;
    uint32_t IndexToFormIDMap_uiLastFree;
    BSTScatterTableEntry_unsigned_int_unsigned_int* IndexToFormIDMap_pTerminator;
    void* allocator;
    BSTScatterTableEntry_unsigned_int_unsigned_int* IndexToFormIDMap_pTable;
    uint32_t iCurrentIndex;

    void FindEntry(BSTScatterTableEntry_unsigned_int_unsigned_int*& found, uint32_t id, uint32_t hash) const
    {
        found = 0;
        if (IndexToFormIDMap_pTable)
        {
            BSTScatterTableEntry_unsigned_int_unsigned_int* entry = IndexToFormIDMap_pTable + (size_t(IndexToFormIDMap_uiSize - 1) & size_t(hash));
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->Key == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != IndexToFormIDMap_pTerminator);
            }
        }
    }

    bool FindMappedId(uint32_t id, uint32_t& output) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, id, 0);
        BSTScatterTableEntry_unsigned_int_unsigned_int* found;
        FindEntry(found, id, hash);
        const bool exists = found != 0;
        if (exists)
            output = found->Value;
        return exists;
    }

    void BGSSaveLoadFormIDMap_Save(BGSSaveLoadFile* writer) const;
};

inline void WriteId(BGSSaveLoadFile* writer, uint32_t id)
{
    SaveGameDataToFileFunction(writer, &id, sizeof(id));
}

void BGSSaveLoadFormIDMap::BGSSaveLoadFormIDMap_Save(BGSSaveLoadFile* apFile) const
{
    const uint32_t icount = iCurrentIndex - 1;
    SaveGameDataToFileFunction(apFile, &icount, sizeof(icount));
    for (uint32_t i = 1; i < iCurrentIndex; ++i)
    {
        uint32_t mappedId;
        if (TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, i))
            mappedId = i;
        else
        {
            if (!FindMappedId(i, mappedId))
                mappedId = 0;
        }
        WriteId(apFile, mappedId);
    }
}
}   // namespace ns_BGSSaveLoadFormIDMap_Save

// @f4 0x140cdb4d0  game/savegame/BGSSaveLoadFormIDMap.cpp:111
namespace ns_BGSSaveLoadFormIDMap_Load {
struct Stream;

struct Table;
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(Table* table, void* entries, uint32_t hash, const uint32_t& key,
                   const uint32_t& value, void* result);
void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(Table* table);

struct Table
{
    char pad00[0x20];
    void* entries;

    void Insert(const uint32_t& key, const uint32_t& value, bool& result)
    {
        uint32_t hashValue;
        BSCRC32_GenerateCRC_2(&hashValue, key, 0);
        uint32_t hash = hashValue;
        while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(this, entries, hash, key, value, &result))
            BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(this);
    }
};

struct BGSSaveLoadFormIDMap
{
    char pad00[8];
    Table idToIndex;
    char pad30[8];
    Table indexToId;
    uint32_t iCurrentIndex;
    void Load(Stream* stream);
};

class BGSSaveLoadGame;
extern BGSSaveLoadGame* pSaveLoadGame;

void BGSSaveLoadFormIDMap_Clear(BGSSaveLoadFormIDMap* self);
void LoadGameDataFromFileFunction(Stream* stream, void* buffer, uint32_t size);
uint32_t BGSSaveLoadGame_GetConvertedFormID(void* manager, uint32_t formID);
inline uint32_t ResolveID(uint32_t formID)
{
    if ((uint8_t)(formID >> 24) != 0xff)
        formID = BGSSaveLoadGame_GetConvertedFormID(pSaveLoadGame, formID);
    return formID;
}

void BGSSaveLoadFormIDMap::Load(Stream* apFile)
{
    BGSSaveLoadFormIDMap_Clear(this);
    uint32_t icount = 0;
    LoadGameDataFromFileFunction(apFile, &icount, 4);
    for (uint32_t i = 0; i < icount; ++i)
    {
        uint32_t iformID = 0;
        LoadGameDataFromFileFunction(apFile, &iformID, 4);
        uint32_t iconvertedFormID = ResolveID(iformID);
        bool inserted;
        if (iconvertedFormID)
            idToIndex.Insert(iconvertedFormID, iCurrentIndex, inserted);
        indexToId.Insert(iCurrentIndex, iconvertedFormID, inserted);
        ++iCurrentIndex;
    }
}
}   // namespace ns_BGSSaveLoadFormIDMap_Load

// @f4 0x140cdb6b0  game/savegame/BGSSaveLoadFormIDMap.cpp:142
namespace ns_BGSSaveLoadFormIDMap_Swap {
// src: PC_PDB_2019 0x140cdb6b0

struct BSTScatterTableBase {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    void* sentinel;
    uint64_t pad18;
    void* entries;

    void Swap(BSTScatterTableBase* other) {
        std::swap(other->capacity, capacity);
        std::swap(other->freeCount, freeCount);
        std::swap(other->freeOffset, freeOffset);
        std::swap(other->sentinel, sentinel);
        std::swap(other->entries, entries);
    }
};

struct BSTScatterTableKernel {
    uint64_t pad00;
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableKernel, public BSTScatterTableBase {
public:
    void Swap(BSTHashMap& other) {
        BSTScatterTableBase::Swap(&other);
    }
};

class BGSSaveLoadFormIDMap {
public:
    BSTHashMap<unsigned int, unsigned int> FormIDToIndexMap;
    BSTHashMap<unsigned int, unsigned int> IndexToFormIDMap;
    unsigned int iCurrentIndex;

    void Swap(BGSSaveLoadFormIDMap& arRhs);
};

void BGSSaveLoadFormIDMap::Swap(BGSSaveLoadFormIDMap& arRhs) {
    FormIDToIndexMap.Swap(arRhs.FormIDToIndexMap);
    IndexToFormIDMap.Swap(arRhs.IndexToFormIDMap);
    std::swap(arRhs.iCurrentIndex, iCurrentIndex);
}
}   // namespace ns_BGSSaveLoadFormIDMap_Swap

// @f4 0x140cdb790  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSSaveLoadFormIDMap_lambda_7b450ed6_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}

// @f4 0x140cdb7a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadFormIDMap_lambda_7b450ed6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadFormIDMap_lambda_7b450ed6_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadFormIDMap_lambda_7b450ed6_operator_call

// @f4 0x140cdb830  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadFormIDMap_lambda_06bb739e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}

// @f4 0x140cdb850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadFormIDMap_lambda_06bb739e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadFormIDMap_lambda_06bb739e_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSSaveLoadFormIDMap_lambda_06bb739e_helper_func_cdecl

// @f4 0x142a9c350  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadFormIDMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadFormIDMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadFormIDMap);
}

// @f4 0x142bd7f00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadFormIDMap {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadFormIDMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadFormIDMap
