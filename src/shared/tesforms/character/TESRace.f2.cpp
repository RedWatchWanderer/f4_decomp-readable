// Functions of shared/tesforms/character/TESRace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <string.h>
#include "types/TESRace.h"
#include "types/BGSBodyPart.h"
#include "types/PART_DATA.h"
#include "types/RACE_DATA.h"

// @f4 0x140603bd0  shared/tesforms/character/TESRace.cpp:3286
float TESRace_GetOnCrippleGenericDebrisScale(TESRace* self, BGSBodyPart* apBodyPart)
{
    const float fret = self->Data.fOnCrippleGenericDebrisScale;
    if (!(apBodyPart == 0)) {
        const float fbodyDataRet = apBodyPart->Data.fOnCrippleGenericDebrisScale;
        if (!(fbodyDataRet == _mm_cvtss_f32(_mm_setzero_ps()))) {
            return fbodyDataRet;
        } else {
            return fret;
        }
    } else {
        return fret;
    }
}

// @f4 0x140603cf0  shared/tesforms/character/TESRace.cpp:3391
float TESRace_GetDismemberGenericDebrisScale(TESRace* self, BGSBodyPart* apBodyPart)
{
    const float fret = self->Data.fDismemberGenericDebrisScale;
    if (!(apBodyPart == 0)) {
        const float fbodyDataRet = apBodyPart->Data.fDismemberGenericDebrisScale;
        if (!(fbodyDataRet == _mm_cvtss_f32(_mm_setzero_ps()))) {
            return fbodyDataRet;
        } else {
            return fret;
        }
    } else {
        return fret;
    }
}

// @f4 0x140603e10  shared/tesforms/character/TESRace.cpp:3493
float TESRace_GetExplosionGenericDebrisScale(TESRace* self, BGSBodyPart* apBodyPart)
{
    const float fret = self->Data.fExplosionGenericDebrisScale;
    if (!(apBodyPart == 0)) {
        const float fbodyDataRet = apBodyPart->Data.fExplosionGenericDebrisScale;
        if (!(fbodyDataRet == _mm_cvtss_f32(_mm_setzero_ps()))) {
            return fbodyDataRet;
        } else {
            return fret;
        }
    } else {
        return fret;
    }
}

// @f4 0x1406112e0  shared/tesforms/character/TESRace.h:949

// src: TESRace record loader and its idle chatter subrecords.

struct IdleChatterTime {
  float fMin, fMax;
};
struct IdleChatterTimeEntry {
  TESRace *Key;
  IdleChatterTime Value;
  IdleChatterTimeEntry *pNext;
};
struct OverwriteExisting {};
extern void BSCRC32_GenerateCRC_uint64(unsigned *result, TESRace *key, unsigned seed);
struct IdleChatterTimeMap {
  unsigned state, capacity, freeCount, lastFree;
  IdleChatterTimeEntry *end;
  void *allocator;
  IdleChatterTimeEntry *entries;
  bool BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor(IdleChatterTimeEntry *, unsigned, TESRace *const &,
                     const IdleChatterTime &, const OverwriteExisting &);
  void BSTScatterTableBase_Rehash_TESRace();

  static unsigned hash(TESRace *key) {
    unsigned result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
  }
  bool find(TESRace *const &key, IdleChatterTime &result) const {
    size_t index = hash(key);
    IdleChatterTimeEntry *match = 0;
    if (entries) {
      IdleChatterTimeEntry *entry = entries + ((capacity - 1) & index);
      if (entry && entry->pNext) {
        while (entry && entry->Key != key) {
          entry = entry->pNext;
          if (!entry)
            break;
          if (entry == end)
            return false;
        }
        match = entry;
      }
    }
    if (match) {
      result = match->Value;
      return true;
    }
    return false;
  }
  void insert(TESRace *key, const IdleChatterTime &value) {
    unsigned index = hash(key);
    OverwriteExisting overwrite;
    while (!BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor(entries, index, key, value, overwrite))
      BSTScatterTableBase_Rehash_TESRace();
  }
};
extern IdleChatterTimeMap TESRace_AllIdleChatterMinMaxMap_at_8;

void TESRace::SetChatterMaxValue(float amount) {
  IdleChatterTime value = {0.0f, 0.0f};
  TESRace *target = this;
  bool found = TESRace_AllIdleChatterMinMaxMap_at_8.find(target, value);
  if ((!found || value.fMin == 0.0f) && amount == 0.0f) {
    size_t index = TESRace_AllIdleChatterMinMaxMap_at_8.hash(this);
    if (!TESRace_AllIdleChatterMinMaxMap_at_8.entries)
      return;
    IdleChatterTimeEntry *entry =
        TESRace_AllIdleChatterMinMaxMap_at_8.entries + ((TESRace_AllIdleChatterMinMaxMap_at_8.capacity - 1) & index);
    if (!entry->pNext)
      return;
    IdleChatterTimeEntry *previous = 0;
    do {
      if (entry->Key == this) {
        IdleChatterTimeEntry *next = entry->pNext;
        if (next == TESRace_AllIdleChatterMinMaxMap_at_8.end) {
          if (previous)
            previous->pNext = TESRace_AllIdleChatterMinMaxMap_at_8.end;
          entry->pNext = 0;
        } else {
          entry->pNext = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
          next->pNext = 0;
        }
        ++TESRace_AllIdleChatterMinMaxMap_at_8.freeCount;
        return;
      }
      previous = entry;
      entry = entry->pNext;
    } while (entry != TESRace_AllIdleChatterMinMaxMap_at_8.end);
  } else {
    value.fMax = amount;
    TESRace_AllIdleChatterMinMaxMap_at_8.insert(this, value);
  }
}


// @f4 0x140611520  shared/tesforms/character/TESRace.h:935
namespace ns_TESRace_SetChatterMinValue {
// src: TESRace record loader and its idle chatter subrecords.
struct TESRace;
struct IDLE_CHATTER_VALUE {
  float fMin, fMax;
};
struct BSTScatterTableEntry_TESRace_ptr_IDLE_CHATTER_VALUE {
  TESRace *Key;
  IDLE_CHATTER_VALUE Value;
  BSTScatterTableEntry_TESRace_ptr_IDLE_CHATTER_VALUE *pNext;
};
struct OverwriteExisting {};
extern void BSCRC32_GenerateCRC_uint64(unsigned *result, TESRace *key, unsigned seed);
struct IdleChatterTimeMap {
  unsigned state, capacity, freeCount, lastFree;
  BSTScatterTableEntry_TESRace_ptr_IDLE_CHATTER_VALUE *end;
  void *allocator;
  BSTScatterTableEntry_TESRace_ptr_IDLE_CHATTER_VALUE *entries;
  bool BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor(BSTScatterTableEntry_TESRace_ptr_IDLE_CHATTER_VALUE *, unsigned, TESRace *const &,
                     const IDLE_CHATTER_VALUE &, const OverwriteExisting &);
  void BSTScatterTableBase_Rehash_TESRace();

  static unsigned hash(TESRace *key) {
    unsigned result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
  }
  bool find(TESRace *const &key, IDLE_CHATTER_VALUE &result) const {
    size_t index = hash(key);
    BSTScatterTableEntry_TESRace_ptr_IDLE_CHATTER_VALUE *match = 0;
    if (entries) {
      BSTScatterTableEntry_TESRace_ptr_IDLE_CHATTER_VALUE *entry = entries + ((capacity - 1) & index);
      if (entry && entry->pNext) {
        while (entry && entry->Key != key) {
          entry = entry->pNext;
          if (!entry)
            break;
          if (entry == end)
            return false;
        }
        match = entry;
      }
    }
    if (match) {
      result = match->Value;
      return true;
    }
    return false;
  }
  void insert(TESRace *key, const IDLE_CHATTER_VALUE &value) {
    unsigned index = hash(key);
    OverwriteExisting overwrite;
    while (!BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor(entries, index, key, value, overwrite))
      BSTScatterTableBase_Rehash_TESRace();
  }
};
extern IdleChatterTimeMap TESRace_AllIdleChatterMinMaxMap_at_8;

void TESRace_SetChatterMinValue(TESRace *key, float afMin) {
  IDLE_CHATTER_VALUE chatterdata = {0.0f, 0.0f};
  TESRace *target = key;
  bool found = TESRace_AllIdleChatterMinMaxMap_at_8.find(target, chatterdata);
  if ((!found || chatterdata.fMax == 0.0f) && afMin == 0.0f) {
    size_t index = TESRace_AllIdleChatterMinMaxMap_at_8.hash(key);
    if (!TESRace_AllIdleChatterMinMaxMap_at_8.entries)
      return;
    BSTScatterTableEntry_TESRace_ptr_IDLE_CHATTER_VALUE *entry =
        TESRace_AllIdleChatterMinMaxMap_at_8.entries + ((TESRace_AllIdleChatterMinMaxMap_at_8.capacity - 1) & index);
    if (!entry->pNext)
      return;
    BSTScatterTableEntry_TESRace_ptr_IDLE_CHATTER_VALUE *previous = 0;
    do {
      if (entry->Key == key) {
        BSTScatterTableEntry_TESRace_ptr_IDLE_CHATTER_VALUE *next = entry->pNext;
        if (next == TESRace_AllIdleChatterMinMaxMap_at_8.end) {
          if (previous)
            previous->pNext = TESRace_AllIdleChatterMinMaxMap_at_8.end;
          entry->pNext = 0;
        } else {
          entry->pNext = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
          next->pNext = 0;
        }
        ++TESRace_AllIdleChatterMinMaxMap_at_8.freeCount;
        return;
      }
      previous = entry;
      entry = entry->pNext;
    } while (entry != TESRace_AllIdleChatterMinMaxMap_at_8.end);
  } else {
    chatterdata.fMin = afMin;
    TESRace_AllIdleChatterMinMaxMap_at_8.insert(key, chatterdata);
  }
}
}   // namespace ns_TESRace_SetChatterMinValue
