// Scaleform::ArrayData<Scaleform::Render::Primitive::MeshEntry,Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry,2>,Scaleform::ArrayDefaultPolicy>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ArrayDefaultPolicy.h"

namespace layout {
struct Primitive_MeshEntry;

struct ArrayData_MeshEntry
{
    Primitive_MeshEntry* Data;   // 0x00
    unsigned __int64 Size;   // 0x08
    ArrayDefaultPolicy Policy;   // 0x10
};   // 0x18
}
