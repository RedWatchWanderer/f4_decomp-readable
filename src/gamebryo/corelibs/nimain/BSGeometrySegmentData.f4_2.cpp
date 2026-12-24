// Functions of gamebryo/corelibs/nimain/BSGeometrySegmentData in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>

// @f4 0x141b9aa00
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSGeometrySegmentFlagData_ReadFromJson {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
namespace Json {
class Value;
}
// The integer constructor takes the destination and a signed default value.
extern void Json_Value_ctor_int(Json::Value *, int);
namespace Json {
class Value {
  union {
    __int64 integer;
    double real;
    void *pointer;
  } value_;
  unsigned type_;
  void *comments_;
  size_t start_, limit_;

public:
  Value(bool);
  Value(int v) { Json_Value_ctor_int(this, v); }
  ~Value();
  bool isMember(const char *) const;
  Value get(const char *, const Value &) const;
  bool asBool() const;
  const char *asCString() const;
  unsigned asUInt() const;
  unsigned size() const;
  const Value &operator[](const char *) const;
  const Value &operator[](unsigned) const;
};
} // namespace Json
extern const char *DeltaBones_JSON_NAME, *DeltaCount_JSON_NAME, *AllSegmentsAreEnabled_JSON_NAME_Legacy,
    *BaseBoneName_JSON_NAME, *BaseCollisionFilter_JSON_NAME_Legacy, *BoneName_JSON_NAME, *BoneDeltaList_JSON_NAME,
    *CollisionFilterDeltas_JSON_NAME_Legacy, *Deltas_JSON_NAME_Legacy;
extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDefaultC, BSGeometrySegmentFlagData_SegmentBoneDisabledC;
extern int BSsprintf_char_u_int64_char(char *, size_t, const char *, ...);
namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned data, unsigned initial);
}
// SetAt receives the kernel, entry array and previous-value functor by address.
extern bool BSTScatterTableKernel_SetAt_BGSSaveLoadManager(void *, void *, unsigned, const unsigned &,
                          const BSFixedString &, void *);
// Rehash takes the same kernel address as SetAt.
extern void BSTScatterTableBase_Rehash_BGSSaveLoadManager(void *);
struct DeltaMap {
  void *tableBase;
  struct Kernel {
    struct Entry {
      unsigned key;
      BSFixedString value;
      Entry *next;
      Entry(unsigned index, const BSFixedString &bone, Entry *chain)
          : key(index), value(bone), next(chain) {}
      __forceinline void Create(const unsigned &index,
                                const BSFixedString &bone, Entry *chain) {
        new (this) Entry(index, bone, chain);
      }
    };
    unsigned state, capacity, freeCount, nextFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    __forceinline void Set(const unsigned& key, const BSFixedString& value) {
      SetAt(key, key, value);
    }
    __forceinline void SetFilter(unsigned segment, const char* filter) {
      // Q14: Keep the hash input separate from the key passed by reference.
      const unsigned key = segment;
      SetAt(key, segment, BSFixedString(filter));
    }
    __forceinline void SetAt(const unsigned& key, unsigned hashInput, const BSFixedString& value) {
      unsigned crc;
      BSCRC32::GenerateCRC(crc, hashInput, 0);
      const unsigned hash = crc;
      struct NoOpPreviousValueFunctor {} prev;
      while (!BSTScatterTableKernel_SetAt_BGSSaveLoadManager(this, entries, hash, key, value, &prev))
        BSTScatterTableBase_Rehash_BGSSaveLoadManager(this);
    }
    __forceinline Entry *FreeEntry(Entry *table, unsigned mask) {
      Entry *freeEntry = 0;
      const unsigned numFree = freeCount;
      if (!numFree)
        return 0;
      while (!freeEntry) {
        nextFree = (nextFree - 1) & mask;
        if (!table[nextFree].next)
          freeEntry = table + nextFree;
      }
      freeCount = numFree - 1;
      return freeEntry;
    }
    __forceinline bool Put(Entry *table, unsigned hash, const unsigned &key,
                           const BSFixedString &value) {
      if (!table)
        return false;
      unsigned mask = capacity - 1;
      Entry *slot = table + (hash & mask);
      if (!slot->next) {
        slot->Create(key, value, sentinel);
        --freeCount;
        return true;
      }
      Entry *it = slot;
      do {
        if (it->key == key) {
          it->value = value;
          return true;
        }
        it = it->next;
      } while (it != sentinel);
      Entry *freeEntry = FreeEntry(table, capacity - 1);
      if (!freeEntry)
        return false;
      unsigned previousHash;
      BSCRC32::GenerateCRC(previousHash, slot->key, 0);
      Entry *home = table + (previousHash & (capacity - 1));
      if (slot == home) {
        freeEntry->Create(key, value, slot->next);
        slot->next = freeEntry;
      } else {
        while (home->next != slot)
          home = home->next;
        memcpy_s(freeEntry, sizeof(Entry), slot, sizeof(Entry));
        home->next = freeEntry;
        slot->Create(key, value, sentinel);
      }
      return true;
    }
    __forceinline void SetBone(unsigned key, const BSFixedString &value) {
      unsigned crc;
      BSCRC32::GenerateCRC(crc, key, 0);
      const unsigned hash = crc;
      while (!Put(entries, hash, key, value))
        BSTScatterTableBase_Rehash_BGSSaveLoadManager(this);
    }
  } kernel;
};
class BSGeometrySegmentFlagData {
  DeltaMap SegmentDeltas;
  BSFixedString BaseBoneName;

public:
  void ReadFromJson(const Json::Value &arData);
};
// src: PC_PDB_2019 0x141b9aa00
void BSGeometrySegmentFlagData::ReadFromJson(const Json::Value &arData) {
  bool allEnabled = false;
  if (arData.isMember(AllSegmentsAreEnabled_JSON_NAME_Legacy)) {
    allEnabled = arData.get(AllSegmentsAreEnabled_JSON_NAME_Legacy, true).asBool();
    BaseBoneName = allEnabled ? BSGeometrySegmentFlagData_SegmentBoneDefaultC : BSGeometrySegmentFlagData_SegmentBoneDisabledC;
  } else if (arData.isMember(BaseCollisionFilter_JSON_NAME_Legacy)) {
    char filterAsString[5];
    BSsprintf_char_u_int64_char(filterAsString, sizeof(filterAsString), "*%u",
                  arData[BaseCollisionFilter_JSON_NAME_Legacy].asUInt());
    BaseBoneName = filterAsString;
  } else if (arData.isMember(BaseBoneName_JSON_NAME)) {
    BaseBoneName = arData.get(BaseBoneName_JSON_NAME, true).asCString();
  }
  unsigned count = arData.get(DeltaCount_JSON_NAME, 0).asUInt();
  if (!count)
    return;
  if (arData.isMember(Deltas_JSON_NAME_Legacy)) {
    Json::Value deltas = arData.get(Deltas_JSON_NAME_Legacy, 0);
    for (unsigned i = 0; i < count; ++i)
      SegmentDeltas.kernel.Set(deltas[i].asUInt(),
                               allEnabled ? BSGeometrySegmentFlagData_SegmentBoneDisabledC : BSGeometrySegmentFlagData_SegmentBoneDefaultC);
  } else if (arData.isMember(CollisionFilterDeltas_JSON_NAME_Legacy)) {
    Json::Value deltas = arData.get(CollisionFilterDeltas_JSON_NAME_Legacy, 0);
    for (unsigned i = 0; i < count; ++i) {
      unsigned filter = deltas[i].asUInt();
      char filterAsString[5];
      BSsprintf_char_u_int64_char(filterAsString, sizeof(filterAsString), "*%u",
                    filter >> 24);
      SegmentDeltas.kernel.SetFilter(filter & 0xffffff, filterAsString);
    }
  } else if (arData.isMember(DeltaBones_JSON_NAME)) {
    Json::Value deltas = arData.get(DeltaBones_JSON_NAME, 0);
    // The first pass visits every index list even though the sum is unused.
    unsigned total = 0;
    for (unsigned i = 0; i < count; ++i)
      total += deltas[i][BoneDeltaList_JSON_NAME].size();
    for (unsigned i = 0; i < count; ++i) {
      const Json::Value &bone = deltas[i];
      const Json::Value &indices = bone[BoneDeltaList_JSON_NAME];
      unsigned length = indices.size();
      for (unsigned j = 0; j < length; ++j) {
        BSFixedString name(bone[BoneName_JSON_NAME].asCString());
        if (BaseBoneName.pData != name.pData)
          SegmentDeltas.kernel.SetBone(indices[j].asUInt(), name);
      }
    }
  }
}
}   // namespace ns_BSGeometrySegmentFlagData_ReadFromJson
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
