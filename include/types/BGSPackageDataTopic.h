// BGSPackageDataTopic: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSNamedPackageData.h"
#include "shared/IPackageData.h"
#include "types/BGSTopicSubtypeUnion.h"

class IPackageData;

class BGSPackageDataTopic : public BGSNamedPackageData<IPackageData>
{
public:
    virtual ~BGSPackageDataTopic();
    virtual bool Compare(const IPackageData *) const;

    BGSTopicSubtypeUnion Data;   // 0x10
};   // 0x18
