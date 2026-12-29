// hkOArchive: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkBool;
class hkStreamWriter;

class hkOArchive : public hkReferencedObject
{
public:
    virtual ~hkOArchive();
    void write8u(unsigned char);
    void write32u(unsigned int);
    void writeArrayFloat32(const double *, int);
    void writeArrayFloat32(const float *, int);
    void writeArrayGeneric(const void *, int, int);
    int writeRaw(const void *, int);
    void setByteSwap(hkBool);
    hkBool isOk() const;
    hkStreamWriter *getStreamWriter();
    void setStreamWriter(hkStreamWriter *);

    __declspec(align(8)) uint8_t m_writer[0x8];   // hkRefPtr<hkStreamWriter>, 0x10
    hkBool m_byteSwap;   // 0x18
};   // 0x20
