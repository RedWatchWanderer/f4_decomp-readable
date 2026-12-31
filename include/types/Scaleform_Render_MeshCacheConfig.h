// Scaleform::Render::MeshCacheConfig: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render { struct MeshCacheParams; }}

namespace Scaleform { namespace Render {
class MeshCacheConfig
{
public:
    virtual ~MeshCacheConfig();
    virtual bool SetParams(const Scaleform::Render::MeshCacheParams &);
    virtual const Scaleform::Render::MeshCacheParams &GetParams() const;
    virtual void ClearCache();
};
}}   // namespace Scaleform::Render
