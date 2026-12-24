// Functions of game/ai/combat/CombatPathBuilder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x1411e3c20
namespace ns_CombatPathBuilder_FindCloseLocation_BSPathingLocation_float_NiPoint3_BSPathingLocation {
// src: reasoned name unknown; kept as the placeholder.
// Collects candidates into a scrap array (CombatPathBuilder_FindCloseEdges) and, when there are any, lets CombatPathBuilder_FindCloseLocation_CombatPathBuilder pick from them.

void BSTArrayBase_ctor(BSTArrayBase* base);   // BSTArrayBase's constructor
void BSTArrayBase_dtor(BSTArrayBase* base);   // BSTArrayBase's destructor

class ScrapHeap;

// The block of a BSScrapArray: the scrap heap it came from, the data and its capacity.
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArray
{
    ScrapArray() { BSTArrayBase_ctor(&base); }
    ~ScrapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

bool CombatPathBuilder_FindCloseEdges(void* owner, void* source, float radius, ScrapArray* candidates);
bool CombatPathBuilder_FindCloseLocation_CombatPathBuilder(void* owner, void* source, float radius, void* filter, ScrapArray* candidates,
                   void* result);

bool CombatPathBuilder_FindCloseLocation_BSPathingLocation_float_NiPoint3_BSPathingLocation(void* owner, void* source, float radius, void* filter, void* result)
{
    bool found = false;
    ScrapArray candidates;
    if (CombatPathBuilder_FindCloseEdges(owner, source, radius, &candidates))
        found = CombatPathBuilder_FindCloseLocation_CombatPathBuilder(owner, source, radius, filter, &candidates, result);
    return found;
}
}   // namespace ns_CombatPathBuilder_FindCloseLocation_BSPathingLocation_float_NiPoint3_BSPathingLocation

// @f4 0x1411e5560
namespace ns_CombatPathBuilderStandard_BuildHighLevelPath {
// src: PC_PDB_2019 0x1411e5560

// Builds the navmesh-info level path from the start to the goal location. When
// the goal cannot be reached directly, retries through close edges around it;
// then trims the virtual path at the first node outside a loaded cell.

class BSNavmeshInfo;
class BSPathingLockData;
class BSPathingDoor;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool IsLoaded() const;
};

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool Unk08();
};

struct FindTriangleForLocationWaterFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationWaterFilter(float afWaterHeight, uint8_t aucTraversalType, float afMinZ, float afMaxZ);
    virtual bool Unk08();

    uint64_t unk08[2];
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    BSPathingLocation(const NiPoint3& arLocation, const BSNavmeshInfo* apNavmeshInfo, uint16_t ausTriangle);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);

    const BSNavmeshInfo* GetBestNavMeshInfo() const;
    const BSTSmartPointer<BSPathingCell>& GetCell() const;
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);

    NiPoint3 Location;
    uint8_t unk0c[0x24];
};

class BSVirtualPathingNode : public BSPathingLocation
{
public:
    bool IsVirtualTeleportDoorNode() const;

    uint64_t unk30;
};

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pAllocator(0), pBuffer(0), uiCapacity(0) {}
    void Deallocate();

    void* pAllocator;
    void* pBuffer;
    uint32_t uiCapacity;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    ~BSScrapArray()
    {
        if (pBuffer) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();
    template <class U>
    uint32_t Add(U aItem);
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union
    {
        void* pHeap;
        char LocalBuffer[N];
    };
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
public:
    T& operator[](uint32_t auiIndex)
    {
        T* pdata = (this->uiCapacity & 0x80000000) ? (T*)this->LocalBuffer : (T*)this->pHeap;
        return pdata[auiIndex];
    }
};

class BSIntrusiveRefCounted
{
public:
    uint32_t uiRefCount;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    void SetLoadedVirtualNodeIndices(int aiFirst, int aiLast);


    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
};

class BSPathingRequest
{
public:
    uint8_t unk00[0xd0];
    BSPathingLockData* pLockData;     // +0xd0
    BSPathingLockData* GetLockData() const { return pLockData; }
    uint32_t unkd8;
    uint8_t ucTraversalType;          // +0xdc
    uint8_t unkdd[0x67];
    int iFlags;                       // +0x144
};

struct BSNavmeshEdgeLocation
{
    const BSNavmeshInfo* pNavmeshInfo;
    uint16_t usTriangle;
    uint8_t unk0a[0xe];
    NiPoint3 Location;
    uint32_t unk24;
};

struct BSScrapNavmeshInfoPath
{
public:
    BSScrapNavmeshInfoPath();

    BSScrapArray<const BSNavmeshInfo*> NavmeshInfos;
    BSTArray<BSTSmartPointer<BSPathingDoor>, BSScrapArrayAllocator> Doors;
};

namespace BSPathing
{
    enum DOOR_LOCK_DISPOSITION
    {
        DLD_NONE = 0
    };
}

template <class T, class U, uint32_t N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void ClearSearchData();
};

class BSNavmeshInfoSearch : public AStarSearch<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor>, 22>
{
public:
    BSNavmeshInfoSearch();
    virtual ~BSNavmeshInfoSearch();

    bool Pathfind(BSPathingLockData* apLockData, const NiPoint3& arStart, const BSNavmeshInfo* apStartInfo, const NiPoint3& arGoal, const BSNavmeshInfo* apGoalInfo, BSScrapNavmeshInfoPath& arPath, BSPathing::DOOR_LOCK_DISPOSITION aeDisposition, bool abFlag);

    uint8_t unk08[0x236];
    bool bAllowLockedDoors;      // +0x23e
    uint8_t unk23f;
};

class PathingWaterInterface
{
public:
    virtual ~PathingWaterInterface();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual float GetWaterHeight(const BSPathingLocation& arLocation);
};

class Pathing
{
public:
    uint64_t unk00[7];
    PathingWaterInterface Water;      // +0x38
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_3;

class CombatPathBuilder
{
public:
    virtual ~CombatPathBuilder();
    virtual void Unk08();
    virtual void Unk10();
    virtual float GetCloseEdgeRadius();

    bool FindCloseEdges(BSPathingLocation& arLocation, float afRadius, BSScrapArray<BSNavmeshEdgeLocation>& arEdges) const;
    bool CheckPathingDistance(const NiPoint3& arStart, const NiPoint3& arGoal, float afDistance) const;

protected:
    bool ConstructVirtualPath(const BSScrapNavmeshInfoPath& arPath, const BSPathingLocation& arGoal);

public:
    BSPathingRequest* pRequest;       // +0x08
    BSPathingSolution* pSolution;     // +0x10
    BSPathingLocation StartLocation;  // +0x18
    int iStatus;                      // +0x48
    uint8_t unk4c[0x34];
};

class CombatPathBuilderStandard : public CombatPathBuilder
{
public:
    BSPathingLocation GoalLocation;   // +0x80
    NiPoint3 GoalRadiusLocation;      // +0xb0
    float fGoalRadiusOverride;        // +0xbc
    uint8_t RayCastPathArray[0x110];  // +0xc0

protected:
    void BuildHighLevelPath();
};

void CombatPathBuilderStandard::BuildHighLevelPath()
{
    const BSNavmeshInfo* pstartInfo = StartLocation.GetBestNavMeshInfo();
    const BSNavmeshInfo* pgoalInfo = GoalLocation.GetBestNavMeshInfo();
    if (pstartInfo && pgoalInfo) {
        if (!((pRequest->iFlags >> 30) & 3)) {
            bool bfound = false;
            BSPathingSolution* psolution = pSolution;
            psolution->VirtualPathingNodes.Add(BSPathingLocation(StartLocation));
            if (pstartInfo == pgoalInfo) {
                BSPathingSolution* psolution = pSolution;
                psolution->VirtualPathingNodes.Add(BSPathingLocation(GoalLocation));
                bfound = true;
            } else {
                BSScrapNavmeshInfoPath infoPath;
                BSNavmeshInfoSearch infoSearch;
                infoSearch.bAllowLockedDoors = ((uint32_t)pRequest->iFlags >> 23) & 1;
                if (infoSearch.Pathfind(pRequest->GetLockData(), StartLocation.Location, pstartInfo, GoalLocation.Location, pgoalInfo, infoPath, BSPathing::DLD_NONE, false)
                    && ConstructVirtualPath(infoPath, GoalLocation)) {
                    bfound = true;
                } else {
                    BSScrapArray<BSNavmeshEdgeLocation> edgeArray;
                    float fradius = GetCloseEdgeRadius();
                    if (FindCloseEdges(GoalLocation, fradius, edgeArray)) {
                        for (uint32_t i = 0; i < edgeArray.size; ++i) {
                            if (CheckPathingDistance(edgeArray[i].Location, GoalLocation.Location, fradius)) {
                                infoSearch.ClearSearchData();
                                BSPathingLockData* plockData = pRequest->GetLockData();
                                if (infoSearch.Pathfind(plockData, StartLocation.Location, pstartInfo, edgeArray[i].Location, edgeArray[i].pNavmeshInfo, infoPath, BSPathing::DLD_NONE, false)
                                    && ConstructVirtualPath(infoPath, GoalLocation)) {
                                    GoalLocation = BSPathingLocation(edgeArray[i].Location, edgeArray[i].pNavmeshInfo, edgeArray[i].usTriangle);
                                    bfound = true;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            if (bfound) {
                const BSTSmartPointer<BSPathingCell>& spstartCell = StartLocation.GetCell();
                if (spstartCell.pObject && spstartCell.pObject->IsLoaded()) {
                    uint32_t ulastIndex = pSolution->VirtualPathingNodes.size - 1;
                    for (uint32_t i = 1; i < pSolution->VirtualPathingNodes.size; ++i) {
                        BSVirtualPathingNode& rnode = pSolution->VirtualPathingNodes[i];
                        const BSTSmartPointer<BSPathingCell>& spcell = rnode.GetCell();
                        if (!spcell.pObject || !spcell.pObject->IsLoaded() || rnode.IsVirtualTeleportDoorNode()) {
                            ulastIndex = i;
                            GoalLocation = rnode;
                            uint8_t uctraversalType = pRequest->ucTraversalType;
                            FindTriangleForLocationWaterFilter filter(BSTSingletonSDMBase_pinstanceS_3->Water.GetWaterHeight(GoalLocation), uctraversalType, 0.0f, 64.0f);
                            GoalLocation.ResolveNavMeshInfo(filter);
                            GoalRadiusLocation = GoalLocation.Location;
                            if (rnode.IsVirtualTeleportDoorNode())
                                fGoalRadiusOverride = 80.0f;
                            break;
                        }
                    }
                    pSolution->SetLoadedVirtualNodeIndices(0, ulastIndex);
                } else {
                    iStatus = 4;
                }
            } else {
                iStatus = 5;
            }
        }
    } else {
        iStatus = 5;
    }
}
}   // namespace ns_CombatPathBuilderStandard_BuildHighLevelPath

// @f4 0x1411e8b80
namespace ns_BSTArray_ConditionalRemove_lambda_d0701c5c_bool {
struct BSNavmesh {
    virtual ~BSNavmesh();
    volatile long refCount;
};

struct NavmeshPtr {
    BSNavmesh* pPtr;

    ~NavmeshPtr() {
        BSNavmesh* p = pPtr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                delete p;
            }
        }
    }
};

struct Array;

extern "C" {
uint32_t SortedFind_CombatPathBuilder_2(const Array* arr, const NavmeshPtr* val);
void BSTArray_Remove_CombatPathBuilder(Array* arr, uint32_t idx, uint32_t count);
}

struct Ctx {
    const Array* other;
};

struct Iter {
    NavmeshPtr* ptr;
    Iter() : ptr(0) {}
    Iter(NavmeshPtr* p) : ptr(p) {}
};

struct EndIter {
    NavmeshPtr* ptr;
    EndIter(NavmeshPtr* p) : ptr(p) {}
    ~EndIter() {}
};

struct Array : public BSScrapArrayAllocator, public BSTArrayBase {
    NavmeshPtr* Data() const { return static_cast<NavmeshPtr*>(data); }

    Iter Begin() const {
        if (size == 0) {
            return Iter(0);
        }
        return Iter(Data());
    }

    EndIter End(uint32_t sz) const {
        return EndIter(!sz ? 0 : (Data() + sz));
    }

    Iter RemoveFastAt(Iter it, uint32_t curSize) {
        uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
        uint32_t count = 1;
        uint32_t remain = curSize - idx - 1;
        if (remain < count) {
            count = remain;
        }
        Data()[idx].~NavmeshPtr();
        MoveItems(data, idx, size - count, count, sizeof(NavmeshPtr));
        if (--size == 0) {
            return Iter(0);
        }
        return Iter(Data() + idx);
    }

    Iter RemoveOrderedAt(Iter it) {
        uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
        BSTArray_Remove_CombatPathBuilder(this, idx, 1);
        if (size == 0) {
            return Iter(0);
        }
        return Iter(Data() + idx);
    }

    void BSTArray_ConditionalRemove_lambda_d0701c5c_bool(Ctx* ctx, bool fastRemove);
};

// Iterates navmesh smart pointers and removes entries absent from the sorted target array.
// src: PC_PDB_2019 0x1411e8b80
void Array::BSTArray_ConditionalRemove_lambda_d0701c5c_bool(Ctx* ctx, bool fastRemove) {
    Iter it = Begin();
    int result = 1;
    uint32_t curSize;
    while (it.ptr != End(curSize = size).ptr && result == 1) {
        Iter& ref = it;
        if (SortedFind_CombatPathBuilder_2(ctx->other, ref.ptr) == 0xFFFFFFFFu) {
            if (fastRemove) {
                it = RemoveFastAt(ref, curSize);
            } else {
                it = RemoveOrderedAt(ref);
            }
        } else {
            ++ref.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_d0701c5c_bool

// @f4 0x1411e9d30
namespace ns_CombatEventSource_IsRegistered_CombatPathTeleportEvent {
// Takes the spin lock, spinning with the given pause count.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool IsInArray_CombatController_2(void* object, void* argument);

extern uint32_t CombatEventT_CombatPathTeleportEvent_uiEventID;

// Holds a spin lock for the lifetime of a scope.
struct ScopedSpinLock {
    ScopedSpinLock(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~ScopedSpinLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// One bucket of the hash table: key, value and the next entry of the chain.
struct HashEntry {
    uint32_t key;
    void* value;
    HashEntry* next;
};

// A hash table keyed by a 32-bit value, guarded by a spin lock.
struct LockedHashTable {
    uint64_t header;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    HashEntry* endOfChain;
    uint64_t unk20;
    HashEntry* entries;
    BSSpinLock lock;

    bool GetAt(uint32_t key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
        HashEntry* result = 0;
        if (entries) {
            HashEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        bool found = result != 0;
        if (found) {
            value = result->value;
        }
        return found;
    }
};

bool CombatEventSource_IsRegistered_CombatPathTeleportEvent(LockedHashTable* table, void* argument)
{
    ScopedSpinLock guard(&table->lock);
    uint32_t key = CombatEventT_CombatPathTeleportEvent_uiEventID;
    bool result = false;
    void* value;
    if (table->GetAt(key, value)) {
        result = IsInArray_CombatController_2(value, argument);
    }
    return result;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatPathTeleportEvent

// @f4 0x1411e9e30
namespace ns_CombatEventSource_NotifyInternal_CombatPathTeleportEvent {
struct Callback;
struct CallbackTable;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatPathTeleportEvent(CallbackTable* table, Callback* callback);

extern uint32_t CombatEventT_CombatPathTeleportEvent_uiEventID;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct Callback {
    void* field_00;
    void* field_08;
    void (*function)(Callback* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct CallbackArray {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            Callback* heap;
            Callback buffer[16];
        };
    };

    CallbackArray() { BSTArrayBase_ctor(&base); }

    ~CallbackArray()
    {
        if (data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Callback* data() { return allocator.local ? allocator.buffer : allocator.heap; }

    Allocator allocator;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct TableEntry {
    uint32_t key;
    void* value;
    TableEntry* next;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    TableEntry* entry;
    bool found;
};

struct CallbackTable {
    uint8_t field_00[0xc];
    uint32_t capacity;
    uint8_t field_10[0x8];
    TableEntry* sentinel;
    uint8_t field_20[0x8];
    TableEntry* entries;
    BSSpinLock lock;
    uint32_t enabledMask;
    uint32_t stamp;

    TableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        TableEntry* result = NULL;
        if (entries) {
            TableEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
};

// Calls every callback registered under the current key, under the table's lock.
bool CombatEventSource_NotifyInternal_CombatPathTeleportEvent(CallbackTable* table, void* argument)
{
    bool called = false;
    if ((table->enabledMask & (1 << CombatEventT_CombatPathTeleportEvent_uiEventID)) > 0) {
        ScopedLock guard(&table->lock);

        uint32_t key = CombatEventT_CombatPathTeleportEvent_uiEventID;
        uint32_t stamp = table->stamp;
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);

        TableLookup found = table->find(key, hash);
        if (found.found) {
            void* list = found.entry->value;
            CallbackArray callbacks;
            BSTArray_CopyTo_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384(list, &callbacks);

            for (uint32_t i = 0; i < callbacks.base.size; ++i) {
                Callback* callback = &callbacks.data()[i];
                if (table->stamp == stamp || CombatEventSource_IsRegistered_CombatPathTeleportEvent(table, callback)) {
                    callback->function(callback, argument);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatPathTeleportEvent

// @f4 0x142ac0440
namespace ns_init_bCombatPathSmoothing {
// src: PC_PDB_2019 0x142ac0440: bCombatPathSmoothing. One definition, two functions: its dynamic initializer 0x142ac0440 and its atexit
// destructor 0x142bed8d0.
SettingT<INISettingCollection> bCombatPathSmoothing("bCombatPathSmoothing:Combat", true);
}   // namespace ns_init_bCombatPathSmoothing

// @f4 0x142bed8d0
namespace ns_atexit_bCombatPathSmoothing {
// src: PC_PDB_2019 0x142ac0440: bCombatPathSmoothing. One definition, two functions: its dynamic initializer 0x142ac0440 and its atexit
// destructor 0x142bed8d0.
SettingT<INISettingCollection> bCombatPathSmoothing("bCombatPathSmoothing:Combat", true);
}   // namespace ns_atexit_bCombatPathSmoothing
