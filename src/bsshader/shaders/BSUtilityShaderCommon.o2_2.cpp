// Functions of bsshader/shaders/BSUtilityShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include <string.h>
#include <float.h>

// @f4 0x1429035b0
namespace ns_CellVisualizer_containsCellRecursive {
// One node of a binary tree: each side is either a leaf value or the index of a child node.
struct TreeNode
{
    bool IsLeftLeaf() const { return ((uiFlags >> 31) & 1) != 0; }
    bool IsRightLeaf() const { return ((uiFlags >> 30) & 1) != 0; }

    uint32_t GetLeft() const { return uiChildren >> 16; }
    uint32_t GetRight() const { return uiChildren & 0xffff; }

    uint32_t uiFlags;
    uint32_t uiChildren;
};

struct TreeData
{
    uint64_t uiHeader[8];
    uint32_t uiNodeOffset;

    const TreeNode* GetNodes() const
    {
        return reinterpret_cast<const TreeNode*>(reinterpret_cast<const uint8_t*>(this) + uiNodeOffset);
    }
};

struct TreeOwner
{
    bool CellVisualizer_containsCellRecursive(int aiNode, uint32_t auiValue);

    uint64_t uiOwnerData[0xd1];
    TreeData* pTree;
};

// Returns whether the value is a leaf somewhere below the node.
bool TreeOwner::CellVisualizer_containsCellRecursive(int aiNode, uint32_t auiValue)
{
    TreeNode kNode = pTree->GetNodes()[aiNode];
    bool bFound = false;
    if (kNode.IsLeftLeaf())
    {
        if (kNode.GetLeft() == auiValue)
            bFound = true;
    }
    else if (CellVisualizer_containsCellRecursive(kNode.GetLeft(), auiValue))
    {
        bFound = true;
    }

    if (!bFound)
    {
        if (kNode.IsRightLeaf())
        {
            if (kNode.GetRight() == auiValue)
                bFound = true;
        }
        else if (CellVisualizer_containsCellRecursive(kNode.GetRight(), auiValue))
        {
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace ns_CellVisualizer_containsCellRecursive

// @f4 0x1429038b0
namespace ns_MultiPointTraverse_filterPoints {
struct Point
{
    float x;
    float y;
    float z;
};

struct Container
{
    Point* points;
};

struct BoundsRecord
{
    float minX;
    float minY;
    float minZ;
    uint8_t pad0c[4];
    float maxX;
    float maxY;
    float maxZ;
    uint8_t pad1c[8];
    uint32_t mask;
};

struct Data
{
    uint8_t pad00[0x30];
    int32_t currentIndex;
    BoundsRecord records[1];
};

struct Holder
{
    Data* data;
};

bool MultiPointTraverse_filterPoints(Container* container, Holder* holder, uint32_t mask)
{
    Data* data = holder->data;
    uint32_t result = 0;

    int32_t recordIndex = data->currentIndex;
    int64_t recordOffset = (int64_t)recordIndex + (int64_t)recordIndex * 4;
    float minX = *(float*)((uint8_t*)data + recordOffset * 8 + 0x34);
    float minY = *(float*)((uint8_t*)data + recordOffset * 8 + 0x38);
    float minZ = *(float*)((uint8_t*)data + recordOffset * 8 + 0x3c);
    float maxX = *(float*)((uint8_t*)data + recordOffset * 8 + 0x44);
    float maxY = *(float*)((uint8_t*)data + recordOffset * 8 + 0x48);
    float maxZ = *(float*)((uint8_t*)data + recordOffset * 8 + 0x4c);

    int32_t index = 0;
    while (mask != 0)
    {
        if (index >= 32)
            break;

        unsigned long bit;
        _BitScanForward(&bit, mask);
        index += (int32_t)bit;

        int64_t pointIndex = (int64_t)index;
        int64_t pointOffset = pointIndex + pointIndex * 2;
        Point* point = (Point*)((uint8_t*)container->points + pointOffset * 4);

        if (point->x >= minX && maxX >= point->x &&
            point->y >= minY && maxY >= point->y &&
            point->z >= minZ && maxZ >= point->z)
        {
            result |= 1u << index;
        }

        ++index;
        mask >>= bit + 1;
    }

    if (result == 0)
        return false;

    int32_t writeIndex = data->currentIndex;
    int64_t writeOffset = (int64_t)writeIndex + (int64_t)writeIndex * 4;
    *(uint32_t*)((uint8_t*)data + writeOffset * 8 + 0x58) = result;
    return true;
}
}   // namespace ns_MultiPointTraverse_filterPoints

// @f4 0x142905810
namespace ns_TestBit {
// True when bit index is set in the bit array.
bool TestBit_2(const uint32_t* bits, int32_t index)
{
    return (bits[index >> 5] & (1 << (index & 0x1F))) != 0;
}
}   // namespace ns_TestBit

// @f4 0x142907020
namespace ns_Umbra_QueryContext_isGateOpen_caller {
struct Entry
{
    uint64_t field0;
    uint32_t field8;
    volatile uint32_t offset;
};

struct IndexedTable
{
    uint64_t field0;
    Entry* entries;
    uint64_t field10;
    uint8_t* volatile data;
};

struct Flags
{
    uint32_t value;
    uint16_t field4;
    uint16_t field6;
};

struct DataTable
{
    uint64_t field0;
    uint8_t* values;
    uint64_t field10;
    int32_t field18;
    int32_t field1c;
    int32_t field20;
    int32_t field24;
    int32_t stride;
};

unsigned char Umbra_QueryContext_isGateOpen(void*, void*, void*);

bool Umbra_QueryContext_isGateOpen_caller(void* a, IndexedTable* b, uint32_t* c, Flags* d, bool e, DataTable* f, const uint32_t* g, bool h)
{
    uint32_t flags = d->value;
    uint32_t index = flags & 0x3ffffff;

    if (!e)
    {
        Entry* entry = b->entries;
        if (entry != 0)
        {
            uint8_t* base = b->data;
            uint32_t offset = entry->offset;
            int64_t signedIndex = (int32_t)index;
            base += offset;
            index = *(uint32_t*)(base + signedIndex * 4);
        }
    }

    if ((((uint8_t)(flags >> 27) & 1)) != 0)
    {
        if (Umbra_QueryContext_isGateOpen(a, b, d) == 0)
            return false;
    }

    *c = index;
    uint32_t second = d->field6;
    c[1] = second;
    int64_t scaled = (int64_t)f->stride * (int64_t)(int32_t)index;
    int32_t total = *(int32_t*)(f->values + scaled) + (int32_t)second;
    c[2] = (uint32_t)total;

    if (h)
    {
        int64_t wordIndex = (int64_t)total >> 5;
        uint32_t bitIndex = (uint32_t)total & 0x1f;
        uint32_t word = g[wordIndex];
        return (word & (1u << bitIndex)) == 0;
    }

    return true;
}
}   // namespace ns_Umbra_QueryContext_isGateOpen_caller

// @f4 0x14290a030
namespace ns_ReadBitsPortalRay {
// The count bits starting at bit index of the word array (the field may span two words).
uint32_t ReadBitsPortalRay(const uint32_t* words, int index, uint32_t count)
{
    uint32_t word = index >> 5;
    uint32_t shift = index & 0x1F;
    return ((~((1 << (0x1F - shift)) - 1) & (words[word + 1] << (0x20 - shift))) | (words[word] >> shift)) & ((1 << count) - 1);
}
}   // namespace ns_ReadBitsPortalRay

// @f4 0x14290bc10
namespace ns_Umbra_QueryContext_getGateCost_caller {
extern float real_3f800000;

struct State90bc10
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t unk29;
    uint8_t unk2a;
    uint8_t unk2b;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t mode;
};

struct FlagData90bc10
{
    uint32_t flags;
};

float Umbra_QueryContext_getGateCost();

bool Umbra_QueryContext_getGateCost_caller(State90bc10* actor, const FlagData90bc10* data, float* accumulator, float* multiplier)
{
    if ((uint8_t)(data->flags >> 0x1b) & 1) {
        void* root = actor->unk00;
        if (*(void**)((uint8_t*)root + 0x20) != 0) {
            float value = Umbra_QueryContext_getGateCost();
            void* rootAgain = actor->unk00;
            if (*(uint8_t*)((uint8_t*)rootAgain + 0x28) == 0) {
                float one = real_3f800000;
                if (one > value) {
                    actor->mode = 3;
                    return false;
                }
                *multiplier *= value;
                value *= *accumulator;
            } else {
                float zero = 0.0f;
                if (zero > value) {
                    actor->mode = 3;
                    return false;
                }
                value += *accumulator;
            }
            *accumulator = value;
        }
    }
    return true;
}
}   // namespace ns_Umbra_QueryContext_getGateCost_caller

// @f4 0x1429187e0
namespace ns_ReadBitsLittleEndian {
// Reads count bits starting at bit position pos from a little-endian array of 32-bit words.
uint32_t ReadBitsLittleEndian(const uint32_t* words, int pos, uint32_t count)
{
    uint32_t index = pos >> 5;
    uint32_t shift = pos & 31;
    uint32_t low = words[index] >> shift;
    uint32_t high = words[index + 1] << (32 - shift);
    uint32_t highMask = ~((1u << (31 - shift)) - 1);
    return ((high & highMask) | low) & ((1u << count) - 1);
}
}   // namespace ns_ReadBitsLittleEndian
