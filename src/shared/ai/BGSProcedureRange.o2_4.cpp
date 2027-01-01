// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "BSTEventSource.inl"

// @f4 0x140026ac0  bscore/bstevent.h:166
class MovementMessageUpdateRequestImmediate;
template void BSTEventSource<MovementMessageUpdateRequestImmediate>::UnregisterSink(BSTEventSink<MovementMessageUpdateRequestImmediate>*);
