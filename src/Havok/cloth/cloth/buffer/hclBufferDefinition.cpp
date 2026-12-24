// Functions of Havok/cloth/cloth/buffer/hclBufferDefinition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141f80440
namespace ns_hclBufferDefinition_ctor_void {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
	unsigned int u18;
	unsigned int u1c;
	unsigned __int64 u20;
	Member28_Object k28;
};

extern char string_410[];
extern void* hclBufferDefinition_vftable[];
void hkStringPtr_ctor_char(void*, void*);
void hclBufferLayout_ctor(void*);

Object* hclBufferDefinition_ctor_void(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = hclBufferDefinition_vftable;
	hkStringPtr_ctor_char(&apThis->k10, string_410);
	apThis->u18 = 0;
	apThis->u1c = 0xffffffff;
	apThis->u20 = 0;
	hclBufferLayout_ctor(&apThis->k28);
	return apThis;
}
}   // namespace ns_hclBufferDefinition_ctor_void

// @f4 0x141f804a0
namespace ns_hclBufferDefinition_checkBufferValidity_hclBuffer {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    unsigned int m18;
    uint8_t pad1c[0x14];
    unsigned int m30;
    uint8_t pad34[0xc];
    unsigned int m40;
    uint8_t pad44[0x14];
    unsigned int m58;
    uint8_t pad5c[0x14];
    unsigned int m70;
};

struct Object2
{
    uint8_t m0;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned int m20;
    unsigned int m24;
};

Object2* hclBufferDefinition_checkBufferValidity(Object3* apArg1, Object2* __restrict apArg2, Object* apArg3)
{
    unsigned int value = apArg3->m18;
    unsigned int value2 = apArg3->m70;
    unsigned int value3 = apArg3->m58;
    unsigned int value4 = apArg3->m40;
    unsigned int value5 = value3 > value2 ? value3 : value2;
    if (value4 > value5)
    {
        value5 = value4;
    }
    if (value > value5)
    {
        value5 = value;
    }
    unsigned int zero = 0;
    apArg2->m0 = 1;
    if (value != 0)
    {
        if (value != value5)
        {
            apArg2->m0 = (uint8_t)zero;
        }
    }
    if (value4 != 0)
    {
        if (value4 != value5)
        {
            apArg2->m0 = (uint8_t)zero;
        }
    }
    if (value3 != 0)
    {
        if (value3 != value5)
        {
            apArg2->m0 = (uint8_t)zero;
        }
    }
    if (value2 != 0)
    {
        if (value2 != value5)
        {
            apArg2->m0 = (uint8_t)zero;
        }
    }
    if (value5 != apArg1->m20)
    {
        apArg2->m0 = (uint8_t)zero;
    }
    unsigned int value6 = apArg1->m24;
    if (value6 != 0)
    {
        if (apArg3->m30 != value6)
        {
            apArg2->m0 = (uint8_t)zero;
        }
    }
    return apArg2;
}
}   // namespace ns_hclBufferDefinition_checkBufferValidity_hclBuffer

// @f4 0x141f80710
namespace ns_getVectorBuffer {
// Returns the part of the object for the slot: +0x38, +0x50 or +0x68 for slots 1 to 3, +0x10 for any other slot.
char* getVectorBuffer(char* object, int slot)
{
    switch (slot) {
    case 0:
        return object + 0x10;
    case 1:
        return object + 0x38;
    case 2:
        return object + 0x50;
    case 3:
        return object + 0x68;
    }
    return object + 0x10;
}
}   // namespace ns_getVectorBuffer

// @f4 0x141f80740
namespace ns_buffersOverlap {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned char uc;
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned char uc;
};

unsigned char buffersOverlap(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = (unsigned __int64)apArg1->uc + apArg1->u0;
	if (apThis->u0 >= (v0))
	{
	return 0;
	}
	return apArg1->u0 < ((unsigned __int64)apThis->uc + apThis->u0);
}
}   // namespace ns_buffersOverlap

// @f4 0x141f80770
namespace ns_hkMath_max2_unsigned_int_unsigned_int_hclBufferDefinition {
// Returns the larger of two unsigned values.
unsigned int hkMath_max2_unsigned_int_unsigned_int_hclBufferDefinition(unsigned int a, unsigned int b)
{
    if (a > b) {
        b = a;
    }
    return b;
}
}   // namespace ns_hkMath_max2_unsigned_int_unsigned_int_hclBufferDefinition

// @f4 0x141f80780
namespace ns_hkEnum_operator_enum_hclBufferLayout_TriangleFormat {
unsigned char hkEnum_operator_enum_hclBufferLayout_TriangleFormat(const unsigned char* value)
{
    return *value;
}
}   // namespace ns_hkEnum_operator_enum_hclBufferLayout_TriangleFormat

// @f4 0x141f80790
namespace ns_hclBufferUsage_areTrianglesRead {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x4];
	unsigned char u4;
};

struct Arg1
{
	unsigned char u0;
};

Arg1* hclBufferUsage_areTrianglesRead(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = (unsigned char)apThis->u4;
	return apArg1;
}
}   // namespace ns_hclBufferUsage_areTrianglesRead

// @f4 0x141f807a0
namespace ns_hclBufferUsage_isComponentUsed {
struct Bool {
    char value;
    Bool(bool b) : value(b) {}
};

struct Flags {
    char entries[1];
    Bool hclBufferUsage_isComponentUsed(int index) const;
};

// Answers (as a one-byte boolean returned by value) whether flag byte `index` is set.
Bool Flags::hclBufferUsage_isComponentUsed(int index) const
{
    return Bool(entries[index] != 0);
}
}   // namespace ns_hclBufferUsage_isComponentUsed
