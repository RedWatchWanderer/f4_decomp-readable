// hknpWeldingUtil: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkcdWeldingUtil.h"

class hkSimdFloat32;
class hkcdVertex;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpManifold;
struct hknpShapeCollector;

struct hknpWeldingUtil : public hkcdWeldingUtil
{
public:
    // src: PC_PDB_2019
    enum motionWeldSetupResult
    {
        SUCCESS,
        PENETRATING,
        VELOCITY_TOO_LOW,
        FURTHER_THAN_CAST_DISTANCE,
    };

    static int setupMotionWeldConfigBodyB(const hknpCdBody &, const hknpCdBodyBase &, const hknpManifold &, const hkSimdFloat32 &, void *, hkcdVertex *, hknpShapeCollector *);
};   // 0x1
