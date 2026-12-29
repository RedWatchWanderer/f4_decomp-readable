// BSNodeReferences: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiObject.h"
#include "shared/NiTPrimitiveArray.h"

class BSStream;
class NiObject;
class NiStream;

class BSNodeReferences : public NiObject
{
public:
    virtual ~BSNodeReferences();
    virtual void SaveBinary(NiStream &);
    bool AddParentRef(BSStream &, NiObject *);

    NiTPrimitiveArray<NiAVObject *> RefNodeA;   // 0x10
};   // 0x28
