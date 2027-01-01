// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <float.h>

// @f4 0x14119cc90  game/ai/combat/CombatBehaviorStack.inl:74
// src: PDB 1.10.155 name CombatBehaviorStack::Allocate.
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    RangeStreamRef Allocate();

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// description (ours): (appends a 16-byte range entry to the stream and returns a reference to it)
RangeStreamRef RangeStream::Allocate()
{
    uint32_t newSize = uiSize + sizeof(RangeStreamEntry);
    CombatBehaviorStack_CheckBuffer(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = uiSize;
    uiSize = newSize;
    new (pBuffer + ref.offset) RangeStreamEntry;
    return ref;
}
