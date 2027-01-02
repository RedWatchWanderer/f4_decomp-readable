// Functions of Havok/cloth/cloth/buffer/hclBufferDefinition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "shared/Member10_Object.h"
#include "shared/Member28_Object.h"

// @f4 0x141f80440  Havok/cloth/cloth/buffer/hclBufferDefinition.cpp:15
struct hclBufferDefinition;

struct hclBufferDefinition
{
	void** pVtable;
	unsigned int m_memSizeAndRefCount;
	char pad0c[0x4];
	Member10_Object m_name;
	unsigned int m_type;
	unsigned int m_subType;
	unsigned __int64 u20;
	Member28_Object k28;
};

extern void* hclBufferDefinition_vftable[];
void hkStringPtr_ctor_char(void*, void*);
void hclBufferLayout_ctor(void*);

hclBufferDefinition* hclBufferDefinition_ctor(hclBufferDefinition* apThis)
{
	apThis->m_memSizeAndRefCount = 0xffff0001;
	apThis->pVtable = hclBufferDefinition_vftable;
	hkStringPtr_ctor_char(&apThis->m_name, "Unnamed");
	apThis->m_type = 0;
	apThis->m_subType = 0xffffffff;
	apThis->u20 = 0;
	hclBufferLayout_ctor(&apThis->k28);
	return apThis;
}

// @f4 0x141f804a0  Havok/cloth/cloth/buffer/hclBufferDefinition.cpp:68
namespace ns_hclBufferDefinition_checkBufferValidity {
struct hclBuffer;
struct hkBool;
struct hclBufferDefinition;

struct hclBuffer
{
    uint8_t pad0[0x18];
    unsigned int m_positions_m_numElements;
    uint8_t pad1c[0x14];
    unsigned int m_triangles_m_numElements;
    uint8_t pad34[0xc];
    unsigned int m_normals_m_numElements;
    uint8_t pad44[0x14];
    unsigned int m_tangents_m_numElements;
    uint8_t pad5c[0x14];
    unsigned int m_biTangents_m_numElements;
};

struct hkBool
{
    uint8_t m_bool;
};

struct hclBufferDefinition
{
    uint8_t pad0[0x20];
    unsigned int m_numVertices;
    unsigned int m_numTriangles;
};

hkBool* hclBufferDefinition_checkBufferValidity(hclBufferDefinition* apArg1, hkBool* __restrict apArg2, hclBuffer* buffer)
{
    unsigned int value = buffer->m_positions_m_numElements;
    unsigned int numElements = buffer->m_biTangents_m_numElements;
    unsigned int numElements2 = buffer->m_tangents_m_numElements;
    unsigned int numElements3 = buffer->m_normals_m_numElements;
    unsigned int value5 = numElements2 > numElements ? numElements2 : numElements;
    if (numElements3 > value5)
    {
        value5 = numElements3;
    }
    if (value > value5)
    {
        value5 = value;
    }
    unsigned int zero = 0;
    apArg2->m_bool = 1;
    if (value != 0)
    {
        if (value != value5)
        {
            apArg2->m_bool = (uint8_t)zero;
        }
    }
    if (numElements3 != 0)
    {
        if (numElements3 != value5)
        {
            apArg2->m_bool = (uint8_t)zero;
        }
    }
    if (numElements2 != 0)
    {
        if (numElements2 != value5)
        {
            apArg2->m_bool = (uint8_t)zero;
        }
    }
    if (numElements != 0)
    {
        if (numElements != value5)
        {
            apArg2->m_bool = (uint8_t)zero;
        }
    }
    if (value5 != apArg1->m_numVertices)
    {
        apArg2->m_bool = (uint8_t)zero;
    }
    if (apArg1->m_numTriangles != 0)
    {
        if (buffer->m_triangles_m_numElements != apArg1->m_numTriangles)
        {
            apArg2->m_bool = (uint8_t)zero;
        }
    }
    return apArg2;
}
}   // namespace ns_hclBufferDefinition_checkBufferValidity

// @f4 0x141f80710  Havok/cloth/cloth/buffer/hclBufferDefinition.cpp:21
// Returns the part of the object for the slot: +0x38, +0x50 or +0x68 for slots 1 to 3, +0x10 for any other slot.
char* getVectorBuffer(char* buffer, int element)
{
    switch (element) {
    case 0:
        return buffer + 0x10;
    case 1:
        return buffer + 0x38;
    case 2:
        return buffer + 0x50;
    case 3:
        return buffer + 0x68;
    }
    return buffer + 0x10;
}

// @f4 0x141f80740  Havok/cloth/cloth/buffer/hclBufferDefinition.cpp:55
namespace ns_buffersOverlap {
struct hclVectorBuffer;
struct Object;

struct hclVectorBuffer
{
	unsigned __int64 m_bufferStart;
	char pad08[0x4];
	unsigned char m_stride;
};

struct Object
{
	unsigned __int64 m_bufferStart;
	char pad08[0x4];
	unsigned char m_stride;
};

unsigned char buffersOverlap(Object* bufferA, hclVectorBuffer* bufferB)
{
	if (bufferA->m_bufferStart >= ((unsigned __int64)bufferB->m_stride + bufferB->m_bufferStart))
	{
	return 0;
	}
	return bufferB->m_bufferStart < ((unsigned __int64)bufferA->m_stride + bufferA->m_bufferStart);
}
}   // namespace ns_buffersOverlap

// @f4 0x141f80770  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:823
// Returns the larger of two unsigned values.
unsigned int hkMath_max2_unsigned_int_unsigned_int_hclBufferDefinition(unsigned int x, unsigned int y)
{
    if (x > y) {
        y = x;
    }
    return y;
}

// @f4 0x141f80780  Havok/common/base/types/hkBaseTypes.h:759
unsigned char hkEnum_operator_enum_hclBufferLayout_TriangleFormat(const unsigned char* value)
{
    return *value;
}

// @f4 0x141f80790  Havok/cloth/cloth/buffer/usage/hclBufferUsage.inl:41
namespace ns_hclBufferUsage_areTrianglesRead {
struct hclBufferUsage;
struct hkBool;

struct hclBufferUsage
{
	char pad00[0x4];
	unsigned char m_trianglesRead;
};

struct hkBool
{
	unsigned char m_bool;
};

hkBool* hclBufferUsage_areTrianglesRead(hclBufferUsage* apThis, hkBool* apArg1)
{
	apArg1->m_bool = apThis->m_trianglesRead;
	return apArg1;
}
}   // namespace ns_hclBufferUsage_areTrianglesRead

// @f4 0x141f807a0  Havok/cloth/cloth/buffer/usage/hclBufferUsage.inl:36
struct Bool {
    char value;
    Bool(bool b) : value(b) {}
};

struct Flags {
    char entries[1];
    Bool hclBufferUsage_isComponentUsed(int component) const;
};

// Answers (as a one-byte boolean returned by value) whether flag byte `index` is set.
Bool Flags::hclBufferUsage_isComponentUsed(int component) const
{
    return Bool(entries[component] != 0);
}
