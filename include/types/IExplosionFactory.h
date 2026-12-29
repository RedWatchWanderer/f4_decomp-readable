// IExplosionFactory: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Explosion;
struct SpawnExplosionData;

class IExplosionFactory
{
public:
    virtual ~IExplosionFactory();
    virtual Explosion *Create(SpawnExplosionData &);
    static void UnregisterFactory(unsigned char);
};   // 0x8
