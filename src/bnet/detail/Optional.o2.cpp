// Functions of bnet/detail/Optional in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include <atomic>
#include <vector>
#include <utility>
#include <memory>
#include <type_traits>
#include <thr/xtimec.h>
#include <random>
#include <stdexcept>
#include <stdlib.h>
#include <stdio.h>

// @f4 0x1425ad2a0
namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_ctor_bnet_ServerInfo_Protocol_void {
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

Object* bnet_detail_Optional_bnet_ServerInfo_Protocol_ctor_bnet_ServerInfo_Protocol_void(Object* apThis, Arg1* apArg1)
{
	apThis->u4 = 1;
	apThis->u0 = apArg1->u0;
	return apThis;
}
}   // namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_ctor_bnet_ServerInfo_Protocol_void

// @f4 0x1425ad300
namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_ctor_bnet_NullOptT {
struct Object
{
    Object* bnet_detail_Optional_bnet_ServerInfo_Protocol_ctor_bnet_NullOptT();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object* Object::bnet_detail_Optional_bnet_ServerInfo_Protocol_ctor_bnet_NullOptT()
{
    value = 0;
    return this;
}
}   // namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_ctor_bnet_NullOptT

// @f4 0x1425f1fc0
namespace ns_bnet_detail_Optional_unsigned_long_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_detail_Optional_unsigned_long_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_detail_Optional_unsigned_long_dtor

// @f4 0x1425f45d0
namespace ns_bnet_detail_Optional_unsigned_long_GetRefData {
void* bnet_detail_Optional_unsigned_long_GetRefData(void* value)
{
    return value;
}
}   // namespace ns_bnet_detail_Optional_unsigned_long_GetRefData

// @f4 0x1425f45e0
namespace ns_bnet_detail_Optional_unsigned_long_GetRefData_2 {
void* bnet_detail_Optional_unsigned_long_GetRefData_2(void* value)
{
    return value;
}
}   // namespace ns_bnet_detail_Optional_unsigned_long_GetRefData_2

// @f4 0x14267f490
namespace ns_bnet_detail_Optional_GetData {
// Returns its argument unchanged.
void* bnet_detail_Optional_GetData(void* object)
{
    return object;
}
}   // namespace ns_bnet_detail_Optional_GetData

// @f4 0x14267f4a0
namespace ns_bnet_detail_Optional_GetData_2 {
// Returns its argument unchanged.
void* bnet_detail_Optional_GetData_2(void* object)
{
    return object;
}
}   // namespace ns_bnet_detail_Optional_GetData_2

// @f4 0x14267f4b0
namespace ns_bnet_detail_Optional_bnet_BNetServer_GetData {
// Returns its argument unchanged.
void* bnet_detail_Optional_bnet_BNetServer_GetData(void* object)
{
    return object;
}
}   // namespace ns_bnet_detail_Optional_bnet_BNetServer_GetData

// @f4 0x14267f4c0
namespace ns_bnet_detail_Optional_bnet_BNetServer_GetData_2 {
// Returns its argument unchanged.
void* bnet_detail_Optional_bnet_BNetServer_GetData_2(void* object)
{
    return object;
}
}   // namespace ns_bnet_detail_Optional_bnet_BNetServer_GetData_2
