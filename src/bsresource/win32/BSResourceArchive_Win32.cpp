// Functions of bsresource/win32/BSResourceArchive_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x141b8ce70
namespace ns_BSResource_Archive2_ReaderStream_CreatePlatformContext {
uint32_t BSResource_Archive2_ReaderStream_CreatePlatformContext()
{
    return 8;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_CreatePlatformContext

// @f4 0x141b8ce80
namespace ns_BSResource_Archive2_ReaderStream_PlatformRead {
// src: REASONED clears the output field and returns the constant result.
uint32_t ClearQwordOutputAt0AndReturn8(const void*, const void*, const void*, uint64_t* output) {
    output[0] = 0;
    return 0x8;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_PlatformRead

// @f4 0x141b8cea0
namespace ns_BSResource_Archive2_ReaderStream_PlatformSeek {
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

unsigned int BSResource_Archive2_ReaderStream_PlatformSeek(void*, void*, Arg2* apArg2)
{
	apArg2->u0 = 0;
	return 8;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_PlatformSeek

// @f4 0x141b8cec0
namespace ns_BSResource_Archive2_ReaderStream_DestroyPlatformContext {
// Does nothing (an empty override or callback).
void BSResource_Archive2_ReaderStream_DestroyPlatformContext()
{
}
}   // namespace ns_BSResource_Archive2_ReaderStream_DestroyPlatformContext
