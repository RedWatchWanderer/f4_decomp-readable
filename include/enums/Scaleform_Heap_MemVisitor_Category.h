// Scaleform::Heap::MemVisitor::Category
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
    namespace Heap
    {
        namespace MemVisitor_Category
        {
            enum Category
            {
                Cat_SysAlloc,
                Cat_SysAllocFree,
                Cat_Starter,
                Cat_StarterFree,
                Cat_Bookkeeper,
                Cat_BookkeeperFree,
                Cat_SystemDirect,
                Cat_AllocBitSet,
                Cat_AllocBitSetFree,
                Cat_AllocTiny,
                Cat_AllocTinyFree,
                Cat_DebugInfo,
                Cat_DebugInfoFree,
                Cat_DebugPagePool,
                Cat_DebugPageFree,
                Cat_DebugDataPool,
                Cat_DebugDataBusy,
                Cat_DebugDataFree,
                Cat_Other,
            };
        }
    }
}
