// Functions of bsshader/BSMaterialManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"
#include "NiPoint2.h"
#include "BSTSingletonSDM.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x14285fa50
namespace ns_BSMaterialManager_ctor {
class BSMaterialManager;
extern BSMaterialManager* BSTSingletonSDMBase_pinstanceS_74;
extern bool bActive_2;
template<class T> class BSTSingletonSDMOpStaticBuffer {};
template<class T,class Op> struct BSTSDMTraits {typedef T Singleton;typedef Op Operations;static void Register(T* value){BSTSingletonSDMBase_pinstanceS_74=value;}};
template<class Traits> struct BSTSingletonSDMBase:public Traits,public Traits::Operations {BSTSingletonSDMBase(){Traits::Register(static_cast<typename Traits::Singleton*>(this));}};
template<class T,template<class>class Op> class BSTSingletonSDM:public BSTSingletonSDMBase<BSTSDMTraits<T,Op<T> > > {};
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    void* Allocate(size_t,unsigned int,bool);
    static MemoryManager& GetInstance(){if(MemoryManager_Instance_uiinitFence!=2)UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer),&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer;}
protected:static void UpdateInitState(char*,unsigned int*);
};
template<class T> class BSTAtomicValue {
public:
    T Value;
    BSTAtomicValue(T value){SetValue(value);}
    typename std::remove_volatile<T>::type SetValue(const T& value){return Value=value;}
};
class BSShaderMaterial;
class BSMaterialManager:public BSTSingletonSDM<BSMaterialManager,BSTSingletonSDMOpStaticBuffer> {
public:
    BSShaderMaterial** ppTable;
    unsigned int TableSize,Active,MaxActive;
    BSTAtomicValue<unsigned int> UniqueCounter;
    BSTAtomicValue<volatile unsigned int> Ctrl;
    BSMaterialManager();
};
// src: PC_PDB_2019 0x14285fa50
BSMaterialManager::BSMaterialManager()
    :ppTable(static_cast<BSShaderMaterial**>(MemoryManager::GetInstance().Allocate(8192*sizeof(BSShaderMaterial*),0,false))),TableSize(8192),Active(0),MaxActive(5461),UniqueCounter(0),Ctrl(0) {
    memset(ppTable,0,TableSize*sizeof(*ppTable));
    bActive_2=true;
}
}   // namespace ns_BSMaterialManager_ctor

// @f4 0x14285fae0
namespace ns_BSMaterialManager_dtor {
extern unsigned char bActive_2;
extern void* BSTSingletonSDMBase_pinstanceS_74;

void BSMaterialManager_dtor()
{
    bActive_2 = 0;
    BSTSingletonSDMBase_pinstanceS_74 = 0;
}
}   // namespace ns_BSMaterialManager_dtor

// @f4 0x14285fb00
namespace ns_BSMaterialManager_RegisterMaterial {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) { _InterlockedExchange((long *)&value, desired); }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
  virtual ~BSShaderMaterial();
  virtual BSShaderMaterial *Create() const;
  virtual void CopyMembers(const BSShaderMaterial *);
  virtual unsigned ComputeCRC32(unsigned, bool) const;
  virtual BSShaderMaterial *GetDefault() const;
  virtual unsigned GetType() const;
  void GetRegistrationPolicy(bool &forceUnique) const {
    switch (GetType()) {
    case 5:
      forceUnique = true;
      break;
    default:
      forceUnique = false;
      break;
    }
  }
  bool IsCopy(const BSShaderMaterial *) const;
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  NiPoint2 kTexCoordOffset[2], kTexCoordScale[2];
  unsigned uiHashKey, uiUniqueCode;
};

extern BSShaderMaterial deadbeef_2;
extern bool bActive_2;
extern BSTAtomicValue<unsigned> BSMaterialManagerUtil_RegisterHits, BSMaterialManagerUtil_RegisterMisses;

class BSMaterialManager : public BSTSingletonSDM<BSMaterialManager, BSTSingletonSDMOpStaticBuffer> {
  BSShaderMaterial **ppTable;
  unsigned TableSize, Active, MaxActive;
  BSTAtomicValue<unsigned> UniqueCounter;
  BSTAtomicValue<volatile unsigned> Ctrl;

  static __forceinline BSShaderMaterial **AllocateTable(unsigned count) {
    MemoryManager &manager = MemoryManager::Instance();
    size_t bytes = size_t(count) * sizeof(BSShaderMaterial *);
    BSShaderMaterial **table = static_cast<BSShaderMaterial **>(manager.Allocate(bytes, 0, false));
    memset(table, 0, bytes);
    return table;
  }

  __forceinline void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned expected = Ctrl.value & 0x7fffffffu;
    unsigned observed = Ctrl.compareExchange(expected, expected + 1);
    while (observed != expected) {
      if (observed & 0x80000000u) {
        arSleeper.wait();
        expected = Ctrl.value;
      } else {
        expected = observed;
      }
      expected &= 0x7fffffffu;
      observed = Ctrl.compareExchange(expected, expected + 1);
    }
  }

  __forceinline bool TryWrite(BSSafeSleep &sleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      sleeper.wait();
    }
    return acquired;
  }

  __forceinline static unsigned FreeSlot(BSShaderMaterial **table, unsigned mask, unsigned key) {
    unsigned i = key & mask;
    while (table[i])
      i = (5 * i + 1) & mask;
    return i;
  }

  __forceinline BSShaderMaterial *RegisterImpl(BSShaderMaterial *apMaterial, bool &abForceUnique,
                                               bool abDefaultGlowmap) {
    BSShaderMaterial *result = 0;
    if (bActive_2 && apMaterial) {
      const bool requested = abForceUnique;
      apMaterial->GetRegistrationPolicy(abForceUnique);
      abForceUnique |= requested;
      if (!abForceUnique) {
        if ((apMaterial->uiHashKey != ~0u && !apMaterial->uiUniqueCode) ||
            apMaterial == apMaterial->GetDefault()) {
          apMaterial->IncRef();
          result = apMaterial;
        } else {

          unsigned code = unsigned(abDefaultGlowmap) << 31;
          unsigned key = apMaterial->ComputeCRC32(code, false);
          BSSafeSleep sleeper;
          do {
            AcquireReadCtrl(sleeper);
            unsigned remaining = TableSize;
            unsigned mask = remaining - 1;
            unsigned empty = ~0u;
            bool done = false;
            unsigned i = key & mask;
            while (!done && remaining) {
              BSShaderMaterial *entry = ppTable[i];
              if (!entry) {
                if (empty == ~0u)
                  empty = i;
                done = true;
              } else if (entry == &deadbeef_2) {
                if (empty == ~0u)
                  empty = i;
              } else if (entry->uiHashKey == key) {
                done = entry->IsCopy(apMaterial);
                if (done) {
                  result = ppTable[i];
                  result->IncRef();
                  // Publish the reference before releasing the read lock.
                  _mm_mfence();
                  Ctrl.decrement();
                }
                BSMaterialManagerUtil_RegisterHits.increment();
              }
              i = (5 * i + 1) & mask;
              --remaining;
            }

            if (result)
              break;
            if (!TryWrite(sleeper))
              continue;
            BSMaterialManagerUtil_RegisterMisses.increment();
            if (Active == MaxActive) {
              unsigned count = TableSize << 1;
              BSShaderMaterial **table = AllocateTable(count);
              unsigned mask = count - 1;
              for (unsigned j = 0; j < TableSize; ++j) {
                BSShaderMaterial *old = ppTable[j];
                if (old)
                  table[FreeSlot(table, mask, old->uiHashKey)] = old;
              }
              i = FreeSlot(table, mask, key);
              result = apMaterial->Create();
              if (result) {
                result->CopyMembers(apMaterial);
                result->uiHashKey = key;
                result->uiUniqueCode = code;
                result->IncRef();
                table[i] = result;
                ++Active;
                TableSize = count;
                MaxActive = count * 2 / 3;
                BSShaderMaterial **old = ppTable;
                MemoryManager::Instance().Deallocate(old, false);
                ppTable = table;
              }
            } else {
              result = apMaterial->Create();
              if (result) {
                result->CopyMembers(apMaterial);
                result->uiHashKey = key;
                result->uiUniqueCode = code;
                result->IncRef();
                ppTable[empty] = result;
                ++Active;
              }
            }
            // Publish the table update before releasing the write lock.
            _mm_mfence();
            Ctrl.releaseWriter(0);
          } while (!result);
        }
      } else {
        result = apMaterial->Create();
        result->CopyMembers(apMaterial);
        result->uiHashKey = ~0u;
        result->uiUniqueCode = _InterlockedIncrement((long *)&UniqueCounter.value);
        result->IncRef();
      }
    }
    return result;
  }

public:
  BSShaderMaterial *RegisterMaterial(BSShaderMaterial *, bool, bool);
};

// src: PC_PDB_2019 0x14285fb00
BSShaderMaterial *BSMaterialManager::RegisterMaterial(BSShaderMaterial *apMaterial, bool abForceUnique,
                                                      bool abDefaultGlowmap) {
  return RegisterImpl(apMaterial, abForceUnique, abDefaultGlowmap);
}
}   // namespace ns_BSMaterialManager_RegisterMaterial

// @f4 0x14285ffa0
namespace ns_BSMaterialManager_UnregisterMaterial {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) { _InterlockedExchange((long *)&value, desired); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

class BSShaderMaterial {
public:
  virtual ~BSShaderMaterial();
  virtual BSShaderMaterial *Create() const;
  virtual void CopyMembers(const BSShaderMaterial *);
  virtual unsigned ComputeCRC32(unsigned, bool) const;
  virtual BSShaderMaterial *GetDefault() const;
  virtual unsigned GetType() const;
  long refs;
  float kTexCoordOffset[2][2], kTexCoordScale[2][2];
  unsigned uiHashKey, uiUniqueCode;
};
extern BSShaderMaterial deadbeef_2;
extern bool bActive_2;

class BSMaterialManager {
  char singleton;
  BSShaderMaterial **ppTable;
  unsigned TableSize, Active, MaxActive;
  unsigned UniqueCounter;
  BSTAtomicValue<volatile unsigned> Ctrl;

public:
  void UnregisterMaterial(BSShaderMaterial *apMaterial);
};

// src: PC_PDB_2019 0x14285ffa0
void BSMaterialManager::UnregisterMaterial(BSShaderMaterial *apMaterial) {
  if (!bActive_2)
    return;
  if (_InterlockedDecrement(&apMaterial->refs) != 0)
    return;
  if (apMaterial->uiHashKey == ~0u) {
    delete apMaterial;
    return;
  }
  BSSafeSleep sleeper;
  while (Ctrl.compareExchange(0, 0x80000000u) != 0)
    sleeper.wait();
  unsigned remaining = TableSize;
  unsigned mask = remaining - 1;
  unsigned i = apMaterial->uiHashKey & mask;
  unsigned found = ~0u;
  while (remaining && found == ~0u) {
    if (ppTable[i] == apMaterial)
      found = i;
    i = (5 * i + 1) & mask;
    --remaining;
  }
  if (apMaterial->refs == 0) {
    if (found != ~0u) {
      ppTable[found] = &deadbeef_2;
      --Active;
      _mm_mfence();
    }
    _mm_mfence();
    Ctrl.releaseWriter(0);
    delete apMaterial;
  } else {
    _mm_mfence();
    Ctrl.releaseWriter(0);
  }
}
}   // namespace ns_BSMaterialManager_UnregisterMaterial
