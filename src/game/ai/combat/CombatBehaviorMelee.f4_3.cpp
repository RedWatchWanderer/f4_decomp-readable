// Functions of game/ai/combat/CombatBehaviorMelee in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x1411649e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorContextMelee_ctor_CombatInventoryItem_CombatBehaviorContextMelee_ATTACK_TYPE {
#define BSTARRAY_SPECIAL_MEMBERS

class HandleManager;
class TESObjectWEAP;

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class TESForm
{
public:
	virtual ~TESForm();
	uint8_t pad08[0x1a - 0x8];
	uint8_t ucFormType;
	uint8_t pad1b[0x20 - 0x1b];
};

class TBO_InstanceData
{
public:
	virtual void Release(uint32_t auiFlags);   // slot 0, called when the count drops to zero
	uint32_t uiRefCount;
};

class BGSObjectInstance
{
public:
	BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
	BGSObjectInstance(const BGSObjectInstance& a);
	~BGSObjectInstance()
	{
		TBO_InstanceData* p = pInstanceData;
		if (p && !_InterlockedDecrement((long*)&p->uiRefCount))
			p->Release(1);
	}
	BGSObjectInstance& operator=(const BGSObjectInstance& a);

	TESForm* pObject;
	TBO_InstanceData* pInstanceData;
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
	BGSObjectInstanceT(const BGSObjectInstance& a) : BGSObjectInstance(a) {}
	BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apData) : BGSObjectInstance(apObject, apData) {}
};

class BGSEquipSlot;

class BGSEquipIndex
{
public:
	BGSEquipIndex() : uiIndex((uint32_t)-1) {}
	BGSEquipIndex& operator=(const BGSEquipIndex& a) { uiIndex = a.uiIndex; return *this; }
	uint32_t uiIndex;
};

class TESObjectREFR : public TESForm
{
public:
	BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};


enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_2 = 2
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	__forceinline NiPointer& operator=(T* apObject)
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	NiPointer& operator=(const NiPointer& arPointer) { return operator=(arPointer.m_pObject); }
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};


struct CombatBehaviorStackFrame
{
	uint64_t unk00;
	uint32_t uiDataOffset;
	uint32_t unk0c;
};

struct CombatBehaviorStack
{
	char* pDataBuffer;
	uint64_t unk08;
	uint32_t uiCapacity : 31;
	uint32_t bLocal : 1;
	uint32_t unk14;
	union
	{
		CombatBehaviorStackFrame* pHeap;
		CombatBehaviorStackFrame kLocal[1];
	};

	CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
	template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }

	struct ObjectPtr
	{
		CombatBehaviorStack* pStack;
		uint32_t uiIndex;

		template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
	};
};

class CombatController
{
public:
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();
	CombatBehaviorStack::ObjectPtr GetCurrentObject() const { return kCurrentObject; }
	CombatController* GetCombatController() const { return pTree->pController; }

	uint8_t pad00[0x128];
	CombatBehaviorStack::ObjectPtr kCurrentObject;
	uint8_t pad138[0x158 - 0x138];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class RefCounted : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount);
		if (!uiCount)
			DeleteThis();
	}
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

extern float AITimer_fTimer;

class AITimer
{
public:
	bool IsExpired() const { return AITimer_fTimer - fStart >= fEnd; }

	float fStart;
	float fEnd;
};

class CombatObject : public RefCounted
{
public:
	__forceinline void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
};


class CombatAimController : public CombatObject
{
public:
	enum PRIORITY
	{
		PRIORITY_3 = 3
	};

	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual void vf07();
	virtual void vf08();
	virtual void vf09();
	virtual void vf0a();
	virtual void vf0b();
	virtual void vf0c();
	virtual void vf0d();   // +0x68

	bool IsNotFlag1() const { return !((uiFlags >> 1) & 1); }

	uint8_t pad10[0x34 - 0x10];
	uint32_t uiFlags;
	AITimer Timer;
};

class CombatMeleeAimController : public CombatAimController
{
public:
	CombatMeleeAimController(CombatController* apController, PRIORITY aePriority, float afMin, float afMax);
	uint8_t pad40[0x50 - 0x40];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BGSAttackData;

class CombatAttackData
{
public:
	BGSAttackData* pAttackData;
	NiPoint3 AttackVector;
	NiPoint3 AttackTranslation;
	float fAttackDistance;
	float fAttackTime;
	AITimer RecoveryTimer;
};


class SubgraphIdentifier
{
public:
	SubgraphIdentifier() { SubgraphIdentifier_ctor_void(); }
	void SubgraphIdentifier_ctor_void();   // SubgraphIdentifier's constructor body (unbound in the map)
	uint64_t uiValue;
};

class CombatFormObject
{
public:
	virtual ~CombatFormObject();
	virtual void vf01();
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual float GetReach() const;   // +0x30
	uint8_t pad08[0x10 - 0x8];
};

class CombatInventoryItem : public CombatFormObject
{
public:
	BGSObjectInstance GetItem() const { return Item; }

	BGSObjectInstance Item;
	float fScore;
	uint32_t Flags;
	const BGSEquipSlot* pSlot;
};

class CombatBehaviorContextBase
{
};

template <class T, class B>
class CombatBehaviorStaticBlackboardBase : public B
{
};

template <class B>
class CombatStaticBlackboard : public B
{
public:
	CombatStaticBlackboard();
};

template <class T>
class CombatBehaviorContext : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >
{
};

class CombatUtilities
{
public:
	static float GetWeaponReach(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

class CombatFormulas
{
public:
	static float CalcWeaponAnimationSpeed(const Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
};

extern const float fCombatBashReach_uValue_str;
extern const float real_3f800000;
extern const float fCombatMeleeTrackTargetDistanceMin_uValue_str;
extern const float fCombatMeleeTrackTargetDistanceMax_uValue_str;

class CombatBehaviorContextMelee : public CombatBehaviorContext<CombatBehaviorContextMelee>
{
public:
	enum ATTACK_TYPE
	{
		ATTACK_TYPE_1 = 1
	};

	CombatBehaviorContextMelee(const CombatInventoryItem* apEquippedItem, ATTACK_TYPE aeType);

	BSTArray<CombatAttackData> AttackDataArray;
	BSTArray<CombatAttackData> ChargeAttackDataArray;
	ATTACK_TYPE eType;
	float fReach;
	float fMinAttackDistance;
	float fMaxAttackDistance;
	float fSpeedMult;
	SubgraphIdentifier CurrentEquipmentSet;
	BGSObjectInstance Item;
	BGSEquipIndex EquipIndex;
	NiPointer<CombatMeleeAimController> spAimController;
};

// src: PC_PDB_2019 0x1411649e0
CombatBehaviorContextMelee::CombatBehaviorContextMelee(const CombatInventoryItem* apEquippedItem, ATTACK_TYPE aeType)
	: eType(aeType), fReach(-1.0f), fMinAttackDistance(-3.402823466e+38F), fMaxAttackDistance(-3.402823466e+38F), fSpeedMult(1.0f), Item(0, 0), spAimController(0)
{
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	EquipIndex = spattacker.pPointer->GetEquipIndex(apEquippedItem->pSlot);
	BGSObjectInstance& rItem = Item;
	rItem = apEquippedItem->GetItem();
	BGSObjectInstanceT<TESObjectWEAP> weapon(rItem.pObject->ucFormType == 0x2b ? BGSObjectInstanceT<TESObjectWEAP>(rItem.pObject, rItem.pInstanceData) : BGSObjectInstanceT<TESObjectWEAP>(0, 0));
	if (eType == ATTACK_TYPE_1)
		fReach = fCombatBashReach_uValue_str;
	else if (weapon.pObject && (uint8_t)(((uint8_t*)weapon.pObject)[0x2cf] - 7) <= 2)
		fReach = CombatUtilities::GetWeaponReach(spattacker.pPointer, weapon);
	else
		fReach = apEquippedItem->GetReach();
	float fSpeed;
	fSpeedMult = (eType != ATTACK_TYPE_1 && (fSpeed = CombatFormulas::CalcWeaponAnimationSpeed(spattacker.pPointer, weapon, EquipIndex)) > 0.0f) ? real_3f800000 / fSpeed : real_3f800000;
	if (eType != ATTACK_TYPE_1)
	{
		spAimController = new CombatMeleeAimController(CombatBehaviorController_pCurrentThread->GetCombatController(), CombatAimController::PRIORITY_3, fReach + fCombatMeleeTrackTargetDistanceMin_uValue_str, fReach + fCombatMeleeTrackTargetDistanceMax_uValue_str);
		if (spAimController->Timer.IsExpired() && spAimController->IsNotFlag1())
			spAimController->vf0d();
	}
}
}   // namespace ns_CombatBehaviorContextMelee_ctor_CombatInventoryItem_CombatBehaviorContextMelee_ATTACK_TYPE
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1411654d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorContextMelee_StartChargeAttack {
#define BSTARRAY_SPECIAL_MEMBERS

class TESObjectREFR;
class BGSAction;

class BSFixedString
{
public:
	BSFixedString();
	~BSFixedString();
	BSFixedString& operator=(const BSFixedString& arRhs);
	bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

	const char* pData;
};

template <class T>
class NiPointer
{
public:
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }
	T* m_pObject;
};

class BGSEquipIndex
{
public:
	uint32_t uiIndex;
};

class ActionInput
{
public:
	enum ACTIONPRIORITY
	{
		ACTIONPRIORITY_2 = 2
	};

	struct Data
	{
		BGSEquipIndex kEquipIndex;
		Data(BGSEquipIndex akEquipIndex) : kEquipIndex(akEquipIndex) {}
	};

	virtual ~ActionInput();

	NiPointer<TESObjectREFR> spSource;
	NiPointer<TESObjectREFR> spTarget;
	BGSAction* pAction;
	ACTIONPRIORITY ePriority;
	Data kData;
};

struct BGSActionDataNames
{
	BSFixedString strActionName;
	BSFixedString strAnimEvent;
};

class BGSActionData : public ActionInput, public BGSActionDataNames
{
public:
	virtual ~BGSActionData();

	uint32_t uiUnk38;
	void* pUnk40;
	void* pUnk48;
	uint32_t uiUnk50;
	uint32_t uiUnk54;
	uint32_t uiUnk58;
	uint32_t uiUnk5c;
};

class TESActionData : public BGSActionData
{
public:
	virtual ~TESActionData();
};

namespace AnimationSystemUtils
{
	class UtilsClipData
	{
	public:
		~UtilsClipData();

		uint8_t pad00[0x20];
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	void Clear()
	{
		T* pData = (T*)this->data;
		if (pData)
		{
			uint32_t uiCount = size;
			if (uiCount)
			{
				uint64_t n = uiCount;
				do
				{
					pData->~T();
					++pData;
				} while (--n);
			}
			size = 0;
		}
	}
	T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
	const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class TESObjectREFR
{
};

class BGSAttackData
{
public:
	uint8_t pad00[0x10];
	BSFixedString strEventName;
};

class Actor : public TESObjectREFR
{
public:
	const NiPointer<BGSAttackData>& GetCurrentAttackData() const;
};

class CombatAnimation
{
public:
	enum ANIM
	{
		ANIM_0 = 0
	};

	enum STATE
	{
		STATE_0 = 0
	};

	CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
	~CombatAnimation();

	void SetAnimEvent(const BSFixedString& arEvent)
	{
		ActionData.strActionName = arEvent;
		ClipData.Clear();
		eState = STATE_0;
	}
	bool Execute();

	TESActionData ActionData;
	BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
	STATE eState;
};

class CombatUtilities
{
public:
	static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
	static bool IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget, BGSAttackData* apAttackData, float afAngle, float* apfAngleOut, bool abFlag);
};

class AITimer
{
public:
	float fStart;
	float fEnd;
};

class CombatAttackData
{
public:
	BGSAttackData* pAttackData;
	NiPoint3 AttackVector;
	NiPoint3 AttackTranslation;
	float fAttackDistance;
	float fAttackTime;
	AITimer RecoveryTimer;
};

class CombatInventory
{
public:
	uint8_t pad00[0x1bc];
	float fMaxRange1bc;
};

class CombatController
{
public:
	uint8_t pad00[0x50];
	CombatInventory* pInventory;
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern const float fCombatAttackCheckTargetRangeDistance_uValue_str;
extern const float fCombatAttackStrikeAngleMult_uValue_str;

class TESForm;
class TBO_InstanceData;

class BGSObjectInstance
{
public:
	TESForm* pObject;
	TBO_InstanceData* pInstanceData;
};

template <class T>
class BSTHeapArray
{
public:
	template <class F> uint32_t Find(const F& arFunc) const
	{
		uint32_t uiIndex = (uint32_t)-1;
		for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i)
		{
			if (arFunc((*this)[i]))
				uiIndex = i;
		}
		return uiIndex;
	}
	T& operator[](uint32_t auiIndex) { return pData[auiIndex]; }
	const T& operator[](uint32_t auiIndex) const { return pData[auiIndex]; }

	T* pData;
	uint32_t uiCapacity;
	uint32_t pad0c;
	uint32_t uiSize;
	uint32_t pad14;
};

class CombatBehaviorContextMelee
{
public:
	enum ATTACK_TYPE
	{
	};

	uint32_t GetChargeAttackIndex(const BSFixedString& arEvent) const
	{
		const BSTArray<CombatAttackData, BSTArrayHeapAllocator>& rArray = ChargeAttackDataArray;
		uint32_t uiIndex = (uint32_t)-1;
		for (uint32_t i = 0; i < rArray.size && uiIndex == (uint32_t)-1; ++i)
		{
			if (rArray[i].pAttackData->strEventName == arEvent)
				uiIndex = i;
		}
		return uiIndex;
	}
	const CombatAttackData* StartChargeAttack(Actor& arAttacker, Actor& arTarget);
	bool CheckAttack(Actor& arAttacker, Actor& arTarget, const CombatAttackData& arAttackData);

	BSTArray<CombatAttackData, BSTArrayHeapAllocator> AttackDataArray;
	BSTArray<CombatAttackData, BSTArrayHeapAllocator> ChargeAttackDataArray;
	ATTACK_TYPE eType;
	float fReach;
	float fMinAttackDistance;
	float fMaxAttackDistance;
	float fSpeedMult;
	uint64_t CurrentEquipmentSet;
	BGSObjectInstance Item;
	BGSEquipIndex EquipIndex;
};

// src: PC_PDB_2019 0x1411654d0
const CombatAttackData* CombatBehaviorContextMelee::StartChargeAttack(Actor& arAttacker, Actor& arTarget)
{
	const CombatAttackData* pResult = 0;
	const NiPointer<BGSAttackData>& spAttackData = arAttacker.GetCurrentAttackData();
	uint32_t uiIndex = spAttackData ? GetChargeAttackIndex(spAttackData->strEventName) : (uint32_t)-1;
	if (uiIndex < ChargeAttackDataArray.size)
	{
		const CombatAttackData& rAttackData = ChargeAttackDataArray[uiIndex];
		float fDistance = rAttackData.fAttackDistance + fReach + CombatBehaviorController_pCurrentThread->pTree->pController->pInventory->fMaxRange1bc + fCombatAttackCheckTargetRangeDistance_uValue_str;
		if (!(CombatUtilities::CalculateDistanceSquared(&arAttacker, &arTarget) >= fDistance * fDistance)
			&& CombatUtilities::IsTargetWithinStrikeAngle(&arAttacker, &arTarget, rAttackData.pAttackData, fCombatAttackStrikeAngleMult_uValue_str, 0, false)
			&& CheckAttack(arAttacker, arTarget, rAttackData))
		{
			CombatAnimation anim(&arAttacker, CombatAnimation::ANIM_0, ActionInput::Data(EquipIndex));
			anim.SetAnimEvent(rAttackData.pAttackData->strEventName);
			if (anim.Execute())
				pResult = &rAttackData;
		}
	}
	return pResult;
}
}   // namespace ns_CombatBehaviorContextMelee_StartChargeAttack
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
