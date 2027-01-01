// Umbra::TomeCollection::ErrorCode
// src: PC_PDB_2019
#pragma once

namespace Umbra
{
    namespace TomeCollection_ErrorCode
    {
        enum ErrorCode
        {
            SUCCESS,
            ERROR_OUT_OF_MEMORY,
            ERROR_INVALID_PARAM,
            ERROR_NO_MATCHING_DATA,
            ERROR_CORRUPT_TOME,
            ERROR_OVERLAPPING_TOMES,
            ERROR_IO,
            ERROR_OLDER_VERSION,
            ERROR_NEWER_VERSION,
            ERROR_CORRUPTED,
            ERROR_UNBUILT,
            ERROR_BAD_ENDIAN,
            ERROR_INVALID_INPUT_TOMES,
        };
    }
}
