// SubgraphAndOffsetDBData: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTSmartPointer.h"
#include "shared/BSAnimationDBData.h"
#include "shared/SubgraphIdentifier.h"

class BSFixedString;
namespace BSResource { class Stream; }

class SubgraphAndOffsetDBData : public BSAnimationDBData
{
public:
    SubgraphAndOffsetDBData();
    virtual ~SubgraphAndOffsetDBData();
    virtual const BSFixedString &GetDBDataTypeImpl() const;
    virtual bool LoadImpl(const char *, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &);

    SubgraphIdentifier IdentifierForData;   // 0x8
};   // 0x10
