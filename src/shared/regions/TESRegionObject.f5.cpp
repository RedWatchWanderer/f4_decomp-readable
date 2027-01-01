// Functions of shared/regions/TESRegionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <math.h>
#include <new>
#include "types/TESRegionObjectBase.h"

// @f4 0x140294790  shared/regions/TESRegionObject.cpp:61
extern float flastXDim;  // flastXDim
extern float flastYDim;  // flastYDim
extern float fLastDiagonalDim;  // fLastDiagonalDim

class TESBoundObject : public TESForm {};


class TESRegionObject;

class TESRegionObjectList : public BSSimpleList<TESRegionObject*>
{
public:
    virtual ~TESRegionObjectList();
    TESRegionObjectList(bool);
    bool bOwnsTESRegionObjectMemory;  // meaning unknown
    uint32_t iCount;  // meaning unknown
};

class TESRegionObject : public TESRegionObjectBase
{
public:
    TESRegionObject(TESRegionObject* apParent, TESForm* apForm, short asRadius);
    void ConstrainData();

    TESForm* pForm;
    struct REGION_OBJECT_DATA
    {
        float fDensity;  // meaning unknown
        uint8_t cCluster;  // meaning unknown
        uint8_t cMinSlopeDegrees;  // meaning unknown
        uint8_t cMaxSlopeDegrees;  // meaning unknown
        uint8_t cObjectFlags;  // meaning unknown
        uint16_t sParentRadius;  // meaning unknown
        uint16_t sGenerateNearRadius;  // meaning unknown
        float fMinimumZ;  // meaning unknown
        float fMaximumZ;  // meaning unknown
        float fSinkBase;  // meaning unknown
        float fSinkVariance;  // meaning unknown
        float fScaleVariance;  // meaning unknown
        float fUnknown30;  // meaning unknown
        uint16_t sZAngleVariance;  // meaning unknown
        uint32_t dVertexColor;  // meaning unknown
    } Data;
    TESRegionObjectList* pChildren;
    TESRegionObject* pParent;
};

// src: PC_PDB_2019 0x140294790
TESRegionObject::TESRegionObject(TESRegionObject* apParent, TESForm* apForm, short asRadius)
    : pForm(apForm)
{
    Data.fDensity = 30.0f;
    Data.cCluster = 0;
    Data.cMinSlopeDegrees = 0;
    Data.cMaxSlopeDegrees = 90;
    Data.cObjectFlags = 0;
    Data.sParentRadius = 512;
    Data.fMinimumZ = 0.0f;
    Data.fMaximumZ = 200000.0f;
    Data.fSinkBase = 0.0f;
    Data.fSinkVariance = 0.0f;
    Data.fScaleVariance = 0.0f;
    Data.fUnknown30 = 0.0f;
    Data.sZAngleVariance = 0;
    Data.dVertexColor = 0xffffff;

    if (asRadius >= 0)
        Data.sGenerateNearRadius = static_cast<uint16_t>(asRadius);
    else
    {
        float diagonal;
        if (!apForm)
            diagonal = 0.0f;
        else if (!dynamic_cast<TESBoundObject*>(apForm))
            diagonal = 0.0f;
        else
        {
            float fXDim = 0.0f;
            float fYDim = 0.0f;
            if (fXDim != flastXDim || fYDim != flastYDim)
            {
                flastXDim = fXDim;
                flastYDim = fYDim;
                fLastDiagonalDim = sqrtf(fXDim * fXDim + fYDim * fYDim);
            }
            diagonal = fLastDiagonalDim;
        }
        Data.sGenerateNearRadius = static_cast<uint16_t>(diagonal * 0.5f);
    }

    void* memory = MemoryManager::Instance().Allocate(sizeof(TESRegionObjectList), 0, false);
    pChildren = memory ? new (memory) TESRegionObjectList(true) : nullptr;
    pParent = apParent;
    BSSimpleList<TESRegionObject*>* node = pChildren;

    if (apParent)
    {
        if (Data.cMinSlopeDegrees < apParent->Data.cMinSlopeDegrees)
            Data.cMinSlopeDegrees = apParent->Data.cMinSlopeDegrees;
        if (Data.cMaxSlopeDegrees > apParent->Data.cMaxSlopeDegrees)
            Data.cMaxSlopeDegrees = apParent->Data.cMaxSlopeDegrees;
    }
    for (; node && node->m_item; node = node->m_pkNext)
        node->m_item->ConstrainData();
}
