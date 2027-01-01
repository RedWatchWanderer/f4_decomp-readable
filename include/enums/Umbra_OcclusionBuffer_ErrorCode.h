// Umbra::OcclusionBuffer::ErrorCode
// src: PC_PDB_2019
#pragma once

namespace Umbra
{
    namespace OcclusionBuffer_ErrorCode
    {
        enum ErrorCode
        {
            ERROR_OK,
            ERROR_INVALID_DIMENSIONS,
            ERROR_INVALID_STRIDE,
            ERROR_INVALID_FORMAT,
            ERROR_INVALID_POINTER,
            ERROR_EMPTY_BUFFER,
        };
    }
}
