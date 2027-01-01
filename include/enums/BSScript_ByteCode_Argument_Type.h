// BSScript::ByteCode::Argument::Type
// src: PC_PDB_2019
#pragma once

namespace BSScript
{
    namespace ByteCode
    {
        namespace Argument_Type
        {
            enum Type
            {
                None,
                Var,
                StringLit,
                IntLit,
                FloatLit,
                BoolLit,
                LocalVar,
                MemberVar,
                TypeName,
                TYPE_MAX,
                TYPE_BITS = 4,
            };
        }
    }
}
