// Functions of bsshader/BSMaterialManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x1428600e0
namespace ns_AcquireRead {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void AcquireRead_BSTAtomicValue_u_int_BSSafeSleep(volatile long* lock, uint32_t* spin)
{
    long cur = *lock;
    cur &= 0x7fffffff;
    for (;;)
    {
        long comparand = cur;
        long exchange = cur + 1;
        long prev = CompareExchange(lock, exchange, comparand);
        if (prev == cur)
        {
            break;
        }
        if (prev < 0)
        {
            uint32_t n = *spin;
            if (n < 10000)
            {
                *spin = n + 1;
                Sleep(0);
                cur = *lock;
            }
            else
            {
                Sleep(1);
                cur = *lock;
            }
        }
        else
        {
            cur = prev;
        }
        cur &= 0x7fffffff;
    }
}
}   // namespace ns_AcquireRead

// @f4 0x142860190
namespace ns_AcquireWrite {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSSafeSleep
{
public:
    void DoSleep()
    {
        if (uiCounter < 10000) {
            ++uiCounter;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    unsigned int uiCounter;
};

template <class T>
struct BSTAtomicValue
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

namespace {
// src: PC_PDB_2019 0x142860190
void AcquireWrite(BSTAtomicValue<volatile long>& aCtrl, BSSafeSleep& aSleeper)
{
    while (aCtrl.CompareExchange(0, static_cast<long>(0x80000000)) != 0)
        aSleeper.DoSleep();
}
}
}   // namespace ns_AcquireWrite

// @f4 0x142860210
namespace ns_TryPromoteToWriteOrReleaseRead {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

// src: PC_PDB_2019 0x142860210
struct BSSafeSleep { unsigned int uiCounter; };
template <class T> struct BSTAtomicValue {
  volatile long value;
  bool CompareExchange(const volatile unsigned int& aExpected, const volatile unsigned int& aNew) {
    return (unsigned int)_InterlockedCompareExchange(&value, (long)aNew, (long)aExpected) == 1u;
  }
};

bool TryPromoteToWriteOrReleaseRead(BSTAtomicValue<unsigned int volatile>& aCtrl, BSSafeSleep& aSleeper)
{
  bool ok = aCtrl.CompareExchange(1u, 0x80000000u);
  if (!ok) {
    _InterlockedDecrement(&aCtrl.value);
    if (aSleeper.uiCounter < 10000) {
      aSleeper.uiCounter++;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
  return ok;
}
}   // namespace ns_TryPromoteToWriteOrReleaseRead
