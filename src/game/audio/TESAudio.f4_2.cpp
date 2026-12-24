// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140c8c6b0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_TESAudio_UpdateRegionSounds {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class BSISoundDescriptor {
public:
  struct ExtraResolutionData;
  virtual void vfunc0();
  virtual void vfunc1();
  virtual void vfunc2();
  virtual bool CanPlay(float afDistance) const;
};

class BGSSoundDescriptorForm {
public:
  char formHeader[0x14];
  unsigned formID;
  char formTail[8];
  BSISoundDescriptor descriptor;
  unsigned GetFormID() const { return formID; }
};

struct TESRegionSound {
  BGSSoundDescriptorForm *sound;
  unsigned flags;
  float chance;
};

class BSSoundHandle {
public:
  unsigned soundID;
  bool assumeSuccess;
  unsigned char state;
  BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}
  void *operator new(size_t size);
};

class BSAudioManager {
public:
  char pad[0x20c];
  unsigned char flags;
};

class TESRegionData;
class TESRegionDataList;
class TESRegion {
public:
  char pad[0x20];
  TESRegionDataList *dataList;
};
class BGSAcousticSpace {
public:
  char pad[0x70];
  TESRegion *region;
  TESRegion *QRegion() const { return region; }
};
class TESWeather {
public:
  char pad[0xa77];
  unsigned char flags;
};
class Sky {
public:
  char pad[0x48];
  TESWeather *currentWeather;
};
class TES {
public:
  char pad[0x98];
  Sky *sky;
};
class PlayerRegionState;

template <class T> class RegionSoundArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~RegionSoundArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T *begin() { return static_cast<T *>(data); }
  T *end() { return static_cast<T *>(data) + size; }
};

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T> class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~ScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  class iterator : public BSTArrayIteratorBase {
  public:
    T *cur;
    iterator(T *p) : cur(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    iterator &operator++() {
      ++cur;
      return *this;
    }
    T &operator*() const { return *cur; }
  };
  __forceinline iterator begin() {
    T *p = static_cast<T *>(data);
    if (!size)
      p = 0;
    return iterator(p);
  }
  __forceinline iterator end() {
    T *p = 0;
    if (size)
      p = static_cast<T *>(data) + size;
    return iterator(p);
  }
};

class BSAudio : public BSAudioManager {};
extern BSAudio &BSAudioManager_QInstance();
extern unsigned int BSAudioManager_OutstandingIOTasks();
extern void TESAudio_SetAcousticSpace(BGSAcousticSpace &arSpace);
enum REGION_DATA_ID { kRegionSound = 7 };
extern TESRegionData *TESRegionDataList_Find(TESRegionDataList *self, REGION_DATA_ID aFind);
// The output array uses the heap allocator followed by the element count.
extern void PlayerRegionState_GetRegionSoundsCopy(PlayerRegionState *self, RegionSoundArray<TESRegionSound *> &arOutSounds);
extern unsigned int TESRegionSound_QWeatherFlags(TESRegionSound const *self);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void *operator_new(unsigned __int64 aSize);
extern void operator_delete_void(void *apPtr);
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *self, BSSoundHandle &arHandle, BSISoundDescriptor const &arDescriptor,
                          float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData *apData);
extern void BSSoundHandle_SetPriority(BSSoundHandle *self, unsigned char aiPriority);
extern unsigned short BSAudioUtil_ClampFadeTimeSeconds(float afSeconds);
extern bool BSSoundHandle_FadeInPlay(BSSoundHandle *self, unsigned short ausMilliseconds);
extern bool BSSoundHandle_IsPlaying(BSSoundHandle const *self);
extern bool BSSoundHandle_FadeOutAndRelease(BSSoundHandle *self, unsigned short ausMilliseconds);
extern float BSRandom_Float0To1();
extern NiPoint3 const &BSAudioManager_GetListenerPosition(BSAudioManager const *self);
extern void RandomizeXZPosition(NiPoint3 &arPosition, float afMinAxisOffset, float afMaxAxisOffset);
extern float BSAudioManager_GetListenerDistance(BSAudioManager const *self, NiPoint3 const &arEmitterPosition);
extern bool BSSoundHandle_SetPosition(BSSoundHandle *self, NiPoint3 const &arPos);
extern bool BSSoundHandle_Play(BSSoundHandle *self);
__forceinline void *BSSoundHandle::operator new(size_t size) { return operator_new(size); }

extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 47; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

enum ForEachResult { kStop, kContinue };

struct SoundHandleEntry {
  unsigned key;
  BSSoundHandle *value;
  SoundHandleEntry *next;
};

// The table calls pass the map address and an opaque previous-value handler.
extern bool BSTScatterTableKernel_SetAt_TESAudio(void *self, SoundHandleEntry *apTable, unsigned int auiHashValue, unsigned int const &aKey,
                          BSSoundHandle *const &aValue, void *arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_TESAudio(void *self);

struct CopyValueFunctor {
  BSSoundHandle *&out;
  CopyValueFunctor(BSSoundHandle *&o) : out(o) {}
  void operator()(BSSoundHandle *const &v) const { out = v; }
};

struct SoundHandleMap {
  typedef SoundHandleEntry Entry;
  struct NoOpPreviousValueFunctor {};
  struct iterator {
    Entry *cur;
    Entry *last;
    iterator(Entry *e) : cur(e), last(e) {}
    bool IsFree() const { return cur < last && !cur->next; }
    void Skip() {
      while (IsFree())
        ++cur;
    }
    iterator &operator++() {
      do
        ++cur;
      while (cur < last && !cur->next);
      return *this;
    }
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    Entry *operator->() const { return cur; }
  };

  unsigned pad;
  unsigned uiSize, uiFree, uiLastFree;
  Entry *pTerminator;
  void *allocator;
  Entry *pTable;

  __forceinline iterator begin() {
    Entry *table = pTable;
    iterator it(0);
    if (table) {
      it.cur = table;
      it.last = table + uiSize;
      it.Skip();
    }
    return it;
  }
  __forceinline iterator end() {
    return iterator(pTable ? pTable + uiSize : 0);
  }

  __forceinline const Entry *GetAt(const Entry *table, unsigned hash, const unsigned &key) const {
    const Entry *found = 0;
    if (table) {
      const Entry *entry = table + (hash & (uiSize - 1));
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
  __forceinline bool GetAt(const unsigned &key, BSSoundHandle *&value) const {
    unsigned raw;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(raw, key, 0);
    const Entry *found = GetAt(pTable, raw, key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
  __forceinline void SetAt(const unsigned &key, BSSoundHandle *const &value) {
    NoOpPreviousValueFunctor previous;
    unsigned crc;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, key, 0);
    unsigned hash = crc;
    while (!BSTScatterTableKernel_SetAt_TESAudio(this, pTable, hash, key, value, &previous))
      BSTScatterTableBase_Rehash_TESAudio(this);
  }
  __forceinline bool RemoveAt(const unsigned &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, key, 0);
    if (pTable) {
      Entry *entry = pTable + ((uiSize - 1) & size_t(hash));
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == pTerminator) {
              if (previous)
                previous->next = pTerminator;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++uiFree;
            return true;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != pTerminator);
      }
    }
    return false;
  }
  __forceinline bool RemoveAt(const unsigned &key, BSSoundHandle *&value) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, key, 0);
    if (pTable) {
      Entry *entry = pTable + ((uiSize - 1) & size_t(hash));
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            CopyValueFunctor functor(value);
            functor(entry->value);
            if (next == pTerminator) {
              if (previous)
                previous->next = pTerminator;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++uiFree;
            return true;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != pTerminator);
      }
    }
    return false;
  }
  template <class Functor> __forceinline void ForEach(Functor &f) {
    iterator it = begin();
    iterator last = end();
    ForEachResult result = kContinue;
    for (; it != last && result == kContinue; ++it)
      result = f(it->key, it->value);
  }
  __forceinline void ReleaseAll() {
    if (uiSize != uiFree) {
      if (pTable) {
        Entry *entry = pTable;
        for (unsigned i = uiSize; i; ++entry) {
          --i;
          if (entry->next) {
            BSSoundHandle *handle = entry->value;
            if (handle) {
              BSSoundHandle_FadeOutAndRelease(handle, 300);
              MemoryManager::Instance().Deallocate(handle, false);
            }
            entry->next = 0;
          }
        }
      } else {
        uiSize = 0;
      }
      uiFree = uiSize;
      uiLastFree = uiSize;
    }
  }
};

struct NotInRegionFinder {
  ScrapArray<unsigned> ids;
  RegionSoundArray<TESRegionSound *> *lookup;
  NotInRegionFinder(RegionSoundArray<TESRegionSound *> *l) : lookup(l) {}
  __forceinline ForEachResult operator()(unsigned auiID, BSSoundHandle *apValue);
};

extern ForEachResult NotInRegionFinder_operator_call(NotInRegionFinder *self, unsigned int auiID, BSSoundHandle *apValue);
__forceinline ForEachResult NotInRegionFinder::operator()(unsigned auiID, BSSoundHandle *apValue) {
  return NotInRegionFinder_operator_call(this, auiID, apValue);
}

struct RegionSoundData {
  char pad[0x18];
  RegionSoundArray<TESRegionSound *> sounds;
};

extern bool bRegionSoundsEnabled_uValue_str;
extern int TESAudio_RegionSoundUpdateDisabler_iDisablerCount;
extern PlayerRegionState *BSTSingletonSDMBase_pinstanceS_44;
extern BSSpinLock SpaceLock_2;
extern BGSAcousticSpace *pCurrentSpace;
extern BGSAcousticSpace *pCurrentCellSpace;
extern unsigned __int64 uiLastRegionUpdate;
extern int uRegionSoundsAllowedPerUpdate_uValue_str;
extern TES *tes_2;
extern float fRegionSoundPlacementBase_uValue_str;
extern float fRegionSoundPlacementRandomOffset_uValue_str;
extern float fRegionSoundPlacementZOffset_uValue_str;
extern float fRegionLoopFadeInTime_uValue_str;
extern float fRegionLoopFadeOutTime_uValue_str;
extern float fRegionUpdateTimeSecC;
extern SoundHandleMap CurrentRegionSounds_at_8;

static inline TESRegion *GetCurrentRegion() {
  if (!pCurrentSpace && pCurrentCellSpace)
    TESAudio_SetAcousticSpace(*pCurrentCellSpace);
  return pCurrentSpace ? pCurrentSpace->QRegion() : 0;
}

struct SoundIter {
  TESRegionSound **p;
  SoundIter(TESRegionSound **q) : p(q) {}
};

namespace TESAudio {
void UpdateRegionSounds();
}

// src: PC_PDB_2019 0x140c8c6b0
void TESAudio::UpdateRegionSounds() {
  MemoryContext context;
  if ((BSAudioManager_QInstance().flags & 1) && bRegionSoundsEnabled_uValue_str && TESAudio_RegionSoundUpdateDisabler_iDisablerCount <= 0 && !BSAudioManager_OutstandingIOTasks() && BSTSingletonSDMBase_pinstanceS_44) {
    BSSoundHandle *phndle = 0;
    RegionSoundArray<TESRegionSound *> *plookup = 0;
    BSAutoLock<BSSpinLock> lock(SpaceLock_2);
    TESRegion *region = GetCurrentRegion();
    if (region) {
      TESRegionData *data = TESRegionDataList_Find(region->dataList, kRegionSound);
      if (data)
        plookup = &reinterpret_cast<RegionSoundData *>(data)->sounds;
    }
    RegionSoundArray<TESRegionSound *> playerRegionSounds;
    if (!plookup) {
      PlayerRegionState_GetRegionSoundsCopy(BSTSingletonSDMBase_pinstanceS_44, playerRegionSounds);
      plookup = &playerRegionSounds;
    }
    unsigned __int64 now = GetTickCount64();
    if (now - uiLastRegionUpdate > 500 && plookup->size) {
      int count = uRegionSoundsAllowedPerUpdate_uValue_str;
      NiPoint3 loc(NiPoint3::ZERO);
      BSSoundHandle hndle;
      Sky *sky = tes_2->sky;
      TESRegionSound **last = plookup->end();
      for (SoundIter it = plookup->begin(); it.p != last; ++it.p) {
        TESRegionSound *regionSound = *it.p;
        if (regionSound && regionSound->sound) {
          BGSSoundDescriptorForm *sound = regionSound->sound;
          bool canPlay = sound->descriptor.CanPlay(fRegionSoundPlacementBase_uValue_str);
          bool looping = !(regionSound->chance < 1.0f);
          if (canPlay && sky && sky->currentWeather) {
            unsigned weather = sky->currentWeather->flags;
            if (!(weather & TESRegionSound_QWeatherFlags(regionSound)))
              canPlay = weather ? false : canPlay;
          }
          bool found = CurrentRegionSounds_at_8.GetAt(sound->GetFormID(), phndle);
          if (looping && !found && canPlay) {
            if (count) {
              BSSoundHandle *pnew = new BSSoundHandle;
              BSSoundHandle *created = pnew;
              BSAudioManager *manager = &BSAudioManager_QInstance();
              BSAudioManager_GetSoundHandle(manager, *created, sound->descriptor, fRegionSoundPlacementBase_uValue_str, 0x80, 0);
              created->assumeSuccess = true;
              CurrentRegionSounds_at_8.SetAt(sound->GetFormID(), pnew);
              BSSoundHandle_SetPriority(created, 0xc0);
              BSSoundHandle_FadeInPlay(created, BSAudioUtil_ClampFadeTimeSeconds(fRegionLoopFadeInTime_uValue_str));
              --count;
            }
          } else if (looping && found && !canPlay && BSSoundHandle_IsPlaying(phndle)) {
            BSSoundHandle_FadeOutAndRelease(phndle, BSAudioUtil_ClampFadeTimeSeconds(fRegionLoopFadeOutTime_uValue_str));
            CurrentRegionSounds_at_8.RemoveAt(sound->GetFormID());
            operator_delete_void(phndle);
          } else if (count && !looping && canPlay) {
            float chance = fRegionUpdateTimeSecC * regionSound->chance;
            if (!(BSRandom_Float0To1() > chance)) {
              loc = BSAudioManager_GetListenerPosition(&BSAudioManager_QInstance());
              RandomizeXZPosition(loc, fRegionSoundPlacementBase_uValue_str, fRegionSoundPlacementRandomOffset_uValue_str);
              loc.z += fRegionSoundPlacementZOffset_uValue_str;
              float distance = BSAudioManager_GetListenerDistance(&BSAudioManager_QInstance(), loc);
              BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), hndle, sound->descriptor, distance, 0x90, 0);
              BSSoundHandle_SetPriority(&hndle, 0xc0);
              BSSoundHandle_SetPosition(&hndle, loc);
              BSSoundHandle_Play(&hndle);
              --count;
            }
          }
        }
      }
      NotInRegionFinder finder(plookup);
      CurrentRegionSounds_at_8.ForEach(finder);
      for (unsigned key : finder.ids) {
        if (CurrentRegionSounds_at_8.RemoveAt(key, phndle))
          operator_delete_void(phndle);
      }
      uiLastRegionUpdate = now;
    } else if (!plookup || !plookup->size) {
      CurrentRegionSounds_at_8.ReleaseAll();
    }
  }
}
}   // namespace ns_TESAudio_UpdateRegionSounds
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
