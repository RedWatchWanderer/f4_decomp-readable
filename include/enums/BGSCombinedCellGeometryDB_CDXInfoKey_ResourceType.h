// BGSCombinedCellGeometryDB::CDXInfoKey::ResourceType
// src: PC_PDB_2019
#pragma once

namespace BGSCombinedCellGeometryDB
{
    namespace CDXInfoKey_ResourceType
    {
        enum ResourceType
        {
            RT_STATIC_GEOM,
            RT_LIGHTING_MATERIAL,
            RT_EFFECT_MATERIAL,
            RT_TEXTURE,
            RT_TEXTURE_SRGB,
            RT_MODEL,
            RT_REF_KEY,
            RT_VISIBILITY,
            RT_NONE,
        };
    }
}
