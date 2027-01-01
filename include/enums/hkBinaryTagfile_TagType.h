// hkBinaryTagfile::TagType
// src: PC_PDB_2019
#pragma once

namespace hkBinaryTagfile
{
    enum TagType
    {
        TAG_EOF = -1,
        TAG_NONE,
        TAG_FILE_INFO,
        TAG_METADATA,
        TAG_OBJECT,
        TAG_OBJECT_REMEMBER,
        TAG_OBJECT_BACKREF,
        TAG_OBJECT_NULL,
        TAG_FILE_END,
    };
}
