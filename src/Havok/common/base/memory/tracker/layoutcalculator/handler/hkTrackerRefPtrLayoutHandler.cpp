// Functions of Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerRefPtrLayoutHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ac4f90
namespace ns_hkTrackerRefPtrLayoutHandler_getReferences {
struct EntryArray;

struct PtrArray {
    uint64_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Owner {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    PtrArray array;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray*,uint32_t);

void hkTrackerRefPtrLayoutHandler_getReferences(Owner* unused, Owner* owner, uint64_t* source)
{
    if (source == 0)
        return;

    PtrArray* array = &owner->array;
    uint64_t value = *source;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (EntryArray*)array, 8);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace ns_hkTrackerRefPtrLayoutHandler_getReferences

// @f4 0x141ac4ff0
namespace ns_hkTrackerRefPtrLayoutHandler_getSize {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int hkTrackerRefPtrLayoutHandler_getSize()
{
    return 8;
}
}   // namespace ns_hkTrackerRefPtrLayoutHandler_getSize
