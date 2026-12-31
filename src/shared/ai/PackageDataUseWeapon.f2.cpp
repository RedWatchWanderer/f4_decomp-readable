// Functions of shared/ai/PackageDataUseWeapon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "shared/TESPackageData.h"
#include "shared/TESObjectWEAP.h"
#include "types/PackageTarget.h"
#include "types/PackageLocation.h"
#include "types/TESUseWeaponPackageData.h"

// @f4 0x140724420  shared/ai/PackageDataUseWeapon.cpp:167
// src: PC_PDB_2019 0x140724420
// TESUseWeaponPackageData::Compare - true when the two use-weapon package
// data sets differ.





bool TESUseWeaponPackageData::Compare(TESPackageData* apCompare)
{
	TESUseWeaponPackageData* pcomp = dynamic_cast<TESUseWeaponPackageData*>(apCompare);
	if (!pcomp)
		return true;
	if (pWeapon != pcomp->pWeapon)
		return true;
	if (pAttackTarget)
	{
		if (pAttackTarget->Compare(pcomp->pAttackTarget))
			return true;
	}
	else if (pcomp->pAttackTarget)
	{
		return true;
	}
	if (pTargetLocation)
	{
		if (pTargetLocation->Compare(pcomp->pTargetLocation))
			return true;
	}
	else if (pcomp->pTargetLocation)
	{
		return true;
	}
	if (bAlwaysHit != pcomp->bAlwaysHit)
		return true;
	if (bDoNoDamage != pcomp->bDoNoDamage)
		return true;
	if (bCrouch != pcomp->bCrouch)
		return true;
	if (bHoldFire != pcomp->bHoldFire)
		return true;
	if (bVolleyFire != pcomp->bVolleyFire)
		return true;
	if (bRepeatFire != pcomp->bRepeatFire)
		return true;
	if (sBurstCount != pcomp->sBurstCount)
		return true;
	if (sVolleyShotsMin != pcomp->sVolleyShotsMin)
		return true;
	if (sVolleyShotsMax != pcomp->sVolleyShotsMax)
		return true;
	if (fabsf(fVolleyWaitMin - pcomp->fVolleyWaitMin) > 0.01)
		return true;
	if (fabsf(fVolleyWaitMax - pcomp->fVolleyWaitMax) > 0.01)
		return true;
	else
		return false;
}
