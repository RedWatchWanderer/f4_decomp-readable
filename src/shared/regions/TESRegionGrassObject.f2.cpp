// Functions of shared/regions/TESRegionGrassObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <math.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include "shared/TESDataHandler.h"
#include "types/TESObjectLAND.h"
#include "types/TESLandTexture.h"
#include "types/TESObjectCELL.h"
#include "enums/REGION_DATA_ID.h"

// @f4 0x140290fa0  shared/regions/TESRegionGrassObject.cpp:132
class TESWorldSpace;
class TESRegionPoint {
public:
    struct { float x, y; } Point;
    TESRegionPoint();
};
class TESGrass {
public:
    struct Virtuals {
        void* formMethods[103];
        unsigned char (*GetDensity)(const TESGrass*);
        void* grassProperties[5];
        float (*GetMinSlope)(const TESGrass*);
        float (*GetMaxSlope)(const TESGrass*);
        unsigned short (*GetDistanceFromWaterLevel)(const TESGrass*);
        void* setWaterDistance;
        int (*GetUnderwaterState)(const TESGrass*);
    }* vtable;
};
class TESRegionGrassObject {
public:
    virtual ~TESRegionGrassObject();
    virtual int GetID() const;
    virtual void SetParentTexture(TESLandTexture*);
    virtual TESLandTexture* GetParentTexture() const;
    virtual void unresolved_vfunc_4();
    virtual TESRegionGrassObject* Copy(TESRegionGrassObject*) const;
    virtual float GetGenerateChance(const NiPoint3&, TESWorldSpace*, bool);
    TESGrass* pObject;
    TESLandTexture* pParent;
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern TESObjectCELL* TESDataHandler_GetCellFromWorldCoord(TESDataHandler*,float,float,TESWorldSpace*,bool);
extern TESObjectLAND* TESObjectCELL_GetLand(TESObjectCELL*);
extern TESLandTexture* TESObjectLAND_GetMainTexture_NiPoint3(TESObjectLAND*,const NiPoint3&);
extern float TESObjectCELL_GetExteriorWaterHeight(TESObjectCELL*);
extern bool TESObjectLAND_GetLandHeight_NiPoint3(TESObjectLAND*,const NiPoint3&,float&);
extern bool TESObjectLAND_GetLandNormal_TESLand(TESObjectLAND*,const NiPoint3&,NiPoint3&,NiPoint3&);
extern float TESRegionObject_ConvertNormalToAngle(const NiPoint3& normal);
extern float TESObjectCELL_GetScaleBasedOnLocation(TESObjectCELL*,TESRegionPoint*,int,TESRegionGrassObject*);

// src: PC_PDB_2019 0x140290fa0
float TESRegionGrassObject::GetGenerateChance(const NiPoint3& arWorldLoc, TESWorldSpace* apWorldSpace, bool abRegionTest)
{
    TESRegionPoint locAsPt;
    TESGrass* pgrass = pObject;
    if (!pgrass)
        return 0.0f;
    TESObjectCELL* pcell = TESDataHandler_GetCellFromWorldCoord(BSTSingletonSDMBase_pinstanceS_TESDataHandler, arWorldLoc.x, arWorldLoc.y, apWorldSpace, false);
    if (!pcell || (pcell->sCellFlags & 1))
        return 0.0f;
    float fchance = pgrass->vtable->GetDensity(pgrass) * 0.01f;
    locAsPt.Point.x = arWorldLoc.x;
    locAsPt.Point.y = arWorldLoc.y;
    if (GetParentTexture()) {
        TESLandTexture* ptexTest = TESObjectLAND_GetMainTexture_NiPoint3(TESObjectCELL_GetLand(pcell), arWorldLoc);
        if (!ptexTest)
            return 0.0f;
        unsigned textureID = ptexTest->iFormID;
        if (textureID != GetParentTexture()->iFormID)
            return 0.0f;
    }
    float distance = static_cast<float>(pObject->vtable->GetDistanceFromWaterLevel(pObject));
    float fwaterheight = TESObjectCELL_GetExteriorWaterHeight(pcell);
    float flandheight;
    TESObjectLAND_GetLandHeight_NiPoint3(TESObjectCELL_GetLand(pcell), arWorldLoc, flandheight);
    switch (pObject->vtable->GetUnderwaterState(pObject)) {
    case 0:
        if (flandheight < fwaterheight + distance) return 0.0f;
        break;
    case 1:
        if (flandheight < fwaterheight || flandheight > fwaterheight + distance) return 0.0f;
        break;
    case 2:
        if (flandheight > fwaterheight - distance) return 0.0f;
        break;
    case 3:
        if (flandheight > fwaterheight || flandheight < fwaterheight - distance) return 0.0f;
        break;
    case 4:
        if (fabsf(fwaterheight - flandheight) < distance) return 0.0f;
        break;
    case 5:
        if (fabsf(fwaterheight - flandheight) > distance) return 0.0f;
        break;
    case 6:
        if (flandheight > fwaterheight + distance) return 0.0f;
        break;
    case 7:
        if (flandheight < fwaterheight - distance) return 0.0f;
        break;
    default: return 0.0f;
    }
    NiPoint3 normal, facenormal;
    if (TESObjectLAND_GetLandNormal_TESLand(TESObjectCELL_GetLand(pcell), arWorldLoc, normal, facenormal)) {
        NiPoint3 slope;
        slope.x = normal.x;
        slope.y = normal.y;
        slope.z = normal.z;
        float fangle = TESRegionObject_ConvertNormalToAngle(slope);
        if (fangle > pObject->vtable->GetMaxSlope(pObject) || fangle < pObject->vtable->GetMinSlope(pObject))
            return 0.0f;
    }
    if (abRegionTest)
        fchance *= TESObjectCELL_GetScaleBasedOnLocation(pcell, &locAsPt, REGION_DATA_GRASS_ID, this);
    return fchance;
}
