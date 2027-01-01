// NiPSysMeshEmitter::MeshEmissionType
// src: PC_PDB_2019
#pragma once

namespace NiPSysMeshEmitter_MeshEmissionType
{
    enum MeshEmissionType
    {
        NI_EMIT_FROM_VERTICES,
        NI_EMIT_FROM_FACE_CENTER,
        NI_EMIT_FROM_EDGE_CENTER,
        NI_EMIT_FROM_FACE_SURFACE,
        NI_EMIT_FROM_EDGE_SURFACE,
        NI_EMIT_MAX,
    };
}
