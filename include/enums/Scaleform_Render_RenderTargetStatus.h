// Scaleform::Render::RenderTargetStatus
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
    namespace Render
    {
        enum RenderTargetStatus
        {
            RTS_InUse,
            RTS_Available,
            RTS_Unresolved,
            RTS_Lost,
        };
    }
}
