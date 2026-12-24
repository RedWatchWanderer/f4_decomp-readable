// Functions of bnet/Sequence in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>

// @f4 0x1425fbd80
namespace ns_bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_ctor {
extern void* bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable[];
extern void* bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_2[];
void bnet_Composite_bnet_ta_NonThreadSafe_ctor(void* apThis);

void** bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_ctor(void** apThis)
{
	bnet_Composite_bnet_ta_NonThreadSafe_ctor(apThis);
	apThis[0] = bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable;
	apThis[3] = bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_2;
	return apThis;
}
}   // namespace ns_bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_ctor
