// hkbInternal::hks::CodeGenerator::ExpressionKind
// src: PC_PDB_2019
#pragma once

namespace hkbInternal
{
    namespace hks
    {
        namespace CodeGenerator_ExpressionKind
        {
            enum ExpressionKind
            {
                VVOID,
                VNIL,
                VTRUE,
                VFALSE,
                VK,
                VKNUM,
                VLOCAL,
                VUPVAL,
                VGLOBAL,
                VSLOT,
                VINDEXED,
                VJMP,
                VRELOCABLE,
                VNONRELOC,
                VCALL,
                VVARARG,
                VINTRINSIC,
            };
        }
    }
}
