// Functions of shared/ai/PackageDataFollow in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140723660
namespace ns_TESFollowPackageData_Compare {
// src: PC_PDB_2019 0x140723660

extern unsigned char TESFollowPackageData_RTTI_Type_Descriptor[];
extern unsigned char TESPackageData_RTTI_Type_Descriptor[];
extern "C" bool PackageLocation_Compare(void* apA, void* apB);

class PackageLocation;

class TESPackageData
{
public:
	virtual ~TESPackageData();
};

class TESFollowPackageData : public TESPackageData
{
public:
	virtual bool Compare(TESPackageData* apCompare);

	PackageLocation* pStartLocation;	// 0x08
	float fTriggerRadius;				// 0x10
};

bool TESFollowPackageData::Compare(TESPackageData* apCompare)
{
	TESFollowPackageData* pCompare = (TESFollowPackageData*)__RTDynamicCast(apCompare, 0, TESPackageData_RTTI_Type_Descriptor, TESFollowPackageData_RTTI_Type_Descriptor, 0);
	if (!pCompare)
		return true;
	if (fTriggerRadius != pCompare->fTriggerRadius)
		return true;
	if (pStartLocation)
	{
		if (PackageLocation_Compare(pStartLocation, pCompare->pStartLocation))
			return true;
	}
	else
	{
		if (pCompare->pStartLocation != 0)
			return true;
	}
	return false;
}
}   // namespace ns_TESFollowPackageData_Compare
