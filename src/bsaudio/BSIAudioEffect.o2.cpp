// Functions of bsaudio/BSIAudioEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfcd00
namespace ns_atexit_EffectIDA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray EffectIDA;
void BSTArray_EffectIDData_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_EffectIDA()
{
    if (EffectIDA.heap.data) {
        BSTArray_EffectIDData_BSTArrayHeapAllocator_DestructItems(&EffectIDA, 0, EffectIDA.base.size);
        EffectIDA.heap.Deallocate();
        EffectIDA.base.size = 0;
    }
    BSTArrayBase_dtor(&EffectIDA.base);
    BSTArrayHeapAllocator_dtor(&EffectIDA.heap);
}
}   // namespace ns_atexit_EffectIDA

// @f4 0x142bfcd60
namespace ns_atexit_BSAudioEffects_sBSDelayEffectParamsCreator {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSIAudioEffectParameters_vftable;
extern void* BSAudioEffects_sBSDelayEffectParamsCreator;

void atexit_BSAudioEffects_sBSDelayEffectParamsCreator()
{
    BSAudioEffects_sBSDelayEffectParamsCreator = &IBSTCreator_BSIAudioEffectParameters_vftable;
}
}   // namespace ns_atexit_BSAudioEffects_sBSDelayEffectParamsCreator

// @f4 0x142bfcd70
namespace ns_atexit_BSAudioEffects_sBSDelayEffectParamsNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSAudioEffects_sBSDelayEffectParamsNameC;
void BSFixedString_dtor(void *object);

void atexit_BSAudioEffects_sBSDelayEffectParamsNameC() { BSFixedString_dtor(&BSAudioEffects_sBSDelayEffectParamsNameC); }
}   // namespace ns_atexit_BSAudioEffects_sBSDelayEffectParamsNameC

// @f4 0x142bfcd80
namespace ns_atexit_BSAudioEffects_sBSOverdriveParamsCreator {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSIAudioEffectParameters_vftable;
extern void* BSAudioEffects_sBSOverdriveParamsCreator;

void atexit_BSAudioEffects_sBSOverdriveParamsCreator()
{
    BSAudioEffects_sBSOverdriveParamsCreator = &IBSTCreator_BSIAudioEffectParameters_vftable;
}
}   // namespace ns_atexit_BSAudioEffects_sBSOverdriveParamsCreator

// @f4 0x142bfcd90
namespace ns_atexit_BSAudioEffects_sBSOverdriveParamsNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSAudioEffects_sBSOverdriveParamsNameC;
void BSFixedString_dtor(void *object);

void atexit_BSAudioEffects_sBSOverdriveParamsNameC() { BSFixedString_dtor(&BSAudioEffects_sBSOverdriveParamsNameC); }
}   // namespace ns_atexit_BSAudioEffects_sBSOverdriveParamsNameC

// @f4 0x142bfcda0
namespace ns_atexit_BSAudioEffects_sBSStateVariableFilterParamsCreator {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSIAudioEffectParameters_vftable;
extern void* BSAudioEffects_sBSStateVariableFilterParamsCreator;

void atexit_BSAudioEffects_sBSStateVariableFilterParamsCreator()
{
    BSAudioEffects_sBSStateVariableFilterParamsCreator = &IBSTCreator_BSIAudioEffectParameters_vftable;
}
}   // namespace ns_atexit_BSAudioEffects_sBSStateVariableFilterParamsCreator

// @f4 0x142bfcdb0
namespace ns_atexit_BSAudioEffects_sBSStateVariableFilterParamsNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSAudioEffects_sBSStateVariableFilterParamsNameC;
void BSFixedString_dtor(void *object);

void atexit_BSAudioEffects_sBSStateVariableFilterParamsNameC() { BSFixedString_dtor(&BSAudioEffects_sBSStateVariableFilterParamsNameC); }
}   // namespace ns_atexit_BSAudioEffects_sBSStateVariableFilterParamsNameC
