#pragma once
#include "f4_common.h"

// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(void* info);
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);
    // src: reasoned (stream slots 1-4)
    // src: reasoned (reads or writes raw bytes and returns the count)

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned __int64 GetLine(char *, unsigned __int64);
    unsigned __int64 PutS(const char *);
};
