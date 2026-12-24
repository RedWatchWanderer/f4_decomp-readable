// Functions of shared/tesforms/character/TESQuest in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include <new.h>
#include <intrin.h>
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"

// @f4 0x1405da140
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESQuest_FillAliases {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// TESQuest::FillAliases
// src: PC_PDB_2019 0x1405da140

class TESQuest;
class BGSLocation;
class TESFile;
class HandleManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

extern __declspec(thread) unsigned int etMemContextS_2;

struct AutoMemContext
{
	AutoMemContext(unsigned int auiContext) : uiOld(etMemContextS_2) { etMemContextS_2 = auiContext; }
	~AutoMemContext() { etMemContextS_2 = uiOld; }
	unsigned int uiOld;
};

class BSAutoWriteLock
{
public:
	explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
	~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
	BSReadWriteLock* pLock;
};

inline bool operator==(const BSFixedString& aLHS, const BSFixedString& aRHS) { return aLHS.pData == aRHS.pData; }

extern TESQuest* TESQuest_pCurrPartialQuest;
extern unsigned int TESQuest_uiCurrPartialAliasIdx;

extern BSFixedString BGSRefAlias_Type;
extern BSFixedString BGSRefAlias_CollType;
extern BSFixedString BGSLocAlias_Type;

template <class T, class U>
class BSPointerHandle : public U
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& aOther) : U(aOther) {}
	BSPointerHandle& operator=(const BSPointerHandle& aOther) { this->iBits = aOther.iBits; return *this; }
	bool operator==(const BSPointerHandle& aOther) const { return this->iBits == aOther.iBits; }
	bool operator!=(const BSPointerHandle& aOther) const { return this->iBits != aOther.iBits; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

extern RefHandle BSUntypedPointerHandle_21_5_hNull;
extern RefHandle hPlayer_2;

template <class Handle> class BSPointerHandleManager;
template <>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
	class Entry
	{
	public:
		bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
		unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
		unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

		unsigned int iHandleEntryBits;
		NiPointer<BSHandleRefObject> spPointer;
	};
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class ManagerClass>
class BSPointerHandleManagerInterface
{
public:
	// @f4-second-body 0x14000ab60
	static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
	{
		if (arHandle.iBits)
		{
			const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
			const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
			const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
			arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
			if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
			{
				arHandle.iBits = 0;
				arspSmartPointerOut = 0;
			}
		}
		else
		{
			arspSmartPointerOut = 0;
		}
		return arspSmartPointerOut != 0;
	}
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
	// Q14: cast union member aInlineBits instead of (const char*)this + 8 to avoid Q4.
	inline const RefHandle* QBuffer() const
	{
		return (uiMode & 0x80000000) ? reinterpret_cast<const RefHandle*>(aInlineBits) : pData;
	}
	inline const RefHandle& operator[](unsigned int auiIndex) const
	{
		const RefHandle* p = (auiIndex < uiCount) ? &QBuffer()[auiIndex] : &BSUntypedPointerHandle_21_5_hNull;
		return *p;
	}
	inline RefHandle GetFirst() const
	{
		const RefHandle* p = (0 < uiCount) ? QBuffer() : &BSUntypedPointerHandle_21_5_hNull;
		return *p;
	}
	unsigned int QSize() const { return uiCount; }

	unsigned int uiMode;
	unsigned int unknown004;
	union
	{
		RefHandle* pData;
		unsigned int aInlineBits[N];
	};
	unsigned int uiCount;
	unsigned int unknown014;
};

namespace BSContainer
{
	enum ForEachResult
	{
		kContinue = 0,
		kStop = 1
	};

	template <class T>
	struct ArrayElementDeleter
	{
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	// Q14: element read through the allocator's inline buffer accessor; dead const-ref temporaries align pass-2 SIB order.
	T& operator[](unsigned int auiIndex)
	{
		T* const& rpKey0 = static_cast<T*>(this->QBuffer()) + 0;
		T* const& rpKey1 = static_cast<T*>(this->QBuffer()) + 1;
		(void)rpKey0;
		(void)rpKey1;
		return static_cast<T*>(this->QBuffer())[auiIndex];
	}
	const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
	template <class Functor>
	BSContainer::ForEachResult ForEach(Functor& arFunctor);
};

namespace BSCRC32
{
	void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiValue2);
	void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiValue, unsigned int auiValue2);
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	void* pHeap;
	Entry* pTable;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key key_type;
	typedef Value mapped_type;
	typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
	typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
	typedef typename Traits::key_type key_type;
	typedef typename Traits::mapped_type mapped_type;
	typedef typename Traits::entry_type entry_type;

	struct NoOpPreviousValueFunctor
	{
	};

	template <class Functor>
	bool SetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey, const mapped_type& aValue, Functor& aFunctor);

	unsigned int unk00;
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiGood;
	entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::entry_type entry_type;
	typedef typename Traits::key_type key_type;
	typedef typename Traits::mapped_type mapped_type;
	typedef BSTScatterTableKernel<Traits> kernel_type;

	inline unsigned int Hash(unsigned int aKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, aKey, 0);
		return uiHash;
	}

	inline unsigned int Hash(const void* aKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey, 0);
		return uiHash;
	}

	inline const entry_type* FindEntry(unsigned int auiHash, key_type aKey) const
	{
		const entry_type* pFound = 0;
		if (kAllocator.pTable)
		{
			const entry_type* pEntry = &kAllocator.pTable[auiHash & (this->uiSize - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == aKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != this->pTerminator);
			}
		}
		return pFound;
	}

	inline bool Contains(key_type aKey) const
	{
		unsigned int uiHash = Hash(aKey);
		return FindEntry(uiHash, aKey) != 0;
	}

	inline bool GetAt(key_type aKey, mapped_type& aValue) const
	{
		unsigned int uiHash = Hash(aKey);
		const entry_type* pEntry = FindEntry(uiHash, aKey);
		if (pEntry)
		{
			aValue = pEntry->value;
			return true;
		}
		return false;
	}

	inline void SetAt(const key_type& aKey, const mapped_type& aValue)
	{
		unsigned int uiHash = Hash(aKey);
		typename kernel_type::NoOpPreviousValueFunctor kFunctor;
		while (!static_cast<kernel_type&>(*this).SetAt(kAllocator.pTable, uiHash, aKey, aValue, kFunctor))
			Rehash();
	}

	unsigned int size() const { return this->uiSize - this->uiFree; }

	typename Traits::allocator_type kAllocator;

private:
	void Rehash();
};

struct BSTScatterTableHeader
{
	void* unknown000;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
	virtual ~BSTHashMap();
};

class BSTObjectArenaScrapAllocBase
{
public:
	BSTObjectArenaScrapAllocBase();
	void* unknown000;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
	void* Allocate(unsigned int auiSize) const;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int N, unsigned int M>
class BSTBTreePolicy
{
public:
	struct Node
	{
		unsigned int aKeys[8];
		Node* apChildren[9];
		unsigned int uiCount;
		unsigned int unknown06c;
		unsigned int unknown070;
		unsigned int unknown074;
		unsigned int unknown078;
		unsigned int unknown07c;
	};

	BSTBTreePolicy()
	{
		unknown008 = 0;
		unknown00c = 8;
		pRoot = 0;
		unknown018 = 0;
		Node* pNode = static_cast<Node*>(allocator.Allocate(0x80));
		pNode->uiCount = 0;
		pNode->apChildren[0] = 0;
		pRoot = pNode;
	}
	~BSTBTreePolicy();
	bool SetAtImpl(const Key& arKey, const Value& arValue);
	bool Contains(Key aValue) const
	{
		if (!pRoot)
			return false;
		const Node* pNode = pRoot;
		do
		{
			// Q14: cache uiCount to match the single load and empty-node jump at +0x068f/+0x07bd.
			const unsigned int uiCount = pNode->uiCount;
			unsigned int uiLow = 0;
			unsigned int uiHigh = uiCount;
			while (uiLow < uiHigh)
			{
				unsigned int uiMid = (uiLow + uiHigh) >> 1;
				if (aValue <= pNode->aKeys[uiMid])
					uiHigh = uiMid;
				else
					uiLow = uiMid + 1;
			}
			if (uiHigh < uiCount && pNode->aKeys[uiHigh] == aValue)
				return true;
			pNode = pNode->apChildren[uiHigh];
		} while (pNode);
		return false;
	}

	Allocator allocator;
	unsigned int unknown008;
	unsigned int unknown00c;
	Node* pRoot;
	void* unknown018;
};

template <class T>
class BSTScrapSet
{
public:
	struct Entry
	{
		T key;
		T value;
	};
	bool Contains(T aValue) const { return policy.Contains(aValue); }
	bool Insert(const T& arValue) { return policy.SetAtImpl(arValue, arValue); }

private:
	BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> policy;
};

class BSPrecisionTimer
{
public:
	static __int64 GetTimer();

	__int64 iStartTime;
	__int64 iTargetTime;
};

class PeriodicUpdateTimer : public BSPrecisionTimer
{
public:
	bool IsTimeUp() const { return GetTimer() - iStartTime > iTargetTime; }

	unsigned int uiUpdateCount;
	bool bStopped;
};

class BGSStoryEvent
{
public:
	BGSStoryEvent(const BGSStoryEvent& aEvent);
	static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

	unsigned int uiID;
	unsigned int uiIndex;
	unsigned __int64 MemberArray[6];
};

class BGSBaseAlias
{
public:
	virtual ~BGSBaseAlias();
	virtual bool Load(TESFile* apFile);
	virtual void InitItem(TESForm* apForm);
	virtual const BSFixedString& QType() const = 0;
	virtual TESQuest* QExternalQuest() const = 0;
	virtual void ClearExternalQuest() = 0;
	virtual void UpdateFromExternalAlias() const = 0;
	virtual BGSBaseAlias* GetLinkedAlias() const = 0;

	unsigned int QForceToAlias() const;
	bool IsOptional() const { return ((uiFlags >> 1) & 1) != 0; }
	bool IsCreated() const { return ((uiFlags >> 11) & 1) != 0; }

	BSFixedString AliasName;
	TESQuest* pOwningQuest;
	unsigned int uiAliasID;
	unsigned int uiFlags;
	unsigned short eFillType;
};

class BGSRefAlias : public BGSBaseAlias
{
};

class BGSLocAlias : public BGSBaseAlias
{
};

typedef BSTHashMap<const BGSBaseAlias*, unsigned int, BSTDefaultScatterTable> ForceIntoMap;
extern ForceIntoMap BGSBaseAlias_AllForceIntoMap;

inline unsigned int QForcedIntoAlias(const BGSBaseAlias* apAlias)
{
	unsigned int uiForced = (unsigned int)-1;
	BGSBaseAlias_AllForceIntoMap.GetAt(apAlias, uiForced);
	return uiForced;
}

namespace
{
	struct SharedConditionCache
	{
	};
}

extern BSTArray<SharedConditionCache*, BSTArrayHeapAllocator> ConditionCacheA;

class TESQuest : public TESForm
{
public:
	bool FillAliases(const BGSStoryEvent* apTriggerEvent, PeriodicUpdateTimer* apTimer, bool* apOutTimeOut);
	void ClearPartialAliasFill();
	void ReserveAliasedForms(bool abForce) const;
	BGSLocation* FindLocForAlias(BGSLocAlias* apAlias, const BGSStoryEvent* apTriggerEvent) const;
	BGSLocation* GetAliasedLoc(unsigned int auiAliasID) const;
	void StoreRefHandleInAlias(unsigned int auiAliasID, RefHandle ahHandle);


	uint64_t unk020;
	uint64_t unk028;
	uint64_t unk030;
	BSTArray<void*, BSTArrayHeapAllocator> InstanceDataA;
	unsigned int uiCurrentInstanceID;
	BSTArray<void*, BSTArrayHeapAllocator> FileOffsetA;
	BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;
	// Q14: split BSTHashMap vptr from scatter base to omit spurious derived-to-base null check on this+0x88.
	void* pAliasedLocMap_vptr;
	BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage> >, 8> > pAliasedLocMap;
	BSTArray<BSTSmallArray<RefHandle, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;
	BSReadWriteLock AliasAccessLock;
	BGSLocation* pNonDormantLocation;
	void* pQuestCompleteXPGlobal;
	BSFixedString cSWFFile;
	uint64_t data;
	unsigned int uiEventID;
	BSTArray<void*, BSTArrayHeapAllocator> m_listStages;
	BSTArray<void*, BSTArrayHeapAllocator> m_listObjectives;
	uint64_t unk130;
	uint64_t unk138;
	uint64_t unk140;
	uint64_t unk148;
	uint64_t unk150;
	uint64_t unk158;
	uint64_t unk160;
	uint64_t unk168;
	uint64_t unk170;
	uint64_t unk178;
	uint64_t unk180;
	uint64_t unk188;
	void* objConditions;
	void* StoryManagerConditions;
	uint64_t unk1a0;
	uint64_t unk1a8;
	uint64_t unk1b0;
	uint64_t unk1b8;
	uint64_t unk1c0;
	uint64_t unk1c8;
	uint64_t unk1d0;
	uint64_t unk1d8;
	uint64_t unk1e0;
	uint64_t unk1e8;
	uint64_t unk1f0;
	uint64_t unk1f8;
	uint64_t unk200;
	uint64_t unk208;
	uint64_t unk210;
	uint64_t unk218;
	uint64_t unk220;
	uint64_t unk228;
	uint64_t unk230;
	uint64_t unk238;
	uint64_t unk240;
	uint64_t unk248;
	uint64_t unk250;
	uint64_t unk258;
	uint64_t unk260;
	uint64_t unk268;
	uint64_t unk270;
	uint64_t unk278;
	uint64_t unk280;
	uint64_t unk288;
	BSTArray<void*, BSTArrayHeapAllocator> ScenesA;
	void* pTextGlobalA;
	unsigned int uiTotalRefsAliased;
	unsigned short usCurrentStage;
	bool bAlreadyRun;
	uint64_t cFormEditorID_pString;
	uint64_t cFormEditorID_uiLength;
	const BGSStoryEvent* pStartEventData;

private:
	// Q14: defined later in the same unit (0x1405e0950); __declspec(noalias) preserves its callee-escape behavior.
	__declspec(noalias) RefHandle FindRefsForAlias(BGSRefAlias* apAlias, BSTSmallArray<RefHandle, 1>* apHandles, const BGSStoryEvent* apTriggerEvent, PeriodicUpdateTimer* apTimer, bool& arTimedOut) const;
	void AddAliasedRefAt(unsigned int auiAliasID, RefHandle ahHandle);
	unsigned int GetAliasIndex(unsigned int auiAliasID) const;
	inline const RefHandle& GetAliasedRefAt(unsigned int auiIndex) const
	{
		return (0 < hAliasedHandlesA[auiIndex].QSize()) ? hAliasedHandlesA[auiIndex].QBuffer()[0] : BSUntypedPointerHandle_21_5_hNull;
	}
};

inline BGSRefAlias* AsRefAlias(BGSBaseAlias* apAlias)
{
	if (apAlias && (apAlias->QType() == BGSRefAlias_Type || apAlias->QType() == BGSRefAlias_CollType))
		return static_cast<BGSRefAlias*>(apAlias);
	return 0;
}

inline BGSLocAlias* AsLocAlias(BGSBaseAlias* apAlias)
{
	if (apAlias && apAlias->QType() == BGSLocAlias_Type)
		return static_cast<BGSLocAlias*>(apAlias);
	return 0;
}

bool TESQuest::FillAliases(const BGSStoryEvent* apTriggerEvent, PeriodicUpdateTimer* apTimer, bool* apOutTimeOut)
{
	bool bResult = true;
	// Q14: hoist bAnyForced declaration so NColor keeps forcefilledmap in r14 and this in r13.
	bool bAnyForced = false;
	if (apOutTimeOut)
		*apOutTimeOut = false;

	bool bfindtimedout = false;
	// Q14: place rLocMap after bfindtimedout so lea r14, [rcx+0x90] schedules at +0x004e.
	BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage> >, 8> >& rLocMap = pAliasedLocMap;
	bool bContinuing = this == TESQuest_pCurrPartialQuest;
	unsigned int uiStartIndex = bContinuing ? TESQuest_uiCurrPartialAliasIdx : 0;
	// Q14: query pAliasedLocMap.size() directly to match Gopt reassociation at +0x006d..+0x0075.
	if (bContinuing || (pAliasedLocMap.size() + uiTotalRefsAliased == 0 && !pStartEventData))
	{
		BSAutoWriteLock lock(AliasAccessLock);
		pStartEventData = apTriggerEvent;

		unsigned int uiAliasCount = pAliasesA.size;
		for (unsigned int uiIndex = uiStartIndex; uiIndex < uiAliasCount && bResult; ++uiIndex)
		{
			BGSBaseAlias* pAlias = pAliasesA[uiIndex];
			bool bOptional = pAliasesA[uiIndex]->IsOptional();
			BGSRefAlias* pRefAlias = AsRefAlias(pAlias);
			if (pRefAlias)
			{
				if (pRefAlias->QType() == BGSRefAlias_CollType)
				{
					if (hAliasedHandlesA[uiIndex].QSize() == 0)
					{
						FindRefsForAlias(pRefAlias, &hAliasedHandlesA[uiIndex], apTriggerEvent, apTimer, bfindtimedout);
						if (!bfindtimedout)
						{
							unsigned int uiCount = hAliasedHandlesA[uiIndex].QSize();
							if (uiCount)
								uiTotalRefsAliased += uiCount;
							else if (!bOptional)
								bResult = false;
						}
					}
				}
				else if ((pRefAlias ? GetAliasedRefAt(uiIndex).iBits : BSUntypedPointerHandle_21_5_hNull.iBits) == BSUntypedPointerHandle_21_5_hNull.iBits && !pRefAlias->IsCreated())
				{
					RefHandle href;
					href = FindRefsForAlias(pRefAlias, 0, apTriggerEvent, apTimer, bfindtimedout);
					if (!bfindtimedout)
					{
						NiPointer<TESObjectREFR> spref;
						BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
						if (spref)
						{
							AddAliasedRefAt(uiIndex, href);
							StoreRefHandleInAlias(pRefAlias->QForceToAlias(), href);
						}
						else if (!bOptional)
							bResult = false;
					}
				}
			}
			else
			{
				BGSLocAlias* pLocAlias = AsLocAlias(pAliasesA[uiIndex]);
				if (pLocAlias)
				{
					// Q14: location lookup written as hash plus entry search with the key read once (a Contains wrapper is not inlined).
					const unsigned int uiKey = pLocAlias->uiAliasID;
					if (!rLocMap.FindEntry(rLocMap.Hash(uiKey), uiKey) && !pLocAlias->IsCreated())
					{
						BGSLocation* ploc = FindLocForAlias(pLocAlias, apTriggerEvent);
						if (ploc)
						{
							unsigned int uiAliasID = pLocAlias->uiAliasID;
							rLocMap.SetAt(uiAliasID, ploc);
							unsigned int uiforceinto = pLocAlias->QForceToAlias();
							// Q14: signed -1 comparison merges with DecRefCount -1 temp, lowering max_live 41 -> 40 for R3.
							if ((int)uiforceinto != -1)
								rLocMap.SetAt(uiforceinto, ploc);
						}
						else if (!bOptional)
							bResult = false;
					}
				}
			}
			// Q14: direct if/else-if avoids synthetic bContinue local and matches R4 reload scheduling.
			if (!bfindtimedout && (!bResult || uiIndex + 1 >= uiAliasCount))
			{
				if (bContinuing)
				{
					TESQuest_pCurrPartialQuest = 0;
					TESQuest_uiCurrPartialAliasIdx = 0;
				}
			}
			else if (bfindtimedout || (apTimer && apTimer->IsTimeUp()))
			{
				TESQuest_pCurrPartialQuest = this;
				TESQuest_uiCurrPartialAliasIdx = bfindtimedout ? uiIndex : uiIndex + 1;
				bResult = false;
				if (apOutTimeOut)
					*apOutTimeOut = true;
				pStartEventData = 0;
			}
		}
		if (this != TESQuest_pCurrPartialQuest)
		{
			if (bResult)
			{
				BSTScrapSet<unsigned int> forcefilledmap;
				for (unsigned int uiAliasIndex = 0; uiAliasIndex < uiAliasCount; ++uiAliasIndex)
				{
					const BGSBaseAlias* pAlias = pAliasesA[uiAliasIndex];
					unsigned int uiforced = QForcedIntoAlias(pAlias);
					if (uiforced != -1 && !forcefilledmap.Contains(uiforced))
					{
						bool bFilled = false;
						if (pAlias->IsCreated())
						{
							// Q14: set bAnyForced inside both branches to keep mov sil, 1 at +0x06ca and forcefilledmap > L1 offset.
							bAnyForced = true;
							bFilled = true;
						}
						else
						{
							bAnyForced = true;
							unsigned int uiAliasID = pAlias->uiAliasID;
							// Q14: aliased handle read written out at the call site.
							unsigned int uiBits;
							if (uiAliasID == (unsigned int)-2)
								uiBits = hPlayer_2.iBits;
							else
							{
								unsigned int uiIndex = GetAliasIndex(uiAliasID);
								uiBits = (uiIndex != (unsigned int)-1) ? hAliasedHandlesA[uiIndex][0].iBits : BSUntypedPointerHandle_21_5_hNull.iBits;
							}
							bFilled = (uiBits != BSUntypedPointerHandle_21_5_hNull.iBits) || (GetAliasedLoc(uiAliasID) != 0);
						}
						if (bFilled)
							forcefilledmap.Insert(uiforced);
					}
				}
				if (bAnyForced)
				{
					// Q14: uiAliasIndex < uiAliasCount && bResult triggers add rdi, 8 IVR in Loop 2 (R5-R9 exact).
					for (unsigned int uiAliasIndex = 0; uiAliasIndex < uiAliasCount && bResult; ++uiAliasIndex)
					{
						BGSBaseAlias* pAlias = pAliasesA[uiAliasIndex];
						if (pAlias->IsCreated() && !pAlias->IsOptional() && !forcefilledmap.Contains(pAlias->uiAliasID))
							bResult = false;
					}
				}
			}

			if (bResult)
			{
				ReserveAliasedForms(true);
				if (pStartEventData)
				{
					AutoMemContext kContext(0x57);
					pStartEventData = new BGSStoryEvent(*pStartEventData);
				}
				AddChange(0x10000000);
			}
			else
			{
				ClearPartialAliasFill();
			}

			BSContainer::ArrayElementDeleter<SharedConditionCache> kDeleter;
			ConditionCacheA.ForEach(kDeleter);
			if (ConditionCacheA.data)
			{
				ConditionCacheA.Deallocate();
				ConditionCacheA.size = 0;
			}
		}
	}
	return bResult;
}
}   // namespace ns_TESQuest_FillAliases
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405db200
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESQuest_ClearRefCollectionAlias {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class, bases TESForm and BSHandleRefObject, the size 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (class template NiPointer: the constructors, the destructor, the assignment, the conversion, the dereference and getPtr)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    ~NiPointer() { Release(m_pObject); }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& smartPointer);
};

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) { Manager::GetSmartPointer(arHandle, *this); }
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

// The handle manager's entry table: 16-byte entries holding the entry bits and the referenced object.
struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle entry table

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.iBits;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || static_cast<uint32_t>(smartPointer->m_uiRefCount) >> 11 != index)
        {
            handle.iBits = 0;
            smartPointer = 0;
        }
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}

// src: PDB 1.10.155 (the small-array heap allocator core: members, Initialize, QAllocSize, QBuffer and Deallocate)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (an empty base class with a user-declared destructor)
template <class T>
class BSTArrayIteratorBase
{
public:
    ~BSTArrayIteratorBase() {}
};

// src: PDB 1.10.155 (class template BSTArrayIterator: operator!=, operator==, operator* and operator++)
template <class T>
class BSTArrayIterator : private BSTArrayIteratorBase<T>
{
    template <class TElement, class TAllocator>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    bool operator==(const BSTArrayIterator& arOther) const { return pCurrent == arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArray over the shared allocator and base: begin, end, operator[] and Clear)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(pbegin()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(pend()); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

protected:
    T* pbegin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->QBuffer());
    }

    T* pend()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->QBuffer()) + size;
    }
};

// src: PDB 1.10.155 (class template BSTSmallArray over BSTArray with the small-array heap allocator)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PC_PDB_2019 (LockForWrite and UnlockWrite); src: PDB 1.10.155 (members, the size 0x8)
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// src: PDB 1.10.155 (class BGSDynamicPersistenceManager, the nested RefPromoteAutoLock struct of size 0x1 and its constructor and destructor)
class BGSDynamicPersistenceManager {
public:
    class RefPromoteAutoLock {
    public:
        RefPromoteAutoLock();
        ~RefPromoteAutoLock();
    };
};

// src: PDB 1.10.155 (class BGSBaseAlias, the size 0x28, and UpdateLinkedAliases)
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();

    void UpdateLinkedAliases() const;

    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (class BGSRefAlias over BGSBaseAlias, the size 0x48)
class BGSRefAlias : public BGSBaseAlias {
public:
    uint8_t unknown028[0x20];
};

// src: PDB 1.10.155 (class BGSRefCollectionAlias over BGSRefAlias, the member ucMaxInitialCount, the size 0x50)
class BGSRefCollectionAlias : public BGSRefAlias {
public:
    unsigned char ucMaxInitialCount;   // 48
    uint8_t unknown049[7];
};

// src: PC_PDB_2019 0x1405db200 (ClearRefCollectionAlias); src: PDB 1.10.155 (class TESQuest, the members
// hAliasedHandlesA, AliasAccessLock and uiTotalRefsAliased, the size 0x2f0)
class TESQuest : public TESForm {
public:
    void ClearRefCollectionAlias(const BGSRefCollectionAlias& arAlias);

protected:
    void ClearAliasFromRef(const BGSRefAlias& arAlias, TESObjectREFR& arRef);

private:
    unsigned int GetAliasIndex(const BGSBaseAlias& arAlias) const;

public:
    uint8_t unknown020[0x98];
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    uint8_t unknown0d8[0x1d8];
    uint32_t uiTotalRefsAliased;
};

// src: PC_PDB_2019 0x1405db200
void TESQuest::ClearRefCollectionAlias(const BGSRefCollectionAlias& arAlias)
{
    BGSDynamicPersistenceManager::RefPromoteAutoLock promotelocker;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(AliasAccessLock);
    unsigned int uiIndex = GetAliasIndex(arAlias);
    if (uiIndex != 0xFFFFFFFF) {
        for (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href : hAliasedHandlesA[uiIndex]) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(href);
            if (spref)
                ClearAliasFromRef(arAlias, *spref);
        }
        BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>& handles = hAliasedHandlesA[uiIndex];
        uiTotalRefsAliased -= handles.size;
        handles.Clear(true);
    }
    arAlias.UpdateLinkedAliases();
}
}   // namespace ns_TESQuest_ClearRefCollectionAlias
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405dca50
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESQuest_OutputAliases {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1405dca50 (function name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases and layouts of the stand-in types)

class HandleManager;
class TESObjectREFR;
class BGSLocation;
class TESQuest;

namespace BSStringPool
{
    class Entry;
}

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class, member, QString); a private stand-in because the shared header declares no member
class BSFixedString
{
public:
    const char* QString() const;

    BSStringPool::Entry* pData;   // 0x0
};

// src: PDB 1.10.155 (class, PrintLine and its parameters)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);

    static ConsoleLog* GetSingleton();
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_54;   // ConsoleLog::pinstanceS

inline ConsoleLog* ConsoleLog::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_54; }

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aCRC, unsigned int aValue, unsigned int aSeed);
}

// src: PDB 1.10.155 (the class template, member, the default constructor, the destructor, the conversion and the
// dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (the class template, its member)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);

extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

// src: PDB 1.10.155 (class template, member, the constructors, the destructor and the comparison)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& aIt) const { return pCurrent != aIt.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    T* pCurrent;
};

// src: PDB 1.10.155 (class over the kit's allocator and base: begin, end, operator[])
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }
    unsigned int QSize() const { return size; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class, members, QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, QBuffer)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.uiUsingInternalBuffer ? ExtendedBuffer.Core.Buffer.InternalA : ExtendedBuffer.Core.Buffer.pExternal; }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

// src: PDB 1.10.155 (class, LockForRead, UnlockRead and the members)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

// src: PDB 1.10.155 (Lock and Unlock): the read-lock policy of the shared BSAutoLock
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PDB 1.10.155 (class, virtual slots, AliasName, QName, QType)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile* apFile) = 0;
    virtual void InitItem(TESForm* apForm) = 0;
    virtual const BSFixedString& QType() const = 0;

    const BSFixedString& QName() const { return AliasName; }

    BSFixedString AliasName;       // 08
    TESQuest* pOwningQuest;        // 10
    unsigned int uiAliasID;        // 18
    unsigned int uiFlags;          // 1c
    unsigned short eFillType;      // 20
    uint8_t unknown022[0x6];
};

class BGSRefAlias : public BGSBaseAlias
{
};

extern BSFixedString BGSRefAlias_Type;   // BGSRefAlias::Type
extern BSFixedString BGSRefAlias_CollType;   // BGSRefAlias::CollType
extern BSFixedString BGSLocAlias_Type;   // BGSLocAlias::Type

// the checked cast to a reference alias: the alias when its type is a reference or a reference collection
inline BGSRefAlias* AsRefAlias(BGSBaseAlias* apAlias)
{
    BGSRefAlias* pResult = 0;
    if (apAlias && (apAlias->QType().pData == BGSRefAlias_Type.pData || apAlias->QType().pData == BGSRefAlias_CollType.pData))
        pResult = static_cast<BGSRefAlias*>(apAlias);
    return pResult;
}

// src: PDB 1.10.155 (class, bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (the scatter table: members, GetAt)
template <class Key, class Value>
class BSTDefaultScatterTableMap
{
public:
    struct Entry
    {
        Key key;          // 00
        Value value;      // 08
        Entry* pNext;     // 10
    };

    Entry* Find(Key aKey, unsigned int auiCRC)
    {
        if (!pTable)
            return 0;
        Entry* pEntry = &pTable[auiCRC & (uiSize - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
        Entry* pResult = 0;
        do
        {
            if (pEntry->key == aKey)
            {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return pResult;
    }

    bool GetAt(Key aKey, Value& arValue)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        Entry* pResult = Find(aKey, uiCRC);
        if (pResult)
        {
            arValue = pResult->value;
            return true;
        }
        return false;
    }

    uint8_t unknown00[0xc];
    unsigned int uiSize;      // 0c
    unsigned int uiFree;      // 10
    unsigned int uiLastFree;  // 14
    Entry* pSentinel;         // 18
    uint8_t unknown20[0x8];
    Entry* pTable;            // 28
};

// the lambda in OutputAliases: the alias and the running index, captured by reference
struct OutputAliasesCollFunctor
{
    BGSRefAlias*& prefalias;
    unsigned int& uiindex;
};

BSContainer::ForEachResult lambda_7f5663dd_operator_call(const OutputAliasesCollFunctor* apThis, ObjectRefHandle aHandle);

// prints one alias line with no form
inline void PrintAliasNone(const char* apFormat, const char* apAliasName)
{
    ConsoleLog::GetSingleton()->PrintLine(apFormat, apAliasName);
}

// prints one alias line with the form it is filled with
inline void PrintAliasForm(const char* apFormat, const char* apAliasName, const TESForm* apForm, unsigned int auiFormID)
{
    ConsoleLog::GetSingleton()->PrintLine(apFormat, apAliasName, apForm->GetFormEditorID(), auiFormID);
}

// src: PDB 1.10.155 (class, base, members at their offsets, the size, 0x2f0)
class TESQuest : public TESForm
{
public:
    void OutputAliases();

    uint8_t unknown020[0x50];
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;   // 70
    BSTDefaultScatterTableMap<unsigned int, BGSLocation*> pAliasedLocMap;      // 88
    BSTArray<BSTSmallArray<ObjectRefHandle, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;   // b8
    BSReadWriteLock AliasAccessLock;   // d0
};

// src: PC_PDB_2019 0x1405dca50
void TESQuest::OutputAliases()
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> aliasLock(AliasAccessLock);

    unsigned int uiindex;
    const unsigned int uiCount = pAliasesA.QSize();
    ConsoleLog::GetSingleton()->PrintLine("- %u Aliases for quest '%s' (%08X)-", uiCount, GetFormEditorID(), GetFormID());

    for (unsigned int i = 0; i < uiCount; ++i)
    {
        BGSRefAlias* prefalias = AsRefAlias(pAliasesA[i]);

        if (prefalias)
        {
            if (prefalias->QType().pData == BGSRefAlias_CollType.pData)
            {
                if (hAliasedHandlesA[i].QSize())
                {
                    uiindex = 0;
                    OutputAliasesCollFunctor kFunctor = { prefalias, uiindex };
                    BSTSmallArray<ObjectRefHandle, 1>& rHandles = hAliasedHandlesA[i];
                    const unsigned int uiSize = rHandles.QSize();
                    BSTArrayIterator<ObjectRefHandle> it(uiSize == 0 ? 0 : static_cast<ObjectRefHandle*>(rHandles.QBuffer()));
                    BSTArrayIterator<ObjectRefHandle>* pit = &it;
                    for (BSTArrayIterator<ObjectRefHandle> end(uiSize == 0 ? 0 : static_cast<ObjectRefHandle*>(rHandles.QBuffer()) + uiSize); *pit != end; ++*pit)
                    {
                        if (lambda_7f5663dd_operator_call(&kFunctor, **pit) != BSContainer::Continue)
                            break;
                    }
                }
                else
                {
                    PrintAliasNone("REF COLL '%s' -> NONE", prefalias->QName().QString());
                }
            }
            else
            {
                ObjectRefHandle hRef(hAliasedHandlesA[i].QSize() > 0 ? hAliasedHandlesA[i][0] : BSUntypedPointerHandle_21_5_hNull);
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hRef, spref);
                if (spref)
                    PrintAliasForm("REF '%s'-> '%s' (%08X)", prefalias->QName().QString(), spref, spref->GetFormID());
                else
                    PrintAliasNone("REF '%s'-> NONE", prefalias->QName().QString());
            }
        }
        else
        {
            BGSBaseAlias* pLocAlias = pAliasesA[i];
            if (pLocAlias && pLocAlias->QType().pData == BGSLocAlias_Type.pData)
            {
                BGSLocation* pLocation = 0;
                if (pAliasedLocMap.GetAt(pLocAlias->uiAliasID, pLocation) && pLocation)
                    PrintAliasForm("LOC '%s'-> '%s' (%08X)", pLocAlias->QName().QString(), (TESForm*)pLocation, ((TESForm*)pLocation)->GetFormID());
                else
                    PrintAliasNone("LOC '%s'-> NONE", pLocAlias->QName().QString());
            }
        }
    }
}
}   // namespace ns_TESQuest_OutputAliases
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405de630
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESQuest_FreeAllChildData {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1405de630 (function name and its parameter)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and layout names of the stand-in types; untouched
// ranges are gaps named by their offset)

class BGSBaseAlias;
class BGSScene;
class BGSLocation;
class BGSQuestInstanceText;
class BGSQuestObjective;
class BGSStoryEvent;
class TESFile;
class TESGlobal;
class TESQuest;
class TESQuestStage;
class TESTopic;
class TESTopicInfo;
class BGSDialogueBranch;
class QueuedPromoteQuestTask;
struct BSStringPoolEntry;

namespace BSContainer
{
// src: PDB 1.10.155 (enumeration, the enumerators)
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TAllocator>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    ~BSTArrayConstIterator() {}

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator() : BSTArrayConstIterator<T>(0) {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, QEmpty,
// QSize, begin, end, GetIndex, RemoveFast, Clear and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }
    unsigned int QSize() const { return size; }

    __forceinline BSTArrayIterator<T> begin()
    {
        return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()));
    }
    __forceinline BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size);
    }

    __forceinline unsigned int GetIndex(BSTArrayIterator<T> aWhere) const
    {
        return static_cast<unsigned int>(aWhere.pCurrent - static_cast<const T*>(this->QBuffer()));
    }

    unsigned int GetIndex(BSTArrayConstIterator<T> aWhere) const
    {
        return static_cast<unsigned int>(aWhere.pCurrent - static_cast<const T*>(this->QBuffer()));
    }

    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
    {
        const unsigned int uiRemaining = size - aiIndex - aiHowMany;
        const unsigned int uiMoveCount = uiRemaining < aiHowMany ? uiRemaining : aiHowMany;
        this->MoveItems(static_cast<T*>(this->QBuffer()), aiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= aiHowMany;
    }

    __forceinline BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        RemoveFast(uiIndex, 1);
        aWhere = BSTArrayIterator<T>(!size ? static_cast<T*>(0) : static_cast<T*>(this->QBuffer()) + uiIndex);
        return aWhere;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    __forceinline BSContainer::ForEachResult ForEach(const TFunctor& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = arFunctor(*iter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and
// QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the static NoOpFunctor)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // BSTScatterTableKernel<...>::NoOpFunctor, the static member that does nothing; no map name
    static void NoOpFunctor(const typename TTraits::KeyType&, const typename TTraits::ValueType&);

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, ClearImpl and KillTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

protected:
    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

private:
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory)
    {
        EntryType* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = this->uiSize;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<
                            TLookup, TStored, TStorage, THashPolicy<TLookup>,
                            TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable
    : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                             BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and Clear)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (the virtual destructor and the size, 0x20); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base and the member; the size, 0x28)
class BGSStoryManagerTreeForm : public TESForm
{
public:
    unsigned int iLastVisitorID;
    uint8_t unknown024[0x4];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10); a private stand-in until include/ has it
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PDB 1.10.155 (base and the member; the size, 0x10)
class TESFullName : public BaseFormComponent
{
public:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (the member)
class BSFixedString
{
public:
    BSStringPoolEntry* pData;
};

// src: PDB 1.10.155 (struct QUEST_DATA: the members)
struct QUEST_DATA
{
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority;
    unsigned char ucQuestType;
};

// src: PDB 1.10.155 (class TESCondition: the member)
class TESCondition
{
public:
    class TESConditionItem* pHead;
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x8)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

// src: PDB 1.10.155 (base)
class TESTopicInfo : public TESForm
{
};

// src: PC_PDB_2019 0x14058da70 (SetSceneActive); src: PDB 1.10.155 (bases, the members with their offsets; the
// size, 0xe8)
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    virtual ~BGSScene();

    void SetSceneActive(bool abActive);

    uint8_t unknown028[0x80];
    TESQuest* pParentQuest;       // a8
    BGSScene* pTemplateScene;     // b0
    uint8_t unknown0B8[0x30];
};

// src: PC_PDB_2019 0x140cdc9d0 (UnloadForm with its parameters); src: PDB 1.10.155 (class)
class BGSSaveLoadGame
{
public:
    void UnloadForm(TESForm* apForm, bool abUnloadWhileLoadingSaveGame);
};

// pSaveLoadGame (src: PDB 1.10.155): a global the shared map does not name, read through its placeholder
extern BGSSaveLoadGame* pSaveLoadGame_2;

// src: PC_PDB_2019 0x14010ec30 (ReleaseForm with its parameter); src: PDB 1.10.155 (class)
class TESDataHandler
{
public:
    void ReleaseForm(TESForm* apForm);
};

// the data handler (src: PDB 1.10.155): a global the shared map does not name, read through its placeholder
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

// src: PDB 1.10.155 (member, the dereference)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (the member at its offset)
class PlayerCharacter
{
public:
    uint8_t unknown000[0xd70];
    BGSScene* pAllowDialogueCameraScene;   // d70
    uint8_t unknown0D78[0x98];
};

// pPlayer (src: PDB 1.10.155): a global the shared map does not name, read through its placeholder
extern NiPointer<PlayerCharacter> pPlayer_2;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders. The shared map names its type for the ForEachTopicInfo
// instance below; its call operator is declared only: it runs only inside that instance.
// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter)
class QuestTopicInfoUnloader
{
public:
    BSContainer::ForEachResult operator()(TESTopicInfo* apInfo) const;
};

// src: PDB 1.10.155 (the class, its bases and members at their offsets; the size, 0x2f0)
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName
{
public:
    // src: PDB 1.10.155 (the nested functor class and its call operator)
    class ClearArraysFunctor
    {
    public:
        ClearArraysFunctor() {}

        BSContainer::ForEachResult operator()(BGSDialogueBranch* apBranch,
                                              BSTArray<TESTopic*, BSTArrayHeapAllocator>* apTopics) const;
    };

    template <class TFunctor>
    BSContainer::ForEachResult ForEachTopicInfo(const TFunctor& arFunctor) const;

    template <class TFunctor>
    void ForEachTopicArray(const TFunctor& arFunctor);

    bool QHasDialogueData() const { return ((data.usFlags >> 15) & 1) != 0; }
    bool GetStartsEnabled() const { return ((data.usFlags >> 4) & 1) != 0; }
    bool QWantDormant() const { return ((data.usFlags >> 14) & 1) != 0; }

    void FreeAllChildData(bool abForce);

    uint8_t unknown038[0xa0];
    BGSLocation* pNonDormantLocation;   // d8
    TESGlobal* pQuestCompleteXPGlobal;  // e0
    BSFixedString cSWFFile;             // e8
    QUEST_DATA data;                    // f0
    unsigned int uiEventID;             // f8
    uint8_t unknown0FC[0x4];
    BSTArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;        // 100
    BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator> m_listObjectives;   // 118
    uint8_t unknown130[0x60];
    TESCondition objConditions;             // 190
    TESCondition StoryManagerConditions;    // 198
    BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTDefaultScatterTable>
        BranchedDialogueA[2];   // 1a0
    BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicsA[6];   // 200
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;       // 290
    uint8_t unknown2A8[0x48];
};

// src: PC_PDB_2019 0x1405de630
void TESQuest::FreeAllChildData(bool abForce)
{
    if (!abForce && (!QHasDialogueData() || (GetStartsEnabled() && !QWantDormant())))
        return;

    ForEachTopicInfo(QuestTopicInfoUnloader());

    ScenesA.ForEach(
        [](BGSScene* apScene) -> BSContainer::ForEachResult
        {
            pSaveLoadGame_2->UnloadForm(apScene, false);
            return BSContainer::Continue;
        });

    data.usFlags &= 0x7fff;
    if (!abForce)
    {
        ScenesA.ForEach(
            [](BGSScene* apScene) -> BSContainer::ForEachResult
            {
                if (apScene)
                    apScene->SetSceneActive(false);
                return BSContainer::Continue;
            });
    }

    ForEachTopicArray(ClearArraysFunctor());
    for (unsigned int uiIndex = 0; uiIndex < 2; ++uiIndex)
        BranchedDialogueA[uiIndex].Clear(false);

    BSTArray<BGSScene*, BSTArrayHeapAllocator>& rScenes = ScenesA;
    BSTArrayIterator<BGSScene*> iter = rScenes.begin();
    while (iter != rScenes.end() && true)
    {
        BGSScene* pScene = *iter;
        if (pScene && pScene->pTemplateScene)
        {
            BSTSingletonSDMBase_pinstanceS_17->ReleaseForm(pScene);
            pScene->pParentQuest = 0;
            if (pPlayer_2 && pPlayer_2->pAllowDialogueCameraScene == pScene)
                pPlayer_2->pAllowDialogueCameraScene = 0;
            delete pScene;
            iter = rScenes.RemoveFast(iter);
        }
        else
        {
            ++iter;
        }
    }

    ScenesA.ForEach(
        [](BGSScene* apScene) -> BSContainer::ForEachResult
        {
            if (apScene)
            {
                if (pPlayer_2 && pPlayer_2->pAllowDialogueCameraScene == apScene)
                    pPlayer_2->pAllowDialogueCameraScene = 0;
                BSTSingletonSDMBase_pinstanceS_17->ReleaseForm(apScene);
                apScene->pParentQuest = 0;
                delete apScene;
            }
            return BSContainer::Continue;
        });

    ScenesA.Clear(true);
}
}   // namespace ns_TESQuest_FreeAllChildData
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405e7880
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_32645187 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambdas are the one TESQuest::ForEachTopicInfo passes to this ForEach instance (inside its lambda over the branch
// map) and the one TESQuest::FreeAllChildData passes to ForEachTopicInfo, which it calls.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closures'
// members, layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy (0x140011fe0);
// the game's code inlines it.// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (member, the constructors, the destructor and the comparison with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor, dereference and increment with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor);
};

// src: PDB 1.10.155 (member); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class TESTopicInfo : public TESForm
{
};

// src: PDB 1.10.155 (base, members, the member template VisitTopicInfos with its parameter); a private stand-in until
// include/ has it
class TESTopic : public TESForm
{
public:
    // Each of the topic's infos is passed to the functor while it answers Continue; its last answer is returned.
    template <class InfoFunctor>
    BSContainer::ForEachResult VisitTopicInfos(const InfoFunctor& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; eResult == BSContainer::Continue && i < uiNumTopicInfos; ++i)
            eResult = arFunc(pTopicInfosA[i]);
        return eResult;
    }

    uint8_t unknown020[0x30];
    TESTopicInfo** pTopicInfosA;  // 50
    uint8_t unknown058[0x8];
    unsigned int uiNumTopicInfos;  // 60
    uint8_t unknown064[0x14];
};

// src: PDB 1.10.155 (UnloadForm with its parameters); a private stand-in until include/ has it
class BGSSaveLoadGame
{
public:
    void UnloadForm(TESForm* apForm, bool abUnloadWhileLoadingSaveGame);
};

// pSaveLoadGame (src: PDB 1.10.155), the game's save-load manager: a global the shared map does not name, read through
// its placeholder
extern BGSSaveLoadGame* pSaveLoadGame_2;

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter; the closure's name is ours):
// FreeAllChildData's lambda, which unloads each topic info's saved changes
struct TopicInfoUnloader
{
    BSContainer::ForEachResult operator()(TESTopicInfo* apInfo) const
    {
        pSaveLoadGame_2->UnloadForm(apInfo, false);
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter; the closure's
// name is ours): the lambda inside ForEachTopicInfo's lambda, which passes every info of a topic to the functor and
// keeps the answer in the caller's result
struct TopicInfoVisitor
{
    TopicInfoVisitor(BSContainer::ForEachResult& eresult, const TopicInfoUnloader& arFunctor)
        : eresult(eresult), arFunctor(arFunctor)
    {
    }

    BSContainer::ForEachResult operator()(TESTopic* apTopic) const
    {
        eresult = apTopic->VisitTopicInfos(arFunctor);
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const TopicInfoUnloader& arFunctor;
};

// The instance is written as its explicit specialization; the body is the template's: each item is passed to the
// functor until it answers anything but Continue, which is then returned.
template <>
template <>
BSContainer::ForEachResult BSTArray<TESTopic*, BSTArrayHeapAllocator>::ForEach<TopicInfoVisitor>(
    const TopicInfoVisitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BSTArrayIterator<TESTopic*> it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_32645187
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405e8080
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_c61225d1 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambdas are the one TESQuest::ForEachTopicInfo passes to this ForEach instance (for each of its topic arrays) and
// the one TESQuest::FreeAllChildData passes to ForEachTopicInfo, which it calls.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closures'
// members, layouts)

// The heap allocator's const buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x1400248f0); the game's code inlines it.// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (member, the constructors, the destructor, the comparison, dereference and increment with their
// parameters); the copy constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, the const begin and end and the const
// member template ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor) const;
};

// src: PDB 1.10.155 (member); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class TESTopicInfo : public TESForm
{
};

// src: PDB 1.10.155 (base, members, the member template VisitTopicInfos with its parameter); a private stand-in until
// include/ has it
class TESTopic : public TESForm
{
public:
    // Each of the topic's infos is passed to the functor while it answers Continue; its last answer is returned.
    template <class InfoFunctor>
    BSContainer::ForEachResult VisitTopicInfos(const InfoFunctor& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; eResult == BSContainer::Continue && i < uiNumTopicInfos; ++i)
            eResult = arFunc(pTopicInfosA[i]);
        return eResult;
    }

    uint8_t unknown020[0x30];
    TESTopicInfo** pTopicInfosA;  // 50
    uint8_t unknown058[0x8];
    unsigned int uiNumTopicInfos;  // 60
    uint8_t unknown064[0x14];
};

// src: PDB 1.10.155 (UnloadForm with its parameters); a private stand-in until include/ has it
class BGSSaveLoadGame
{
public:
    void UnloadForm(TESForm* apForm, bool abUnloadWhileLoadingSaveGame);
};

// pSaveLoadGame (src: PDB 1.10.155), the game's save-load manager: a global the shared map does not name, read through
// its placeholder
extern BGSSaveLoadGame* pSaveLoadGame_2;

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter; the closure's name is ours):
// FreeAllChildData's lambda, which unloads each topic info's saved changes
struct TopicInfoUnloader
{
    BSContainer::ForEachResult operator()(TESTopicInfo* apInfo) const
    {
        pSaveLoadGame_2->UnloadForm(apInfo, false);
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter; the closure's
// name is ours): ForEachTopicInfo's lambda for its topic arrays, which passes every info of a topic to the functor and
// keeps the answer in the caller's result
struct TopicInfoVisitor
{
    TopicInfoVisitor(BSContainer::ForEachResult& eresult, const TopicInfoUnloader& arFunctor)
        : eresult(eresult), arFunctor(arFunctor)
    {
    }

    BSContainer::ForEachResult operator()(TESTopic* apTopic) const
    {
        eresult = apTopic->VisitTopicInfos(arFunctor);
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const TopicInfoUnloader& arFunctor;
};

// The instance is written as its explicit specialization; the body is the template's: each item is passed to the
// functor until it answers anything but Continue, which is then returned.
template <>
template <>
BSContainer::ForEachResult BSTArray<TESTopic*, BSTArrayHeapAllocator>::ForEach<TopicInfoVisitor>(
    const TopicInfoVisitor& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BSTArrayConstIterator<TESTopic*> it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_c61225d1
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405e9750
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2506c8c6 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambdas are the ones TESQuest::ForEachTopicInfo passes to this ForEachImpl instance (inside its lambda over the branch
// map) and the one TESQuest::LoadAllChildData passes to ForEachTopicInfo, which it calls.
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the function-template instance, its parameter, and the class, base, member, method, parameter
// and enumerator names, the closures' members and layouts; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (member, the constructors, the destructor and the comparison with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor, dereference and increment with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code of ForEach's instances shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    // Each item is passed to the functor until it answers anything but Continue, which is then returned.
    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};

// src: PDB 1.10.155 (member); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;  // 10
    uint8_t unknown014[0xC];
};

// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class TESTopicInfo : public TESForm
{
public:
    uint8_t unknown020[0x30];
};

// src: PDB 1.10.155 (base, members, the member template VisitTopicInfos with its parameter); a private stand-in until
// include/ has it
class TESTopic : public TESForm
{
public:
    // Each of the topic's infos is passed to the functor while it answers Continue; its last answer is returned.
    template <class InfoFunctor>
    BSContainer::ForEachResult VisitTopicInfos(const InfoFunctor& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; eResult == BSContainer::Continue && i < uiNumTopicInfos; ++i)
            eResult = arFunc(pTopicInfosA[i]);
        return eResult;
    }

    uint8_t unknown020[0x30];
    TESTopicInfo** pTopicInfosA;  // 50
    uint8_t unknown058[0x8];
    unsigned int uiNumTopicInfos;  // 60
    uint8_t unknown064[0x14];
};

// src: PDB 1.10.155 (LoadForm with its parameter); a private stand-in until include/ has it
class BGSSaveLoadGame
{
public:
    bool LoadForm(TESForm* apForm);
};

// pSaveLoadGame (src: PDB 1.10.155), the game's save-load manager: a global the shared map does not name, read through
// its placeholder
extern BGSSaveLoadGame* pSaveLoadGame_2;

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter):
// LoadAllChildData's lambda, which loads each topic info's saved changes and clears one of its form flags
class lambda_58211eaf473454fd99244719eee1abb8
{
public:
    BSContainer::ForEachResult operator()(TESTopicInfo* apInfo) const
    {
        pSaveLoadGame_2->LoadForm(apInfo);
        apInfo->iFormFlags &= ~0x200000u;  // a form flag the PDB does not name
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter): the lambda inside ForEachTopicInfo's lambda, which passes every info of a topic to the functor and
// keeps the answer in the caller's result
class lambda_72ddcbe0fd2e21d08bdaec2030b3af98
{
public:
    lambda_72ddcbe0fd2e21d08bdaec2030b3af98(BSContainer::ForEachResult& eresult, const lambda_58211eaf473454fd99244719eee1abb8& arFunctor)
        : eresult(eresult), arFunctor(arFunctor)
    {
    }

    BSContainer::ForEachResult operator()(TESTopic* apTopic) const
    {
        eresult = apTopic->VisitTopicInfos(arFunctor);
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const lambda_58211eaf473454fd99244719eee1abb8& arFunctor;
};

class BGSDialogueBranch;

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameters): ForEachTopicInfo's lambda over the branch map, which passes every topic of a branch to the visitor
// while the branch has topics, and answers with the caller's result
class lambda_2506c8c69bbaf7a62872b932d7dc615d
{
public:
    BSContainer::ForEachResult operator()(BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>* apArray) const
    {
        if (apArray)
            apArray->ForEach(lambda_72ddcbe0fd2e21d08bdaec2030b3af98(eresult, arFunctor));
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const lambda_58211eaf473454fd99244719eee1abb8& arFunctor;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

typedef BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                             BSTScatterTableDefaultKVStorage>
    TopicEntry;
typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<TopicEntry>, 8>
    TopicTraits;

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (the const iterator: its constructors, the empty-slot test, the comparison and the increment)
    struct ConstIterator
    {
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot())
                    ++pCurr;
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& aRhs) : pCurr(aRhs.pCurr), pEnd(aRhs.pEnd) {}
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

protected:
    // BSTScatterTableBase<...>::ForEachImpl over ForEachTopicInfo's lambda (src: PDB 1.10.155): the one instance this
    // unit defines; it has no shared-map name of its own.
    void ForEachImpl(const lambda_2506c8c69bbaf7a62872b932d7dc615d& aFunctor) const;

public:
    EntryType* pTable;
};

template <class TTraits>
void BSTScatterTableBase<TTraits>::ForEachImpl(const lambda_2506c8c69bbaf7a62872b932d7dc615d& aFunctor) const
{
    ConstIterator iter(pTable, this->uiSize);
    ConstIterator iterEnd(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0);
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != iterEnd)
    {
        if (eResult != BSContainer::Continue)
            break;
        eResult = aFunctor(iter.pCurr->QKey(), iter.pCurr->QValue());
        ++iter;
    }
}

template void BSTScatterTableBase<TopicTraits>::ForEachImpl(const lambda_2506c8c69bbaf7a62872b932d7dc615d& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2506c8c6
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405e9ad0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_bc51f26d {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambdas are the ones TESQuest::ForEachTopicInfo passes to this ForEachImpl instance (inside its lambda over the branch
// map) and the one TESQuest::LoadAllChildDataForAllQuests passes to ForEachTopicInfo, which it calls.
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the function-template instance, its parameter, and the class, base, member, method, parameter
// and enumerator names, the closures' members and layouts; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (member, the constructors, the destructor and the comparison with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor, dereference and increment with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code of ForEach's instances shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    // Each item is passed to the functor until it answers anything but Continue, which is then returned.
    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};

// src: PDB 1.10.155 (member); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;  // 10
    uint8_t unknown014[0xC];
};

// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class TESTopicInfo : public TESForm
{
public:
    uint8_t unknown020[0x30];
};

// src: PDB 1.10.155 (base, members, the member template VisitTopicInfos with its parameter); a private stand-in until
// include/ has it
class TESTopic : public TESForm
{
public:
    // Each of the topic's infos is passed to the functor while it answers Continue; its last answer is returned.
    template <class InfoFunctor>
    BSContainer::ForEachResult VisitTopicInfos(const InfoFunctor& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; eResult == BSContainer::Continue && i < uiNumTopicInfos; ++i)
            eResult = arFunc(pTopicInfosA[i]);
        return eResult;
    }

    uint8_t unknown020[0x30];
    TESTopicInfo** pTopicInfosA;  // 50
    uint8_t unknown058[0x8];
    unsigned int uiNumTopicInfos;  // 60
    uint8_t unknown064[0x14];
};

// src: PDB 1.10.155 (LoadForm with its parameter); a private stand-in until include/ has it
class BGSSaveLoadGame
{
public:
    bool LoadForm(TESForm* apForm);
};

// pSaveLoadGame (src: PDB 1.10.155), the game's save-load manager: a global the shared map does not name, read through
// its placeholder
extern BGSSaveLoadGame* pSaveLoadGame_2;

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter):
// LoadAllChildDataForAllQuests' lambda, which loads each topic info's saved changes and clears one of its form flags
class lambda_7d47fbdd9a8504bed856d3d07d0aebe7
{
public:
    BSContainer::ForEachResult operator()(TESTopicInfo* apInfo) const
    {
        pSaveLoadGame_2->LoadForm(apInfo);
        apInfo->iFormFlags &= ~0x200000u;  // a form flag the PDB does not name
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter): the lambda inside ForEachTopicInfo's lambda, which passes every info of a topic to the functor and
// keeps the answer in the caller's result
class lambda_2c8a76c0508413733b2b83d458e91fdf
{
public:
    lambda_2c8a76c0508413733b2b83d458e91fdf(BSContainer::ForEachResult& eresult, const lambda_7d47fbdd9a8504bed856d3d07d0aebe7& arFunctor)
        : eresult(eresult), arFunctor(arFunctor)
    {
    }

    BSContainer::ForEachResult operator()(TESTopic* apTopic) const
    {
        eresult = apTopic->VisitTopicInfos(arFunctor);
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const lambda_7d47fbdd9a8504bed856d3d07d0aebe7& arFunctor;
};

class BGSDialogueBranch;

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameters): ForEachTopicInfo's lambda over the branch map, which passes every topic of a branch to the visitor
// while the branch has topics, and answers with the caller's result
class lambda_bc51f26d83b2a5ee53f5343caef3bc4f
{
public:
    BSContainer::ForEachResult operator()(BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>* apArray) const
    {
        if (apArray)
            apArray->ForEach(lambda_2c8a76c0508413733b2b83d458e91fdf(eresult, arFunctor));
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const lambda_7d47fbdd9a8504bed856d3d07d0aebe7& arFunctor;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

typedef BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                             BSTScatterTableDefaultKVStorage>
    TopicEntry;
typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<TopicEntry>, 8>
    TopicTraits;

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (the const iterator: its constructors, the empty-slot test, the comparison and the increment)
    struct ConstIterator
    {
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot())
                    ++pCurr;
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& aRhs) : pCurr(aRhs.pCurr), pEnd(aRhs.pEnd) {}
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

protected:
    // BSTScatterTableBase<...>::ForEachImpl over ForEachTopicInfo's lambda (src: PDB 1.10.155): the one instance this
    // unit defines; it has no shared-map name of its own.
    void ForEachImpl(const lambda_bc51f26d83b2a5ee53f5343caef3bc4f& aFunctor) const;

public:
    EntryType* pTable;
};

template <class TTraits>
void BSTScatterTableBase<TTraits>::ForEachImpl(const lambda_bc51f26d83b2a5ee53f5343caef3bc4f& aFunctor) const
{
    ConstIterator iter(pTable, this->uiSize);
    ConstIterator iterEnd(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0);
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != iterEnd)
    {
        if (eResult != BSContainer::Continue)
            break;
        eResult = aFunctor(iter.pCurr->QKey(), iter.pCurr->QValue());
        ++iter;
    }
}

template void BSTScatterTableBase<TopicTraits>::ForEachImpl(const lambda_bc51f26d83b2a5ee53f5343caef3bc4f& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_bc51f26d
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405ea860
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESQuest_ForEachScene_lambda_47d8dd0d {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one TESQuest::LoadAllChildDataForAllQuests passes to this ForEachScene instance.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure,
// layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy (0x140011fe0);
// the game's code inlines it.// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (member, the constructors, the destructor and the comparison with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor, dereference and increment with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code of ForEach's instances shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    // Each item is passed to the functor until it answers anything but Continue, which is then returned.
    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};

// src: PDB 1.10.155 (member); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;  // 10
    uint8_t unknown014[0xC];
};

// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class BGSScene : public TESForm
{
};

// src: PDB 1.10.155 (LoadForm with its parameter); a private stand-in until include/ has it
class BGSSaveLoadGame
{
public:
    bool LoadForm(TESForm* apForm);
};

// pSaveLoadGame (src: PDB 1.10.155), the game's save-load manager: a global the shared map does not name, read through
// its placeholder
extern BGSSaveLoadGame* pSaveLoadGame_2;

// src: PDB 1.10.155 (member, the member template ForEachScene with its parameter); a private stand-in until include/
// has it
class TESQuest
{
public:
    template <class SceneFunctor>
    void ForEachScene(const SceneFunctor& arkFunctor);

    uint8_t unknown000[0x290];
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;  // 290
    uint8_t unknown2A8[0x48];
};

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter; the closure's name is ours):
// LoadAllChildDataForAllQuests' lambda, which loads each scene's saved changes and clears one of its form flags
struct AllQuestsSceneChangesLoader
{
    BSContainer::ForEachResult operator()(BGSScene* apScene) const
    {
        pSaveLoadGame_2->LoadForm(apScene);
        apScene->iFormFlags &= ~0x200000u;  // a form flag the PDB does not name
        return BSContainer::Continue;
    }
};

// The instance is written as its explicit specialization; the body is the template's: every scene of the quest is
// passed to the functor.
template <>
void TESQuest::ForEachScene<AllQuestsSceneChangesLoader>(const AllQuestsSceneChangesLoader& arkFunctor)
{
    ScenesA.ForEach(arkFunctor);
}
}   // namespace ns_TESQuest_ForEachScene_lambda_47d8dd0d
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405ea930
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESQuest_ForEachScene_lambda_64fa20a5 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one TESQuest::LoadAllChildData passes to this ForEachScene instance.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure,
// layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy (0x140011fe0);
// the game's code inlines it.// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (member, the constructors, the destructor and the comparison with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor, dereference and increment with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code of ForEach's instances shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    // Each item is passed to the functor until it answers anything but Continue, which is then returned.
    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};

// src: PDB 1.10.155 (member); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;  // 10
    uint8_t unknown014[0xC];
};

// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class BGSScene : public TESForm
{
};

// src: PDB 1.10.155 (LoadForm with its parameter); a private stand-in until include/ has it
class BGSSaveLoadGame
{
public:
    bool LoadForm(TESForm* apForm);
};

// pSaveLoadGame (src: PDB 1.10.155), the game's save-load manager: a global the shared map does not name, read through
// its placeholder
extern BGSSaveLoadGame* pSaveLoadGame_2;

// src: PDB 1.10.155 (member, the member template ForEachScene with its parameter); a private stand-in until include/
// has it
class TESQuest
{
public:
    template <class SceneFunctor>
    void ForEachScene(const SceneFunctor& arkFunctor);

    uint8_t unknown000[0x290];
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;  // 290
    uint8_t unknown2A8[0x48];
};

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter; the closure's name is ours):
// LoadAllChildData's lambda, which loads each scene's saved changes and clears one of its form flags
struct SceneChangesLoader
{
    BSContainer::ForEachResult operator()(BGSScene* apScene) const
    {
        pSaveLoadGame_2->LoadForm(apScene);
        apScene->iFormFlags &= ~0x200000u;  // a form flag the PDB does not name
        return BSContainer::Continue;
    }
};

// The instance is written as its explicit specialization; the body is the template's: every scene of the quest is
// passed to the functor.
template <>
void TESQuest::ForEachScene<SceneChangesLoader>(const SceneChangesLoader& arkFunctor)
{
    ScenesA.ForEach(arkFunctor);
}
}   // namespace ns_TESQuest_ForEachScene_lambda_64fa20a5
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
