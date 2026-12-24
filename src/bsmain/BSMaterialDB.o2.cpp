// Functions of bsmain/BSMaterialDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <cstring>
#include "BSTEventSource.h"
#include "BSSpinLock.h"

// @f4 0x141ca20d0
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSMaterialDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// An interlocked operand staged through memory.
struct AtomicValue {
	volatile uint32_t value;

	AtomicValue(uint32_t v) : value(v) {}
};

struct LockWord {
	uint32_t value;

	uint32_t CompareExchange(uint32_t newValue, uint32_t expected)
	{
		AtomicValue exchange(newValue);
		AtomicValue comparand(expected);
		return _InterlockedCompareExchange(reinterpret_cast<long*>(&value), exchange.value, comparand.value);
	}

	bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSMaterialDB(uint32_t& spinCount);
};

// Tries to turn a single holder into the exclusive writer; on failure drops the hold and backs off,
// yielding for the first 10000 attempts and sleeping a millisecond after that.
bool LockWord::BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSMaterialDB(uint32_t& spinCount)
{
	bool acquired = CompareExchange(0x80000000, 1) == 1;
	if (!acquired) {
		_InterlockedDecrement(reinterpret_cast<long*>(&value));
		if (spinCount < 10000) {
			++spinCount;
			Sleep(0);
		} else {
			Sleep(1);
		}
	} else {
		_mm_mfence();
	}
	return acquired;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSMaterialDB

// @f4 0x141ca21a0
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_UserFlush {
// Returns a null pointer.
void *BSResource_EntryDB_BSMaterialDB_DBTraits_UserFlush()
{
    return 0;
}
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_UserFlush
