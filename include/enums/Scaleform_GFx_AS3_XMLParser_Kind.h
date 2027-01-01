// Scaleform::GFx::AS3::XMLParser::Kind
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace XMLParser_Kind
            {
                enum Kind
                {
                    kNone,
                    kElement,
                    kText,
                    kComment,
                    kDecl,
                    kCData,
                    kDocType,
                    kProcInstr,
                };
            }
        }
    }
}
