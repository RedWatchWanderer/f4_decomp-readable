// Umbra::Query::ErrorCode
// src: PC_PDB_2019
#pragma once

namespace Umbra
{
    namespace Query_ErrorCode
    {
        enum ErrorCode
        {
            ERROR_OK,
            ERROR_GENERIC_ERROR,
            ERROR_OUT_OF_MEMORY,
            ERROR_INVALID_ARGUMENT,
            ERROR_SLOTDATA_UNAVAILABLE,
            ERROR_OUTSIDE_SCENE,
            ERROR_NO_TOME,
            ERROR_UNSUPPORTED_OPERATION,
            ERROR_NO_PATH,
        };
    }
}
