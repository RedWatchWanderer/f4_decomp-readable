// Functions of game/misc/ChargenUtils in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x140cb1d90
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_lambda_5214f09a_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BGSTextureSet;
class BSFixedStringCS {
public:
  BSStringPool::Entry *pData;
};
class BGSLocalizedString {
public:
  BSFixedStringCS StringData;
};

namespace BGSCharacterMorph {
struct Preset {
  BGSLocalizedString Name;
  BSFixedString cMorph;
  BGSTextureSet *pTextureSet;
  unsigned char cFlags;
  unsigned uiID;
};
} // namespace BGSCharacterMorph
template <class T> struct MorphArray : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  T *begin() const { return empty() ? 0 : static_cast<T *>(data); }
  T *end() const { return empty() ? 0 : static_cast<T *>(data) + size; }
};
namespace BGSCharacterMorph {
struct Group {
  BSFixedString Name;
  MorphArray<Preset> PresetsA;
  MorphArray<unsigned> SlidersA;
  unsigned short usPresetMaskID;
};
} // namespace BGSCharacterMorph
typedef BGSCharacterMorph::Group Group;
typedef BGSCharacterMorph::Preset Preset;
struct PresetArray : MorphArray<Preset> {
  void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  __forceinline explicit PresetArray(unsigned count) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    InitialReserve(allocator, count, sizeof(Preset));
  }
  unsigned BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_Add(const Preset &);
};
struct GroupMap {
  void *policy;
  unsigned capacity, freeCount, lastFree;
  void *sentinel;
  void *entries;
  bool BSTScatterTableKernel_SetAt_ChargenUtils_6(void *, unsigned, const Group *const &,
                     PresetArray *const &, struct KeepPrevious &);
  void BSTScatterTableBase_Rehash_ChargenUtils_6();
};
struct KeepPrevious {};
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, uint64_t, unsigned);
inline unsigned HashGroup(const Group *group) {
  unsigned hash;
  BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<uint64_t>(group), 0);
  return hash;
}
struct ChargenMorphs {
  char characterData[0x2d8];
  MorphArray<const Group *> groups;
  void *mapPolicy;
  GroupMap presets;
};
struct CollectPresets {
  ChargenMorphs *morphs;
  struct SelectedGroup {
    // SetAt takes the original key by reference. Both passes read the same group.
    const Group *const &key;
    const Group &group;
    explicit SelectedGroup(const Group *const &source) : key(source), group(*source) {}
    __forceinline void Store(ChargenMorphs *const &morphs, PresetArray *ppresets) const {
      PresetArray *destination = ppresets;
      for (const Preset &preset : group.PresetsA)
        if (preset.cFlags & 1)
          destination->BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_Add(preset);
      GroupMap &map = morphs->presets;
      unsigned hash = HashGroup(&group);
      KeepPrevious handler;
      while (!map.BSTScatterTableKernel_SetAt_ChargenUtils_6(map.entries, hash, key, ppresets, handler))
        map.BSTScatterTableBase_Rehash_ChargenUtils_6();
    }
  };
  unsigned operator()(const Group *apGroup) const;
};
// The callback receives its capture in the first argument and the group in the second.
// ChargenUtils <lambda_5214f09a63670a28d3049fe4f54db03c>::operator()
// src: PC_PDB_2019 0x140cb1d90
unsigned CollectPresets::operator()(const Group *apGroup) const {
  const SelectedGroup selected(apGroup);
  bool display = selected.group.SlidersA.size > 0;
  unsigned count = 0;
  for (const Preset &preset : selected.group.PresetsA) {
    if (preset.cFlags & 1) {
      display = true;
      ++count;
    }
  }
  if (display) {
    MorphArray<const Group *> &groups = morphs->groups;
    {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&groups);
      unsigned index =
          groups.AddUninitialized(allocator, groups.capacity, sizeof(apGroup));
      if (index != ~0u)
        new (static_cast<const Group **>(groups.data) + index)
            const Group *(&selected.group);
    }
    if (count) {
      selected.Store(morphs, new PresetArray(count));
    }
  }
  return 1;
}
}   // namespace ns_lambda_5214f09a_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
