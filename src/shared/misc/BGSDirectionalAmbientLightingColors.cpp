// Functions of shared/misc/BGSDirectionalAmbientLightingColors in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"

// @f4 0x14018b4c0
namespace ns_BGSDirectionalAmbientLightingColors_ctor {
uint64_t * BGSDirectionalAmbientLightingColors_ctor(uint64_t *argument1)

{

  *argument1 = 0xffffff00ffffff;

  argument1[1] = 0xffffff00ffffff;

  argument1[2] = 0xffffff00ffffff;

  *(uint32_t *)(argument1 + 3) = 0;

  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x3f800000;

  return argument1;

}
}   // namespace ns_BGSDirectionalAmbientLightingColors_ctor

// @f4 0x14018b4f0
namespace ns_BGSDirectionalAmbientLightingColors_Load {
void TESFile_GetChunkData_void_u_int(void*, void*, int);

void BGSDirectionalAmbientLightingColors_Load(void* apArg1, void* apArg2)
{
    TESFile_GetChunkData_void_u_int(apArg2, apArg1, 0x20);
}
}   // namespace ns_BGSDirectionalAmbientLightingColors_Load

// @f4 0x14018b510
namespace ns_BGSDirectionalAmbientLightingColors_Copy {
struct Record
{
    void* first;        // 0x00
    void* second;       // 0x08
    void* third;        // 0x10
    uint32_t value;     // 0x18
};

// Copies the record.
void BGSDirectionalAmbientLightingColors_Copy(Record* destination, const Record* source)
{
    destination->first = source->first;
    destination->second = source->second;
    destination->third = source->third;
    destination->value = source->value;
}
}   // namespace ns_BGSDirectionalAmbientLightingColors_Copy

// @f4 0x14018b540
namespace ns_BGSDirectionalAmbientLightingColors_Compare {
extern "C" {
    int32_t memcmp_2(const void* param1, const void* param2, size_t param3);
}

bool BGSDirectionalAmbientLightingColors_Compare(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x20;
    int32_t result = memcmp_2(param_rdi, param_rsi, compare_size);

    return (result != 0);
}
}   // namespace ns_BGSDirectionalAmbientLightingColors_Compare
