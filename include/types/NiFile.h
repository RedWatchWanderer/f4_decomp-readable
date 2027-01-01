// NiFile: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "shared/NiBinaryStream.h"

class NiFile : public NiBinaryStream
{
public:
    // src: PC_PDB_2019
    enum OpenMode
    {
        READ_ONLY,
        WRITE_ONLY,
        APPEND_ONLY,
        READWRITE,
    };

    virtual ~NiFile();
    virtual void Seek(__int64, int);
    virtual unsigned __int64 GetFileSize() const;
};
