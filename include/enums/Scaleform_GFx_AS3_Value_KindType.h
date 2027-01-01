// Scaleform::GFx::AS3::Value::KindType
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Value_KindType
            {
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kMethodInd,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure,
                };
            }
        }
    }
}
