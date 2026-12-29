// Functions of shared/tesforms/character/BGSPerk in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"

// @f4 0x140570ef0
namespace ns_BGSPerk_IsPerkAttainable {
// src: PC_PDB_2019 0x140570ef0
// Walks perk conditions; for sex (0x46) runs GetIsSexConditionFunction and keeps the 1.0 result.


class TESQuest;
class BGSStoryEvent;
class Actor;
class BGSPackageDataList;
struct ConditionCheckParams {
	ConditionCheckParams(TESObjectREFR* apActionRef);

	TESObjectREFR* pActionRef;
	TESObjectREFR* pTargetRef;
	const TESQuest* pScopeQuest;
	const BGSStoryEvent* pScopeEvent;
	Actor* pScopeActor;
	const BGSPackageDataList* pRunningPackageData;
	void* pObjectTemplateItem;
	const void* pExtraForms[5];
	unsigned int uiExtraFormCount;
	bool bOutDispFailure;
};

class Script {
public:
	static bool GetIsSexConditionFunction(
		ConditionCheckParams& akParams,
		void* apValue1,
		void* apValue2,
		float& afReturnVal);
};

// Q5: private types the shared headers lack; offsets from the PDB and target shape.
struct TESConditionItem {
	TESConditionItem* pNext;  // +0x00
	uint8_t _pad0[0x10];
	unsigned short usFunctionCode;  // +0x18
	uint8_t _pad1[0x6];
	void* pComparisonValue;  // +0x20
};

class BGSPerk {
public:
	bool IsPerkAttainable(TESObjectREFR* apActionRef) const;

private:
	uint8_t _pad0[0x60];
	TESConditionItem* pPerkConditions;  // +0x60 (TESCondition head)
};

bool BGSPerk::IsPerkAttainable(TESObjectREFR* apActionRef) const
{
	TESConditionItem* pcurrCondition = pPerkConditions;
	bool bresult = true;

	while (pcurrCondition) {
		if (pcurrCondition->usFunctionCode == 0x46) {
			float freturnVal = 0.0f;
			ConditionCheckParams kdata(apActionRef);
			Script::GetIsSexConditionFunction(
				kdata, pcurrCondition->pComparisonValue, 0, freturnVal);
			bresult = (freturnVal == 1.0f);
		}
		pcurrCondition = pcurrCondition->pNext;
	}

	return bresult;
}
}   // namespace ns_BGSPerk_IsPerkAttainable
