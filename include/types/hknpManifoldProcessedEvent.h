// hknpManifoldProcessedEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBinaryBodyEvent.h"

class hkOstream;
struct hkcdManifold4;
struct hknpManifoldCollisionCache;
class hknpWorld;

struct hknpManifoldProcessedEvent : public hknpBinaryBodyEvent
{
public:
    void getManifold(const hknpWorld &, hkcdManifold4 &) const;
    void printCommand(hknpWorld *, hkOstream &) const;

    unsigned int m_shapeKeys[2];   // 0x10
    unsigned char m_isNewManifold;   // 0x18
    unsigned char m_flipped;   // 0x19
    hknpManifoldCollisionCache *m_manifoldCache;   // 0x20
    hkcdManifold4 m_manifold;   // 0x30
};   // 0xb0
