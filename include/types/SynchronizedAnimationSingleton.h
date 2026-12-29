// SynchronizedAnimationSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/ISynchronizedAnimationSingleton.h"

class SynchronizedAnimationSingleton : public ISynchronizedAnimationSingleton, public BSTSingletonSDM<SynchronizedAnimationSingleton,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~SynchronizedAnimationSingleton();
};   // 0x10
