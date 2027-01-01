// Functions of game/ai/movement/StaticAvoidNodeManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSTEventSink.h"
#include <float.h>
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/HashMap.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"
#include "BSTEventSource.h"
#include "types/CellAttachDetachEvent.h"
#include "types/BSNavmeshInfo.h"
#include "types/StaticAvoidNodeArray.h"
#include "types/StaticAvoidNode.h"
#include "types/ScrapHeap.h"
#include "NiPoint3.h"
#include "BSTArray.inl"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

// @f4 0x140f4d2e0  game/ai/movement/StaticAvoidNodeManager.cpp:43
namespace ns_StaticAvoidNodeManager_ctor {
struct AvoidMapTraits {};
struct AvoidHashPolicy {};
class AvoidMapKernel : public AvoidMapTraits, public AvoidHashPolicy {
public:
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    AvoidMapKernel(void* terminator) : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(terminator) {}
};
struct AvoidMapAllocator {};
class AvoidScatterTable : public AvoidMapKernel, public AvoidMapAllocator {
public:
    void* pTable;
    AvoidScatterTable(void* terminator) : AvoidMapKernel(terminator), pTable(0) {}
};
struct AvoidHashMapTraits {};
class AvoidIdSet : public AvoidHashMapTraits, public AvoidScatterTable {
public:
    AvoidIdSet(void* terminator) : AvoidScatterTable(terminator) {}
};
class IStaticAvoidNodeManager;
class StaticAvoidNodeManager;
extern IStaticAvoidNodeManager* BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS;
extern StaticAvoidNodeManager* BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;
template<class T> class BSTSingletonExplicit {
public:
    BSTSingletonExplicit() { BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS = static_cast<T*>(this); }
};
class IStaticAvoidNodeManager : public BSTSingletonExplicit<IStaticAvoidNodeManager> {
public:
    virtual ~IStaticAvoidNodeManager();
};
struct CellAttachDetachEvent;
struct AvoidSingletonTraits {};
struct AvoidSingletonStaticBuffer {};
template<class T> class AvoidSingleton : public AvoidSingletonTraits, public AvoidSingletonStaticBuffer {
public:
    AvoidSingleton() { BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager = static_cast<T*>(this); }
};
extern unsigned int BSTScatterTableKernel_deadbeef_StaticAvoidNodeArray;
class StaticAvoidNodeManager : public IStaticAvoidNodeManager, public BSTEventSink<CellAttachDetachEvent>, public AvoidSingleton<StaticAvoidNodeManager> {
public:
    AvoidIdSet AvoidNodeMap;
    BSSpinLock Lock;
    StaticAvoidNodeManager();
    virtual ~StaticAvoidNodeManager();
};
// src: PC_PDB_2019 0x140f4d2e0
StaticAvoidNodeManager::StaticAvoidNodeManager() : AvoidNodeMap(&BSTScatterTableKernel_deadbeef_StaticAvoidNodeArray)
{
    Lock.owningThread = 0;
    Lock.lockCount = 0;
    Lock;
}
}   // namespace ns_StaticAvoidNodeManager_ctor

// @f4 0x140f4d380  game/ai/movement/StaticAvoidNodeManager.cpp:49
namespace ns_StaticAvoidNodeManager_dtor {

template <class T>
struct BSTEventSink {
    virtual void OnEvent(T*) {}
};

struct SubObject {};

struct StaticAvoidNodeManager {
    virtual void vf0() {}
    virtual void AddAvoidNode() {}
    virtual void RemoveAvoidNode() {}
    virtual void GetAvoidNodesForNavmesh() {}
    virtual void vf4() {}
    virtual void vf5() {}

    void* field8;
    char pad[0x10];
    SubObject sub;

    StaticAvoidNodeManager(int) {}
};

extern "C" void BSTScatterTableBase_dtor_StaticAvoidNodeArray(SubObject* p);
extern "C" void IStaticAvoidNodeManager_dtor(void* p);
extern void* StaticAvoidNodeManager_vftable_BSTEventSink;
extern void* BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;

void StaticAvoidNodeManager_dtor(StaticAvoidNodeManager* self) {
    StaticAvoidNodeManager tmp(0);
    *(void**)self = *(void**)&tmp;
    self->field8 = &StaticAvoidNodeManager_vftable_BSTEventSink;
    BSTScatterTableBase_dtor_StaticAvoidNodeArray(&self->sub);
    BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager = 0;
    BSTEventSink<CellAttachDetachEvent> sink;
    self->field8 = *(void**)&sink;
    IStaticAvoidNodeManager_dtor(self);
}
}   // namespace ns_StaticAvoidNodeManager_dtor

// @f4 0x140f4d3e0  game/ai/movement/StaticAvoidNodeManager.cpp:58
namespace ns_StaticAvoidNodeManager_ProcessEvent {
struct BSTScatterTableDefaultKVStorage {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
enum BSEventNotifyControl { Continue, Stop };
class TESObjectCELL;

struct CellAttachDetachEvent {
    enum EVENT_TYPE { kDetach = 2 };
    TESObjectCELL& rCell;
    EVENT_TYPE eType;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T const& operator[](uint32_t i) const { return static_cast<T const*>(data)[i]; }
};
class NavMeshInfoMap {
public:
    const BSTArray<BSNavmeshInfo*>* FindNavMeshInfoForCell(TESObjectCELL* cell);
};
class TES {
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};
extern TES* tes;
namespace BSCRC32 { void GenerateCRC(uint32_t&, uint64_t, uint32_t); }

template<class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template<class K> struct BSTScatterTableDefaultHashPolicy {
    static uint32_t GetHash(const K& key) {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        return hash;
    }
};
template<class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef H HashPolicy;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};
template<class T> class BSTScatterTableKernel {
    uint32_t unk00, capacity, freeCount, freeOffset;
    typename T::Entry* sentinel;
    void* unk18;
    typename T::Entry* entries;
public:
    struct AlwaysMatchExtractValueFunctor {
        typename T::Value& result;
        bool operator()(typename T::Value& value) const { result = value; return true; }
    };
    template<class F> bool ConditionalRemoveAt(typename T::Entry* table, uint32_t hash, const typename T::Key& key, F& match) {
        typedef typename T::Entry Entry;
        if (!table) return false;
        Entry* entry = &table[hash & (capacity - 1)];
        if (!entry->next) return false;
        Entry* prev = 0;
        while (entry->key != key) {
            prev = entry;
            entry = entry->next;
            if (entry == sentinel) return false;
        }
        if (!match(entry->value)) return false;
        Entry* next = entry->next;
        entry->next = 0;
        entry->~Entry();
        if (next == sentinel) {
            if (prev) prev->next = sentinel;
        } else {
            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
            next->next = 0;
        }
        ++freeCount;
        return true;
    }
    bool Remove(const typename T::Key& key, typename T::Value& result) {
        AlwaysMatchExtractValueFunctor extract = { result };
        return ConditionalRemoveAt(entries, T::HashPolicy::GetHash(key), key, extract);
    }
};

typedef BSTScatterTableEntry<const BSNavmeshInfo*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage> AvoidEntry;
typedef BSTScatterTableTraits<const BSNavmeshInfo*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<const BSNavmeshInfo*>, BSTScatterTableHeapAllocator<AvoidEntry>, 8> AvoidTraits;
class IStaticAvoidNodeManager { public: virtual ~IStaticAvoidNodeManager(); };
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T&, BSTEventSource<T>*) = 0;
};
class StaticAvoidNodeManager : public IStaticAvoidNodeManager, public BSTEventSink<CellAttachDetachEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const CellAttachDetachEvent&, BSTEventSource<CellAttachDetachEvent>*);
    char pad10[8];
    struct {
        void* unk00;
        BSTScatterTableKernel<AvoidTraits> kernel;
    } AvoidNodeMap;
    BSSpinLock Lock;
};

// src: PC_PDB_2019 0x140f4d3e0
BSEventNotifyControl StaticAvoidNodeManager::ProcessEvent(const CellAttachDetachEvent& arEvent, BSTEventSource<CellAttachDetachEvent>*)
{
    if (arEvent.eType == CellAttachDetachEvent::kDetach) {
        const BSTArray<BSNavmeshInfo*>* pmeshesInCell = tes->GetNavMeshInfoMap()->FindNavMeshInfoForCell(&arEvent.rCell);
        if (pmeshesInCell) {
            StaticAvoidNodeArray* pignore;
            for (uint32_t i = 0; i < pmeshesInCell->size; ++i) {
                AvoidNodeMap.kernel.Remove((*pmeshesInCell)[i], pignore);
            }
        }
    }
    return Continue;
}
}   // namespace ns_StaticAvoidNodeManager_ProcessEvent

// @f4 0x140f4d800  game/ai/movement/StaticAvoidNodeManager.cpp:178
namespace ns_StaticAvoidNodeManager_RemoveAvoidNode {
// src: PC_PDB_2019 0x140f4d800

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct BSPathingLocation {
    float x;
    float y;
    float z;
};

struct StaticAvoidNode {
    float x;
    float y;
    float z;
    float fRadius;
    uint32_t uiFlags;
};

struct BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr {
    void* Key;
    void* Value;
    BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr* pNext;
};

extern "C" {
    bool BSPathingLocation_ResolveNavMeshInfoOnly(const BSPathingLocation& a_loc);
    void* BSPathingLocation_GetBestNavMeshInfo(const BSPathingLocation& a_loc);
    void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
    extern float fNodeDistanceThresholdSC_uValue_str;
    int32_t Find_StaticAvoidNode(void* a_cellNodes, const StaticAvoidNode* a_query, uint32_t a_unk, const float* a_rSq);
    void BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_Remove(void* a_cellNodes, int32_t a_idx, uint32_t a_count);
}

struct BSTHashMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr* pTerminator;
    uint64_t unk20;
    BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr* pTable;

    bool Find(void* a_key, void*& a_out) const {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
        BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr* entries = this->pTable;
        BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr* found = nullptr;
        if (entries) {
            BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr* entry = &entries[hash & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == a_key) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        bool ok = (found != nullptr);
        if (ok) {
            a_out = found->Value;
        }
        return ok;
    }
};

struct StaticAvoidNodeManager {
    uint64_t unk00[0x10 / 8];
    BSTHashMap AvoidNodeMap;
    BSSpinLock Lock;

    virtual ~StaticAvoidNodeManager();
    virtual bool RemoveAvoidNode(BSPathingLocation& a_loc, float a_radius, uint32_t a_id);
};

bool StaticAvoidNodeManager::RemoveAvoidNode(BSPathingLocation& arLocation, float afRadius, uint32_t auiFlags) {
    bool removed = false;
    if (BSPathingLocation_ResolveNavMeshInfoOnly(arLocation)) {
        LockGuard guard(&Lock);
        void* key = BSPathingLocation_GetBestNavMeshInfo(arLocation);
        void* parray;
        if (key && AvoidNodeMap.Find(key, parray)) {
            StaticAvoidNode searchNode;
            searchNode.x = arLocation.x;
            searchNode.y = arLocation.y;
            searchNode.z = arLocation.z;
            searchNode.fRadius = afRadius;
            searchNode.uiFlags = auiFlags;
            float findPrevNode = fNodeDistanceThresholdSC_uValue_str * fNodeDistanceThresholdSC_uValue_str;
            unsigned int uinodeIndex = Find_StaticAvoidNode(parray, &searchNode, 0, &findPrevNode);
            if (uinodeIndex != 0xFFFFFFFF) {
                BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_Remove(parray, uinodeIndex, 1);
                removed = true;
            }
        }
    }
    return removed;
}
}   // namespace ns_StaticAvoidNodeManager_RemoveAvoidNode

// @f4 0x140f4d990  game/ai/movement/StaticAvoidNodeManager.cpp:221
namespace ns_StaticAvoidNodeManager_GetAvoidNodesForNavmesh {
namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiStart);
}



// A dynamic array of T; CopyTo hands the elements to an array with another allocator.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDest) const;
};

// A dynamic array whose block goes away with it.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

// One bucket of the map: the key, the value, and the next entry of the bucket's chain.
struct BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr {
    const BSNavmeshInfo* Key;
    BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>* Value;
    BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr* pNext;
};

// BSTHashMap<BSNavmeshInfo const*, StaticAvoidNodeArray*, BSTDefaultScatterTable>.
struct BSTHashMap {
    uint8_t pad00[0x0c];
    uint32_t uiSize;
    uint8_t pad10[0x08];
    BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr* pTerminator;
    uint8_t pad20[0x08];
    BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr* pTable;

    // Looks the key up by the CRC of its address, then walks that bucket's chain until the
    // sentinel. The value is written only when an entry was found.
    bool GetAt(const BSNavmeshInfo* const& key, BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>*& outVal) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
        BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr* table = pTable;
        BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr* found = 0;
        if (table) {
            BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr* entry = &table[crc & (uiSize - 1)];
            if (entry && entry->pNext != 0) {
                do {
                    if (entry->Key == key) { found = entry; break; }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        bool ok = (found != 0);
        if (ok) outVal = found->Value;
        return ok;
    }
};

// Holds the avoid nodes of every navmesh that has them.
class StaticAvoidNodeManager {
public:
    virtual void GetAvoidNodesForNavmesh(BSNavmeshInfo const& arNavmeshInfo, BSScrapArray<StaticAvoidNode>& arOutStaticNodes);
    uint8_t pad08[0x10];
    BSTHashMap AvoidNodeMap;
    BSSpinLock Lock;
};

// src: PC_PDB_2019 0x140f4d990
void StaticAvoidNodeManager::GetAvoidNodesForNavmesh(BSNavmeshInfo const& arNavmeshInfo, BSScrapArray<StaticAvoidNode>& arOutStaticNodes) {
    BSSpinLock* pLock = &Lock;
    pLock->Lock();
    BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>* arr;
    if (AvoidNodeMap.GetAt(&arNavmeshInfo, arr)) {
        arr->CopyTo(arOutStaticNodes);
    }
    if (pLock) pLock->Unlock();
}
}   // namespace ns_StaticAvoidNodeManager_GetAvoidNodesForNavmesh

// @f4 0x140f4da60  game/ai/movement/StaticAvoidNodeManager.cpp:237
namespace ns_StaticAvoidNodeManager_IsLocationInAvoidNode {
extern void BSSpinLock_Lock(BSSpinLock *, const char *);
struct TableGuard {
  BSSpinLock *lock;
  TableGuard(BSSpinLock &value) : lock(&value) { BSSpinLock_Lock(lock, 0); }
  ~TableGuard() {
    if (lock) {
      lock->Unlock();
    }
  }
};
struct Sphere {
  NiPoint3 center;
  float radius;
  unsigned flags;
  bool contains(const NiPoint3 &point) const {
    float x = center.x - point.x, y = center.y - point.y,
          z = center.z - point.z;
    return x * x + y * y + z * z <= radius * radius;
  }
};
struct StaticAvoidNodeArray {
  Sphere *AvoidNodes_pBuffer;
  unsigned long long allocation;
  unsigned AvoidNodes_iSize;
};
struct BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr {
  void *Key;
  StaticAvoidNodeArray *spheres;
  BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr *pNext;
  bool occupied() const { return pNext != 0; }
};
struct StaticAvoidNodeManager;
struct Iterator {
  enum Position { First, End };
  Iterator(const StaticAvoidNodeManager &table, Position position);
  BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr *entry;
  BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr *limit;
  ~Iterator() {}
  bool atOccupiedOrEnd() const { return entry >= limit || entry->occupied(); }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  Iterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->pNext);
    return *this;
  }
  BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr *operator->() const { return entry; }
  bool operator!=(const Iterator &other) const { return entry != other.entry; }
};
// src: RTTI, manager singleton constructor
struct StaticAvoidNodeManager {
  char managerData[0x24];
  unsigned AvoidNodeMap_uiSize, AvoidNodeMap_uiFree;
  char mapState[0x14];
  BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr *AvoidNodeMap_pTable;
  BSSpinLock Lock;
    bool IsLocationInAvoidNode(const NiPoint3 &point);
};
inline Iterator::Iterator(const StaticAvoidNodeManager &t, Position position)
    : entry(0), limit(0) {
  if (position == First) {
    if (t.AvoidNodeMap_pTable) {
      limit = t.AvoidNodeMap_pTable + t.AvoidNodeMap_uiSize;
      entry = t.AvoidNodeMap_pTable;
      skip();
    }
  } else {
    entry = t.AvoidNodeMap_pTable ? t.AvoidNodeMap_pTable + t.AvoidNodeMap_uiSize : 0;
    limit = entry;
  }
}

bool StaticAvoidNodeManager::IsLocationInAvoidNode(const NiPoint3 &arLocation) {
  bool found = false;
  if (AvoidNodeMap_uiSize - AvoidNodeMap_uiFree) {
    TableGuard guard(Lock);
    for (Iterator it(*this, Iterator::First);
         it != Iterator(*this, Iterator::End) && !found; ++it) {
      StaticAvoidNodeArray *set = 0;
      if (it.operator->())
        set = it->spheres;
      for (unsigned i = 0; i < set->AvoidNodes_iSize && !found; ++i)
        found = set->AvoidNodes_pBuffer[i].contains(arLocation);
    }
  }
  return found;
}
}   // namespace ns_StaticAvoidNodeManager_IsLocationInAvoidNode

// @f4 0x140f4df70  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSNavmeshInfo_StaticAvoidNodeManager: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSNavmeshInfo_StaticAvoidNodeManager(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x140f4df90  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSNavmeshInfo_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BSNavmeshInfo_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BSNavmeshInfo_BSIntToType

// @f4 0x140f4dfb0  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableEntry*, unsigned int, const BSNavmeshInfo* const&, BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableKernel::AlwaysMatchExtractValueFunctor&);

// @f4 0x140f4e090  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_StaticAvoidNode_BSScrapArrayAllocator {
struct StaticAvoidNode {
    float x, y, z, radius;
    unsigned flags;
    StaticAvoidNode(const StaticAvoidNode& other)
        : x(other.x), y(other.y), z(other.z), radius(other.radius), flags(other.flags) {}
};

class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140f4e090
void BSTArray<StaticAvoidNode, BSScrapArrayAllocator>::ConstructItems<const StaticAvoidNode&>(
    unsigned aiStartIndex, unsigned aiCount, const StaticAvoidNode& aP0)
{
    StaticAvoidNode* ploc = static_cast<StaticAvoidNode*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) StaticAvoidNode(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_StaticAvoidNode_BSScrapArrayAllocator

// @f4 0x140f4e1d0  bscore/BSTArray.inl:1352
struct Element20
{
    Element20(const Element20& other) :
        unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk10(other.unk10)
    {
    }

    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
};

struct Element20Array
{
    Element20* pBuffer;
};

void BSTArray_ConstructItems_StaticAvoidNode(Element20Array* array, uint32_t aiStartIndex, uint32_t aiCount, const Element20& value)
{
    Element20* ploc = array->pBuffer + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++ploc)
    {
        new (ploc) Element20(value);
    }
}

// @f4 0x140f4e310  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_StaticAvoidNode {

struct StaticAvoidNode
{
    NiPoint3 Location;
    uint32_t fRadius;
    uint32_t uiFlags;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140f4e310
template <>
template <>
bool BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>::CopyTo<StaticAvoidNode, BSScrapArrayAllocator>(BSTArray<StaticAvoidNode, BSScrapArrayAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(StaticAvoidNode)))
        {
            const uint32_t originalSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this)
            {
                if (uiIndex < originalSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_StaticAvoidNode

// @f4 0x140f4e6e0  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableEntry*, unsigned int, const BSNavmeshInfo* const&, StaticAvoidNodeArray*&) const;

// @f4 0x140f4e750  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableBase::KillTable(void (&)(const BSNavmeshInfo* const&, StaticAvoidNodeArray* const&), bool);

// @f4 0x140f4e810  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableKernel::SetAt(BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableEntry*, unsigned int, const BSNavmeshInfo* const&, StaticAvoidNodeArray* const&, BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140f4e980  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableBase::SetAtImpl(const BSNavmeshInfo* const&, StaticAvoidNodeArray* const&, BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140f4ea10  bscore/BSTArray.inl:43
namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ctor

// @f4 0x140f4ecb0  game/ai/movement/StaticAvoidNodeManager.h:55
namespace ns_StaticAvoidNodeArray_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct StaticAvoidNodeArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint8_t unknown14[4];
    void* rNavmeshInfo;
};
// Constructs the array and stores the associated pointer.
StaticAvoidNodeArray* StaticAvoidNodeArray_ctor(StaticAvoidNodeArray* self, void* arNavmeshInfo)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    self->rNavmeshInfo = arNavmeshInfo;
    return self;
}
}   // namespace ns_StaticAvoidNodeArray_ctor

// @f4 0x140f4ece0  bscore/BSTArray.inl:155
namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_dtor

// @f4 0x140f4ed60  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableBase::~BSTScatterTableBase();

// @f4 0x140f4eeb0
namespace ns_StaticAvoidNodeArray_dtor {
struct StaticAvoidNodeArray : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(StaticAvoidNodeArray* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void StaticAvoidNodeArray_dtor(StaticAvoidNodeArray* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_StaticAvoidNodeArray_dtor

// @f4 0x140f4efe8
namespace ns_StaticAvoidNodeManager_vector_deleting_dtor {
// src: RTTI StaticAvoidNodeManager and its two base vtables
struct CellAttachDetachEvent;

class IStaticAvoidNodeManager
{
public:
    virtual ~IStaticAvoidNodeManager();
};

// src: PC_PDB_2019 0x140f4efe8
// The event sink's destructor dispatches to the complete manager.
class StaticAvoidNodeManager : public IStaticAvoidNodeManager,
                               public BSTEventSink<CellAttachDetachEvent>
{
public:
    StaticAvoidNodeManager();
    virtual ~StaticAvoidNodeManager();
};

StaticAvoidNodeManager::StaticAvoidNodeManager()
{
}
}   // namespace ns_StaticAvoidNodeManager_vector_deleting_dtor

// @f4 0x140f4f000
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_StaticAvoidNodeArray {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Heap object holding a non-owning pointer at 0x10.
struct BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr
{
    void* Key;
    uint64_t Value;
    void* pNext;  // 0x10

    BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr* BSTScatterTableEntry_scalar_deleting_dtor_StaticAvoidNodeArray(uint32_t flags);
};

// Deleting destructor: clears the pointer and frees the object when asked to.
BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr* BSTScatterTableEntry_BSNavmeshInfo_ptr_StaticAvoidNodeArray_ptr::BSTScatterTableEntry_scalar_deleting_dtor_StaticAvoidNodeArray(uint32_t flags)
{
    pNext = 0;
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_StaticAvoidNodeArray

// @f4 0x140f4f050
struct MenuShaderTarget;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void IStaticAvoidNodeManager_dtor(MenuShaderTarget* target);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

MenuShaderTarget* IStaticAvoidNodeManager_scalar_deleting_dtor(MenuShaderTarget* target, uint32_t flags)
{
    IStaticAvoidNodeManager_dtor(target);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, target, false);
    }
    return target;
}

// @f4 0x140f4f0b0
namespace ns_StaticAvoidNodeArray_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct StaticAvoidNodeArray {
    BSTArrayHeapAllocator allocator;
    uint32_t AvoidNodes_iSize;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* StaticAvoidNodeArray_scalar_deleting_dtor(StaticAvoidNodeArray* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->AvoidNodes_iSize = 0;
    }
    BSTArrayBase_dtor(&object->AvoidNodes_iSize);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_StaticAvoidNodeArray_scalar_deleting_dtor

// @f4 0x140f4f130
namespace ns_StaticAvoidNodeManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// StaticAvoidNodeManager (src: RTTI)
struct StaticAvoidNodeManager {
    const void* const* vtable;
    const void* const* vtable08;
    char unknown10[0x10];
    char member20[8];
};

// src: RTTI vtable ??_7?$BSTEventSink@UCellAttachDetachEvent@@@@6B@
extern const void* const BSTEventSink_CellAttachDetachEvent_vftable[];
// src: RTTI vtable ??_7StaticAvoidNodeManager@@6B@
extern const void* const StaticAvoidNodeManager_vftable_IStaticAvoidNodeManager[];
// src: RTTI vtable ??_7StaticAvoidNodeManager@@6B?$BSTSingletonExplicit@VIStaticAvoidNodeManager@@@@@
extern const void* const StaticAvoidNodeManager_vftable_BSTEventSink[];
extern void* BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;
void BSTScatterTableBase_dtor_StaticAvoidNodeArray(void* object);
void IStaticAvoidNodeManager_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the StaticAvoidNodeManager vtable)
StaticAvoidNodeManager* StaticAvoidNodeManager_ScalarDeletingDestructor(StaticAvoidNodeManager* object, uint32_t flags)
{
    object->vtable = StaticAvoidNodeManager_vftable_IStaticAvoidNodeManager;
    object->vtable08 = StaticAvoidNodeManager_vftable_BSTEventSink;
    BSTScatterTableBase_dtor_StaticAvoidNodeArray(object->member20);
    BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager = 0;
    object->vtable08 = BSTEventSink_CellAttachDetachEvent_vftable;
    IStaticAvoidNodeManager_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_StaticAvoidNodeManager_scalar_deleting_dtor

// @f4 0x140f4f1c0  bscore/BSTArray.inl:584
template unsigned int BSTArray<StaticAvoidNode, BSScrapArrayAllocator>::Add(const StaticAvoidNode&);

// @f4 0x140f4f250  bscore/BSTArray.inl:584
template unsigned int BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>::Add(const StaticAvoidNode&);

// @f4 0x140f4f2d0  bscore/BSTArray.inl:731
template unsigned int BSTArray<StaticAvoidNode, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x140f4f310  bscore/BSTArray.inl:731
template unsigned int BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140f4f350  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BSNavmeshInfo const*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140f4f420  bscore/BSTArray.inl:1188
template void BSTArray<StaticAvoidNode, BSScrapArrayAllocator>::Clear(bool);

// @f4 0x140f4f450  bscore/BSTArray.inl:1188
template void BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140f4f4e0  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSNavmeshInfo const*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140f4f5e0  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableEntry* BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableEntry*, unsigned int, const BSNavmeshInfo* const&) const;

// @f4 0x140f4f660  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableBase::GetAtImpl(const BSNavmeshInfo* const&, StaticAvoidNodeArray*&) const;

// @f4 0x140f4f700  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableEntry* BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableEntry*);

// @f4 0x140f4f7a0  bscore/BSTScatterTable.h:1634
template unsigned int BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const*>::Hash(const BSNavmeshInfo* const&) const;

// @f4 0x140f4f830  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
template void BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140f4f860  bscore/BSTScatterTable.h:148
void BSTScatterTableKernel_NoOpFunctor_StaticAvoidNodeArray()
{
}
template void BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableKernel::NoOpFunctor(const BSNavmeshInfo* const&, StaticAvoidNodeArray* const&);

// @f4 0x140f4f870  bscore/BSTArray.inl:367
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int uiAllocSize;
};
int BSTArray_StaticAvoidNode_BSScrapArrayAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->uiAllocSize;
}

// @f4 0x140f4f880  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableEntry* BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableKernel::QTerminatorAddr();

// @f4 0x140f4f890  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableBase::Rehash();

// @f4 0x140f4f9a0  bscore/BSTArray.inl:1040
template void BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);

// @f4 0x140f4fa00  bscore/bsthashmap.h:228
template bool BSTHashMap<BSNavmeshInfo const*, StaticAvoidNodeArray*>::MapBase::RemoveAt(const BSNavmeshInfo* const&, StaticAvoidNodeArray*&);

// @f4 0x140f4fa60  bscore/BSTScatterTable.h:681
template bool BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableKernel::RemoveAt(BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableEntry*, unsigned int, const BSNavmeshInfo* const&, StaticAvoidNodeArray*&);

// @f4 0x140f4fa90  bscore/BSTScatterTable.h:1150
template bool BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableBase::RemoveAtImpl(const BSNavmeshInfo* const&, StaticAvoidNodeArray*&);

// @f4 0x140f4faf0  bscore/BSTArray.inl:451
template bool BSTArray<StaticAvoidNode, BSScrapArrayAllocator>::SetAllocSize(unsigned int);

// @f4 0x140f4fb40  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableKernel::SetAt(BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableEntry*);

// @f4 0x140f4fc90  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BSNavmeshInfo const*, StaticAvoidNodeArray*>::TableBase::SetAtImpl(const BSNavmeshInfo* const&, StaticAvoidNodeArray* const&);

// @f4 0x140f4fd20  bscore/BSTArray.inl:380
template bool BSTArray<StaticAvoidNode, BSScrapArrayAllocator>::SetSize(unsigned int);

// @f4 0x142ab16c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager

// @f4 0x142ab16d0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_StaticAvoidNodeManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_StaticAvoidNodeManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_StaticAvoidNodeManager);
}

// @f4 0x142be6530
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager

// @f4 0x142be6540
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_StaticAvoidNodeManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_StaticAvoidNodeManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_StaticAvoidNodeManager

// @f4 0x142be6550


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fNodeDistanceThresholdSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fNodeDistanceThreshold:Pathfinding" (the key of the setting at fNodeDistanceThresholdSC)
void DestroyINISetting_fNodeDistanceThreshold_Pathfinding()
{
	fNodeDistanceThresholdSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fNodeDistanceThresholdSC));
	Setting_dtor(&fNodeDistanceThresholdSC);
}
