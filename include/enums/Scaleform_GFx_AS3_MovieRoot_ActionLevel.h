// Scaleform::GFx::AS3::MovieRoot::ActionLevel
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace MovieRoot_ActionLevel
            {
                enum ActionLevel
                {
                    AL_Highest,
                    AL_High,
                    AL_EnterFrame,
                    AL_Frame,
                    AL_ControllerEvents,
                    AL_Render,
                    AL_Count_,
                    AL_Lowest = 5,
                    AL_Manual,
                    AL_Total,
                };
            }
        }
    }
}
