#include "BSTArray.h"
#include <stdio.h>
#include <string>

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(std::string *, size_t, size_t);
extern const char string_1041[];
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

inline void operator delete(void *block) throw() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

namespace std {
template <> inline void string::_Copy(size_t capacity, size_t oldLength) {
  std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(this, capacity, oldLength);
}
}

struct KeyFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};

struct KeyArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
};

enum INPUT_DEVICE { kKeyboard };

class ControlMap {
public:
  void ParseInputKey(const char *apKeys, KeyArray &arKeys, INPUT_DEVICE aeDevice) const;
};

// src: PC_PDB_2019 0x141b28f50
void ControlMap::ParseInputKey(const char *apKeys, KeyArray &arKeys, INPUT_DEVICE aeDevice) const {
  std::string keys(apKeys);
  std::string token;
  while (!keys.empty()) {
    size_t pos = keys.find(',');
    int value = 0xff;
    token = keys.substr(0, pos);
    if (pos != std::string::npos)
      keys = keys.substr(pos + 1);
    else
      keys.clear();
    sscanf_s(token.c_str(), string_1041, &value);
    KeyFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &arKeys.allocator;
    unsigned index = arKeys.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
                                                   arKeys.allocator.capacity, 4);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
      int *slot = static_cast<int *>(arKeys.allocator.data) + index;
      if (slot)
        *slot = value;
    }
  }
}
