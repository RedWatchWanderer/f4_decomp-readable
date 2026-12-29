// hclBSWorld: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "types/hclWorld.h"

class hclBSWorld : public hclWorld
{
public:
    virtual ~hclBSWorld();

    BSReadWriteLock WorldLock;   // 0xa0
};   // 0xa8
