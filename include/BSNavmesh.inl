// BSNavmesh.inl: small member functions of BSNavmesh that the searches have inline
// src: PC_PDB_2019 (names and parameters)
#pragma once
#include "types/BSNavmesh.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSNavmeshVertex.h"

inline const BSNavmeshVertex* BSNavmesh::GetVertex(unsigned short ausVertex) const { return &Vertices[ausVertex]; }
inline const BSNavmeshTriangle* BSNavmesh::GetTriangle(unsigned short ausTriangle) const { return &Triangles[ausTriangle]; }
inline unsigned int BSNavmesh::GetKey(const BSFastNavmeshTriHandle& arTriangle) { return static_cast<const BSNavmesh*>(arTriangle.pNavmesh)->QNavmeshID() << 16 | arTriangle.usTriangle; }
inline NiPoint3 BSNavmesh::GetCenter(const BSNavmeshTriangle& arTriangle) const
{
    NiPoint3 center = GetVertex(arTriangle.Vertices[0])->Location;
    center += GetVertex(arTriangle.Vertices[1])->Location;
    center += GetVertex(arTriangle.Vertices[2])->Location;
    center *= 0.333333f;
    return center;
}
inline NiPoint3 BSNavmesh::GetCenter(unsigned short ausTriangle) const { return GetCenter(*GetTriangle(ausTriangle)); }
inline NiPoint3 BSNavmesh::GetCenter(const BSFastNavmeshTriHandle& arTriangle) { return static_cast<const BSNavmesh*>(arTriangle.pNavmesh)->GetCenter(arTriangle.usTriangle); }
