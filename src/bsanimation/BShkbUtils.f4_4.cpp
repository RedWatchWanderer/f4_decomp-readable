// Functions of bsanimation/BShkbUtils in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include <new>
#include <type_traits>
#include "BSNonReentrantSpinLock.h"
#include <string.h>

// @f4 0x1417043f0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BShkbUtils_CreateStateArrayFromVariables {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class hkbVariableValueSet;
class hkbBehaviorGraph {
public:
    char graphData[0x110];
    hkbVariableValueSet* m_variableValueSet;
    char runtimeState[0x92];
    bool m_isActive;

    void initVariablesBeforeActivate();
    hkbVariableValueSet* accessVariableValues() { return m_variableValueSet; }
    bool isActive() const { return m_isActive; }
};

namespace BSContainer {
    enum ForEachResult : int { kStop, kContinue };
}

template<class K, class V> struct BSTDefaultScatterTable;
template<class K, class V, template<class, class> class Table>
class BSTHashMap {
    struct Entry {
        K key;
        V value;
        Entry* next;
    };
    char hashState[12];
    unsigned capacity;
    char scatterState[24];
    Entry* entries;

    static bool IsEmpty(Entry* cur, Entry* end) { return cur < end && !cur->next; }

public:
    template<class F> void ForEach(F& visit) const {
        Entry* cur = 0;
        Entry* limit = 0;
        if (entries) {
            cur = entries;
            limit = entries + capacity;
            while (IsEmpty(cur, limit))
                ++cur;
        }
        Entry* end = entries ? entries + capacity : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (cur != end && result == BSContainer::kContinue) {
            result = visit(cur->key, cur->value);
            do {
                ++cur;
            } while (cur < limit && !cur->next);
        }
    }
};

class BSTObjectArenaScrapAllocBase {
    void* pScrapHeap;
public:
    BSTObjectArenaScrapAllocBase();
};

struct StateEntry {
    BSFixedString name;
    unsigned index;
};

class ChunkQueue : public BSTObjectArenaScrapAllocBase {
    struct Page {
        StateEntry entries[32];
        Page* next;
    };
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    StateEntry* pCurrAddPos;
    StateEntry* pCurrHeadPos;
    unsigned Size;

public:
    ChunkQueue()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~ChunkQueue();

    struct Iterator {
        StateEntry* entry;
        Page* page;
        Iterator(StateEntry* p, Page* b) : entry(p), page(b) {}
        Iterator(const Iterator& other) : entry(other.entry), page(other.page) {}
        void advance() {
            ++entry;
            if (entry >= page->entries + 32) {
                page = page->next;
                if (page)
                    entry = page->entries;
            }
        }
    };

    Iterator end() const {
        StateEntry* limit = pCurrAddPos;
        if (pCurr && limit >= pCurr->entries + 32 && pCurr->next)
            limit = pCurr->next->entries;
        return Iterator(limit, 0);
    }
    Iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
};

typedef BSTArray<BSFixedString, BSTArrayHeapAllocator> StateArray;
extern bool BSTArray_BSFixedString_BSTArrayHeapAllocator_SetSize(StateArray* self, unsigned aiNewSize);

namespace BShkbUtils {
    class CreateStateArrayFunctor {
    public:
        ChunkQueue states;
        hkbVariableValueSet* values;
        int maxIndex;
        explicit CreateStateArrayFunctor(hkbVariableValueSet* set) : values(set), maxIndex(-1) {}
        BSContainer::ForEachResult operator()(const BSFixedString& arVariableName, int aiVariableID);
    };

    // src: PC_PDB_2019 0x1417043f0
    void CreateStateArrayFromVariables(hkbBehaviorGraph& arhkbBehaviorGraph,
                                       const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& armVariableToID,
                                       StateArray& arPossibleStatesA) {
        hkbBehaviorGraph* graph = &arhkbBehaviorGraph;
        hkbVariableValueSet* values = graph ? graph->accessVariableValues() : 0;
        if (!values) {
            if (!graph || graph->isActive())
                return;
            graph->initVariablesBeforeActivate();
            values = graph->accessVariableValues();
            if (!values)
                return;
        }

        CreateStateArrayFunctor functor(values);
        armVariableToID.ForEach(functor);
        if (functor.maxIndex >= 0) {
            BSTArray_BSFixedString_BSTArrayHeapAllocator_SetSize(&arPossibleStatesA, functor.maxIndex + 1);
            ChunkQueue::Iterator it = functor.states.begin();
            ChunkQueue::Iterator end = functor.states.end();
            for (; it.entry != end.entry; it.advance())
                static_cast<BSFixedString*>(arPossibleStatesA.data)[it.entry->index] = it.entry->name;
        }
    }
}
}   // namespace ns_BShkbUtils_CreateStateArrayFromVariables
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1417064b0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSResourceAssetLoader_loadAsset {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern const char string_2[];  // the empty string

// src: PDB 1.10.155 (class hkClass: member m_name, getName; the size, 0x50)
class hkClass
{
public:
	const char* getName() const;

	const char* m_name;  // 00
	uint8_t unknown008[0x48];
};

struct hkStreamReader;
struct hkTypeInfoRegistry;

// src: PDB 1.10.155 (class hkRootLevelContainer: member and findObjectByType; the size, 0x10)
class hkRootLevelContainer
{
public:
	void* findObjectByType(const char* apTypeName, const void* apContext) const;

	uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (class template FixedLengthMemoryManagementPol: member)
template <class T, unsigned int N>
class FixedLengthMemoryManagementPol
{
public:
	T pMemberString[N];
};

// src: PDB 1.10.155 (class template BSStringT over the fixed policy: bases, members, QString, QLength, SetChar, Set; the size, 0x118)
template <class T, unsigned int N, template <class, unsigned int> class TPolicy>
class BSStringT : private TPolicy<T, N>
{
public:
	BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
	~BSStringT() {}

	const char* QString() const { return pString ? pString : string_2; }
	unsigned int QLength() const { return sLen == 0xffff ? static_cast<unsigned int>(strlen(pString)) : sLen; }
	void SetChar(unsigned __int64 aIndex, const char& aChar)
	{
		if (pString && aIndex < QLength())
		{
			pString[aIndex] = aChar;
			if (aChar == '\0')
				sLen = aIndex <= 0xffff ? static_cast<unsigned short>(aIndex) : static_cast<unsigned short>(0xffff);
		}
	}
	bool Set(const char* apString, unsigned __int64 auiLength);

	char* pString;                // 108
	unsigned short sLen;          // 110
	unsigned short sMaxLen;       // 112
	uint8_t unknown114[0x4];
};

// src: PDB 1.10.155 (class template BSStaticStringT: base)
template <unsigned int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol>
{
public:
	BSStaticStringT() {}
};

namespace FilePathUtilities
{
	// src: PC_PDB_2019 0x141b456b0
	bool Join(const char* apPath1, const char* apPath2, BSStaticStringT<260>& arOutPath);
	// src: PC_PDB_2019 0x141b459d0
	bool NormPath(const char* apPath, BSStaticStringT<260>& arOutPath, bool abResolve);
}

class BSAnimationDBData;

namespace BSResource
{
	enum ErrorCode
	{
	};

	struct Stream;

	class BSTSmartPointerIntrusiveRefCount;

	template <class T, class TWrap>
	class BSTSmartPointer;

	struct EntryBase
	{
		struct ID
		{
			uint8_t unknown000[0xc];
		};
		ID NameID;                                  // 00
		unsigned int Ctrl;                          // 0c
		void* pStream;                              // 10
	};

	template <class TData, class TCArgs>
	class Entry : public EntryBase
	{
	public:
		Entry* pNext;                               // 18
		TData Data;                                 // 20
		unsigned int UserFlags;                     // 28
		uint8_t unknown02c[0x4];
	};

	struct EntryDBBaseUtil
	{
		// src: PC_PDB_2019 0x141b6e100
		static bool ReleaseEntryAction(EntryBase* apEntry);
	};

	template <class TEntry>
	struct EntryQueue
	{
		BSNonReentrantSpinLock Lock;                // 00
		uint8_t unknown004[0x4];
		TEntry* pHead;                              // 08
		TEntry** ppTail;                            // 10

		void Push(TEntry* apEntry);
	};

	template <class TEntry>
	struct EntryBucketQueue
	{
		EntryQueue<TEntry> queues[32];              // 00
		unsigned int uiCurrentQueue;                // 300
	};

	template <class TTraits, class TDB>
	struct EntryDBTraits
	{
		struct CArgs;
	};

	template <class TEntry, class TDB>
	class RHandleType
	{
	public:
		RHandleType() : pEntry(0) {}
		~RHandleType();

		TEntry* GetPtr() const { return pEntry; }
		TEntry* operator->() const { return pEntry; }
		TEntry& operator*() const { return *pEntry; }

		TEntry* pEntry;  // 00
	};

	template <class TTraits>
	struct EntryDBBase
	{
		uint8_t unknown000[0x22700];
		EntryBucketQueue<Entry<BSAnimationDBData*, typename TTraits::CArgs> > ReleaseQueue;  // 22700

		void QueueRelease(Entry<BSAnimationDBData*, typename TTraits::CArgs>* apEntry)
		{
			// Q14: strip complete rotations by clearing the high bits with XOR to preserve the addition.
			const unsigned int next = ReleaseQueue.uiCurrentQueue + 31;
			const unsigned int uiIndex = next ^ (next & ~31u);
			ReleaseQueue.queues[uiIndex].Push(apEntry);
		}
	};

	template <class TTraits>
	class EntryDB : public EntryDBBase<EntryDBTraits<TTraits, EntryDB<TTraits> > >
	{
	};
}

namespace BShkbHkxDB
{
	struct DBTraits
	{
		class ArgsType
		{
		public:
			ArgsType(bool* apLoadedToken, const BSFixedString& arDBDataType) : pLoadedToken(apLoadedToken), DBDataType(arDBDataType)
			{
				if (pLoadedToken)
					*pLoadedToken = false;
			}
			~ArgsType() {}

			bool* pLoadedToken;          // 00
			BSFixedString DBDataType;    // 08
		};
	};

	typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs> AnimationDBEntry;
	typedef BSResource::RHandleType<AnimationDBEntry, BSResource::EntryDB<DBTraits> > AnimationDBHandle;

	// src: PC_PDB_2019 0x1414a6d10
	BSResource::ErrorCode Demand(const char* apPath, AnimationDBHandle& arHandle, bool abUnknown, const DBTraits::ArgsType& arArgs);
}

extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS;  // the entry database singleton

namespace BSResource
{
	template <class TEntry, class TDB>
	RHandleType<TEntry, TDB>::~RHandleType()
	{
		TEntry* entry = pEntry;
		if (entry)
		{
			TDB* db = BSTSingletonSDMBase_pinstanceS;
			if (EntryDBBaseUtil::ReleaseEntryAction(entry))
				db->QueueRelease(entry);
		}
	}
}

namespace BShkbHkxDBUtils
{
	// src: PC_PDB_2019 0x1414a5c70
	const BSFixedString& QhkxDBDataName();
	// BShkbHkxDBUtils::QProjecthkxDBDataName (src: PDB 1.10.155): the shared map has no name at this address.
	const BSFixedString& QProjecthkxDBDataName();
}

// src: PDB 1.10.155 (class BSAnimationDBData: virtual functions; the size, 0x8)
class BSAnimationDBData
{
public:
	virtual ~BSAnimationDBData();
	virtual const BSFixedString& GetDBDataTypeImpl() const = 0;
	virtual bool LoadImpl(const char* apPath, BSResource::BSTSmartPointer<BSResource::Stream, BSResource::BSTSmartPointerIntrusiveRefCount>& arStream) = 0;
};

// src: PDB 1.10.155 (class hkLoader: virtual functions; the size, 0x20)
class hkLoader
{
public:
	virtual ~hkLoader();
	virtual void __first_virtual_table_function__();
	virtual const hkClass* getClassType() const;
	virtual void deleteThisReferencedObject() const;
	virtual void* load(hkStreamReader* apReader, const hkClass& arClass, hkTypeInfoRegistry* apRegistry);
	virtual void* load(const char* apPath, const hkClass& arClass, hkTypeInfoRegistry* apRegistry);
	virtual void* load(hkStreamReader* apReader, const hkClass& arClass);
	virtual void* load(const char* apPath, const hkClass& arClass);
	virtual hkRootLevelContainer* load(hkStreamReader* apReader, hkTypeInfoRegistry* apRegistry);
	virtual hkRootLevelContainer* load(const char* apPath, hkTypeInfoRegistry* apRegistry);
	virtual hkRootLevelContainer* load(hkStreamReader* apReader);
	virtual hkRootLevelContainer* load(const char* apPath);

	uint8_t unknown008[0x18];
};

namespace BShkbHkxDB
{
	class ProjectDBData;

	// src: PDB 1.10.155 (class hkxDBData: bases at 0x0 and 0x20, member pContainer, QProjectData at slot 12; the size, 0x30)
	class hkxDBData : public hkLoader, public BSAnimationDBData
	{
	public:
		virtual ~hkxDBData();
		virtual ProjectDBData* QProjectData();

		hkRootLevelContainer* pContainer;  // 28
	};

	// src: PDB 1.10.155 (class ProjectDBData: member at 0x150)
	class ProjectDBData : public hkxDBData
	{
	public:
		uint8_t unknown030[0x120];
		void* unknown150;  // 150
	};
}

extern const hkClass hkbProjectDataClass_2;   // hkbProjectDataClass (src: PDB 1.10.155)
extern const hkClass hkaAnimationBindingClass_2;   // hkaAnimationBindingClass (src: PDB 1.10.155)
extern const hkClass hkaAnimationContainerClass_2;   // hkaAnimationContainerClass (src: PDB 1.10.155)
extern const hkClass hkRootLevelContainerClass_2;   // hkRootLevelContainerClass (src: PDB 1.10.155)

// src: PDB 1.10.155 (class hkaAnimationContainer: members at 0x30 and 0x38)
class hkaAnimationContainer
{
public:
	uint8_t unknown000[0x30];
	void** unknown030;  // 30
	int unknown038;     // 38
};

struct BSTArrayHeapAllocator;

template <class TMapValue, class TMapAllocator>
class BSTArray;

class hkbAssetLoader
{
public:
	virtual ~hkbAssetLoader();
	virtual void __first_virtual_table_function__();
	virtual const hkClass* getClassType() const;
	virtual void deleteThisReferencedObject() const;
	virtual void* loadAsset(const char* apRootPath, const char* apFilename, const hkClass& refClass) = 0;
	virtual void unloadAsset(const char* apRootPath, const char* apFilename) = 0;
	virtual void* loadAssetFromStream(const char* apRootPath, const char* apFilename, hkStreamReader* apStream, const hkClass& refClass) = 0;
	virtual void* loadUniqueAsset(const char* apRootPath, const char* apFilename, const hkClass& refClass);
	virtual void unloadUniqueAsset(const char* apRootPath, const char* apFilename, void* apAsset);

	uint8_t unknown008[0x8];
};

namespace
{
	// src: PDB 1.10.155 (class, bases, members, loadAsset and the other virtual functions; the size, 0x78)
	class BSResourceAssetLoader : public hkbAssetLoader
	{
	public:
		struct Entry
		{
			Entry* pNext;                                                     // 00
			BShkbHkxDB::AnimationDBHandle Handle;                             // 08
		};

	protected:
		bool AddHandle(BShkbHkxDB::AnimationDBHandle& arHandle);

	public:
		bool ReplicateLastLoadedHandle(BShkbHkxDB::AnimationDBHandle& arHandle) const;

		void* loadAsset(const char* apRootPath, const char* apFilename, const hkClass& refClass);

		uint8_t unknown010[0x48];
		Entry* pLastLoaded;                                                   // 58
		BShkbHkxDB::AnimationDBHandle ProjectHandle;                          // 60
		BSTArray<BShkbHkxDB::AnimationDBHandle, BSTArrayHeapAllocator>* pHandleA;  // 68
		bool bAttemptPopulateHandles;                                         // 70
		bool bLoadedToken;                                                    // 71
		bool bFoundLastFile;                                                  // 72
		uint8_t unknown073[0x5];
	};
}

void* BSResourceAssetLoader::loadAsset(const char* apRootPath, const char* apFilename, const hkClass& refClass)
{
	void* pResult;  // Q14: the merged result value, kept for the bytes (the PDB lists no such local)
	typedef BShkbHkxDB::DBTraits::ArgsType LoadArgs;
	// Q14: separate storage keeps the two requests in distinct stack slots.
	typedef std::aligned_storage<sizeof(LoadArgs), __alignof(LoadArgs)>::type ArgStorage;
	struct { ArgStorage binaryInput; ArgStorage textInput; } input;
	BSStaticStringT<260> sassetPath;
	BSStaticStringT<260> snormAssetPath;
	FilePathUtilities::Join(apRootPath, apFilename, sassetPath);
	if (!FilePathUtilities::NormPath(sassetPath.QString(), snormAssetPath, true))
		snormAssetPath.Set(sassetPath.QString(), 0);

	const bool bIsProjectData = refClass.getName() == hkbProjectDataClass_2.getName();
	BSResource::RHandleType<BShkbHkxDB::AnimationDBEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> > handle;
	const bool bIsAnimationBinding = refClass.getName() == hkaAnimationBindingClass_2.getName();

	if (snormAssetPath.QLength() > 0)
		snormAssetPath.SetChar(static_cast<unsigned __int64>(snormAssetPath.QLength()) - 1, 't');

	const BSFixedString& rDBDataType = bIsProjectData ? BShkbHkxDBUtils::QProjecthkxDBDataName() : BShkbHkxDBUtils::QhkxDBDataName();
	BSResource::ErrorCode eError;
	{
		LoadArgs* args = new (&input.textInput) LoadArgs(&bLoadedToken, rDBDataType);
		eError = BShkbHkxDB::Demand(snormAssetPath.QString(), handle, false, *args);
		args->~LoadArgs();
	}
	if (eError != 0)
	{
		if (snormAssetPath.QLength() > 0)
		{
			snormAssetPath.SetChar(static_cast<unsigned __int64>(snormAssetPath.QLength()) - 1, 'x');
			LoadArgs* args = new (&input.binaryInput) LoadArgs(&bLoadedToken, rDBDataType);
			eError = BShkbHkxDB::Demand(snormAssetPath.QString(), handle, false, *args);
			args->~LoadArgs();
		}
	}

	hkRootLevelContainer* pContainer = eError ? 0 : (handle.GetPtr()->Data ? static_cast<BShkbHkxDB::hkxDBData*>(handle.GetPtr()->Data)->pContainer : 0);
	bFoundLastFile = pContainer != 0;
	if (pContainer)
	{
		AddHandle(handle);
		if (bIsProjectData)
		{
			BShkbHkxDB::ProjectDBData* pProjectData = static_cast<BShkbHkxDB::hkxDBData*>(pLastLoaded->Handle.GetPtr()->Data)->QProjectData();
			if (pProjectData)
			{
				ReplicateLastLoadedHandle(ProjectHandle);
				pResult = pProjectData->unknown150;
			}
			else
				pResult = 0;
		}
		else if (refClass.getName() == hkaAnimationBindingClass_2.getName())
		{
			hkaAnimationContainer* pAnimContainer = static_cast<hkaAnimationContainer*>(pContainer->findObjectByType(hkaAnimationContainerClass_2.getName(), 0));
			if (pAnimContainer && pAnimContainer->unknown038 > 0)
				pResult = pAnimContainer->unknown030[0];
			else
				pResult = 0;
		}
		else if (refClass.getName() == hkRootLevelContainerClass_2.getName())
		{
			pResult = pContainer;
		}
		else
		{
			pResult = pContainer->findObjectByType(refClass.getName(), 0);
		}
	}
	else
		pResult = 0;
	return pResult;
}
}   // namespace ns_BSResourceAssetLoader_loadAsset
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
