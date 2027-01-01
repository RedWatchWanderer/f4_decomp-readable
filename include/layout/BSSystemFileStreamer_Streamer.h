// BSSystemFileStreamer::Streamer: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSReadWriteLock.h"
#include "layout/BSTArray_unsigned_int64.h"
#include "layout/BSTAtomicValue_unsigned_int64.h"

namespace layout {
struct BSSystemFileStreamer_Entry;
struct BSTLocklessQueue_ObjMultiProdCons_ControlRequest;

struct BSSystemFileStreamer_Streamer
{
    char pad00[0x38];
    BSTArray_unsigned_int64 FileVersionA;   // 0x38
    BSReadWriteLock FileVersionProtect;   // 0x50
    char pad58[0x160];
    BSTAtomicValue_unsigned_int64 PinHits;   // 0x1b8
    BSTAtomicValue_unsigned_int64 PinMisses;   // 0x1c0
    char pad1c8[0x10];
    BSTLocklessQueue_ObjMultiProdCons_ControlRequest* pControlRequestQueue;   // 0x1d8
    char pad1e0[0x30];
    BSSystemFileStreamer_Entry* pTombstone;   // 0x210
    char pad218[0x60];
};   // 0x278
}
