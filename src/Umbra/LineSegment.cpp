// Functions of Umbra/LineSegment in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <intrin.h>
#include <math.h>

// @f4 0x14291da10
namespace ns_Umbra_LineSegment_ctor_Umbra_Vector3_Umbra_Vector3 {
struct Arg1;
struct Object;
struct Arg2;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

Object* Umbra_LineSegment_ctor_Umbra_Vector3_Umbra_Vector3(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg2->u0;
	apThis->u10 = apArg2->u4;
	apThis->u14 = apArg2->u8;
	return apThis;
}
}   // namespace ns_Umbra_LineSegment_ctor_Umbra_Vector3_Umbra_Vector3

// @f4 0x14291da40
namespace ns_Umbra_LineSegment_ctor_void {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* Umbra_LineSegment_ctor_void(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace ns_Umbra_LineSegment_ctor_void
