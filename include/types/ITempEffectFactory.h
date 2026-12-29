// ITempEffectFactory: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSTempEffect;

class ITempEffectFactory
{
public:
    virtual ~ITempEffectFactory();
    virtual BSTempEffect *Create();
};   // 0x8
