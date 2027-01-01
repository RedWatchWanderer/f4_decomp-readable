// Functions of bspathfinding/BSPrecomputedNavmeshInfoPath in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string.h>
#include "shared/HashMap.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "types/BSNavmeshInfo.h"
#include "enums/BSContainer.h"
#include "types/BSPathingStreamWrite.h"
#include "BSTArray.inl"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

// @f4 0x142515090  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:34
namespace ns_BSPrecomputedNavmeshInfoPathMap_ctor {
struct BSPrecomputedNavmeshInfoPathMap
{
    char pad0[0x2C];
    unsigned int InfoToIndexMap_uiLastFree; // +0x2C
    char* InfoToIndexMap_pTerminator; // +0x30
    char pad38[0x8];
    void* InfoToIndexMap_pTable; // +0x40
};

extern void* BSTSingletonExplicit_pInstanceS_BSPrecomputedNavmeshInfoPathMap;  // the current instance
extern char BSTScatterTableKernel_deadbeef_BSNavmeshInfo_uint;   // the default settings

void BSTArrayHeapAllocator_ctor(void* array);  // the array base's constructor
void BSTArrayBase_ctor(void* array);  // the array base's constructor

// Registers the object as the current instance and initialises it: two arrays, the settings pointer and cleared
// counters; returns the object.
char* BSPrecomputedNavmeshInfoPathMap_ctor(char* object)
{
    BSPrecomputedNavmeshInfoPathMap* pThis = reinterpret_cast<BSPrecomputedNavmeshInfoPathMap*>(object);
    BSTSingletonExplicit_pInstanceS_BSPrecomputedNavmeshInfoPathMap = object;
    BSTArrayHeapAllocator_ctor(object);
    BSTArrayBase_ctor(object + 0x10);
    *reinterpret_cast<uint32_t*>(object + 0x24) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x28) = 0;
    pThis->InfoToIndexMap_uiLastFree = 0;
    pThis->InfoToIndexMap_pTerminator = &BSTScatterTableKernel_deadbeef_BSNavmeshInfo_uint;
    pThis->InfoToIndexMap_pTable = 0;
    return object;
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathMap_ctor

// @f4 0x1425150e0  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:40
namespace ns_BSPrecomputedNavmeshInfoPathMap_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ItemArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct Member20
{
    void BSTScatterTableBase_dtor_BSNavmeshInfo_uint();
};

struct BSPrecomputedNavmeshInfoPathMap;
extern BSPrecomputedNavmeshInfoPathMap* BSTSingletonExplicit_pInstanceS_BSPrecomputedNavmeshInfoPathMap;

// Singleton teardown: clears its contents, destroys the members in reverse order, then drops the instance pointer.
struct BSPrecomputedNavmeshInfoPathMap
{
    ItemArray AllPaths;
    uint64_t unk18;
    Member20 unk20;

    void BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths();
    void BSPrecomputedNavmeshInfoPathMap_dtor();
};

void BSPrecomputedNavmeshInfoPathMap::BSPrecomputedNavmeshInfoPathMap_dtor()
{
    BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths();
    unk20.BSTScatterTableBase_dtor_BSNavmeshInfo_uint();
    AllPaths.Destroy();
    BSTSingletonExplicit_pInstanceS_BSPrecomputedNavmeshInfoPathMap = 0;
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathMap_dtor

// @f4 0x142515570  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:144
namespace ns_BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths {
struct BSTScatterTableDefaultKVStorage {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};

// src: PC_PDB_2019 (BSContainer::ArrayElementDeleter<T>)
template <class T>
struct ArrayElementDeleter
{
};
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& aFunctor);

    // Frees the storage; the items are plain pointers.
    void ClearAndFree()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};


// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 10 null: the slot is free
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>, reduced)
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    // Drops every entry; the table keeps its storage.
    __forceinline void Clear()
    {
        if (pTable) {
            entry_type* pEntry = pTable;
            unsigned int uiCount = uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    char unk00[0xc];          // 00
    unsigned int uiSize;      // 0c capacity, a power of two
    unsigned int uiFree;      // 10
    unsigned int uiLastFree;  // 14
    entry_type* pTerminator;  // 18
    char unk20[8];            // 20
    entry_type* pTable;       // 28
};

typedef BSTScatterTableEntry<const BSNavmeshInfo*, unsigned int, BSTScatterTableDefaultKVStorage> NavmeshInfoIndexEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<const BSNavmeshInfo*, unsigned int, BSTScatterTableDefaultKVStorage,
                                                    BSTScatterTableDefaultHashPolicy<const BSNavmeshInfo*>,
                                                    BSTScatterTableHeapAllocator<NavmeshInfoIndexEntry>, 8> >
    NavmeshInfoIndexMap;

typedef BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoPath;

// src: PC_PDB_2019 (BSPrecomputedNavmeshInfoPathMap)
class BSPrecomputedNavmeshInfoPathMap
{
public:
    void ClearPrecomputedPaths();

    BSTArray<NavmeshInfoPath*, BSTArrayHeapAllocator> AllPaths;   // 00
    NavmeshInfoIndexMap InfoToIndexMap;                          // 18
};

// src: PC_PDB_2019 0x142515570
void BSPrecomputedNavmeshInfoPathMap::ClearPrecomputedPaths()
{
    BSContainer::ArrayElementDeleter<NavmeshInfoPath> deleter;
    AllPaths.ForEach(deleter);
    AllPaths.ClearAndFree();
    InfoToIndexMap.Clear();
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths

// @f4 0x142515600  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:158
namespace ns_BSPrecomputedNavmeshInfoPathMap_GetPrecomputedPath {
class BSNavmeshInfo;
typedef BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator> BSNavmeshInfoPath;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiStart);   // 0x141b10830
}

// One slot of the navmesh index map (BSTScatterTable entry).  (reasoned layout)
struct NavmeshIndexEntry {
    const BSNavmeshInfo* pKey;            // 0x00
    unsigned int uiIndex;                 // 0x08
    NavmeshIndexEntry* pNext;             // 0x10 (null: the slot is empty)
};

// The navmesh-to-index map (a BSTHashMap<const BSNavmeshInfo*, unsigned int>).  (reasoned layout)
struct NavmeshIndexMap {
    unsigned int uiPad00;
    unsigned int uiCapacity;              // 0x04
    unsigned int uiFree;                  // 0x08
    unsigned int uiPad0C;
    NavmeshIndexEntry* pSentinel;         // 0x10
    unsigned __int64 uiPad18;
    NavmeshIndexEntry* pEntries;          // 0x20

    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Q14: the caller's hash variable is passed in, so both lookups share one stack slot as in the original
    bool Get(const BSNavmeshInfo* apKey, unsigned int& aruiIndex, unsigned int& aruiHash) const
    {
        BSCRC32::GenerateCRC(aruiHash, reinterpret_cast<unsigned __int64>(apKey), 0);
        const NavmeshIndexEntry* pFound = 0;
        if (pEntries) {
            const NavmeshIndexEntry* pEntry = &pEntries[aruiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->pKey == apKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            aruiIndex = pFound->uiIndex;
        return bFound;
    }
};

// src: PC_PDB_2019 (class key); only what this function needs
class BSPrecomputedNavmeshInfoPathMap {
public:
    const BSNavmeshInfoPath* GetPrecomputedPath(const BSNavmeshInfo* apStart, const BSNavmeshInfo* apGoal) const;

    const BSNavmeshInfoPath** AllPaths_pBuffer;    // 0x00: row-major, one per (start, goal) pair
    unsigned __int64 uiPad08;
    unsigned int AllPaths_iSize;             // 0x10
    unsigned int uiPad14;
    unsigned __int64 uiPad18;
    NavmeshIndexMap kIndexMap;            // 0x20
};

// The precomputed path from one navmesh to another, if there is one.  src: PC_PDB_2019 0x142515600
const BSNavmeshInfoPath* BSPrecomputedNavmeshInfoPathMap::GetPrecomputedPath(const BSNavmeshInfo* apStart, const BSNavmeshInfo* apGoal) const
{
    unsigned int uiStart = 0, uiGoal = 0;
    unsigned int uiHash;
    const BSNavmeshInfoPath* pPath = 0;
    if (kIndexMap.Get(apStart, uiStart, uiHash) && kIndexMap.Get(apGoal, uiGoal, uiHash)) {
        unsigned int uiPath = kIndexMap.QSize() * uiStart + uiGoal;
        if (uiPath < AllPaths_iSize)
            pPath = AllPaths_pBuffer[uiPath];
    }
    return pPath;
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathMap_GetPrecomputedPath

// @f4 0x142515750  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:298
namespace ns_BSPrecomputedNavmeshInfoPathMap_Write {
struct ReferenceCollectionStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    unsigned __int64 metadata;
};

struct BSPathingStreamWrite
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool DoWrite(unsigned int count);
};

extern void BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath(BSPathingStreamWrite* writer, void* entry);
extern void BSPathingStream_Trait_Write_BSTHashMap_BSNavmeshInfo(BSPathingStreamWrite* writer, unsigned __int64* metadata);

// src: reasoned name; serializes the collection count, reference entries and metadata.
void SerializeReferenceCollection(ReferenceCollectionStorage* collection,
                                  BSPathingStreamWrite* arStream)
{
    unsigned int count = collection->base.size;
    arStream->DoWrite(count);
    if (count) {
        unsigned __int64 offset = 0;
        unsigned __int64 remaining = count;
        do {
            BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath(arStream, static_cast<char*>(collection->allocator.data) + offset);
            offset += 8;
        } while (--remaining);
    }
    BSPathingStream_Trait_Write_BSTHashMap_BSNavmeshInfo(arStream, &collection->metadata);
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathMap_Write

// @f4 0x1425157c0  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:307
namespace ns_BSPrecomputedNavmeshInfoPathMap_Read {
// BSPrecomputedNavmeshInfoPathMap::Read  // src: PDB 1.10.155

class BSNavmeshInfo;

// Stream used to deserialize pathing data.  src: PDB 1.10.155
struct BSPathingStreamRead;
struct BSPathingStreamReadVtbl {
    bool (__fastcall *DoRead)(BSPathingStreamRead*, void*);
    bool (__fastcall *DoRead_2)(BSPathingStreamRead*, float*);
    bool (__fastcall *DoRead_3)(BSPathingStreamRead*, unsigned __int64*);
    bool (__fastcall *DoRead_4)(BSPathingStreamRead*, __int64*);
    bool (__fastcall *DoRead_5)(BSPathingStreamRead*, unsigned int*);
};
struct BSPathingStreamRead {
    BSPathingStreamReadVtbl* vtable;
};

// BSContainer::ArrayElementDeleter<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>>
// deletes every element it is handed; the object itself is empty.  src: PDB 1.10.155
struct ArrayElementDeleter;

// BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>: the paths of one info.  src: PDB 1.10.155
struct NavmeshInfoPathArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTArray<BSTArray<BSNavmeshInfo const*>*, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct NavmeshInfoPathList : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable>: the info to path index
// map that follows the path list.  Only its address is needed here.  src: PDB 1.10.155
struct NavmeshInfoIndexMap {
    unsigned char abStorage[0x30];
};

// BSPrecomputedNavmeshInfoPathMap  src: PDB 1.10.155
struct BSPrecomputedNavmeshInfoPathMap {
    NavmeshInfoPathList AllPaths;        // 0x00
    NavmeshInfoIndexMap InfoToIndexMap;  // 0x18
    void Read(BSPathingStreamRead& arStream);
};

// BSTArrayHeapAllocator::Deallocate  src: PDB 1.10.155
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* apAllocator);
// BSTArray<T, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<T>>  src: PDB 1.10.155
extern "C" void BSTArray_ForEach_BSPrecomputedNavmeshInfoPath(NavmeshInfoPathList* apArray, ArrayElementDeleter* apDeleter);
// BSTArray<T, BSTArrayHeapAllocator>::SetSize  src: PDB 1.10.155
extern "C" void BSTArray_SetSize_BSNavmeshInfo(NavmeshInfoPathList* apArray, unsigned int auiSize);
// BSPathingStream::Trait<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>*>::Read  src: PDB 1.10.155
extern "C" void BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read(BSPathingStreamRead* apStream, NavmeshInfoPathArray** apPath);
// BSPathingStream::Trait<BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable>>::Read  src: PDB 1.10.155
extern "C" bool BSPathingStream_Trait_Read_BSNavmeshInfo(BSPathingStreamRead* apStream, NavmeshInfoIndexMap* apMap);

void BSPrecomputedNavmeshInfoPathMap::Read(BSPathingStreamRead& arStream)
{
    {
        unsigned int uiCount;

        BSTArray_ForEach_BSPrecomputedNavmeshInfoPath(&AllPaths, (ArrayElementDeleter*)&uiCount);

        unsigned int uiIndex = 0;
        if (AllPaths.data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(&AllPaths);
            AllPaths.size = 0;
        }

        arStream.vtable->DoRead_5(&arStream, &uiCount);
        BSTArray_SetSize_BSNavmeshInfo(&AllPaths, uiCount);

        for (uiIndex = 0; uiIndex < uiCount; ++uiIndex) {
            BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read(&arStream, (NavmeshInfoPathArray**)AllPaths.data + uiIndex);
        }
    }

    BSPathingStream_Trait_Read_BSNavmeshInfo(&arStream, &InfoToIndexMap);
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathMap_Read

// @f4 0x142515e90  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:425
namespace ns_BSPrecomputedNavmeshInfoPathUtils_MergePaths_BSTArray {
class BSNavmeshInfo;
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    long uiRefCount;
};
struct DoorPtr {
    BSPathingDoor* ptr;
    DoorPtr() : ptr(0) {}
    DoorPtr(const DoorPtr& other) : ptr(other.ptr) {
        if (other.ptr) _InterlockedIncrement(&other.ptr->uiRefCount);
    }
    ~DoorPtr() throw() { BSPathingDoor* door = ptr; if (door && !_InterlockedDecrement(&door->uiRefCount)) delete door; }
};
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase*, ScrapFunctor&, unsigned, unsigned) throw();
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* Data() const { return static_cast<T*>(this->data); }
    const T& operator[](unsigned i) const { return Data()[i]; }
    __forceinline unsigned Grow() {
        unsigned cap = this->capacity;
        ScrapFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
        unsigned i = BSTArrayBase_AddUninitialized(this, f, cap, sizeof(T));
        f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        return i;
    }
    __forceinline void Add(const T& value) {
        unsigned i = Grow();
        if (i != ~0u) new (Data() + i) T(value);
    }
    __forceinline void Add() {
        unsigned i = Grow();
        new (Data() + i) T();
    }
    __forceinline ~BSTArray() throw() {
        T* p = Data();
        if (p) {
            for (unsigned i = 0, n = size; i < n; ++i, ++p) p->~T();
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};
struct BSScrapNavmeshInfoPath {
    BSTArray<const BSNavmeshInfo*, BSScrapArrayAllocator> Infos;
    BSTArray<DoorPtr, BSScrapArrayAllocator> Doors;
    BSScrapNavmeshInfoPath() throw();
};
extern bool BSPrecomputedNavmeshInfoPathUtils_ReversePath(const BSScrapNavmeshInfoPath&, BSScrapNavmeshInfoPath&) throw();
namespace BSPrecomputedNavmeshInfoPathUtils {
// src: PC_PDB_2019 0x142515e90
bool MergePaths(const BSScrapNavmeshInfoPath& arPathToStart,
                const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>& arPrecomputedPath,
                const BSScrapNavmeshInfoPath& arPathToGoal,
                BSScrapNavmeshInfoPath& arOutPath) {
    BSScrapNavmeshInfoPath pathFromGoal;
    bool success = BSPrecomputedNavmeshInfoPathUtils_ReversePath(arPathToGoal, pathFromGoal);
    if (success) {
        unsigned startEnd = arPathToStart.Infos.size;
        unsigned middleBegin = 0, middleEnd = arPrecomputedPath.size;
        unsigned goalBegin = 0, goalEnd = pathFromGoal.Infos.size;
        while (middleBegin < middleEnd && startEnd && arPrecomputedPath[middleBegin] == arPathToStart.Infos[startEnd - 1]) {
            ++middleBegin;
            --startEnd;
        }
        --middleBegin;
        while (middleEnd > middleBegin && goalBegin < goalEnd && arPrecomputedPath[middleEnd - 1] == pathFromGoal.Infos[goalBegin]) {
            ++goalBegin;
            --middleEnd;
        }
        --goalBegin;
        for (unsigned i = 0; i < startEnd; ++i) {
            arOutPath.Infos.Add(arPathToStart.Infos[i]);
            arOutPath.Doors.Add(arPathToStart.Doors[i]);
        }
        for (unsigned i = middleBegin; i < middleEnd; ++i) {
            arOutPath.Infos.Add(arPrecomputedPath[i]);
            arOutPath.Doors.Add();
        }
        for (unsigned i = goalBegin; i < goalEnd - 1; ++i) {
            arOutPath.Infos.Add(pathFromGoal.Infos[i]);
            arOutPath.Doors.Add(pathFromGoal.Doors[i]);
        }
        arOutPath.Infos.Add(pathFromGoal.Infos[goalEnd - 1]);
    }
    return success;
}
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathUtils_MergePaths_BSTArray

// @f4 0x142516340  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BSNavmeshInfo {
struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArray_ForEach_BSPrecomputedNavmeshInfoPath(Array* array, uint32_t* scratch);

// Empties the array: runs BSTArray_ForEach_BSPrecomputedNavmeshInfoPath on it, then frees the block when asked and sets the size to 0.
void ClearArray_BSNavmeshInfo(Array* array, bool abFreeMemory)
{
    uint32_t scratch;
    BSTArray_ForEach_BSPrecomputedNavmeshInfoPath(array, &scratch);
    if (array->data) {
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_ClearArray_BSNavmeshInfo

// @f4 0x1425163e0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSPrecomputedNavmeshInfoPath {
class BSNavmeshInfo;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in an array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const BSNavmeshInfo** item) : item(item) {}
    const BSNavmeshInfo*& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const BSNavmeshInfo** item;
};

class Unknown_DestArray;

// BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>::SetSize.  src: f4decomp_symbols.json
bool BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetSize_BSPrecomputedNavmeshInfoPath(Unknown_DestArray* array, uint32_t size);

// A BSTArray<const BSNavmeshInfo*> on the heap allocator.
class Unknown_DestArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const BSNavmeshInfo*& operator[](uint32_t index) { return static_cast<const BSNavmeshInfo**>(data)[index]; }
};

// A BSScrapArray<const BSNavmeshInfo*>.
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        const BSNavmeshInfo** first = nullptr;
        if (size) {
            first = static_cast<const BSNavmeshInfo**>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        const BSNavmeshInfo** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BSNavmeshInfo**>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Copies every item of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_BSPrecomputedNavmeshInfoPath(Unknown_DestArray& arDestArray);
};

bool Unknown_Array::BSTArray_CopyTo_BSPrecomputedNavmeshInfoPath(Unknown_DestArray& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_SetSize_BSPrecomputedNavmeshInfoPath(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(const BSNavmeshInfo*))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t originalSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < originalSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(const BSNavmeshInfo*));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) const BSNavmeshInfo*(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSPrecomputedNavmeshInfoPath

// @f4 0x142516560  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BSPrecomputedNavmeshInfoPath {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern unsigned int MemoryManager_Instance_uiinitFence;   // its initialisation state (2 = ready)

class MemoryManager
{
public:
	static MemoryManager& GetSingleton()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return MemoryManager_Instance_cbuffer;
	}
	void Deallocate(void* apMemory, bool abAligned);

protected:
	static void UpdateInitState(char* apManager, unsigned int* apState);
};

namespace BSContainer
{
	enum ForEachResult
	{
		Stop = 0,
		Continue = 1
	};

	template <class T> struct ArrayElementDeleter
	{
		__forceinline ForEachResult operator()(T*& arpElement)
		{
			delete arpElement;
			return Continue;
		}
	};
}

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator, called by placeholder as BSTArray.h asks.
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
	struct iterator
	{
		T* p;
		iterator(T* ap) : p(ap) {}
		bool operator!=(const iterator& o) const { return p != o.p; }
		iterator& operator++() { ++p; return *this; }
		T& operator*() const { return *p; }
	};

	static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

	~BSTArray()
	{
		if (this->data)
		{
			this->Deallocate();
			this->size = 0;
		}
		BSTArrayBase_dtor(this);
		BSTArrayHeapAllocator_dtor(this);
	}

	iterator begin() { return !this->size ? 0 : (T*)this->data; }
	iterator end() { return !this->size ? 0 : (T*)this->data + this->size; }

	template <class F> BSContainer::ForEachResult ForEach(F& functor)
	{
		for (auto& element : *this)
		{
			if (functor(element) == BSContainer::Stop)
				return BSContainer::Stop;
		}
		return BSContainer::Continue;
	}
};

namespace BGSCharacterTint { class Template { public: class Entry; }; }

// src: PC_PDB_2019 0x142516560
template BSContainer::ForEachResult BSTArray<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator> > >(BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator> >& functor);
}   // namespace ns_BSTArray_ForEach_BSPrecomputedNavmeshInfoPath

// @f4 0x142516630  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_BSPrecomputedNavmeshInfoPathMap {
struct Visitor {
    void (**vtbl)(...);
    uint32_t Visit(uint64_t key) {
        return reinterpret_cast<uint32_t (*)(Visitor*, uint64_t)>(vtbl[1])(this, key);
    }
};
struct BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int {
    uint64_t Key;
    uint64_t val;
    BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int* pNext;
};

struct Iter {
    BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int* cur;
    BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int* end;

    Iter(BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTScatterTableBase {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x142516630
void TraverseEntries(BSTScatterTableBase* table, Visitor** aFunctor) {
    Iter it = table->Begin();
    BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = (*aFunctor)->Visit(it.cur->Key);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSPrecomputedNavmeshInfoPathMap

// @f4 0x1425166d0  bscore/bsthashmaputils.h:141
namespace ns_BSContainer_ForEachKey_BSNavmeshInfo {
struct Visitor {
    void (**vtbl)(...);
    uint32_t Visit(uint64_t key) {
        return reinterpret_cast<uint32_t (*)(Visitor*, uint64_t)>(vtbl[1])(this, key);
    }
};
struct BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int {
    uint64_t Key;
    uint64_t val;
    BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int* pNext;
};

struct Iter {
    BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int* cur;
    BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int* end;

    Iter(BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTHashMap_BSNavmeshInfo_ptr_unsigned_int_BSTDefaultScatterTable {
    uint8_t pad0[0xC];
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1425166d0
void TraverseEntries(BSTHashMap_BSNavmeshInfo_ptr_unsigned_int_BSTDefaultScatterTable* arHashMap, Visitor* arFunctor) {
    Iter it = arHashMap->Begin();
    BSTScatterTableEntry_BSNavmeshInfo_ptr_unsigned_int* end = arHashMap->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = arFunctor->Visit(it.cur->Key);
        it.Advance();
    }
}
}   // namespace ns_BSContainer_ForEachKey_BSNavmeshInfo

// @f4 0x142516770  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableKernel::GetAt(const BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableEntry*, unsigned int, const BSNavmeshInfo* const&, unsigned int&) const;

// @f4 0x1425167e0  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableBase::KillTable(void (&)(const BSNavmeshInfo* const&, const unsigned int&), bool);

// @f4 0x1425168a0  bspathfinding/bspathingstream.h:122
namespace ns_BSPathingStreamRead_Read_BSNavmeshInfo {
// BSPathingStreamRead_Read_BSNavmeshInfo: ask the target for a count through its fifth virtual slot, set the
// list up for that many entries, then hand every entry to BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read.

struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual bool DoRead(uint32_t* count);
};

struct BSTArray_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
};

extern void BSTArray_SetSize_BSNavmeshInfo(void* list, uint32_t count);
extern void BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read(void* target, void* item);

bool BSPathingStreamRead_Read_BSNavmeshInfo(BSPathingStreamRead* target, BSTArray_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator__ptr* arRetVal) {
    uint32_t count;
    target->DoRead(&count);
    BSTArray_SetSize_BSNavmeshInfo(arRetVal, count);
    for (uint32_t i = 0; i < count; ++i) {
        BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read(target, &arRetVal->pBuffer[i]);
    }
    return true;
}
}   // namespace ns_BSPathingStreamRead_Read_BSNavmeshInfo

// @f4 0x142516930  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableKernel::SetAt(BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableEntry*, unsigned int, const BSNavmeshInfo* const&, const unsigned int&, BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x142516aa0  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableBase::SetAtImpl(const BSNavmeshInfo* const&, const unsigned int&, BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x142516b30  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSNavmeshInfo {
struct BSPathingStreamWrite
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual bool DoWrite(uint32_t count) = 0;
};

struct BSTArray_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator__ptr
{
    void** pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

void BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath(BSPathingStreamWrite* object, void* entry);

bool BSPathingStreamWrite_Write_BSNavmeshInfo(BSPathingStreamWrite* object, BSTArray_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator__ptr* arVal)
{
    uint32_t count = arVal->iSize;
    object->DoWrite(count);
    for (uint32_t i = 0; i < count; ++i)
        BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath(object, &arVal->pBuffer[i]);
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSNavmeshInfo

// @f4 0x142516b90  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator {
struct BSPathingStreamWrite {
    void** vtable;
};

struct BSTArray_BSNavmeshInfo_ptr {
    uint8_t unk00[0x10];
    uint32_t iSize;
};

extern "C" bool BSPathingStreamWrite_Write_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator(BSPathingStreamWrite* self, BSTArray_BSNavmeshInfo_ptr* arVal)
{
    uint32_t count = arVal->iSize;
    reinterpret_cast< ::BSPathingStreamWrite*>(self)->DoWrite(count);
    if (count != 0) {
        uint64_t offset = 0;
        uint64_t rsi = count;
        do {
            void** data = *reinterpret_cast<void***>(arVal);
            void* item = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(data) + offset);
            uint32_t value = 0;
            if (item != nullptr) {
                value = *reinterpret_cast<uint32_t*>(item);
            }
            reinterpret_cast< ::BSPathingStreamWrite*>(self)->DoWriteNumericID(value);
            offset += 8;
            --rsi;
        } while (rsi != 0);
    }
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator

// @f4 0x142516c30  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSNavmeshInfo {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSNavmeshInfo: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSNavmeshInfo(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSNavmeshInfo

// @f4 0x142516c50  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_ctor_BSPrecomputedNavmeshInfoPath {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_ctor_BSPrecomputedNavmeshInfoPath: construct the array allocator and base, then return it.
void* BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_ctor_BSPrecomputedNavmeshInfoPath(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_ctor_BSPrecomputedNavmeshInfoPath

// @f4 0x142516de0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSNavmeshInfo {
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocator;  // BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSNavmeshInfo();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArray::BSTArray_dtor_BSNavmeshInfo()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSNavmeshInfo

// @f4 0x142516e20  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor_BSPrecomputedNavmeshInfoPath {
struct BSNavmeshInfo;  // BSNavmeshInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>
struct BSNavmeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor_BSPrecomputedNavmeshInfoPath();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshInfoPtrArray::BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor_BSPrecomputedNavmeshInfoPath()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_dtor_BSPrecomputedNavmeshInfoPath

// @f4 0x142516ec0  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableBase::~BSTScatterTableBase();

// @f4 0x142517080  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_operator_call_BSNavmeshInfo {
extern "C" void BSTArrayBase_dtor(void* base);
extern "C" void BSTArrayHeapAllocator_dtor(void* array);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* flag);
extern "C" void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

// A heap-backed array of records.
// src: reasoned name
struct RecordArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// Destroys the array and frees its storage.
// src: reasoned name
int DestroyRecordArray(void* unused, RecordArray* apThing)
{
    if (apThing != NULL) {
        if (apThing->allocator.data != NULL) {
            apThing->allocator.Deallocate();
            apThing->base.size = 0;
        }
        BSTArrayBase_dtor(&apThing->base);
        BSTArrayHeapAllocator_dtor(apThing);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_operator_call_BSNavmeshInfo

// @f4 0x142517100
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_BSPrecomputedNavmeshInfoPath {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct BSTArray_BSNavmeshInfo_ptr {
    BSTArrayHeapAllocator allocator;
    uint32_t iSize;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_BSPrecomputedNavmeshInfoPath(BSTArray_BSNavmeshInfo_ptr* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->iSize = 0;
    }
    BSTArrayBase_dtor(&object->iSize);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_BSPrecomputedNavmeshInfoPath

// @f4 0x142517180
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSNavmeshInfo_BSTScatterTableDefaultKVStorage {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSNavmeshInfo_BSTScatterTableDefaultKVStorage(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSNavmeshInfo_BSTScatterTableDefaultKVStorage

// @f4 0x1425171d0
namespace ns_BSPrecomputedNavmeshInfoPathMap_INavmeshInfoVisitor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSPrecomputedNavmeshInfoPathMap_INavmeshInfoVisitor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSPrecomputedNavmeshInfoPathMap_INavmeshInfoVisitor_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSPrecomputedNavmeshInfoPathMap_INavmeshInfoVisitor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathMap_INavmeshInfoVisitor_scalar_deleting_dtor

// @f4 0x142517220  bscore/BSTArray.inl:584
template unsigned int BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>::Add(const BSNavmeshInfo* const&);

// @f4 0x142517280  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSPrecomputedNavmeshInfoPath {
class BSPathingDoor;

struct DoorPtr
{
    BSPathingDoor* pPtr;
};

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    DoorPtr* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

uint32_t BSTArray_Add_BSPrecomputedNavmeshInfoPath(ScrapArray* array, DoorPtr&& amValue)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t iindex = array->base.AddUninitialized(functor, capacity, sizeof(DoorPtr));
    DoorPtr* ploc = array->data + iindex;
    if (ploc) {
        ploc->pPtr = amValue.pPtr;
        amValue.pPtr = 0;
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSPrecomputedNavmeshInfoPath

// @f4 0x1425172f0  bscore/BSTArray.inl:714
namespace ns_BSTArray_AddN {
struct Elem
{
    Elem(const Elem& other) : p(other.p) {}
    void* p;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

uint32_t BSTArray_AddN(Array* self, const Elem& aValue, uint32_t aiHowMany)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t oldSize = self->base.size;
    uint32_t ipreviousSize;
    if (!BSTArrayBase_SetAllocSize(&self->base, functor, self->capacity, oldSize + aiHowMany, 8)) {
        ipreviousSize = 0xffffffff;
    } else {
        Elem* item = (Elem*)self->data + self->base.size;
        for (uint32_t i = 0; i < aiHowMany; ++i, ++item)
            new (item) Elem(aValue);
        self->base.size += aiHowMany;
        ipreviousSize = oldSize;
    }
    return ipreviousSize;
}
}   // namespace ns_BSTArray_AddN

// @f4 0x1425173a0  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BSNavmeshInfo const*, unsigned int, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const*, unsigned int, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x142517470  bscore/BSTArray.inl:1188
template void BSTArray<BSTArray<BSNavmeshInfo const*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1425174a0  bscore/BSTArray.inl:1188
template void BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x142517540  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const*, unsigned int, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSNavmeshInfo const*, unsigned int, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x142517640  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableEntry* BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableKernel::GetAt(const BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableEntry*, unsigned int, const BSNavmeshInfo* const&) const;

// @f4 0x1425176c0  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableBase::GetAtImpl(const BSNavmeshInfo* const&, unsigned int&) const;

// @f4 0x142517780  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableEntry* BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableEntry*);

// @f4 0x142517870  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableKernel::NoOpFunctor(const BSNavmeshInfo* const&, const unsigned int&);

// @f4 0x142517880  bscore/BSTArray.inl:367
struct Object
{
    uint8_t unk00[0x8];
    uint32_t iAllocSize; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_QAllocSize(const Object* object)
{
    return object->iAllocSize;
}

// @f4 0x142517890  bscore/BSTScatterTable.h:1615
template const BSNavmeshInfo* const& BSTScatterTableDefaultKVStorage<BSNavmeshInfo const*, unsigned int>::QKey() const;

// @f4 0x1425178a0  bscore/BSTScatterTable.h:77
template const BSNavmeshInfo* const& BSTScatterTableEntry<BSNavmeshInfo const*, unsigned int, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x1425178b0  bscore/bsthashmap.h:309
template unsigned int BSTHashMap<BSNavmeshInfo const*, unsigned int>::MapBase::QSize() const;

// @f4 0x1425178c0  bscore/BSTScatterTable.h:1243
template unsigned int BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableBase::QSizeImpl() const;

// @f4 0x1425178d0  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableEntry* BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableKernel::QTerminatorAddr();

// @f4 0x1425178e0  bscore/BSTScatterTable.h:1616
template const unsigned int& BSTScatterTableDefaultKVStorage<BSNavmeshInfo const*, unsigned int>::QValue() const;

// @f4 0x1425178f0  bscore/BSTScatterTable.h:78
template const unsigned int& BSTScatterTableEntry<BSNavmeshInfo const*, unsigned int, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x142517a20  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_Read_BSTArray_BSNavmeshInfo {
// A source object whose vtable supplies the number of items to collect.  src: vtable slot +0x20
struct BSPathingStreamRead {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual bool DoRead(uint32_t* count) = 0;
};

// A pointer array whose elements are handed to the collector one by one.
struct BSTArray_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator__ptr {
    void** pBuffer;
};

void BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read(BSPathingStreamRead* self, void** item);
void BSTArray_SetSize_BSNavmeshInfo(BSTArray_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator__ptr* array, uint32_t count);

// src: reasoned from the call graph -- gathers item pointers from a source into an array.
bool CollectItemPointers(BSPathingStreamRead* self, BSTArray_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator__ptr* arRetVal)
{
    uint32_t isize;
    self->DoRead(&isize);
    BSTArray_SetSize_BSNavmeshInfo(arRetVal, isize);
    for (uint32_t i = 0; i < isize; ++i)
        BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read(self, &arRetVal->pBuffer[i]);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSTArray_BSNavmeshInfo

// @f4 0x142517a90  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read_BSPrecomputedNavmeshInfoPath_2 {
class BSNavmeshInfo;

class BSNavmeshInfoMap
{
public:
    virtual void Dummy0();
    virtual void GetNavMeshInfoFixID();
    virtual const BSNavmeshInfo* GetInfo(uint32_t auiID);
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;     // BSNavmeshInfoMap::pInstanceS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);
    T* GetData() const { return (T*)this->data; }
};

class BSPathingStreamRead
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void DoRead(uint32_t& arValue);           // 0x20
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void DoReadNumericID(uint32_t& arValue);           // 0x60
};

struct BSPathingStream
{
    template <class T> struct Trait;
};

template <>
struct BSPathingStream::Trait<BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator> >
{
    static bool Read(BSPathingStreamRead& arStream, BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>& arRetVal);
};

// src: PC_PDB_2019 0x142517a90
bool BSPathingStream::Trait<BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator> >::Read(BSPathingStreamRead& arStream, BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>& arRetVal)
{
    uint32_t isize;
    arStream.DoRead(isize);
    arRetVal.SetSize(isize);
    for (uint32_t i = 0; i < isize; i++)
    {
        const BSNavmeshInfo** slot = &arRetVal.GetData()[i];
        uint32_t id = 0;
        arStream.DoReadNumericID(id);
        if (id)
            *slot = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetInfo(id);
        else
            *slot = 0;
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Read_BSPrecomputedNavmeshInfoPath_2

// @f4 0x142517b30  bspathfinding/bspathingstreamhelper.h:289
namespace ns_BSPathingStream_Trait_Read_BSNavmeshInfo_uint {
class BSNavmeshInfo;
extern void BSCRC32_GenerateCRC_uint64(unsigned *, const BSNavmeshInfo *, unsigned);
template <class T> struct NavInfoTable {
  struct Entry {
    const BSNavmeshInfo *key;
    T value;
    Entry *next;
    Entry(const BSNavmeshInfo *source, const T &data, Entry *link)
        : key(source), value(data), next(link) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const BSNavmeshInfo *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};

class BSPathingStreamRead {
public:
  virtual void Unk00();
  virtual void ReadByte();
  virtual void ReadShort();
  virtual void ReadInt();
  virtual void DoRead(unsigned &);
  virtual void ReadFloat();
  virtual void ReadVector();
  virtual void ReadString();
  virtual void ReadValue8();
  virtual void ReadValue9();
  virtual void ReadValue10();
  virtual void ReadValue11();
  virtual void DoReadNumericID(unsigned &);
};
class BSNavmeshInfoMap {
public:
  virtual ~BSNavmeshInfoMap();
  virtual void Clear();
  virtual const BSNavmeshInfo *Get(unsigned id);
};
extern BSNavmeshInfoMap *BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
struct BSTDefaultScatterTable {};
template <class K, class V, class Policy> class BSTHashMap {
public:
  void *policy;
  NavInfoTable<V> table;
};
class BSPathingStream {
public:
  template <class T> class Trait;
};
typedef BSTHashMap<const BSNavmeshInfo *, unsigned, BSTDefaultScatterTable>
    NavInfoMap;
template <> class BSPathingStream::Trait<NavInfoMap> {
public:
  static bool Read(BSPathingStreamRead &arStream, NavInfoMap &arRetVal);
};
extern void BSTScatterTableKernel_NoOpFunctor_BSNavmeshInfo_uint(const BSNavmeshInfo *const &, const unsigned &);
extern void BSTScatterTableBase_Rehash_BSNavmeshInfo_uint(NavInfoTable<unsigned> *);

// src: PC_PDB_2019 0x142517b30
bool BSPathingStream::Trait<NavInfoMap>::Read(BSPathingStreamRead &arStream,
                                              NavInfoMap &arRetVal) {
  NavInfoTable<unsigned> &map = arRetVal.table;
  typedef NavInfoTable<unsigned>::Entry Entry;
  Entry *entry = map.entries;
  if (entry) {
    for (unsigned remaining = map.capacity; remaining--; ++entry) {
      if (entry->next) {
        BSTScatterTableKernel_NoOpFunctor_BSNavmeshInfo_uint(entry->key, entry->value);
        entry->next = 0;
      }
    }
  } else {
    map.capacity = 0;
  }
  map.freeIndex = map.freeCount = map.capacity;
  unsigned isize;
  arStream.DoRead(isize);
  for (unsigned i = 0; i < isize; ++i) {
    unsigned id = 0;
    arStream.DoReadNumericID(id);
    const BSNavmeshInfo *key = id ? BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->Get(id) : 0;
    unsigned val;
    arStream.DoRead(val);
    unsigned firstHash;
    BSCRC32_GenerateCRC_uint64(&firstHash, key, 0);
    const unsigned hash = firstHash;

    for (;;) {
      Entry *cells = map.entries;
      if (cells) {
        const unsigned mask = map.capacity - 1;
        Entry *entry = cells + (size_t(hash) & mask);
        if (!entry->next) {
          new (entry) Entry(key, val, map.sentinel);
          --map.freeCount;
          break;
        }
        if (map.updateExisting(entry, key, val))
          break;
        Entry *slot = map.getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32_GenerateCRC_uint64(&homeHash, entry->key, 0);
          Entry *home = cells + (size_t(homeHash) & (map.capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, val, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            new (entry) Entry(key, val, map.sentinel);
          }

          break;
        }
      }
      BSTScatterTableBase_Rehash_BSNavmeshInfo_uint(&map);
    }
  }
  return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSNavmeshInfo_uint

// @f4 0x142517da0  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableBase::Rehash();

// @f4 0x142517eb0  bscore/BSTArray.inl:451
template bool BSTArray<BSTArray<BSNavmeshInfo const*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);

// @f4 0x142517ef0  bscore/BSTArray.inl:451
template bool BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);

// @f4 0x142517f40  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableKernel::SetAt(BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableEntry*, unsigned int, BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableEntry*);

// @f4 0x142518090  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BSNavmeshInfo const*, unsigned int>::TableBase::SetAtImpl(const BSNavmeshInfo* const&, const unsigned int&);

// @f4 0x142518120  bscore/BSTArray.inl:380
template bool BSTArray<BSTArray<BSNavmeshInfo const*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>::SetSize(unsigned int);

// @f4 0x1425181b0  bscore/BSTArray.inl:380
template bool BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>::SetSize(unsigned int);

// @f4 0x142518270  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:240
namespace ns_BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath {
struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

void BSTArrayHeapAllocator_ctor(void* allocator) throw();
void BSTArrayBase_ctor(void* base) throw();
void BSTArrayBase_dtor(void* base) throw();
void BSTArrayHeapAllocator_dtor(void* allocator) throw();

struct Item
{
    uint32_t id;
};

class BSPathingStreamWrite
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void DoWrite(uint32_t count);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void DoWriteNumericID(uint32_t id);
};

void BSPathingStreamWrite_Write_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator(BSPathingStreamWrite* self, void* source) throw();

bool BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath(BSPathingStreamWrite* arStream, void** arVal)
{
    void* src = *arVal;
    bool result = src != 0;
    if (result) {
        BSPathingStreamWrite_Write_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator(arStream, src);
        return result;
    }
    result = src != 0;
    Array dummy;
    BSTArrayHeapAllocator_ctor(&dummy);
    BSTArrayBase_ctor(&dummy.base);
    uint32_t count = dummy.base.size;
    arStream->DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        Item* item = ((Item**)dummy.data)[i];
        uint32_t id = 0;
        if (item)
            id = item->id;
        arStream->DoWriteNumericID(id);
    }
    if (dummy.data) {
        dummy.Deallocate();
        dummy.base.size = 0;
    }
    BSTArrayBase_dtor(&dummy.base);
    BSTArrayHeapAllocator_dtor(&dummy);
    return result;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath

// @f4 0x142518350  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSTArray_BSNavmeshInfo {
struct BSPathingStreamWrite
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual bool DoWrite(uint32_t count) = 0;
};

struct BSTArray_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator__ptr
{
    void** pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

void BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath(BSPathingStreamWrite* object, void* entry);

bool BSPathingStream_Trait_Write_BSTArray_BSNavmeshInfo(BSPathingStreamWrite* arStream, BSTArray_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator__ptr* arVal)
{
    uint32_t isize = arVal->iSize;
    arStream->DoWrite(isize);
    for (uint32_t i = 0; i < isize; ++i)
        BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath(arStream, &arVal->pBuffer[i]);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSTArray_BSNavmeshInfo

// @f4 0x1425183b0  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath_2 {
// An object identified by the number in its first field.
struct IdentifiedItem {
    uint32_t id;
};

// An array of item pointers, laid out as the engine's dynamic array.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    IdentifiedItem* operator[](uint32_t index) const { return static_cast<IdentifiedItem**>(data)[index]; }
};

class BSPathingStreamWrite {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void WriteCount(uint32_t count);
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void WriteId(uint32_t id);

    bool BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath_2(const ItemArray& items);
};

// Writes the array: its count, then the id of every item (0 for a missing one). Always returns true.
bool BSPathingStreamWrite::BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath_2(const ItemArray& arVal)
{
    uint32_t isize = arVal.size;
    WriteCount(isize);
    for (uint32_t i = 0; i < isize; ++i) {
        IdentifiedItem* item = arVal[i];
        uint32_t id = 0;
        if (item) {
            id = item->id;
        }
        WriteId(id);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Write_BSPrecomputedNavmeshInfoPath_2

// @f4 0x142518420  bspathfinding/bspathingstreamhelper.h:272
namespace ns_BSPathingStream_Trait_Write_BSNavmeshInfo_uint {

struct BSTDefaultScatterTable
{
};

struct BSTScatterTableEntry
{
    const BSNavmeshInfo* Key;
    unsigned int Value;
    BSTScatterTableEntry* pNext;
};

template <typename Key, typename Value, typename Scatter>
struct BSTHashMap
{
    char pad0[0xc];                  // +0
    unsigned int uiSize;             // +0xc
    unsigned int uiFree;             // +0x10
    char pad14[0x14];                // +0x14
    BSTScatterTableEntry* pTable;    // +0x28
};

struct BSPathingStreamWrite
{
    virtual void f0() = 0;
    virtual void f1() = 0;
    virtual void f2() = 0;
    virtual void f3() = 0;
    virtual bool DoWrite(unsigned int a) = 0; // slot 4, +0x20
    virtual void f5() = 0;
    virtual void f6() = 0;
    virtual void f7() = 0;
    virtual void f8() = 0;
    virtual void f9() = 0;
    virtual void f10() = 0;
    virtual void DoWriteNumericID(unsigned int a) = 0; // slot 11, +0x58
};

struct BSPathingStream
{
    template <typename T>
    struct Trait
    {
        static bool Write(BSPathingStreamWrite& arStream, const T& arVal);
    };
};

static inline bool IsEmpty(const BSTScatterTableEntry* cur, const BSTScatterTableEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

// src: PC_PDB_2019 0x142518420
bool BSPathingStream::Trait<BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable> >::Write(
    BSPathingStreamWrite& arStream,
    const BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable>& arVal)
{
    arStream.DoWrite(arVal.uiSize - arVal.uiFree);

    BSTScatterTableEntry* v5 = nullptr;
    BSTScatterTableEntry* v6 = nullptr;
    if (arVal.pTable != nullptr)
    {
        v5 = arVal.pTable;
        v6 = &arVal.pTable[arVal.uiSize];
        while (IsEmpty(v5, v6))
            ++v5;
    }

    while (v5 != (arVal.pTable != nullptr ? &arVal.pTable[arVal.uiSize] : nullptr))
    {
        const BSNavmeshInfo* key = nullptr;
        unsigned int Value = 0;
        if (v5 != nullptr)
        {
            key = v5->Key;
            Value = v5->Value;
        }
        unsigned int NavMeshID = 0;
        if (key != nullptr)
            NavMeshID = key->NavMeshID;
        arStream.DoWriteNumericID(NavMeshID);
        arStream.DoWrite(Value);
        do
            ++v5;
        while (v5 < v6 && v5->pNext == nullptr);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSNavmeshInfo_uint
