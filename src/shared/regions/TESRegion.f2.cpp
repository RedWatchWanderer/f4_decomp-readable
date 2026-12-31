// Functions of shared/regions/TESRegion in the original source (src: PDB 1.10.155).
#include <float.h>
#include "f4_common.h"

// @f4 0x14028b890  shared/regions/TESRegion.cpp:317
namespace ns_TESRegion_GetRegionMinX {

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
    float GetRegionMinX();
};

float TESRegion::GetRegionMinX()
{
    float fxMin = FLT_MAX;
    Node* pcurrent = pPointLists;
    while (pcurrent && pcurrent->unknown000) {
        float ftemp = TESRegionPointList_GetMinX(pcurrent->unknown000);
        if (ftemp < fxMin)
            fxMin = ftemp;
        pcurrent = pcurrent->unknown008;
    }
    return fxMin;
}
}   // namespace ns_TESRegion_GetRegionMinX

// @f4 0x14028b950  shared/regions/TESRegion.cpp:357
namespace ns_TESRegion_GetRegionMinY {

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
    float GetRegionMinY();
};

float TESRegion::GetRegionMinY()
{
    float fyMin = FLT_MAX;
    Node* pcurrent = pPointLists;
    while (pcurrent && pcurrent->unknown000) {
        float ftemp = TESRegionPointList_GetMinY(pcurrent->unknown000);
        if (ftemp < fyMin)
            fyMin = ftemp;
        pcurrent = pcurrent->unknown008;
    }
    return fyMin;
}
}   // namespace ns_TESRegion_GetRegionMinY
