// Scaleform::GFx::AS3::TR::Block::EType
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace TR
            {
                namespace Block_EType
                {
                    enum EType
                    {
                        tUnknown,
                        tDead,
                        tExcTry,
                        tExcCatch = 4,
                        tExcFinally = 8,
                        tLoopBody = 16,
                        tLoopCondition = 32,
                        tSwitchCase = 64,
                    };
                }
            }
        }
    }
}
