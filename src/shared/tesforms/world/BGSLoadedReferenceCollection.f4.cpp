// Functions of shared/tesforms/world/BGSLoadedReferenceCollection in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <new>
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>
#include "fields/LoadedReferenceMap.h"
#include "layout/BSPointerHandle_TESObjectREFR.h"

// @f4 0x140379a70  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:46
namespace ns_LoadedReferenceMap_AddReference {
// LoadedReferenceMap::AddReference
// src: PC_PDB_2019 0x140379a70
// src: New Vegas twin LoadedReferenceMap::AddReference (fnv_decomp fallout_shared/bgsloadedreferencecollection.cpp), CC0

class HandleManager;

class BSHandleRefObject : public NiRefObject
{
public:
	uint32_t QRefCount() const { return m_uiRefCount & 0x3FF; }
};

class TESForm
{
public:
	virtual ~TESForm();
	uint32_t GetFormID() const { return formID; }

	uint8_t pad08[0xc];
	uint32_t formID;   // 14
	uint8_t pad18[0x8];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	uint32_t iBits;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}

	Handle hUntyped;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static BSPointerHandle<T> CreateHandle(T* apPtr);
};

template <class T>
inline BSPointerHandle<T> GetHandle(T* apPtr)
{
	if (apPtr && !apPtr->QRefCount())
		return BSPointerHandle<T>(BSUntypedPointerHandle_21_5_hNull);
	return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(apPtr);
}

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForWrite();
	void UnlockWrite();

	uint32_t uiWriterThread;
	volatile uint32_t uiLock;
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForWrite(); }
	static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableBase : public Traits::HashPolicyType
{
	template <class, class> friend class BSTHashMap;

private:
	void Rehash();

public:
	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const typename Traits::EntryType* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
	};

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& arValue, Functor& arFunctor);
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<Key>,
	BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
	typedef typename BSTHashMap::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

	void SetAt(Key akKey, const Value& arValue)
	{
		unsigned int uiHash = this->GetHash(akKey);
		NoOpPreviousValueFunctor kFunctor;
		while (!BSTHashMap::BSTScatterTableKernel::SetAt(this->kAllocator.pEntries, uiHash, akKey, arValue, kFunctor))
			this->Rehash();
	}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class LoadedReferenceMap
{
public:
	void AddReference(TESObjectREFR* apRef);

	BSReadWriteLock kLock;      // 00
	unsigned __int64 uiPad08;
	BSTHashMap<unsigned int, ObjectRefHandle> kReferences;    // 10
};

void LoadedReferenceMap::AddReference(TESObjectREFR* apRef)
{
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kAutoLock(kLock);
	ObjectRefHandle href = GetHandle(apRef);
	kReferences.SetAt(apRef->GetFormID(), href);
}
}   // namespace ns_LoadedReferenceMap_AddReference

// @f4 0x140379b50  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:56
namespace ns_LoadedReferenceMap_RemoveReference {
class TESObjectREFR;
void BSReadWriteLock_LockForWrite(void*);
void BSCRC32_GenerateCRC_2(void*, int, int);
void BSReadWriteLock_UnlockWrite(void*);
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void*, size_t, const void*, size_t);

struct BSReadWriteLock
{
    uint32_t uiWriterThread;
    uint32_t uiLock;
    void LockForWrite() { BSReadWriteLock_LockForWrite(this); }
    void UnlockWrite() { BSReadWriteLock_UnlockWrite(this); }
};

template <class T>
struct BSAutoWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

struct BSTScatterTableEntry
{
    uint32_t Key;
    uint32_t pad;
    BSTScatterTableEntry* pNext;
};

struct BSTHashMap
{
    uint8_t pad[0x0c];
    uint32_t uiSize;
    uint32_t uiFree;
    BSTScatterTableEntry* pTerminator;
    uint8_t pad2[0x08];
    BSTScatterTableEntry* pTable;

    __forceinline bool Remove(uint32_t key)
    {
        uint32_t crc;
        BSCRC32_GenerateCRC_2(&crc, key, 0);
        BSTScatterTableEntry* curTable = pTable;
        bool result = false;
        if (curTable != 0)
        {
            BSTScatterTableEntry* cur = &curTable[crc & (uiSize - 1)];
            if (cur->pNext != 0)
            {
                BSTScatterTableEntry* prev = 0;
            loop:
                if (cur->Key != key)
                {
                    prev = cur;
                    cur = cur->pNext;
                    if (cur != pTerminator)
                        goto loop;
                    goto done;
                }
                BSTScatterTableEntry* next = cur->pNext;
                BSTScatterTableEntry* sent = pTerminator;
                result = true;
                if (next == sent)
                {
                    if (prev != 0)
                    {
                        prev->pNext = sent;
                    }
                    cur->pNext = 0;
                }
                else
                {
                    cur->pNext = 0;
                    memcpy_s(cur, 16, next, 16);
                    next->pNext = 0;
                }
                uiFree += 1;
            }
        }
    done:
        return result;
    }
};

struct LoadedReferenceMap
{
    BSReadWriteLock Lock;
    BSTHashMap ReferenceMap;

    bool RemoveReference(TESObjectREFR* apRef);
};

bool LoadedReferenceMap::RemoveReference(TESObjectREFR* apRef)
{
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> lock(Lock);
    return ReferenceMap.Remove(((fields::LoadedReferenceMap *)apRef)->ReferenceMap_uiSize);
}
}   // namespace ns_LoadedReferenceMap_RemoveReference

// @f4 0x14037a500  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:308
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSLoadedReferenceCollection_GatherObjects {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESObjectREFR;
class HandleManager;

template <int A, int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    long uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject);
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(uint32_t n) { InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), n, sizeof(T)); }
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
    T* begin()
    {
        T* p = static_cast<T*>(this->data);
        if (!size)
            p = 0;
        return p;
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data) + size;
    }
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

enum ENUM_FORM_ID {};

class TESBoundObject;
class FindObjectIterator {
public:
    struct ObjectData {
        char pad[0x18];
    };
    ENUM_FORM_ID eFormType;
    TESBoundObject* pObject;
    BSPointerHandle<TESObjectREFR> hActivatingRef;
    BSPointerHandle<TESObjectREFR> hCurrentRef;
    float fCurrentDistanceSquared;
    BSTArray<ObjectData, BSScrapArrayAllocator> ObjectArray;
    NiPoint3 SearchCenter;
    float fSearchRadius;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct LoadedReferenceEntry {
    uint32_t first;
    BSPointerHandle<TESObjectREFR> second;
    LoadedReferenceEntry* pNext;
};

class LoadedReferenceHashMap {
public:
    class iterator {
    public:
        iterator() : entry(0), last(0) {}
        iterator(LoadedReferenceEntry* apTable, uint32_t size) : entry(0), last(0)
        {
            if (apTable) {
                entry = apTable;
                last = apTable + size;
                Skip();
            }
        }
        explicit iterator(LoadedReferenceEntry* apEnd) : entry(apEnd), last(apEnd) {}

        bool IsValid() const { return entry >= last || entry->pNext; }
        void Skip()
        {
            while (!IsValid())
                ++entry;
        }
        iterator& operator++()
        {
            do {
                ++entry;
            } while (entry < last && !entry->pNext);
            return *this;
        }
        bool operator!=(const iterator& o) const { return entry != o.entry; }
        LoadedReferenceEntry* operator->() const { return entry; }

        LoadedReferenceEntry* entry;
        LoadedReferenceEntry* last;
    };

    iterator begin() { return iterator(pTable, uiSize); }
    iterator end() { return iterator(pTable ? pTable + uiSize : 0); }

    template <class F>
    void ForEach(F& arFunctor)
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->first, it->second);
    }

    char pad00[0xc];
    uint32_t uiSize;
    char pad10[0x18];
    LoadedReferenceEntry* pTable;
};

class LoadedReferenceMap {
public:
    BSReadWriteLock Lock;
    LoadedReferenceHashMap ReferenceMap;
};

template <class T>
class ArrayIterator {
public:
    ArrayIterator(T* p) : pItem(p) {}
    ArrayIterator(const ArrayIterator& o) : pItem(o.pItem) {}
    bool operator!=(const ArrayIterator& o) const { return pItem != o.pItem; }
    ArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

typedef BSTArray<LoadedReferenceMap*, BSScrapArrayAllocator> MapArray;

// the lambda of GatherObjects: every capture by reference
struct GatherVisitor {
    BSContainer::ForEachResult operator()(uint32_t auiKey, BSPointerHandle<TESObjectREFR> ahRef) const;

    FindObjectIterator& rIterator;
    LoadedReferenceMap*& rpmap;
    MapArray& rmapArray;
    NiPointer<TESObjectREFR>& rspactivatingRef;
    unsigned int& ruiFindFlags;
};

BSContainer::ForEachResult BGSLoadedReferenceCollection_lambda_b7509ea5_operator_call(const GatherVisitor& arSelf, uint32_t auiKey, BSPointerHandle<TESObjectREFR>& arhRef);

inline BSContainer::ForEachResult GatherVisitor::operator()(uint32_t auiKey, BSPointerHandle<TESObjectREFR> ahRef) const
{
    return BGSLoadedReferenceCollection_lambda_b7509ea5_operator_call(*this, auiKey, ahRef);
}

class BGSLoadedReferenceCollection {
public:
    LoadedReferenceMap ItemsMap;
    LoadedReferenceMap WeaponsMap;
    LoadedReferenceMap AmmoMap;
    LoadedReferenceMap ContainersMap;
    LoadedReferenceMap ActorsMap;
    LoadedReferenceMap* GetFormTypeMap(ENUM_FORM_ID aeFormType);
    void GatherObjects(FindObjectIterator& arIterator, unsigned int auiFindFlags);
};

struct ObjectDistanceFunctor {
};

template <class T, class F, class A>
uint32_t ArrayPartitionRecursive(BSTArray<T, A>& arArray, const F& arFunctor, uint32_t auiFirst, uint32_t auiLast);

void ArrayQuickSortRecursive_FindObjectIterator(BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>& arArray, const ObjectDistanceFunctor& arFunctor, uint32_t auiFirst, uint32_t auiLast);


template <class T, class F, class A>
inline void ArrayQuickSort(BSTArray<T, A>& arArray, const F& aFunctor)
{
    uint32_t uiCount = arArray.size;
    if (uiCount > 1) {
        uint32_t uiLast = uiCount - 1;
        if (uiLast) {
            uint32_t uiPivot = ArrayPartitionRecursive(arArray, aFunctor, 0, uiLast);
            if (uiPivot)
                ArrayQuickSortRecursive_FindObjectIterator(arArray, aFunctor, 0, uiPivot - 1);
            if (uiPivot < arArray.size - 1)
                ArrayQuickSortRecursive_FindObjectIterator(arArray, aFunctor, uiPivot + 1, uiLast);
        }
    }
}

// src: PC_PDB_2019 0x14037a500
void BGSLoadedReferenceCollection::GatherObjects(FindObjectIterator& arIterator, unsigned int auiFindFlags)
{
    NiPointer<TESObjectREFR> spactivatingRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arIterator.hActivatingRef, spactivatingRef);
    MapArray mapArray(3);
    LoadedReferenceMap* pformTypemap = GetFormTypeMap(arIterator.eFormType);
    mapArray.Add(pformTypemap ? pformTypemap : &ItemsMap);
    if (auiFindFlags & 1)
        mapArray.Add(&ContainersMap);
    if (auiFindFlags & 6)
        mapArray.Add(&ActorsMap);
    ArrayIterator<LoadedReferenceMap*> itBegin(mapArray.begin());
    ArrayIterator<LoadedReferenceMap*> itEnd(mapArray.end());
    for (ArrayIterator<LoadedReferenceMap*>& it = itBegin; it != itEnd; ++it) {
        LoadedReferenceMap* pmap = *it;
        LoadedReferenceMap* pCur = pmap;
        GatherVisitor kVisitor = { arIterator, pmap, mapArray, spactivatingRef, auiFindFlags };
        BSAutoReadLock kLock(pCur->Lock);
        pCur->ReferenceMap.ForEach(kVisitor);
    }
    if (!(0.0f >= arIterator.fSearchRadius))
        ArrayQuickSort(arIterator.ObjectArray, ObjectDistanceFunctor());
}
}   // namespace ns_BGSLoadedReferenceCollection_GatherObjects
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14037b140  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_FindObjectIterator {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class TESForm;

// Instance data of an object, reference counted at 0x08.  src: PC_PDB_2019 (TBO_InstanceData)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    uint32_t uiRefCount;
};

// An object and its instance data.  src: PC_PDB_2019 (BGSObjectInstance), f4decomp_symbols.json (copy constructor)
class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance& arInstance);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data && !_InterlockedDecrement(reinterpret_cast<long*>(&data->uiRefCount))) {
            delete data;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// A handle to a reference.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
struct BSPointerHandle_TESObjectREFR {
    BSPointerHandle_TESObjectREFR(const BSPointerHandle_TESObjectREFR& aRhs) : iBits(aRhs.iBits) {}

    uint32_t iBits;
};

// A reference found near a point.  src: PC_PDB_2019 FindObjectIterator::ObjectData
struct FindObjectIterator_ObjectData {
    FindObjectIterator_ObjectData(const BSPointerHandle_TESObjectREFR& ahRef, const BGSObjectInstance& aObject, float afDistanceSquared)
        : hRef(ahRef), Object(aObject), fDistanceSquared(afDistanceSquared)
    {
    }

    BSPointerHandle_TESObjectREFR hRef;
    BGSObjectInstance Object;
    float fDistanceSquared;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<FindObjectIterator::ObjectData>.  src: PC_PDB_2019 0x14037b140
class Unknown_Array {
public:
    // Constructs an entry at the end from the three values; returns its index, -1 when the array cannot grow.
    // src: PC_PDB_2019 0x14037b140 (Add)
    uint32_t BSTArray_Add_FindObjectIterator(BSPointerHandle_TESObjectREFR aP0, BGSObjectInstance aP1, float aP2);

    static void Construct(FindObjectIterator_ObjectData* apItem, BSPointerHandle_TESObjectREFR aP0, BGSObjectInstance aP1, float aP2)
    {
        new (apItem) FindObjectIterator_ObjectData(aP0, aP1, aP2);
    }

    BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

uint32_t Unknown_Array::BSTArray_Add_FindObjectIterator(BSPointerHandle_TESObjectREFR aP0, BGSObjectInstance aP1, float aP2)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiAllocSize, sizeof(FindObjectIterator_ObjectData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        Construct(static_cast<FindObjectIterator_ObjectData*>(allocator.pBuffer) + index, aP0, aP1, aP2);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_FindObjectIterator

// @f4 0x14037b580  bscore/BSTArray.inl:1380
class CountedObject {
public:
    virtual ~CountedObject();

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class ObjectPointer {
public:
    ObjectPointer(const ObjectPointer& other);
    ~ObjectPointer() {
        CountedObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    CountedObject* object;
};

struct ObjectRecord;
void BGSObjectInstance_ctor(void* destination, const ObjectRecord* source);

// A weighted slot holding a counted object.
// A counted object paired with its owner key.
struct ObjectRecord {
    uint64_t pObject;
    ObjectPointer spInstanceData;
};

struct WeightedSlot {
    WeightedSlot(uint32_t id, const ObjectRecord& object, float weight) : hRef(id) {
        BGSObjectInstance_ctor(&this->object, &object);
        this->fDistanceSquared = weight;
    }

    uint32_t hRef;
    void* object;
    uint64_t Object_spInstanceData;
    float fDistanceSquared;
};

struct WeightedSlotArray {
    uint64_t pScrapHeap;
    WeightedSlot* pBuffer;
};

// Constructs count slots from start onwards, each holding id, object and weight.
void BSTArray_ConstructItems_FindObjectIterator(WeightedSlotArray* array, uint32_t start, uint32_t count, const layout::BSPointerHandle_TESObjectREFR* id, ObjectRecord object, float weight) {
    WeightedSlot* ploc = array->pBuffer + start;
    if (count) {
        size_t remaining = count;
        do {
            if (ploc) {
                new (ploc) WeightedSlot(id->iBits, object, weight);
            }
            ++ploc;
        } while (--remaining);
    }
}

// @f4 0x14037bb10  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_FindObjectIterator {
struct Manager;
struct BSReadWriteLock {
    uint32_t uiWriterThread;
    uint32_t uiLock;
};
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* ritem;
    void* arFunctor;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_FindObjectIterator(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_c66ea436(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_ForEach_FindObjectIterator(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* pcontainer = TESObjectREFR_HasContainer();
        if (pcontainer) {
            Pair pair;
            pair.ritem = BGSInventoryItem_GetScratchItem();
            pair.arFunctor = arFunctor;
            TESContainer_ForEachContainerObject_lambda_c66ea436(pcontainer, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_FindObjectIterator

// @f4 0x14037bda0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSLoadedReferenceCollection {
struct BSPointerHandle_TESObjectREFR {
    uint32_t iBits;
    BSPointerHandle_TESObjectREFR() : iBits(0) {}
    BSPointerHandle_TESObjectREFR(const BSPointerHandle_TESObjectREFR& o) : iBits(o.iBits) {}
};

struct BSTScatterTableEntry {
    uint32_t Key;
    BSPointerHandle_TESObjectREFR Value;
    BSTScatterTableEntry* pNext;

    BSTScatterTableEntry(const uint32_t& newKey, const BSPointerHandle_TESObjectREFR& newValue, BSTScatterTableEntry* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, const uint32_t* key, const BSPointerHandle_TESObjectREFR* value);
};

// src: PC_PDB_2019 0x14037bda0
bool ScatterTable::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const BSPointerHandle_TESObjectREFR* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLoadedReferenceCollection
