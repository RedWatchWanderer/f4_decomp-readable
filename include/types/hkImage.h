// hkImage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkImage : public hkReferencedObject
{
public:
    virtual ~hkImage();
    virtual void getDescriptor();
    virtual void *accessData();
};   // 0x10
