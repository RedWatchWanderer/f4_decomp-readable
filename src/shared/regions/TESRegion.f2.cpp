// Functions of shared/regions/TESRegion in the original source (src: PDB 1.10.155).
#include <float.h>
#include "f4_common.h"

// @f4 0x14028b890  shared/regions/TESRegion.cpp:317
namespace ns_TESRegion_GetRegionMinX {

float TESRegionPointList_GetMinX(void* object);

struct BSSimpleList_TESRegionPointList_ptr
{
    void* m_item;
    BSSimpleList_TESRegionPointList_ptr* m_pkNext;
};

struct TESRegion
{
    uint8_t unknown000[0x28];
    BSSimpleList_TESRegionPointList_ptr* pPointLists;
    float GetRegionMinX();
};

float TESRegion::GetRegionMinX()
{
    float fxMin = FLT_MAX;
    BSSimpleList_TESRegionPointList_ptr* pcurrent = pPointLists;
    while (pcurrent && pcurrent->m_item) {
        float ftemp = TESRegionPointList_GetMinX(pcurrent->m_item);
        if (ftemp < fxMin)
            fxMin = ftemp;
        pcurrent = pcurrent->m_pkNext;
    }
    return fxMin;
}
}   // namespace ns_TESRegion_GetRegionMinX

// @f4 0x14028b950  shared/regions/TESRegion.cpp:357
namespace ns_TESRegion_GetRegionMinY {

float TESRegionPointList_GetMinY(void* object);

struct BSSimpleList_TESRegionPointList_ptr
{
    void* m_item;
    BSSimpleList_TESRegionPointList_ptr* m_pkNext;
};

struct TESRegion
{
    uint8_t unknown000[0x28];
    BSSimpleList_TESRegionPointList_ptr* pPointLists;
    float GetRegionMinY();
};

float TESRegion::GetRegionMinY()
{
    float fyMin = FLT_MAX;
    BSSimpleList_TESRegionPointList_ptr* pcurrent = pPointLists;
    while (pcurrent && pcurrent->m_item) {
        float ftemp = TESRegionPointList_GetMinY(pcurrent->m_item);
        if (ftemp < fyMin)
            fyMin = ftemp;
        pcurrent = pcurrent->m_pkNext;
    }
    return fyMin;
}
}   // namespace ns_TESRegion_GetRegionMinY
