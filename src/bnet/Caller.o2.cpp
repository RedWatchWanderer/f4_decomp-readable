// Functions of bnet/Caller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <atomic>
#include <vector>
#include <intrin.h>

// @f4 0x1425f1d10
namespace ns_bnet_Caller_void_cdecl_bnet_NetworkLoop_bnet_NetworkLoop_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_Caller_void_cdecl_bnet_NetworkLoop_bnet_NetworkLoop_dtor(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_Caller_void_cdecl_bnet_NetworkLoop_bnet_NetworkLoop_dtor
