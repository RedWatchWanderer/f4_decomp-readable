#include "f4_common.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <new>
#include "types/TBO_InstanceData.h"
#include "types/BGSKeyword.h"
#include "types/ExtraDataList.h"
#include "BSExtraData.h"

class TESBoundObject : public TESForm
{
};


struct REFR_LOCK
{
	unsigned char cBaseLevel;
	TESForm* pKey;
	unsigned char cFlags;

	bool IsLocked() const { return (cFlags & 1) != 0; }
};

class ExtraLock
{
public:
	void* pVTable;
	BSExtraData* pNext;
	unsigned char ucType;
	REFR_LOCK* pLock;
};

REFR_LOCK* TESObjectREFR_GetLock(const TESObjectREFR* refr);
const ExtraLock* TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(const TESObjectREFR* refr);

struct RefCalculation;
TESObjectREFR*& BSTCachedCalculation_lambda_511d3e05_operator_call(RefCalculation* calc);

extern BGSKeyword* CompanionDisableMenuTradeDO_SC_pForm;

typedef bool (*HasKeywordFunc)(IKeywordFormBase* keywords, const BGSKeyword* keyword, const TBO_InstanceData* instance);
typedef bool (*IsDeadFunc)(const Actor* actor, bool notEssential);

template <class T, class F>
struct CachedCalculation
{
	T value;
	bool bHasValue;
	F func;

	CachedCalculation(const F& f) : bHasValue(false), func(f) {}

	__forceinline T& operator()()
	{
		if (!bHasValue)
		{
			T result = func();
			if (bHasValue)
				value = result;
			else
			{
				new (&value) T(result);
				bHasValue = true;
			}
		}
		return value;
	}
};

struct FormTypeCalculation
{
	int AlignedBuffer;
	bool hasValue;
	RefCalculation* Functor;

	int& operator()()
	{
		if (!hasValue)
		{
			int result = BSTCachedCalculation_lambda_511d3e05_operator_call(Functor)->data.pObjectReference->cFormType;
			if (hasValue)
				AlignedBuffer = result;
			else
			{
				new (&AlignedBuffer) int(result);
				hasValue = true;
			}
		}
		return AlignedBuffer;
	}
};

inline bool RefIsLocked(const TESObjectREFR* ref)
{
	const REFR_LOCK* lock = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(ref) ? TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(ref)->pLock : TESObjectREFR_GetLock(ref);
	return lock && lock->IsLocked();
}

inline bool HasKeyword(const Actor& actor, const BGSKeyword* keyword, const TBO_InstanceData* data)
{
	// the IKeywordFormBase base of TESObjectREFR sits at +0x50
	IKeywordFormBase* keywords = (IKeywordFormBase*)((char*)&actor + 0x50);
	return (*(HasKeywordFunc**)keywords)[1](keywords, keyword, data);
}

inline bool IsDead(const Actor& actor, bool notEssential)
{
	return (*(IsDeadFunc**)&actor)[0x600 / 8](&actor, notEssential);
}

inline Actor* AsActor(TESObjectREFR* ref)
{
	if (ref->cFormType == ACHR_ID)
		return static_cast<Actor*>(ref);
	return nullptr;
}

struct QuickContainerCanOpen
{
	FormTypeCalculation* etype;
	RefCalculation* sppickRef;

	bool HUDQuickContainerDataModel_lambda_7523a3a4_operator_call();
};

// src: PC_PDB_2019 0x140a955f0
bool QuickContainerCanOpen::HUDQuickContainerDataModel_lambda_7523a3a4_operator_call()
{
	bool bCanOpen = true;
	switch ((*etype)())
	{
	case 0x1f:
		bCanOpen = RefIsLocked(BSTCachedCalculation_lambda_511d3e05_operator_call(sppickRef)) == false;
		break;
	case 0x2d:
	{
		TESObjectREFR* ref = BSTCachedCalculation_lambda_511d3e05_operator_call(sppickRef);
		Actor* pactor = AsActor(ref);
		BGSKeyword* pdisableTradeKeyword = CompanionDisableMenuTradeDO_SC_pForm;
		auto hasKeywordFunc = [&]() -> bool
		{
			if (!pdisableTradeKeyword)
				return false;
			const TBO_InstanceData* data = pactor->spExtraList.pPtr->GetInstanceData();
			return HasKeyword(*pactor, pdisableTradeKeyword, data);
		};
		auto isAliveFunc = [&]() -> bool
		{
			return pactor && !IsDead(*pactor, true);
		};
		CachedCalculation<bool, decltype(hasKeywordFunc)> hasKeyword(hasKeywordFunc);
		CachedCalculation<bool, decltype(isAliveFunc)> isAlive(isAliveFunc);
		if (pactor)
			bCanOpen = !hasKeyword() && !isAlive();
		break;
	}
	case 0x37:
		bCanOpen = false;
		break;
	}
	return bCanOpen;
}
