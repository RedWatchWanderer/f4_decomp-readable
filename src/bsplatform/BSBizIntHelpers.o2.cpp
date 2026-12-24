// Functions of bsplatform/BSBizIntHelpers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x1425ad2d0
namespace ns_std_forward_bnet_ServerInfo_Protocol {
void* std_forward_bnet_ServerInfo_Protocol(void* value)
{
    return value;
}
}   // namespace ns_std_forward_bnet_ServerInfo_Protocol

// @f4 0x1425ad2e0
namespace ns_std_forward_bnet_ServerInfo_Protocol_2 {
// Returns its argument unchanged.
void* std_forward_bnet_ServerInfo_Protocol_2(void* object)
{
    return object;
}
}   // namespace ns_std_forward_bnet_ServerInfo_Protocol_2

// @f4 0x1425ad520
namespace ns_bnet_impl_StringUtil_FindString_caller {
extern char string_2761[];
extern char string_2762[];
unsigned __int64 bnet_impl_StringUtil_FindString_2(unsigned __int64, void*);

unsigned char bnet_impl_StringUtil_FindString_caller(unsigned __int64 auiArg0)
{
	unsigned __int64 r0 = bnet_impl_StringUtil_FindString_2(auiArg0, string_2761);
	if (!r0)
	{
	unsigned __int64 r1 = bnet_impl_StringUtil_FindString_2(auiArg0, string_2762);
	if (!r1)
	{
	return (unsigned char)r1;
	}
	}
	return 1;
}
}   // namespace ns_bnet_impl_StringUtil_FindString_caller
