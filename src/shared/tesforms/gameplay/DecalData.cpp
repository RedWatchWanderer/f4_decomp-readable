// Functions of shared/tesforms/gameplay/DecalData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x1404c48c0
namespace ns_DecalData_ctor {
// src: reasoned name - init of a bounds/limits record, returns the object

struct Set {
    float minX;      // 0x00
    float maxX;      // 0x04
    float minY;      // 0x08
    float maxY;      // 0x0c
    float width;     // 0x10
    float step;      // 0x14
    float scale;     // 0x18
    uint8_t  mode;   // 0x1c
    uint8_t  flags;  // 0x1d
    uint16_t reserved1e;
    uint32_t handle; // 0x20
};

Set* DecalData_ctor(Set* self)
{
    self->minY = 8.0f;
    self->maxY = 32.0f;
    self->minX = 8.0f;
    self->maxX = 32.0f;
    self->mode = 0x48;
    self->flags = 0;
    self->scale = 1.0f;
    self->width = 32.0f;
    self->step = 4.0f;
    self->handle = 0xffffffff;
    return self;
}
}   // namespace ns_DecalData_ctor

// @f4 0x1404c4910
namespace ns_DecalData_dtor {
// Does nothing (an empty override or callback).
void DecalData_dtor()
{
}
}   // namespace ns_DecalData_dtor

// @f4 0x1404c4920
namespace ns_DecalData_Copy {
void DecalData_Copy(uint64_t self, uint64_t apCopy)
{
    if (!(apCopy == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apCopy);
        *reinterpret_cast<uint64_t*>(self) = value1;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(apCopy + 0x8);
        *reinterpret_cast<uint64_t*>(self + 0x8) = value3;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(apCopy + 0x10);
        *reinterpret_cast<uint64_t*>(self + 0x10) = value5;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(apCopy + 0x18);
        *reinterpret_cast<uint64_t*>(self + 0x18) = value7;
        const uint32_t value9 = *reinterpret_cast<const uint32_t*>(apCopy + 0x20);
        *reinterpret_cast<uint32_t*>(self + 0x20) = value9;
    }
}
}   // namespace ns_DecalData_Copy

// @f4 0x1404c4960
namespace ns_DecalData_Load {
class DecalData;
class TESFile;
bool TESFile_GetChunkData_uint(TESFile* file, void* destination, uint32_t maxSize);

// src: BGSImpactData and BGSTextureSet load their DecalData from a 36-byte chunk.
bool LoadDecalData(DecalData& decal, TESFile* file)
{
    const uint32_t decalDataSize = 36;
    return TESFile_GetChunkData_uint(file, &decal, decalDataSize);
}
}   // namespace ns_DecalData_Load

// @f4 0x1429d0be0
namespace ns_init_DecalData_DefaultDecalData {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_DecalData_DefaultDecalData();

void init_DecalData_DefaultDecalData()
{
    atexit_atonexit(atexit_DecalData_DefaultDecalData);
}
}   // namespace ns_init_DecalData_DefaultDecalData

// @f4 0x142b6c0f0
namespace ns_atexit_DecalData_DefaultDecalData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_DecalData_DefaultDecalData()
{
}
}   // namespace ns_atexit_DecalData_DefaultDecalData
