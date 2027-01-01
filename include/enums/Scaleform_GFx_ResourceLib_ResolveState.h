// Scaleform::GFx::ResourceLib::ResolveState
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
    namespace GFx
    {
        namespace ResourceLib_ResolveState
        {
            enum ResolveState
            {
                RS_Unbound,
                RS_Available,
                RS_WaitingResolve,
                RS_NeedsResolve,
                RS_Error,
            };
        }
    }
}
