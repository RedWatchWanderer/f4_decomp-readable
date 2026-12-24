// Functions of bnet/Optional in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include <atomic>
#include <vector>

// @f4 0x1425ad290
namespace ns_bnet_Optional_bnet_ServerInfo_Protocol_1_ctor_bnet_ServerInfo_Protocol_void {
struct Object;
struct Arg1;

struct Object
{
	unsigned int u0;
	unsigned char u4;
};

struct Arg1
{
	unsigned int u0;
};

Object* bnet_Optional_bnet_ServerInfo_Protocol_1_ctor_bnet_ServerInfo_Protocol_void(Object* apThis, Arg1* apArg1)
{
	apThis->u4 = 1;
	apThis->u0 = apArg1->u0;
	return apThis;
}
}   // namespace ns_bnet_Optional_bnet_ServerInfo_Protocol_1_ctor_bnet_ServerInfo_Protocol_void

// @f4 0x1425ad2f0
namespace ns_bnet_Optional_bnet_ServerInfo_Protocol_1_ctor_bnet_NullOptT {
struct Object
{
    Object* bnet_Optional_bnet_ServerInfo_Protocol_1_ctor_bnet_NullOptT();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object* Object::bnet_Optional_bnet_ServerInfo_Protocol_1_ctor_bnet_NullOptT()
{
    value = 0;
    return this;
}
}   // namespace ns_bnet_Optional_bnet_ServerInfo_Protocol_1_ctor_bnet_NullOptT

// @f4 0x1425f1fb0
namespace ns_bnet_Optional_unsigned_long_1_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_unsigned_long_1_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_Optional_unsigned_long_1_dtor
