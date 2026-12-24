// Functions of Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e14010
namespace ns_hknpCompressedMeshShape_getType {
// src: PC_PDB_2019 0x141e14010
// hknpCompressedMeshShape, virtual function slot 4: the shape reports its
// type to the collision system.

class hknpShapeType
{
public:
    enum Enum
    {
        eCompressedMesh = 5,
    };
};

class hknpCompressedMeshShape
{
public:
    virtual hknpShapeType::Enum getType() const;
};

hknpShapeType::Enum hknpCompressedMeshShape::getType() const
{
    return hknpShapeType::eCompressedMesh;
}
}   // namespace ns_hknpCompressedMeshShape_getType
