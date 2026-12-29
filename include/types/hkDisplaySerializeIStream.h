// hkDisplaySerializeIStream: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkIArchive.h"

class hkDisplayGeometry;
struct hkGeometry;
class hkTransformf;
class hkVector4f;

class hkDisplaySerializeIStream : public hkIArchive
{
public:
    virtual ~hkDisplaySerializeIStream();
    void readQuadVector4(hkVector4f &);
    void readTransform(hkTransformf &);
    void readGeometry(hkGeometry &);
    void readDisplayGeometry(hkDisplayGeometry *&);
};   // 0x20
