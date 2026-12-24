// Functions of bnet/UserProcessorCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <memory>
#include <windows.h>
#include <bitset>
#include <atomic>
#include <vector>
#include <chrono>

// @f4 0x14264a830
namespace ns_bnet_UserProcessorCollection_DoIsCompleted {
struct Guard;
struct Record { unsigned __int64 field00; unsigned __int64 field08; unsigned int field10; long count; };
extern void bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(Record*,Guard*);
extern bool bnet_detail_Composite_DoIsCompleted(Record*);
extern void bnet_impl_WinSRWMutex_unlock_shared(void*);
struct Guard { void* lock; Guard(Record* object) { bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(object,this); } ~Guard() { if(lock) bnet_impl_WinSRWMutex_unlock_shared(lock); } };
bool bnet_JobProcessorCollection_DoIsCompleted(Record* object) {
 bool result;
 { Guard guard(object); result=bnet_detail_Composite_DoIsCompleted(object); }
 return result && _InterlockedOr(&object->count,0) != 0;
}
}   // namespace ns_bnet_UserProcessorCollection_DoIsCompleted
