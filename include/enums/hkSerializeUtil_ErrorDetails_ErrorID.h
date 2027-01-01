// hkSerializeUtil::ErrorDetails::ErrorID
// src: PC_PDB_2019
#pragma once

namespace hkSerializeUtil
{
    namespace ErrorDetails_ErrorID
    {
        enum ErrorID
        {
            ERRORID_NONE,
            ERRORID_READ_FAILED,
            ERRORID_UNSUPPORTED_FORMAT,
            ERRORID_PACKFILE_PLATFORM,
            ERRORID_VERSIONING_FAILED,
            ERRORID_NONHEAP_OBJECT,
            ERRORID_LOAD_FAILED,
            ERRORID_DEPRECATED_NOT_INITIALIZED,
            ERRORID_MAX_ID,
        };
    }
}
