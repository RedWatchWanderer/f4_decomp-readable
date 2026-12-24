// Functions of shared/regions/TESRegionDataMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x14028e8a0
namespace ns_TESRegionDataMap_BlendInto {
class TESRegionData { public:
    virtual ~TESRegionData(); virtual void Copy(); virtual void Clear(); virtual int GetType() const;
    bool bOverride,bIgnore; unsigned char cPriority;
    bool SetPriority(unsigned char);
};
class BSFixedStringCS { const char* data; public: BSFixedStringCS& operator=(const BSFixedStringCS&); };
class TESRegionDataMap : public TESRegionData {
    BSFixedStringCS MapName;
public: virtual void BlendInto(const TESRegionData*,unsigned);
};
extern float real_3ba3d70a;
// src: PC_PDB_2019 0x14028e8a0
void TESRegionDataMap::BlendInto(const TESRegionData* data,unsigned totalBlending) {
    if (!data || data->GetType()!=4 || !totalBlending || data->bIgnore) return;
    const TESRegionDataMap& src=*static_cast<const TESRegionDataMap*>(data);
    if(bIgnore) { bOverride=src.bOverride; SetPriority(src.cPriority); MapName=src.MapName; return; }
    if(bOverride) {
        if(src.bOverride && src.cPriority>cPriority) { bOverride=src.bOverride; SetPriority(src.cPriority); MapName=src.MapName; }
        return;
    }
    if(src.bOverride) { bOverride=src.bOverride; SetPriority(src.cPriority); MapName=src.MapName; return; }
    if(src.cPriority>cPriority) MapName=src.MapName;
    int a=cPriority, b=src.cPriority;
    float weight=float((100-a)*b)+float(a*a)+float((100-b)*a+b*b);
    SetPriority(static_cast<unsigned char>(floorf(weight*real_3ba3d70a)));
}
}   // namespace ns_TESRegionDataMap_BlendInto
