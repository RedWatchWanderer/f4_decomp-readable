// hknpCdBodyBase: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"

class hknpBody;
class hknpBodyQuality;
class hknpMaterial;
class hknpMotion;
class hknpShape;

struct hknpCdBodyBase
{
public:
    const hknpBody * m_body;   // 0x0
    const hknpBodyQuality * m_quality;   // 0x8
    const hknpMotion * m_motion;   // 0x10
    const hknpShape * m_rootShape;   // 0x18
    const hknpMaterial * m_material;   // 0x20
    unsigned int m_shapeKey;   // 0x28
};   // size 0x30

static_assert(sizeof(hknpCdBodyBase) == 0x30, "sizeof(hknpCdBodyBase)");
static_assert(offsetof(hknpCdBodyBase, m_body) == 0x0, "offsetof(hknpCdBodyBase, m_body)");
static_assert(offsetof(hknpCdBodyBase, m_quality) == 0x8, "offsetof(hknpCdBodyBase, m_quality)");
static_assert(offsetof(hknpCdBodyBase, m_motion) == 0x10, "offsetof(hknpCdBodyBase, m_motion)");
static_assert(offsetof(hknpCdBodyBase, m_rootShape) == 0x18, "offsetof(hknpCdBodyBase, m_rootShape)");
static_assert(offsetof(hknpCdBodyBase, m_material) == 0x20, "offsetof(hknpCdBodyBase, m_material)");
static_assert(offsetof(hknpCdBodyBase, m_shapeKey) == 0x28, "offsetof(hknpCdBodyBase, m_shapeKey)");
