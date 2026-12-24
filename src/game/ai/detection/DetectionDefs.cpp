// Functions of game/ai/detection/DetectionDefs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include <new>
#include "BSSpinLock.h"
#include "NiRefObject.h"

// @f4 0x140f5f440
namespace ns_DetectionLevels_Merge {
class DetectionLevels {
public:
    short sVisualLevel;
    short sSoundLevel;

    short GetMaxLevel() const {
        return sVisualLevel > sSoundLevel ? sVisualLevel : sSoundLevel;
    }

    bool IsOutrankedBy(DetectionLevels aOther) const {
        short myMax = GetMaxLevel();
        return aOther.GetMaxLevel() >= myMax;
    }

    bool Merge(DetectionLevels aDetectionLevel);
};

// src: PC_PDB_2019 0x140f5f440
bool DetectionLevels::Merge(DetectionLevels aDetectionLevel) {
    sVisualLevel = sVisualLevel > aDetectionLevel.sVisualLevel ? sVisualLevel : aDetectionLevel.sVisualLevel;
    sSoundLevel = sSoundLevel > aDetectionLevel.sSoundLevel ? sSoundLevel : aDetectionLevel.sSoundLevel;
    return (aDetectionLevel.sVisualLevel > 0 && aDetectionLevel.sVisualLevel >= sVisualLevel) || IsOutrankedBy(aDetectionLevel);
}
}   // namespace ns_DetectionLevels_Merge

// @f4 0x140f5f4a0
namespace ns_DetectionLevels_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void DetectionLevels_SaveGame(uint16_t* src, Cls* dst)
{
    uint32_t edi = dst->unk14 + 2;
    uint16_t bp = src[0];
    if (edi > dst->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(dst, edi);
    }
    uint32_t ecx = dst->unk14;
    uint8_t* rax = dst->data;
    *reinterpret_cast<uint16_t*>(rax + ecx) = bp;
    dst->unk14 = edi;
    uint16_t si = src[1];
    edi += 2;
    if (edi > dst->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(dst, edi);
    }
    uint32_t ecx2 = dst->unk14;
    uint8_t* rax2 = dst->data;
    *reinterpret_cast<uint16_t*>(rax2 + ecx2) = si;
    dst->unk14 = edi;
}
}   // namespace ns_DetectionLevels_SaveGame

// @f4 0x140f5f520
namespace ns_DetectionLevels_LoadGame {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, const void* src, uint32_t a, uint32_t b);

extern "C" void DetectionLevels_LoadGame(void* self, void* dst)
{
    BGSLoadGameBuffer_LoadDataEndian(dst, self, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(dst, static_cast<uint8_t*>(self) + 2, 2, 2);
}
}   // namespace ns_DetectionLevels_LoadGame

// @f4 0x140f5f570
namespace ns_DetectionFormulaData_ctor {
uint32_t * DetectionFormulaData_ctor(uint32_t *argument1)

{

  *argument1 = 0;

  argument1[1] = 0xff7fffff;

  *(uint64_t *)(argument1 + 2) = 0;

  *(uint64_t *)(argument1 + 4) = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  *(uint64_t *)(argument1 + 8) = 0;

  *(uint64_t *)(argument1 + 10) = 0;

  *(uint64_t *)(argument1 + 0xc) = 0;

  *(uint64_t *)(argument1 + 0xe) = 0;

  *(uint64_t *)(argument1 + 0x10) = 0;

  *(uint64_t *)(argument1 + 0x12) = 0;

  *(uint64_t *)(argument1 + 0x14) = 0;

  *(uint64_t *)(argument1 + 0x18) = 0;

  *(uint64_t *)(argument1 + 0x1a) = 0;

  *(uint16_t *)(argument1 + 0x1c) = 0;

  *(uint64_t *)(argument1 + 0x16) = 0x3f800000;

  return argument1;

}
}   // namespace ns_DetectionFormulaData_ctor

// @f4 0x140f5f5d0
namespace ns_DetectionData_ctor_DetectionDefs {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }
};

extern NiPoint3 NiPoint3_ZERO;

// Search record built on the stack by its owner.
struct TargetRecord
{
    uint32_t id;
    float score;
    void* links[10];
    float scale;
    uint32_t flags;
    void* unk60;
    void* unk68;
    bool active;
    bool pending;
    NiPoint3 position;
    int16_t minLevel;
    int16_t maxLevel;
    uint32_t count;

    TargetRecord* DetectionData_ctor_DetectionDefs();
};

// Constructor body: clears the record with the lowest score, unit scale, the default position and -1000 levels.
TargetRecord* TargetRecord::DetectionData_ctor_DetectionDefs()
{
    id = 0;
    float* slot = &score;
    *slot = -FLT_MAX;
    for (int i = 0; i < 10; ++i)
        links[i] = 0;
    scale = 1.0f;
    flags = 0;
    unk60 = 0;
    unk68 = 0;
    active = false;
    pending = false;
    position = NiPoint3_ZERO;
    minLevel = -1000;
    maxLevel = -1000;
    count = 0;
    return this;
}
}   // namespace ns_DetectionData_ctor_DetectionDefs
