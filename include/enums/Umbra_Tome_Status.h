// Umbra::Tome::Status
// src: PC_PDB_2019
#pragma once

namespace Umbra
{
    namespace Tome_Status
    {
        enum Status
        {
            STATUS_OK,
            STATUS_UNINITIALIZED,
            STATUS_CORRUPT,
            STATUS_OLDER_VERSION,
            STATUS_NEWER_VERSION,
            STATUS_BAD_ENDIAN,
            STATUS_BAD_ALIGN,
            STATUS_OUT_OF_MEMORY,
        };
    }
}
