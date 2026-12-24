// Functions of Umbra/MemoryAccess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1428a2d60
namespace ns_Umbra_MemoryAccess_readElem_Umbra_AlignedPtr_Umbra_ImpTile {
void Umbra_MemoryAccess_readElem_Umbra_AlignedPtr_Umbra_ImpTile(unsigned __int64* destination, const unsigned __int64* source)
{
    *destination = *source;
}
}   // namespace ns_Umbra_MemoryAccess_readElem_Umbra_AlignedPtr_Umbra_ImpTile

// @f4 0x1428a2d70
namespace ns_Umbra_MemoryAccess_readElem_Umbra_LeafTileMatchData {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4And8To8AndCToC(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    dest[3] = src[3];
}
}   // namespace ns_Umbra_MemoryAccess_readElem_Umbra_LeafTileMatchData

// @f4 0x1428a2d90
namespace ns_Umbra_MemoryAccess_readElem_Umbra_ObjectBounds {
struct Record {
    uint32_t values[6];
};

// Copies a 24-byte record.
void Umbra_MemoryAccess_readElem_Umbra_ObjectBounds(Record* to, const Record* from)
{
    *to = *from;
}
}   // namespace ns_Umbra_MemoryAccess_readElem_Umbra_ObjectBounds

// @f4 0x1428a2dc0
namespace ns_Umbra_MemoryAccess_readElem_Umbra_SerializedTreeData {
struct Value
{
    uint32_t elements[5];
};

void Umbra_MemoryAccess_readElem_Umbra_SerializedTreeData(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace ns_Umbra_MemoryAccess_readElem_Umbra_SerializedTreeData

// @f4 0x1428a2de0
namespace ns_Umbra_MemoryAccess_readElem_Umbra_ClusterNode {
struct Value
{
    uint32_t elements[5];
};

void Umbra_MemoryAccess_readElem_Umbra_ClusterNode(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace ns_Umbra_MemoryAccess_readElem_Umbra_ClusterNode

// @f4 0x1428a2e00
namespace ns_Umbra_MemoryAccess_readElem_Umbra_DataPtr {
void Umbra_MemoryAccess_readElem_Umbra_DataPtr(uint32_t *destination, const uint32_t *source)
{
    *destination = *source;
}
}   // namespace ns_Umbra_MemoryAccess_readElem_Umbra_DataPtr

// @f4 0x142905800
namespace ns_Umbra_MemoryAccess_tagHead {
// mov eax, 1. // src: reasoned name

int Umbra_MemoryAccess_tagHead(void)
{
    return 1;
}
}   // namespace ns_Umbra_MemoryAccess_tagHead
