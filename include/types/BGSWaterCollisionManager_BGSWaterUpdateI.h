// BGSWaterCollisionManager::BGSWaterUpdateI: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace BGSWaterCollisionManager {
class BGSWaterUpdateI
{
public:
    virtual ~BGSWaterUpdateI();
    virtual float GetWaterHeight() const;
    virtual void RefreshCameraInWater();
    virtual bool IsEnabled() const;
    virtual void Update(float);
    virtual void ResetAllWaterRefData() const;
    virtual bool GetIsSwimmable() const;
};
}   // namespace BGSWaterCollisionManager
