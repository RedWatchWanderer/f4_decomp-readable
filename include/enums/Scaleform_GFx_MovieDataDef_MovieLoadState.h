// Scaleform::GFx::MovieDataDef::MovieLoadState
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
    namespace GFx
    {
        namespace MovieDataDef_MovieLoadState
        {
            enum MovieLoadState
            {
                LS_Uninitialized,
                LS_LoadingFrames,
                LS_LoadFinished,
                LS_LoadCanceled,
                LS_LoadError,
            };
        }
    }
}
