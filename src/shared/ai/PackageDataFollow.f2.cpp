// Functions of shared/ai/PackageDataFollow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/TESPackageData.h"
#include "types/PackageLocation.h"
#include "types/TESFollowPackageData.h"

// @f4 0x140723660  shared/ai/PackageDataFollow.cpp:76
// src: PC_PDB_2019 0x140723660

extern unsigned char TESFollowPackageData_RTTI_Type_Descriptor[];
extern unsigned char TESPackageData_RTTI_Type_Descriptor[];
extern "C" bool PackageLocation_Compare(void* apA, void* apB);



bool TESFollowPackageData::Compare(TESPackageData* apCompare)
{
	TESFollowPackageData* pcomp = (TESFollowPackageData*)__RTDynamicCast(apCompare, 0, TESPackageData_RTTI_Type_Descriptor, TESFollowPackageData_RTTI_Type_Descriptor, 0);
	if (!pcomp)
		return true;
	if (fTriggerRadius != pcomp->fTriggerRadius)
		return true;
	if (pStartLocation)
	{
		if (PackageLocation_Compare(pStartLocation, pcomp->pStartLocation))
			return true;
	}
	else
	{
		if (pcomp->pStartLocation != 0)
			return true;
	}
	return false;
}
