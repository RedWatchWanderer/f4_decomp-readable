// Functions of shared/tempeffects/BSTempEffectWeaponBlood in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "Setting.h"

// @f4 0x140738ec0
namespace ns_BSTempEffectWeaponBlood_GetEffectForWeapon {
class MemoryManager;
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
  unsigned previous;
  __forceinline MemoryContext(unsigned id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
  __forceinline ~MemoryContext() { etMemContextS_2 = previous; }
};

class NiAVObject;

class BSTempEffectWeaponBlood {
public:
  virtual ~BSTempEffectWeaponBlood();
  virtual void DeleteThis();
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    if (!_InterlockedDecrement(&m_uiRefCount))
      DeleteThis();
  }
  static BSTempEffectWeaponBlood *GetEffectForWeapon(NiAVObject *apWeapon3D);
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  __forceinline NiPointer() : m_pObject(0) {}
  __forceinline ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  __forceinline NiPointer &operator=(T *value) {
    if (m_pObject != value)
      Assign(value);
    return *this;
  }
  __forceinline void Assign(T *value) {
    if (value)
      value->IncRefCount();
    T *old = m_pObject;
    m_pObject = value;
    if (old)
      old->DecRefCount();
  }
  __forceinline NiPointer &operator=(const NiPointer &other) {
    if (m_pObject != other.m_pObject)
      Assign(other.m_pObject);
    return *this;
  }
  __forceinline operator T *() const { return m_pObject; }
  __forceinline NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSTempEffectWeaponBlood *BSTempEffectWeaponBlood_ctor(void *self, float afBloodAmount, NiAVObject *apWeapon3D);


struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  BSTScatterTableEntry(const K &k, const V &v, BSTScatterTableEntry *link) : key(k), value(v), next(link) {}
};
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {
  typedef K Key;
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Key Key;
  typedef typename Traits::Value Value;
  typedef typename Traits::Entry Entry;
  unsigned flags, capacity, freeCount, freeIndex;
  Entry *sentinel;
  Entry *GetNewEntry(Entry *apTable);
  struct NoOpPreviousValueFunctor {
    void operator()(Value &) {}
  };
  template <class Handler>
  bool SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, Handler &arPreviousValueHandler) {
    if (apTable) {
      Entry *home = apTable + (static_cast<unsigned __int64>(auiHashValue) & (capacity - 1));
      if (!home->next) {
        new (home) Entry(aKey, aValue, sentinel);
        --freeCount;
        return true;
      }
      Entry *p = home;
      do {
        if (p->key == aKey) {
          arPreviousValueHandler(p->value);
          p->value = aValue;
          return true;
        }
        p = p->next;
      } while (p != sentinel);
      Entry *slot = GetNewEntry(apTable);
      if (slot) {
        unsigned hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<unsigned __int64>(home->key), 0);
        Entry *prev = apTable + (static_cast<unsigned __int64>(hash) & (capacity - 1));
        if (home == prev) {
          new (slot) Entry(aKey, aValue, home->next);
          home->next = slot;
        } else {
          while (prev->next != home)
            prev = prev->next;
          memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
          prev->next = slot;
          new (home) Entry(aKey, aValue, sentinel);
        }
        return true;
      }
    }
    return false;
  }
};
typedef NiPointer<BSTempEffectWeaponBlood> BloodPtr;
typedef BSTScatterTableEntry<NiAVObject *, BloodPtr, BSTScatterTableDefaultKVStorage> BloodEntry;
typedef BSTScatterTableTraits<NiAVObject *, BloodPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>,
                              BSTScatterTableHeapAllocator<BloodEntry>, 8>
    BloodTraits;
typedef BSTScatterTableKernel<BloodTraits> BloodKernel;

struct BloodMap : BloodKernel {
  void *allocator;
  BloodEntry *entries;
  bool GetAt(NiAVObject *const &aKey, NiPointer<BSTempEffectWeaponBlood> &arValue);
  void SetAt(NiAVObject *const &aKey, const NiPointer<BSTempEffectWeaponBlood> &aValue);
};
extern void BSTScatterTableBase_Rehash_BSTempEffectWeaponBlood(BloodMap *self);
extern BloodMap BSTempEffectWeaponBlood_EffectMap_at_8;
extern float fWeaponBloodLifetime_uValue_str;

__forceinline unsigned Hash(NiAVObject *key) {
  unsigned crc;
  BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, (unsigned __int64)key, 0);
  return crc;
}

__forceinline bool BloodMap::GetAt(NiAVObject *const &aKey, NiPointer<BSTempEffectWeaponBlood> &arValue) {
  unsigned hash = Hash(aKey);
  BloodEntry *found = 0;
  if (entries) {
    BloodEntry *e = &entries[hash & (capacity - 1)];
    if (e && e->next) {
      do {
        if (e->key == aKey) {
          found = e;
          break;
        }
        e = e->next;
      } while (e && e != sentinel);
    }
  }
  bool bFound = found != 0;
  if (bFound)
    arValue = found->value;
  return bFound;
}

__forceinline void BloodMap::SetAt(NiAVObject *const &aKey, const NiPointer<BSTempEffectWeaponBlood> &aValue) {
  unsigned hash = Hash(aKey);
  NoOpPreviousValueFunctor handler;
  while (!BloodKernel::SetAt(entries, hash, aKey, aValue, handler))
    BSTScatterTableBase_Rehash_BSTempEffectWeaponBlood(this);
}

// src: PC_PDB_2019 0x140738ec0
BSTempEffectWeaponBlood *BSTempEffectWeaponBlood::GetEffectForWeapon(NiAVObject *apWeapon3D) {
  MemoryContext context(0x5c);
  NiPointer<BSTempEffectWeaponBlood> peffect;
  if (!BSTempEffectWeaponBlood_EffectMap_at_8.GetAt(apWeapon3D, peffect)) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState((char *)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (mem)
      peffect = BSTempEffectWeaponBlood_ctor(mem, fWeaponBloodLifetime_uValue_str, apWeapon3D);
    BSTempEffectWeaponBlood_EffectMap_at_8.SetAt(apWeapon3D, peffect);
  }
  return peffect;
}
}   // namespace ns_BSTempEffectWeaponBlood_GetEffectForWeapon

// @f4 0x142bbd5f0
namespace ns_atexit_fWeaponBloodAlphaToRGBScale {
// src: PC_PDB_2019 0x142a642d0: fWeaponBloodAlphaToRGBScale. One definition, two functions: its dynamic initializer 0x142a642d0 and its atexit
// destructor 0x142bbd5f0.
SettingT<GameSettingCollection> fWeaponBloodAlphaToRGBScale("fWeaponBloodAlphaToRGBScale", 0.85f);
}   // namespace ns_atexit_fWeaponBloodAlphaToRGBScale

// @f4 0x142bbd630
namespace ns_atexit_fWeaponBloodFadeDuration {
// src: PC_PDB_2019 0x142a64340: fWeaponBloodFadeDuration. One definition, two functions: its dynamic initializer 0x142a64340 and its atexit
// destructor 0x142bbd630.
SettingT<GameSettingCollection> fWeaponBloodFadeDuration("fWeaponBloodFadeDuration", 2.0f);
}   // namespace ns_atexit_fWeaponBloodFadeDuration

// @f4 0x142bbd670
namespace ns_atexit_fWeaponBloodFalloffThreshold {
// src: PC_PDB_2019 0x142a643b0: fWeaponBloodFalloffThreshold. One definition, two functions: its dynamic initializer 0x142a643b0 and its atexit
// destructor 0x142bbd670.
SettingT<GameSettingCollection> fWeaponBloodFalloffThreshold("fWeaponBloodFalloffThreshold", 0.3f);
}   // namespace ns_atexit_fWeaponBloodFalloffThreshold

// @f4 0x142bbd6b0
namespace ns_atexit_fWeaponBloodLifetime {
// src: PC_PDB_2019 0x142a64420: fWeaponBloodLifetime. One definition, two functions: its dynamic initializer 0x142a64420 and its atexit
// destructor 0x142bbd6b0.
SettingT<GameSettingCollection> fWeaponBloodLifetime("fWeaponBloodLifetime", 10.0f);
}   // namespace ns_atexit_fWeaponBloodLifetime
