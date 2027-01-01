// hkgpCgoInternal::HTriangle: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkgpIndexedMeshDefinitions_Triangle;

struct hkgpCgoInternal_HTriangle
{
    hkgpIndexedMeshDefinitions_Triangle* m_triangle;   // 0x00
};   // 0x8
}
