// Functions of bnet/detail/implComposite in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>

// @f4 0x1425fbdb0
namespace ns_bnet_detail_implComposite_bnet_ta_NonThreadSafe_ctor {
extern void* bnet_detail_implComposite_bnet_ta_NonThreadSafe_vftable[];
extern void* bnet_detail_implComposite_bnet_ta_NonThreadSafe_vftable_2[];
void bnet_detail_Composite_ctor(void* apThis);

void** bnet_detail_implComposite_bnet_ta_NonThreadSafe_ctor(void** apThis)
{
	bnet_detail_Composite_ctor(apThis);
	apThis[0] = bnet_detail_implComposite_bnet_ta_NonThreadSafe_vftable;
	apThis[3] = bnet_detail_implComposite_bnet_ta_NonThreadSafe_vftable_2;
	return apThis;
}
}   // namespace ns_bnet_detail_implComposite_bnet_ta_NonThreadSafe_ctor
