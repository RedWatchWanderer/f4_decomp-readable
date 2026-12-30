// Functions of shared/regions/TESRegion in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14028b890
namespace ns_TESRegion_GetRegionMinX {
extern float real_7f7fffff;

float TESRegionPointList_GetMinX(void* object);

struct Node
{
    void* unknown000;
    Node* unknown008;
};

struct TESRegion
{
    uint8_t unknown000[0x28];
    Node* pPointLists;
};

float TESRegion_GetRegionMinX(TESRegion* container)
{
    float result = real_7f7fffff;
    Node* node = container->pPointLists;
    while (node && node->unknown000) {
        float value = TESRegionPointList_GetMinX(node->unknown000);
        if (value < result)
            result = value;
        node = node->unknown008;
    }
    return result;
}
}   // namespace ns_TESRegion_GetRegionMinX

// @f4 0x14028b950
namespace ns_TESRegion_GetRegionMinY {
extern float real_7f7fffff;

float TESRegionPointList_GetMinY(void* object);

struct Node
{
    void* unknown000;
    Node* unknown008;
};

struct TESRegion
{
    uint8_t unknown000[0x28];
    Node* pPointLists;
};

float TESRegion_GetRegionMinY(TESRegion* container)
{
    float result = real_7f7fffff;
    Node* node = container->pPointLists;
    while (node && node->unknown000) {
        float value = TESRegionPointList_GetMinY(node->unknown000);
        if (value < result)
            result = value;
        node = node->unknown008;
    }
    return result;
}
}   // namespace ns_TESRegion_GetRegionMinY
