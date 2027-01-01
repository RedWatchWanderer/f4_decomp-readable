// hknpInplaceTriangleShape: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
// Not written, because a type in it has no shared header yet: 6 x function: operator new, delete or conversion.
#pragma once
#include "f4_common.h"

class hknpTriangleShape;

class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(bool);
    hknpInplaceTriangleShape(float);
    hknpTriangleShape * getTriangleShape() const;
    unsigned char m_buffer[240];   // 0x0
};   // size 0xf0

static_assert(sizeof(hknpInplaceTriangleShape) == 0xf0, "sizeof(hknpInplaceTriangleShape)");
