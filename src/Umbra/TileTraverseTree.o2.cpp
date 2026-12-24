// Functions of Umbra/TileTraverseTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1429122c0
namespace ns_Umbra_TileTraverseTree_expandNode {
struct StringTable
{
    uint8_t unk00[0x50];
    uint16_t* data;
    int32_t unk58;
    int32_t length;
};

int32_t Umbra_TileTraverseTree_expandNode(StringTable* table, int32_t index)
{
    uint16_t* data = table->data;
    int32_t first = table->length++;
    data[first] = 0;

    data = table->data;
    int32_t second = table->length++;
    data[second] = 0;

    data = table->data;
    data[index] = (uint16_t)((uint16_t)first | 0x8000);
    return first;
}
}   // namespace ns_Umbra_TileTraverseTree_expandNode
