// hkOstream: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkStreamWriter;

class hkOstream : public hkReferencedObject
{
public:
    virtual ~hkOstream();
    int write(const char *, int);
    void printf(const char *, ...);
    hkStreamWriter *getStreamWriter();
    void setStreamWriter(hkStreamWriter *);

    __declspec(align(8)) uint8_t m_writer[0x8];   // hkRefPtr<hkStreamWriter>, 0x10
};   // 0x18
