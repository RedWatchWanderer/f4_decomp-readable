// BSScript::TypeInfo::RawType
// src: PC_PDB_2019
#pragma once

namespace BSScript
{
    namespace TypeInfo_RawType
    {
        enum RawType
        {
            NONE,
            OBJECT,
            STRING,
            INT,
            FLOAT,
            BOOL,
            VAR,
            STRUCT,
            TYPE_MAX,
            ARRAY_TYPE_START = 10,
            ARRAY_OBJECT,
            ARRAY_STRING,
            ARRAY_INT,
            ARRAY_FLOAT,
            ARRAY_BOOL,
            ARRAY_VAR,
            ARRAY_STRUCT,
            ARRAY_TYPE_MAX,
            RAWTYPE_FORCE_UINT32_SIZE = -1,
        };
    }
}
