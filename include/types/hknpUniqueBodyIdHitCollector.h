// hknpUniqueBodyIdHitCollector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpAllHitsCollector.h"

class hknpBSWorld;
struct hknpCollisionResult;

class hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector
{
public:
    virtual ~hknpUniqueBodyIdHitCollector();
    virtual void addHit(const hknpCollisionResult &);
    void registerAsLatentCollector(hknpBSWorld &);

    __declspec(align(8)) uint8_t spLatentWorld[0x8];   // hkRefPtr<hknpBSWorld>, 0x3f0
};   // 0x400
