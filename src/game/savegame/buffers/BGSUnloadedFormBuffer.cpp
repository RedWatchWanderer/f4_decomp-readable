// Functions of game/savegame/buffers/BGSUnloadedFormBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x140d0b070
namespace ns_BGSUnloadedFormBuffer_GetOverhead {
uint64_t GetSizeTypeSize_SIZE_TYPE(uint32_t, uint64_t, uint64_t, uint64_t);

uint64_t BGSUnloadedFormBuffer_GetOverhead(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1);
    const uint64_t value3 = GetSizeTypeSize_SIZE_TYPE((static_cast<uint32_t>(value2) >> 6), arg2, arg3, arg4);
    return (static_cast<uint64_t>((static_cast<uint32_t>(value3) + static_cast<uint32_t>(value3))) + 9);
}
}   // namespace ns_BGSUnloadedFormBuffer_GetOverhead

// @f4 0x140d0b0b0
namespace ns_BGSUnloadedFormBuffer_QBufferOffset {
int BGSUnloadedFormBuffer_QBufferOffset()
{
    return -1;
}
}   // namespace ns_BGSUnloadedFormBuffer_QBufferOffset

// @f4 0x140d0b0c0
namespace ns_BGSSaveFormBuffer_GetFormType {
struct Object;

struct Object
{
    uint8_t pad0[0x1f];
    unsigned char m8; // +0x8
};

void BGSSaveLoadFormInfo_GetFormType(void*);

void BGSSaveFormBuffer_GetFormType(Object* apArg1)
{
    BGSSaveLoadFormInfo_GetFormType(&apArg1->m8);
}
}   // namespace ns_BGSSaveFormBuffer_GetFormType

// @f4 0x140d0b0d0
namespace ns_BGSUnloadedFormBuffer_GetSizeType {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSUnloadedFormBuffer_GetSizeType(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t value2 = *reinterpret_cast<uint8_t*>(value1);
    uint32_t value3 = value2 >> 6;
    return value3;
}
}   // namespace ns_BGSUnloadedFormBuffer_GetSizeType

// @f4 0x140d0b0e0
namespace ns_BGSLoadGameBuffer_QBufferPtr {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSLoadGameBuffer_QBufferPtr(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BGSLoadGameBuffer_QBufferPtr

// @f4 0x140d0b0f0
namespace ns_BGSSaveLoadScrapBuffer_QBufferPtr {
__int64 BGSSaveLoadScrapBuffer_QBufferPtr(const __int64* value)
{
    return *value;
}
}   // namespace ns_BGSSaveLoadScrapBuffer_QBufferPtr
