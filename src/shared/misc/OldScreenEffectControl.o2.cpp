// Functions of shared/misc/OldScreenEffectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1401e24d0
namespace ns_OldScreenEffectControl_ctor {
struct Object;

#pragma pack(push, 1)
struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned char u40;
	char pad41[0x3];
	unsigned __int64 u44;
	unsigned int u4c;
	unsigned int u50;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned __int64 u64;
	unsigned char u6c;
};
#pragma pack(pop)

extern unsigned __int64 NiPoint2_ZERO;

Object* OldScreenEffectControl_ctor(Object* apThis)
{
	unsigned __int64 v0 = NiPoint2_ZERO;
	apThis->uc = 0x3f800000;
	apThis->u10 = 0xbf800000;
	apThis->u0 = v0;
	apThis->u14 = 0x40000000;
	apThis->u8 = 0;
	apThis->u44 = 0;
	apThis->u5c = 0;
	apThis->u64 = 0;
	apThis->u6c = 0;
	apThis->u18 = 0x3f000000;
	apThis->u1c = 0x3f000000;
	apThis->u20 = 0x40a00000;
	apThis->u24 = 0x41700000;
	apThis->u28 = 0x3dcccccd;
	apThis->u2c = 0x3f19999a;
	apThis->u30 = 0x41b00000;
	apThis->u34 = 0xbdcccccd;
	apThis->u38 = 0x3f800000;
	apThis->u3c = 0x40a00000;
	apThis->u40 = 1;
	apThis->u4c = 0xbf800000;
	apThis->u50 = 0x3f800000;
	apThis->u54 = 0x40a00000;
	return apThis;
}
}   // namespace ns_OldScreenEffectControl_ctor
