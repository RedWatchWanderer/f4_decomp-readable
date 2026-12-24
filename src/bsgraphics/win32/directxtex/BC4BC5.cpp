// Functions of bsgraphics/win32/directxtex/BC4BC5 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <float.h>

// @f4 0x141d5a7b0
namespace ns_DirectX_FindEndPointsBC5U {
// DirectX_FindEndPointsBC5U: applies the same operation to two targets, each with its own pair of
// arguments.

void* DirectX_FindEndPointsBC4U(void* a_target, void* a_first, void* a_second);

void* DirectX_FindEndPointsBC5U(void* a_targetA, void* a_targetB, void* a_firstA, void* a_secondA, void* a_firstB,
                    void* a_secondB)
{
    DirectX_FindEndPointsBC4U(a_targetA, a_firstA, a_secondA);
    return DirectX_FindEndPointsBC4U(a_targetB, a_firstB, a_secondB);
}
}   // namespace ns_DirectX_FindEndPointsBC5U

// @f4 0x141d5a7f0
namespace ns_DirectX_FindEndPointsBC5S {
void DirectX_FindEndPointsBC4S(unsigned __int64, unsigned __int64, unsigned __int64);

void DirectX_FindEndPointsBC5S(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	DirectX_FindEndPointsBC4S(auiArg0, auiArg2, auiArg3);
	DirectX_FindEndPointsBC4S(auiArg1, auiArg4, auiArg5);
}
}   // namespace ns_DirectX_FindEndPointsBC5S

// @f4 0x141d5b3b0
namespace ns_DirectX_BC4_UNORM_DecodeFromIndex {
// src: PC_PDB_2019 0x141d5b3b0

namespace DirectX
{
    class BC4_UNORM
    {
    public:
        float DecodeFromIndex(unsigned long long index) const;

        unsigned char m_data[8];
    };
}

float DirectX::BC4_UNORM::DecodeFromIndex(unsigned long long index) const
{
    if (index == 0)
        return static_cast<float>(m_data[0]) * (1.0f / 255.0f);

    if (index == 1)
        return static_cast<float>(m_data[1]) * (1.0f / 255.0f);

    float const value0 = static_cast<float>(m_data[0]) * (1.0f / 255.0f);
    float const value1 = static_cast<float>(m_data[1]) * (1.0f / 255.0f);

    if (m_data[0] > m_data[1])
    {
        unsigned long long const step = index - 1;
        return (static_cast<float>(7 - step) * value0 + static_cast<float>(step) * value1) * (1.0f / 7.0f);
    }

    if (index == 6)
        return 0.0f;

    if (index == 7)
        return 1.0f;

    unsigned long long const step = index - 1;
    return (static_cast<float>(5 - step) * value0 + static_cast<float>(step) * value1) * (1.0f / 5.0f);
}
}   // namespace ns_DirectX_BC4_UNORM_DecodeFromIndex

// @f4 0x141d5b4c0
namespace ns_DirectX_BC4_SNORM_GetIndex {
uint32_t DirectX_BC4_SNORM_GetIndex(uint64_t* bits, uint8_t index)
{
    uint8_t scaled = (uint8_t)(index * 3);
    uint8_t shift = (uint8_t)(scaled + 0x10);
    return (uint32_t)(*bits >> shift) & 7;
}
}   // namespace ns_DirectX_BC4_SNORM_GetIndex

// @f4 0x141d5b4e0
namespace ns_DirectX_BC4_UNORM_GetIndex {
uint32_t DirectX_BC4_UNORM_GetIndex(uint64_t* bits, uint8_t index)
{
    uint8_t doubled = (uint8_t)(index + index);
    index = (uint8_t)(index + doubled);
    uint32_t shift = (uint8_t)(index + 16);
    return (uint32_t)((*bits >> shift) & 7);
}
}   // namespace ns_DirectX_BC4_UNORM_GetIndex

// @f4 0x141d5b500
namespace ns_DirectX_BC4_SNORM_R {
class BitPacked;

uint32_t DirectX_BC4_SNORM_DecodeFromIndex(BitPacked* self, uint32_t bits);

class BitPacked {
public:
    uint64_t words;

    uint32_t ExtractField(uint8_t value);
};

uint32_t BitPacked::ExtractField(uint8_t value)
{
    uint8_t doubled = value + value;
    uint8_t shift = value + doubled + 0x10;
    uint32_t bits = (uint32_t)((words >> shift) & 7);
    return DirectX_BC4_SNORM_DecodeFromIndex(this, bits);
}
}   // namespace ns_DirectX_BC4_SNORM_R

// @f4 0x141d5b520
namespace ns_DirectX_BC4_UNORM_R {
void DirectX_BC4_UNORM_DecodeFromIndex(void *object, uint32_t value);

void DirectX_BC4_UNORM_R(void *object, unsigned char index) {
  unsigned char doubled = index + index;
  index += doubled;
  unsigned char shift = index + 0x10;
  uint64_t bits = *static_cast<uint64_t *>(object);
  DirectX_BC4_UNORM_DecodeFromIndex(object, static_cast<uint32_t>((bits >> shift) & 7));
}
}   // namespace ns_DirectX_BC4_UNORM_R

// @f4 0x141d5b540
namespace ns_DirectX_BC4_SNORM_SetIndex {
void DirectX_BC4_SNORM_SetIndex(uint64_t* value, uint64_t bitOffset, uint64_t bits)
{
    uint64_t mask = ~(7ULL << (bitOffset * 3 + 16));
    *value = (*value & mask) | (bits << (bitOffset * 3 + 16));
}
}   // namespace ns_DirectX_BC4_SNORM_SetIndex

// @f4 0x141d5b570
namespace ns_DirectX_BC4_UNORM_SetIndex {
void DirectX_BC4_UNORM_SetIndex(uint64_t* value, uint64_t bitOffset, uint64_t bits)
{
    uint64_t mask = ~(7ULL << (bitOffset * 3 + 16));
    *value = (*value & mask) | (bits << (bitOffset * 3 + 16));
}
}   // namespace ns_DirectX_BC4_UNORM_SetIndex
