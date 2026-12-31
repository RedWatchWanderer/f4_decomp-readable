// BSScript::IHandleReaderWriter: struct
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class BSStorage;

namespace BSScript {
struct IHandleReaderWriter
{
    virtual ~IHandleReaderWriter();
    virtual unsigned short GetHandleVersion() const;
    virtual bool WriteHandle(BSStorage &, unsigned __int64) const;
    virtual bool ReadHandle(const BSStorage &, unsigned __int64 &) const;
    virtual bool ReadHandleNoRemap(const BSStorage &, unsigned __int64 &) const;
};
}   // namespace BSScript
