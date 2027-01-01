// Functions of shared/nvflex/CollisionGeometryCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdio.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include "havok_base.h"
#include <stdint.h>
#include <memory>
#include "MemoryManager.h"
#include <vector>
#include <new>
#include <windows.h>
#include <cstdint>
#include <utility>
#include <xutility>
#include <stdexcept>
#include "shared/AlwaysMatchFunctor.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterTableEntry.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/TableEntry.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "enums/BSContainer.h"
#include "layout/BSTScatterTableBase_hknpBodyId_unsigned_int.h"
#include "layout/CollisionGeometryCache_ShapeRef.h"
#include "layout/hknpBodyId.h"
#include "layout/std_list_pair_double.h"

// @f4 0x140256b70  shared/nvflex/CollisionGeometryCache.cpp:381
namespace ns_NVFlex_CollisionGeometryCache_PushToDevice {
struct FlexSolver;
struct FlexMesh;
struct FlexShapeGeometry {
  FlexMesh *mesh;
  unsigned shapeData[2];
};
struct FlexVector {
  float x, y, z, w;
};
extern "C" void flexSetShapes(FlexSolver *, const FlexShapeGeometry *, int,
                              const FlexVector *, const FlexVector *,
                              const unsigned *, const FlexVector *,
                              const FlexVector *, const FlexVector *,
                              const FlexVector *, const unsigned *, int, int);

namespace NVFlex {
struct ProfileRange {
  const char *name;
  double enterTime;
  bool myTimerOff;
};
void NVFlex_Timer_NVFlex_timer_CPU_ctor(ProfileRange *, const char *);
void NVFlex_Timer_NVFlex_timer_CPU_dtor(ProfileRange *);
void BSCRC32_GenerateCRC_uint64(unsigned *, FlexMesh *, unsigned);
struct MeshState {
  void *deviceData;
  unsigned lastUsed;
  unsigned attributes;
};
struct MeshBucket {
  FlexMesh *Key;
  MeshState Value;
  MeshBucket *pNext;
};
struct OverwriteExisting {};
struct MeshMap {
  unsigned metadata, capacity, freeCount, freeIndex;
  MeshBucket *sentinel;
  void *allocation;
  MeshBucket *buckets;
  bool lookup(FlexMesh *key, MeshState &value) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    MeshBucket *found = 0;
    if (buckets) {
      MeshBucket *entry = buckets + (hash & (capacity - 1));
      if (entry && entry->pNext) {
        do {
          if (entry->Key == key) {
            found = entry;
            break;
          }
          entry = entry->pNext;
        } while (entry && entry != sentinel);
      }
    }
    bool present = found != 0;
    if (present)
      value = found->Value;
    return present;
  }
};
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache(MeshMap *, MeshBucket *, unsigned, FlexMesh *const *,
                   const MeshState *, const OverwriteExisting &);
void BSTScatterTableBase_Rehash_CachedShape(MeshMap *);
struct PinnedStorage {
  void *data;
  unsigned capacity;
};
template <class T> struct ShapeArray : PinnedStorage, BSTArrayBase {
  T *items() const { return static_cast<T *>(data); }
  T &operator[](unsigned i) const { return items()[i]; }
};
enum ShapeType { Sphere, Capsule, Box, Convex };
inline ShapeType shapeType(unsigned flags) {
  return static_cast<ShapeType>(flags & 7);
}
struct CollisionGeometryCache {
  char objectCaches[0x80];
  MeshMap meshes;
  char otherCaches[0x30];
  ShapeArray<FlexShapeGeometry> shapeGeometries;
  ShapeArray<unsigned> shapeFlags, shapeOffsets;
  ShapeArray<FlexVector> shapeAabbMins, shapeAabbMaxs, shapePositions, shapeRotations,
      shapePrevPositions, shapePrevRotations;
  unsigned updateCounter;
  void PushToDevice(FlexSolver *solver);
};

// src: STRING "NVFlex::CollisionGeometryCache::PushToDevice"
void CollisionGeometryCache::PushToDevice(FlexSolver *solver) {
  ProfileRange t;
  NVFlex_Timer_NVFlex_timer_CPU_ctor(&t, "NVFlex::CollisionGeometryCache::PushToDevice");
  if (shapeFlags.size) {
    for (unsigned i = 0; i < shapeFlags.size; ++i) {
      if (shapeType(shapeFlags[i]) == Convex) {
        FlexMesh *mesh = shapeGeometries[shapeOffsets[i]].mesh;
        MeshMap &map = meshes;
        MeshState value;
        FlexMesh *key = mesh;
        if (map.lookup(mesh, value)) {
          value.lastUsed = updateCounter;
          unsigned hash;
          BSCRC32_GenerateCRC_uint64(&hash, mesh, 0);
          unsigned savedHash = hash;
          OverwriteExisting overwrite;
          while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache(&map, map.buckets, savedHash, &key, &value,
                                overwrite))
            BSTScatterTableBase_Rehash_CachedShape(&map);
        } else {
          printf("Invalid mesh reference in shape geometries %p\n", mesh);
        }
      }
    }
    {
      ProfileRange upload;
      NVFlex_Timer_NVFlex_timer_CPU_ctor(&upload, "flexSetShapes");
      flexSetShapes(solver, shapeGeometries.items(), shapeGeometries.size, shapeAabbMins.items(),
                    shapeAabbMaxs.items(), shapeOffsets.items(), shapePositions.items(),
                    shapeRotations.items(), shapePrevPositions.items(),
                    shapePrevRotations.items(), shapeFlags.items(), shapeFlags.size, 2);
      NVFlex_Timer_NVFlex_timer_CPU_dtor(&upload);
    }
  } else {
    ProfileRange clear;
    NVFlex_Timer_NVFlex_timer_CPU_ctor(&clear, "flexSetShapes0");
    flexSetShapes(solver, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);
    NVFlex_Timer_NVFlex_timer_CPU_dtor(&clear);
  }
  ++updateCounter;
  NVFlex_Timer_NVFlex_timer_CPU_dtor(&t);
}
} // namespace NVFlex
}   // namespace ns_NVFlex_CollisionGeometryCache_PushToDevice

// @f4 0x140256e80  shared/nvflex/CollisionGeometryCache.cpp:457
namespace ns_NVFlex_CollisionGeometryCache_FindTriangleMesh {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x50];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, uint64_t parent)
{
    void* value = 0;
    Entry* e = table->table.find(parent);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_NVFlex_CollisionGeometryCache_FindTriangleMesh

// @f4 0x1402570b0  shared/nvflex/CollisionGeometryCache.cpp:466
namespace ns_NVFlex_CollisionGeometryCache_TrimTriangleMeshes {
extern "C" void NVFlex_Timer_NVFlex_timer_CPU_ctor(void* self, const char* name);
extern "C" void BSTScatterTableBase_ConditionalRemoveImpl_FlexTriangleMesh(void* self, void* desc);
extern "C" void NVFlex_Timer_NVFlex_timer_CPU_dtor(void* self);

struct CollisionGeometryCache {
    uint8_t unk00[0x80];
    uint8_t unk80;
};

extern "C" void NVFlex_CollisionGeometryCache_TrimTriangleMeshes(CollisionGeometryCache* self)
{
    uint8_t t[0x20];
    NVFlex_Timer_NVFlex_timer_CPU_ctor(t, "TrimTriangleMeshes");
    struct {
        CollisionGeometryCache* obj;
        uint32_t* value;
    } desc;
    uint32_t value = 0x258;
    desc.obj = self;
    desc.value = &value;
    BSTScatterTableBase_ConditionalRemoveImpl_FlexTriangleMesh(&self->unk80, &desc);
    NVFlex_Timer_NVFlex_timer_CPU_dtor(t);
}
}   // namespace ns_NVFlex_CollisionGeometryCache_TrimTriangleMeshes

// @f4 0x140257120  shared/nvflex/CollisionGeometryCache.cpp:39
namespace ns_CollisionGeometryCache_lambda_a6001c0d_operator_call {
extern "C" {
    void flexDestroyTriangleMesh_2(void* param);
}

int32_t CollisionGeometryCache_lambda_a6001c0d_operator_call(void* self, void* m)
{
    flexDestroyTriangleMesh_2(m);
    return BSContainer::Continue;
}
}   // namespace ns_CollisionGeometryCache_lambda_a6001c0d_operator_call

// @f4 0x140257140  shared/nvflex/CollisionGeometryCache.cpp:47
namespace ns_CollisionGeometryCache_lambda_a6001c0d_helper_func_cdecl {
uint32_t flexDestroyTriangleMesh_2(void* first, void* second, void* third, void* fourth);

// Forward the incoming arguments to the queued worker and report success.
uint32_t CollisionGeometryCache_lambda_a6001c0d_helper_func_cdecl(void* m, void* c, void* third, void* fourth)
{
    flexDestroyTriangleMesh_2(m, c, third, fourth);
    return BSContainer::Continue;
}
}   // namespace ns_CollisionGeometryCache_lambda_a6001c0d_helper_func_cdecl

// @f4 0x140257190  shared/nvflex/CollisionGeometryCache.cpp:63
namespace ns_CollisionGeometryCache_lambda_cefb9f69_operator_call {
// src: PC_PDB_2019 0x140257190

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

struct hknpBodyId
{
    unsigned int uiID;
    bool operator==(const hknpBodyId& arOther) const { return uiID == arOther.uiID; }
};

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    __forceinline const entry_type* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey.uiID, 0);
        const entry_type* pFound = 0;
        if (pTable) {
            const entry_type* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const K& akKey, V& arValue) const
    {
        const entry_type* pEntry = Find(akKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    char pad20[0x08];
    entry_type* pTable;
};

struct CachedBody
{
    char pad00[0x18];
    bool bUsed;   // +0x18
    char pad19[0x1c - 0x19];
};

struct CollisionGeometryCache
{
    CachedBody* pBodies;                                  // +0x00 (BSTArray data)
    char pad08[0x18 - 0x08];
    BSTHashMap<hknpBodyId, unsigned int> kBodyMap;      // +0x18
};

struct MarkUsedBodiesClosure
{
    CollisionGeometryCache* pThis;
    unsigned int& ruiUsedCount;
};

int CollisionGeometryCache_lambda_cefb9f69_operator_call(const MarkUsedBodiesClosure& arClosure, hknpBodyId aBodyId)
{
    unsigned int uiIndex;
    if (arClosure.pThis->kBodyMap.GetAt(aBodyId, uiIndex)) {
        arClosure.pThis->pBodies[uiIndex].bUsed = true;
        ++arClosure.ruiUsedCount;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CollisionGeometryCache_lambda_cefb9f69_operator_call

// @f4 0x140257250  shared/nvflex/CollisionGeometryCache.cpp:474
namespace ns_CollisionGeometryCache_lambda_8e153a2e_operator_call {
// Declarations of the two unnamed helpers used below.  Their addresses come from the pack's symbol map.
void BSCRC32_GenerateCRC_uint64(void* out, void* object, uint32_t flags);
void BSTScatterTableKernel_ShapeRef_FlexTriangleMesh_ptr_ConditionalRemoveAt_AlwaysMatchFunctor(void* params, void* neighbor, uint32_t count, void* owner, void* result);

// The Flex triangle-array destructor is a named import in the game's symbol map.
extern "C" void flexDestroyTriangleMesh(void* mesh);

struct RefObject;

struct RefObjectVTable {
    void* unknown0;
    void* unknown8;
    void* unknown10;
    void (__fastcall* release)(RefObject* self);
};

// A word at +8 holds a 16-bit reference count and a 16-bit tag at +0xA.
union RefWord {
    volatile uint32_t value;
    struct {
        uint16_t count;
        uint16_t tag;
    } halves;
};

struct RefObject {
    RefObjectVTable* vtbl;
    RefWord refs;
    uint32_t trailing;
};

// Small parameter block reached at +0x50 of the generation object.
struct GenParams {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
};

struct NVFlex_CollisionGeometryCache {
    int32_t f000;
    int32_t f004;
    int32_t objectInfoArray_iAllocSize;
    int32_t f00C;
    int32_t objectInfoArray_iSize;
    int32_t f014;
    int32_t f018;
    int32_t f01C;
    int32_t f020;
    int32_t objectMap_uiSize;
    int32_t objectMap_uiFree;
    int32_t objectMap_uiLastFree;
    int32_t f030;
    int32_t f034;
    int32_t f038;
    int32_t f03C;
    int32_t f040;
    int32_t f044;
    int32_t f048;
    int32_t f04C;
    GenParams params;
    void* meshMap_pTable;

    int32_t f078;
    int32_t f07C;
    int32_t f080;
    int32_t meshUsage_uiSize;
    int32_t meshUsage_uiFree;
    int32_t meshUsage_uiLastFree;
    int32_t f090;
    int32_t f094;
    int32_t f098;
    int32_t f09C;
    int32_t f0A0;
    int32_t f0A4;
    int32_t f0A8;
    int32_t f0AC;
    int32_t triangleIndices_uiAllocSize;
    int32_t f0B4;
    int32_t triangleIndices_iSize;
    int32_t f0BC;
    int32_t f0C0;
    int32_t f0C4;
    int32_t triangleVertices_uiAllocSize;
    int32_t f0CC;
    int32_t triangleVertices_iSize;
    int32_t f0D4;
    int32_t f0D8;
    int32_t f0DC;
    int32_t shapeGeometries_uiAllocSize;
    int32_t f0E4;
    int32_t shapeGeometries_iSize;
    int32_t f0EC;
    int32_t f0F0;
    int32_t f0F4;
    int32_t shapeFlags_uiAllocSize;
    int32_t f0FC;
    int32_t shapeFlags_iSize;
    int32_t f104;
    int32_t f108;
    int32_t f10C;
    int32_t shapeOffsets_uiAllocSize;
    int32_t f114;
    int32_t shapeOffsets_iSize;
    int32_t f11C;
    int32_t f120;
    int32_t f124;
    int32_t shapeAabbMins_uiAllocSize;
    int32_t f12C;
    int32_t shapeAabbMins_iSize;
    int32_t f134;
    int32_t f138;
    int32_t f13C;
    int32_t shapeAabbMaxs_uiAllocSize;
    int32_t f144;
    int32_t shapeAabbMaxs_iSize;
    int32_t f14C;
    int32_t f150;
    int32_t f154;
    int32_t shapePositions_uiAllocSize;
    int32_t f15C;
    int32_t shapePositions_iSize;
    int32_t f164;
    int32_t f168;
    int32_t f16C;
    int32_t shapeRotations_uiAllocSize;
    int32_t f174;
    int32_t shapeRotations_iSize;
    int32_t f17C;
    int32_t f180;
    int32_t f184;
    int32_t shapePrevPositions_uiAllocSize;
    int32_t f18C;
    int32_t shapePrevPositions_iSize;
    int32_t f194;
    int32_t f198;
    int32_t f19C;
    int32_t shapePrevRotations_uiAllocSize;
    int32_t f1A4;
    int32_t shapePrevRotations_iSize;
    int32_t f1AC;
    int32_t updateCounter;

};

struct Counter {
    int32_t value;
};

struct NVFlex_CollisionGeometryCache_CachedShape {
    RefObject* ref;
    int32_t lastUsed;
};

struct GenerationManager {
    NVFlex_CollisionGeometryCache* __this;
    Counter* kNumFramesBeforeRemove;
};

// Reasoned name: it checks the triangle budget before releasing a Flex triangle mesh and its parameters.
// src: reasoned name from the flexDestroyTriangleMesh call and the generation-state layout
int32_t ReleaseFlexTriangles(GenerationManager* manager, void* m, NVFlex_CollisionGeometryCache_CachedShape* owner, bool* remove)
{
    if ((int32_t)(manager->__this->updateCounter - owner->lastUsed) > manager->kNumFramesBeforeRemove->value) {
        flexDestroyTriangleMesh(m);

        {
            RefObject* const ref = owner->ref;
            if (ref->refs.halves.tag != 0) {
                uint32_t oldValue;
                uint32_t newValue;
                do {
                    oldValue = ref->refs.value;
                    const uint32_t mixed = (oldValue - 1) ^ oldValue;
                    newValue = oldValue ^ (mixed & 0xFFFFu);
                } while (_InterlockedCompareExchange((long*)&ref->refs.value, (long)newValue, (long)oldValue) != (long)oldValue);

                if ((uint16_t)newValue == 0)
                    ref->vtbl->release(ref);
            }
        }

        NVFlex_CollisionGeometryCache* const state = manager->__this;
        uint8_t outParams;
        uint32_t resultCount;
        BSCRC32_GenerateCRC_uint64(&resultCount, owner->ref, 0);

        BSTScatterTableKernel_ShapeRef_FlexTriangleMesh_ptr_ConditionalRemoveAt_AlwaysMatchFunctor(&state->params, state->meshMap_pTable, resultCount, owner, &outParams);

        *remove = true;
    } else {
        *remove = false;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CollisionGeometryCache_lambda_8e153a2e_operator_call

// @f4 0x140257330  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CollisionGeometryCache_lambda_08fdaa6e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool CollisionGeometryCache_lambda_08fdaa6e_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_CollisionGeometryCache_lambda_08fdaa6e_operator_call

// @f4 0x1402573b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CollisionGeometryCache_lambda_d72f437b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool CollisionGeometryCache_lambda_d72f437b_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_CollisionGeometryCache_lambda_d72f437b_operator_call

// @f4 0x140257440  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CollisionGeometryCache_lambda_5ce80261_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CollisionGeometryCache_lambda_5ce80261_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CollisionGeometryCache_lambda_5ce80261_operator_call

// @f4 0x140257490  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CollisionGeometryCache_lambda_5ce80261_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CollisionGeometryCache_lambda_5ce80261_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CollisionGeometryCache_lambda_5ce80261_helper_func_cdecl

// @f4 0x140257510  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CollisionGeometryCache_lambda_54ab8432_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CollisionGeometryCache_lambda_54ab8432_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CollisionGeometryCache_lambda_54ab8432_operator_call

// @f4 0x140257530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CollisionGeometryCache_lambda_54ab8432_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CollisionGeometryCache_lambda_54ab8432_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CollisionGeometryCache_lambda_54ab8432_helper_func_cdecl

// @f4 0x140257700  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_FlexTriangleMesh_CollisionGeometryCache: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_FlexTriangleMesh_CollisionGeometryCache(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x140257720  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_FlexTriangleMesh_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_FlexTriangleMesh_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_FlexTriangleMesh_BSIntToType

// @f4 0x140257740  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_NVFlex_CollisionGeometryCache_ShapeRef: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_NVFlex_CollisionGeometryCache_ShapeRef(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x140257760  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_NVFlex_CollisionGeometryCache_ShapeRef_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_NVFlex_CollisionGeometryCache_ShapeRef_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_NVFlex_CollisionGeometryCache_ShapeRef_BSIntToType

// @f4 0x140257780  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_hknpBodyId_CollisionGeometryCache {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC_hknpBodyId_CollisionGeometryCache(const uint32_t* aData, int aInitialValue)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *aData, aInitialValue);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_hknpBodyId_CollisionGeometryCache

// @f4 0x1402577a0  bscore/BSCRC32.h:88
namespace ns_BSCRC32_CRC_hknpBodyId_BSIntToType {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_hknpBodyId_BSIntToType(int* aData, int aInitialValue, void* apUnused)
{
	int uiCRC;
	BSCRC32_GenerateCRC_2(&uiCRC, *aData, aInitialValue);
	return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_hknpBodyId_BSIntToType

// @f4 0x1402577d0  bscore/BSTScatterTable.h:606
// src: PDB 1.10.155 name BSTScatterTableKernel::ConditionalRemoveAt.
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// description (ours): BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool BSTScatterTableKernel_ShapeRef_FlexTriangleMesh_ptr_ConditionalRemoveAt_AlwaysMatchFunctor(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* pentry = &entries[hash & (table->capacity - 1)];
        if (pentry->next) {
            ScatterTableEntry64* pprev = 0;
            do {
                if (pentry->key == *key) {
                    ScatterTableEntry64* pfree = pentry->next;
                    removed = true;
                    if (pfree == table->sentinel) {
                        if (pprev) {
                            pprev->next = table->sentinel;
                        }
                        pentry->next = 0;
                    } else {
                        pentry->next = 0;
                        memcpy_s(pentry, sizeof(ScatterTableEntry64), pfree, sizeof(ScatterTableEntry64));
                        pfree->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    pprev = pentry;
                    pentry = pentry->next;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}

// @f4 0x1402578a0  bscore/BSTScatterTable.h:1181
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_FlexTriangleMesh {
struct FlexTriangleMesh;
extern "C" void flexDestroyTriangleMesh(FlexTriangleMesh*);
namespace BSCRC32 {
    void GenerateCRC(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}
class hknpShape : public hkReferencedObject {};

namespace NVFlex {
class CollisionGeometryCache {
public:
    struct ShapeRef {
        const hknpShape* shape;
    };
    struct CachedShape {
        ShapeRef ref;
        int lastUsed;
    };
    struct MeshMap {
        struct Entry {
            ShapeRef key;
            FlexTriangleMesh* mesh;
            Entry* next;
        };
        unsigned metadata, capacity, freeCount, freeIndex;
        Entry* sentinel;
        void* allocator;
        Entry* entries;

        __forceinline void Remove(const ShapeRef& ref) {
            unsigned hash;
            BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(ref.shape), 0);
            if (!entries)
                return;
            Entry* entry = entries + (hash & (capacity - 1));
            if (!entry->next)
                return;
            Entry* previous = 0;
            do {
                if (entry->key.shape == ref.shape) {
                    Entry* next = entry->next;
                    if (next == sentinel) {
                        if (previous)
                            previous->next = sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++freeCount;
                    return;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != sentinel);
        }
    };
    char objectInfoAndMap[72];
    void* meshMapState;
    MeshMap meshMap;
    char meshUsageAndArrays[312];
    int updateCounter;
};

struct TrimMeshes {
    CollisionGeometryCache* cache;
    const int* maxAge;

    __forceinline bool operator()(FlexTriangleMesh* mesh, CollisionGeometryCache::CachedShape shape) const {
        if (cache->updateCounter - shape.lastUsed <= *maxAge)
            return false;
        flexDestroyTriangleMesh(mesh);
        shape.ref.shape->removeReference();
        cache->meshMap.Remove(shape.ref);
        return true;
    }
};
}

template<class Key> struct BSTScatterTableDefaultHashPolicy;
template<class Key, class Value, class Storage, class Hash, class Alloc, unsigned Alignment>
struct BSTScatterTableTraits;

typedef NVFlex::CollisionGeometryCache::CachedShape CachedShape;
typedef BSTScatterTableEntry<FlexTriangleMesh*, CachedShape, BSTScatterTableDefaultKVStorage> MeshEntry;
typedef BSTScatterTableTraits<FlexTriangleMesh*, CachedShape, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<FlexTriangleMesh*>, BSTScatterTableHeapAllocator<MeshEntry>, 8> MeshTraits;

template<class Traits> class BSTScatterTableBase;
template<> class BSTScatterTableBase<MeshTraits> {
    struct Entry {
        FlexTriangleMesh* key;
        CachedShape value;
        Entry* next;
    };
    unsigned metadata, capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    struct Iterator {
        Entry* entry;
        Entry* last;
    };
    static bool IsEmpty(Entry* p, Entry* stop) {
        return p < stop && !p->next;
    }
    static Entry* Seek(Entry* p, Entry* stop) {
        while (IsEmpty(p, stop)) ++p;
        return p;
    }
protected:
    template<class Predicate> void ConditionalRemoveImpl(const Predicate& aFunctor);
};

// The two captured pointers supply the cache and age limit for the removal predicate.
template<>
// src: PC_PDB_2019 0x1402578a0
void BSTScatterTableBase<MeshTraits>::ConditionalRemoveImpl(const NVFlex::TrimMeshes& aFunctor)
{
    Entry* first = 0;
    Entry* bound = 0;
    if (entries) {
        bound = entries + capacity;
        first = Seek(entries, bound);
    }
    Iterator iter;
    iter.entry = first;
    iter.last = bound;
    Entry*& curr = iter.entry;
    Entry* limit = iter.last;
    Entry* end = entries ? entries + capacity : 0;
    while (curr != end) {
        if (aFunctor(curr->key, curr->value)) {
            Entry* following = curr;
            Entry* next = curr->next;
            if (next) {
                Entry* removed;
                if (next == sentinel) {
                    unsigned hash;
                    BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(curr->key), 0);
                    Entry* previous = entries + (hash & (capacity - 1));
                    if (previous != curr) {
                        while (previous->next != curr)
                            previous = previous->next;
                        previous->next = sentinel;
                    }
                    removed = curr;
                    ++following;
                } else {
                    curr->key = next->key;
                    curr->value = next->value;
                    curr->next = next->next;
                    removed = next;
                    if (next < curr)
                        ++following;
                }
                removed->next = 0;
                ++freeCount;
            }
            curr = Seek(following, limit);
        } else {
            do {
                ++curr;
            } while (IsEmpty(curr, limit));
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_FlexTriangleMesh

// @f4 0x140257b30  bscore/BSTArray.h:712
namespace ns_BSTArray_hknpBodyId_BSTArrayHeapAllocator_ForEach_lambda_cefb9f69 {
class Visitor
{
public:
    uint32_t CollisionGeometryCache_lambda_cefb9f69_operator_call(uint32_t value);
};

class BSTArray_hknpBodyId
{
public:
    uint32_t BSTArray_hknpBodyId_BSTArrayHeapAllocator_ForEach_lambda_cefb9f69(Visitor* visitor);

    uint32_t* pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

uint32_t BSTArray_hknpBodyId::BSTArray_hknpBodyId_BSTArrayHeapAllocator_ForEach_lambda_cefb9f69(Visitor* functor)
{
    uint32_t result = 1;
    uint32_t* begin = iSize == 0 ? 0 : pBuffer;
    uint32_t* end = iSize == 0 ? 0 : pBuffer + iSize;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor->CollisionGeometryCache_lambda_cefb9f69_operator_call(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_hknpBodyId_BSTArrayHeapAllocator_ForEach_lambda_cefb9f69

// @f4 0x140257ba0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_FlexTriangleMesh {
// addr: 0x140257ba0
// src: reasoned from PC_PDB_2019 0x140257ba0 (BSTScatterTableBase ForEachImpl, CollisionGeometryCache)
// Visits the used slots of a collision-geometry scatter table and destroys
// each cached triangle mesh.

struct FlexTriangleMesh;

struct CachedShape
{
    unsigned long long m_unk00;
    unsigned long long m_unk08;
};

struct FlexEntry
{   static bool IsSlotUnused(const FlexEntry* apEntry, const FlexEntry* apEnd) { return apEntry < apEnd && apEntry->next == nullptr; }
    FlexTriangleMesh* key;           // +0x00
    CachedShape value;     // +0x08
    FlexEntry* next;       // +0x18
};  // size 0x20

struct FlexTable
{
    unsigned int m_unk00;              // +0x00
    unsigned int m_uiCapacity;         // +0x04
    unsigned int m_unk08;              // +0x08
    unsigned int m_unk0C;              // +0x0C
    unsigned int m_unk10;              // +0x10
    unsigned int m_unk14;              // +0x14
    unsigned int m_unk18;              // +0x18
    unsigned int m_unk1C;              // +0x1C
    const FlexEntry* m_pTable; // +0x20
};

extern "C" void flexDestroyTriangleMesh(FlexTriangleMesh* apMesh);

void BSTScatterTableBase_ForEachImpl_FlexTriangleMesh(const FlexTable* apTable)
{
    const FlexEntry* pEntry = nullptr;
    const FlexEntry* pEnd = nullptr;
    if (apTable->m_pTable)
    {
        pEntry = apTable->m_pTable;
        pEnd = apTable->m_pTable + apTable->m_uiCapacity;
        while (FlexEntry::IsSlotUnused(pEntry, pEnd))
            ++pEntry;
    }
    const FlexEntry* pEnd2 = nullptr;
    if (apTable->m_pTable)
        pEnd2 = apTable->m_pTable + apTable->m_uiCapacity;
    while (pEntry != pEnd2)
    {
        flexDestroyTriangleMesh(pEntry->key);
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_FlexTriangleMesh

// @f4 0x140257c90  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_CollisionGeometryCache {
struct Key;
struct Value;

struct BSTScatterTableEntry
{
    const Key* key;
    Value* value;
    BSTScatterTableEntry* pNext;
};

struct HashTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeIndex;
    uint32_t entryCount;
    const BSTScatterTableEntry* chainEnd;

    const BSTScatterTableEntry* Find(const BSTScatterTableEntry* entries, uint32_t hash, const Key* const& key) const
    {
        const BSTScatterTableEntry* found = 0;
        if (entries)
        {
            const size_t index = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
            const BSTScatterTableEntry* entry = entries + index;
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool BSTScatterTableKernel_GetAt_CollisionGeometryCache(const HashTable* table, const BSTScatterTableEntry* apTable, uint32_t auiHashValue,
                  const Key* const& aKey, Value*& aValue)
{
    const BSTScatterTableEntry* entry = table->Find(apTable, auiHashValue, aKey);
    const bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CollisionGeometryCache

// @f4 0x140257d70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CachedShape {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* mgr, uint32_t* initFlag);
void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

struct CachedShape {  // src: reasoned
    uint64_t ref;
    uint64_t unk08;
};

struct BSTScatterTableEntry {  // src: reasoned
    uint64_t key;
    CachedShape Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase {  // src: reasoned
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
    uint64_t unk18;
    BSTScatterTableEntry* pTable;

    typedef void (*EntryCallback)(uint64_t* key, CachedShape* value);

    void FreeBuffer(void* ptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    }

    void BSTScatterTableBase_KillTable_CachedShape(EntryCallback callback, bool deallocate);  // src: reasoned
};

void BSTScatterTableBase::BSTScatterTableBase_KillTable_CachedShape(EntryCallback aFunctor, bool abFreeMemory) {
    BSTScatterTableEntry* pentry = pTable;
    if (pentry) {
        uint32_t uisize = uiSize;
        while (uisize != 0) {
            --uisize;
            if (pentry->pNext) {
                aFunctor(&pentry->key, &pentry->Value);
                pentry->pNext = nullptr;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            FreeBuffer(pTable);
            uiSize = 0;
            pTable = nullptr;
        }
    } else {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CachedShape

// @f4 0x140257e30  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ShapeRef {
struct BSTScatterTableEntry
{
    uint64_t Key;
    uint64_t Value;
    void* pNext;
};

struct EntryTable
{
    uint32_t flags;
    uint32_t count;
    uint32_t firstFree;
    uint32_t nextFree;
    void* allocator;
    uint64_t generation;
    BSTScatterTableEntry* entries;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeEntries(void* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_KillTable_ShapeRef(EntryTable* table, void (*aFunctor)(BSTScatterTableEntry*, uint64_t*), bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->entries;
    if (pentry)
    {
        uint32_t uisize = table->count;
        while (uisize)
        {
            --uisize;
            if (pentry->pNext)
            {
                aFunctor(pentry, &pentry->Value);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory)
        {
            FreeEntries(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->firstFree = table->count;
    table->nextFree = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ShapeRef

// @f4 0x140257ef0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_hknpBodyId_uint {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_hknpBodyId_uint(layout::BSTScatterTableBase_hknpBodyId_unsigned_int* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(reinterpret_cast<unsigned char*>(table) + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(&table->pTable);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t uisize = counts.capacity; uisize--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                aFunctor(entry, entry + 4);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_hknpBodyId_uint
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140257fb0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache {
typedef const char* Key;
struct Val { uint64_t ref; uint64_t b; };
struct BSTScatterTableEntry { Key key; Val Value; BSTScatterTableEntry* pNext; };

extern "C" {
    BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_CachedShape(void* table, BSTScatterTableEntry* entries);
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, Key key, uint32_t seed);
}

static inline void FillEntry(BSTScatterTableEntry* dst, Key key, const Val& val, BSTScatterTableEntry* nxt) {
    dst->key = key;
    dst->Value = val;
    dst->pNext = nxt;
}

struct BSTScatterTableKernel {
    uint32_t f00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;

    // Inserts key-value entry into scatter table, resolving bucket collisions via free-list.
    // src: reasoned name
    bool Insert(BSTScatterTableEntry* entries, uint32_t hash, const Key& key, const Val& val);
};

bool BSTScatterTableKernel::Insert(BSTScatterTableEntry* entries, uint32_t auiHashValue, const Key& aKey, const Val& aValue) {
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[(uiSize - 1) & auiHashValue];
        Key k = aKey;
        if (!phead->pNext) {
            FillEntry(phead, k, aValue, pTerminator);
            --uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->Value = aValue;
                    found = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != pTerminator);
            if (found) {
                inserted = true;
            } else {
                BSTScatterTableEntry* spare = BSTScatterTableKernel_GetNewEntry_CachedShape(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_uint64(&homeHash, phead->key, 0);
                    BSTScatterTableEntry* home = &entries[(uiSize - 1) & homeHash];
                    if (phead == home) {
                        FillEntry(spare, aKey, aValue, phead->pNext);
                        phead->pNext = spare;
                    } else {
                        BSTScatterTableEntry* prev = home;
                        while (prev->pNext != phead) {
                            prev = prev->pNext;
                        }
                        memcpy_s(spare, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        prev->pNext = spare;
                        FillEntry(phead, aKey, aValue, pTerminator);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache

// @f4 0x140258150  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_CollisionGeometryCache {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_ShapeRef(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_CollisionGeometryCache(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_CollisionGeometryCache(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->next) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = phead;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ShapeRef(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->key, 0);
                    ScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->next);
                        phead->next = freeEntry;
                    } else {
                        while (pcoll->next != phead) {
                            pcoll = pcoll->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            phead,
                            sizeof(ScatterTableEntry));
                        pcoll->next = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CollisionGeometryCache

// @f4 0x1402582c0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_hknpBodyId_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_hknpBodyId_unsigned_int
{
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry_hknpBodyId_unsigned_int* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_hknpBodyId_unsigned_int* pTerminator;
};

extern BSTScatterTableEntry_hknpBodyId_unsigned_int* BSTScatterTableKernel_GetNewEntry_hknpBodyId_uint(BSTScatterTableKernel* table, BSTScatterTableEntry_hknpBodyId_unsigned_int* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_hknpBodyId_unsigned_int* entry, BSTScatterTableEntry_hknpBodyId_unsigned_int* next, const uint32_t* key, const uint32_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_hknpBodyId_unsigned_int* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_hknpBodyId_unsigned_int* start, const uint32_t* key)
{
    BSTScatterTableEntry_hknpBodyId_unsigned_int* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_hknpBodyId_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_hknpBodyId_unsigned_int* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_hknpBodyId_unsigned_int* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_hknpBodyId_unsigned_int* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_hknpBodyId_unsigned_int* freeEntry = BSTScatterTableKernel_GetNewEntry_hknpBodyId_uint(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_hknpBodyId_unsigned_int* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(freeEntry, phead->pNext, aKey, aValue);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
                        pcoll->pNext = freeEntry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_hknpBodyId_NoOpPreviousValueFunctor

// @f4 0x140258430  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache {
void BSTScatterTableBase_Rehash_CachedShape(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_CachedShape(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache

// @f4 0x1402584c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_CollisionGeometryCache {
void BSTScatterTableBase_Rehash_ShapeRef(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_CollisionGeometryCache(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_CollisionGeometryCache(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CollisionGeometryCache(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_ShapeRef(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_CollisionGeometryCache

// @f4 0x140258550  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_hknpBodyId_uint_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_hknpBodyId_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, layout::hknpBodyId* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_hknpBodyId_uint(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_hknpBodyId_uint_BSTScatterTableKernel(BSTScatterTableBase* object, layout::hknpBodyId* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, aKey->m_value, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_hknpBodyId_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_hknpBodyId_uint(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_hknpBodyId_uint_BSTScatterTableKernel

// @f4 0x1402585e0  VC/xmemory0:22
namespace ns_std_Allocate_std_List_node_std_pair_double_double_void {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// A 32-byte container element.
struct Element32
{
    uint64_t data[4];
};

// Allocator storage for count elements on the game heap (std::_Allocate shape); throws bad_alloc on overflow or failure.
Element32* std_Allocate_std_List_node_std_pair_double_double_void(size_t _Count)
{
    void* memory = 0;
    if (_Count == 0)
        ;
    else if (((size_t)-1 / sizeof(Element32) < _Count) || (memory = GameHeapAllocate(_Count * sizeof(Element32))) == 0)
        std::_Xbad_alloc();
    return static_cast<Element32*>(memory);
}
}   // namespace ns_std_Allocate_std_List_node_std_pair_double_double_void

// @f4 0x140258650  VC/xmemory0:22
namespace ns_std_Allocate_std_Tree_node_std_pair_char_double_void {
// std_Allocate_std_Tree_node_std_pair_char_double_void: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_std_Tree_node_std_pair_char_double_void(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_std_Tree_node_std_pair_char_double_void

// @f4 0x1402586c0  VC/xmemory0:22
namespace ns_std_Allocate_std_Tree_node_std_pair_char_std_pair_long_double_void {
// std_Allocate_std_Tree_node_std_pair_char_std_pair_long_double_void: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_std_Tree_node_std_pair_char_std_pair_long_double_void(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_std_Tree_node_std_pair_char_std_pair_long_double_void

// @f4 0x140258730  VC/list:850
namespace ns_std_List_buy_Buynode {
struct PairedPointers {
  void *first;
  void *second;
};
extern uint8_t *std_List_alloc_Buynode0(void *owner, const void *key, uint64_t flags);

// src: reasoned append of a record containing a captured pointer pair.
void *AppendCapturedPointerPair(void *owner, const void *_Next, uint64_t _Prev,
                                const PairedPointers &_V0) {
  uint8_t *record = std_List_alloc_Buynode0(owner, _Next, _Prev);
  new (record + 0x10) PairedPointers(_V0);
  return record;
}
}   // namespace ns_std_List_buy_Buynode

// @f4 0x140258760  VC/xtree:945
namespace ns_std_Tree_buy_Buynode_char_double {
struct _Tree_node { char pad00[0x18]; char _Color; char _Isnil; };   // the members used here

struct PairedPointers {
  void *first;
  void *second;
};
extern _Tree_node* std_Tree_buy_Buynode0_char_double(void *owner);

// src: reasoned append of a reset record containing a pointer pair.
void *AppendResetPointerPair(void *owner, const PairedPointers &_V0) {
  _Tree_node* record = std_Tree_buy_Buynode0_char_double(owner);
  PairedPointers *pair = reinterpret_cast<PairedPointers *>(reinterpret_cast<uint8_t*>(record) + 0x20);
  record->_Color = false;
  record->_Isnil = false;
  new (pair) PairedPointers(_V0);
  return record;
}
}   // namespace ns_std_Tree_buy_Buynode_char_double

// @f4 0x1402587a0  VC/xtree:945
namespace ns_std_Tree_buy_Buynode_long {
struct PointerIndexEntry {
  PointerIndexEntry(const PointerIndexEntry &source)
      : object(source.object), index(source.index), context(source.context) {}
  void *object;
  uint32_t index;
  void *context;
};
struct std__Tree_node_std_pair_char_std_pair_long_double_void_ptr {
  uint8_t unknown00[0x18];
  bool _Color;
  bool _Isnil;
  uint8_t unknown1a[6];
  PointerIndexEntry _Myval;
};
extern std__Tree_node_std_pair_char_std_pair_long_double_void_ptr *std_Tree_buy_Buynode0_long(void *owner);
// src: reasoned append of a copied pointer-index entry with reset flags.
std__Tree_node_std_pair_char_std_pair_long_double_void_ptr *
AppendPointerIndexEntry(void *owner, const PointerIndexEntry &_V0) {
  std__Tree_node_std_pair_char_std_pair_long_double_void_ptr *entry = std_Tree_buy_Buynode0_long(owner);
  entry->_Color = false;
  entry->_Isnil = false;
  new (&entry->_Myval) PointerIndexEntry(_V0);
  return entry;
}
}   // namespace ns_std_Tree_buy_Buynode_long

// @f4 0x140258b50  VC/xtree:1836
namespace ns_std_Tree_Insert_at_long {
// std::_Tree::_Insert_at (with custom MemoryManager allocator) // src: STRING "map/set<T> too long"
// Inserts a pre-allocated red-black tree node at the given position and rebalances the tree.

struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" __declspec(dllimport) __declspec(noreturn) void imp_Xlength_error_std_YAXPEBD_Z(const char* message);

struct std__Tree_node_std_pair_char_std_pair_long_double_void_ptr {
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Left;
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Parent;
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Right;
    char _Color;
    char _Isnil;
    uint64_t _Myval[3];
};

struct RBTreeIterator {
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* node;

    RBTreeIterator(std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* ptr) : node(ptr) {}
};

class std__Tree {
public:
    enum {
        RED = 0,
        BLACK = 1
    };

    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Myhead;
    size_t _Mysize;

    static size_t MaxSize() {
        return static_cast<size_t>(-1) / sizeof(std__Tree_node_std_pair_char_std_pair_long_double_void_ptr);
    }

    void RotateLeft(std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* whereNode) {
        std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* promoted = whereNode->_Right;
        whereNode->_Right = promoted->_Left;
        if (!promoted->_Left->_Isnil) {
            promoted->_Left->_Parent = whereNode;
        }
        promoted->_Parent = whereNode->_Parent;
        if (whereNode == _Myhead->_Parent) {
            _Myhead->_Parent = promoted;
        } else if (whereNode == whereNode->_Parent->_Left) {
            whereNode->_Parent->_Left = promoted;
        } else {
            whereNode->_Parent->_Right = promoted;
        }
        promoted->_Left = whereNode;
        whereNode->_Parent = promoted;
    }

    void RotateRight(std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* whereNode) {
        std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* promoted = whereNode->_Left;
        whereNode->_Left = promoted->_Right;
        if (!promoted->_Right->_Isnil) {
            promoted->_Right->_Parent = whereNode;
        }
        promoted->_Parent = whereNode->_Parent;
        if (whereNode == _Myhead->_Parent) {
            _Myhead->_Parent = promoted;
        } else if (whereNode == whereNode->_Parent->_Right) {
            whereNode->_Parent->_Right = promoted;
        } else {
            whereNode->_Parent->_Left = promoted;
        }
        promoted->_Right = whereNode;
        whereNode->_Parent = promoted;
    }

    RBTreeIterator std_Tree_Insert_at_long(bool addLeft, std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* whereNode, const void* valueRef, std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* newNode);
};

RBTreeIterator std__Tree::std_Tree_Insert_at_long(bool _Addleft, std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Wherenode, const void* _Val, std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Node) {
    if (MaxSize() - 1 <= _Mysize) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Node, false);
        imp_Xlength_error_std_YAXPEBD_Z("map/set<T> too long");
    }

    ++_Mysize;
    _Node->_Parent = _Wherenode;

    if (_Wherenode == _Myhead) {
        _Myhead->_Parent = _Node;
        _Myhead->_Left = _Node;
        _Myhead->_Right = _Node;
    } else if (_Addleft) {
        _Wherenode->_Left = _Node;
        if (_Wherenode == _Myhead->_Left) {
            _Myhead->_Left = _Node;
        }
    } else {
        _Wherenode->_Right = _Node;
        if (_Wherenode == _Myhead->_Right) {
            _Myhead->_Right = _Node;
        }
    }

    for (std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* cur = _Node; cur->_Parent->_Color == RED;) {
        if (cur->_Parent == cur->_Parent->_Parent->_Left) {
            _Wherenode = cur->_Parent->_Parent->_Right;
            if (_Wherenode->_Color == RED) {
                cur->_Parent->_Color = BLACK;
                _Wherenode->_Color = BLACK;
                cur->_Parent->_Parent->_Color = RED;
                cur = cur->_Parent->_Parent;
            } else {
                if (cur == cur->_Parent->_Right) {
                    cur = cur->_Parent;
                    RotateLeft(cur);
                }
                cur->_Parent->_Color = BLACK;
                cur->_Parent->_Parent->_Color = RED;
                RotateRight(cur->_Parent->_Parent);
            }
        } else {
            _Wherenode = cur->_Parent->_Parent->_Left;
            if (_Wherenode->_Color == RED) {
                cur->_Parent->_Color = BLACK;
                _Wherenode->_Color = BLACK;
                cur->_Parent->_Parent->_Color = RED;
                cur = cur->_Parent->_Parent;
            } else {
                if (cur == cur->_Parent->_Left) {
                    cur = cur->_Parent;
                    RotateRight(cur);
                }
                cur->_Parent->_Color = BLACK;
                cur->_Parent->_Parent->_Color = RED;
                RotateLeft(cur->_Parent->_Parent);
            }
        }
    }

    _Myhead->_Parent->_Color = BLACK;
    return RBTreeIterator(_Node);
}
}   // namespace ns_std_Tree_Insert_at_long

// @f4 0x1402592c0  VC/xtree:1780
namespace ns_std_Tree_Insert_nohint_char_double {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// A red-black tree node of a std::map-style container keyed by a 64-bit unsigned value (the Visual C++ 2012 _Tree
// node layout: left, parent, right, colour, nil flag, then the value).
struct TreeValue
{
	unsigned long long m_key;
};

struct std__Tree_node_std_pair_char_double_void_ptr
{
	std__Tree_node_std_pair_char_double_void_ptr* _Left;    // 00
	std__Tree_node_std_pair_char_double_void_ptr* _Parent;  // 08
	std__Tree_node_std_pair_char_double_void_ptr* _Right;   // 10
	char                _Color;   // 18
	char                _Isnil;   // 19
	TreeValue _Myval_first;   // 20
};

struct std__Tree_iterator
{
	std__Tree_node_std_pair_char_double_void_ptr* _Ptr;

	std__Tree_iterator(std__Tree_node_std_pair_char_double_void_ptr* a_node) : _Ptr(a_node) {}

	void Decrement()
	{
		if (_Ptr->_Isnil)
			_Ptr = _Ptr->_Right;
		else if (!_Ptr->_Left->_Isnil)
		{
			std__Tree_node_std_pair_char_double_void_ptr* node = _Ptr->_Left;
			while (!node->_Right->_Isnil)
				node = node->_Right;
			_Ptr = node;
		}
		else
		{
			std__Tree_node_std_pair_char_double_void_ptr* parent;
			while (!(parent = _Ptr->_Parent)->_Isnil && _Ptr == parent->_Left)
				_Ptr = parent;
			if (!_Ptr->_Isnil)
				_Ptr = parent;
		}
	}
};

struct TreeInsertResult
{
	std__Tree_iterator m_where;
	bool                   m_inserted;

	TreeInsertResult(const std__Tree_iterator& a_where, bool a_inserted) :
		m_where(a_where), m_inserted(a_inserted) {}
};

// The tree itself: the head (sentinel) node, then the element count.
struct std__Tree
{
	std__Tree_node_std_pair_char_double_void_ptr* _Myhead;  // 00
	unsigned long long  _Mysize;  // 08

	std__Tree_iterator std_Tree_Insert_at_Tmap_traits_char(bool a_addLeft, std__Tree_node_std_pair_char_double_void_ptr* a_where, TreeValue& a_value,
		std__Tree_node_std_pair_char_double_void_ptr* a_node);

	void FreeNode(std__Tree_node_std_pair_char_double_void_ptr* a_node)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(a_node, false);
	}

	TreeInsertResult std_Tree_Insert_nohint_Tmap_traits_double(bool a_leftish, TreeValue& a_value, std__Tree_node_std_pair_char_double_void_ptr* a_node);
};

// Inserts a node unless its key is already present (std::_Tree::_Insert_nohint of a unique-key tree); a duplicate's
// node is freed through the memory manager.
TreeInsertResult std__Tree::std_Tree_Insert_nohint_Tmap_traits_double(bool _Leftish, TreeValue& _Val,
	std__Tree_node_std_pair_char_double_void_ptr* _Newnode)
{
	std__Tree_node_std_pair_char_double_void_ptr* tryNode = _Myhead->_Parent;
	std__Tree_node_std_pair_char_double_void_ptr* whereNode = _Myhead;
	bool addLeft = true;

	while (!tryNode->_Isnil)
	{
		whereNode = tryNode;
		if (_Leftish)
			addLeft = !(tryNode->_Myval_first.m_key < _Val.m_key);
		else
			addLeft = _Val.m_key < tryNode->_Myval_first.m_key;
		tryNode = addLeft ? tryNode->_Left : tryNode->_Right;
	}

	std__Tree_iterator where(whereNode);
	if (!addLeft)
		;
	else if (where._Ptr == _Myhead->_Left)
		return TreeInsertResult(std_Tree_Insert_at_Tmap_traits_char(true, whereNode, _Val, _Newnode), true);
	else
		where.Decrement();

	if (where._Ptr->_Myval_first.m_key < _Val.m_key)
		return TreeInsertResult(std_Tree_Insert_at_Tmap_traits_char(addLeft, whereNode, _Val, _Newnode), true);

	FreeNode(_Newnode);
	return TreeInsertResult(where, false);
}
}   // namespace ns_std_Tree_Insert_nohint_char_double

// @f4 0x140259430  VC/xtree:1780
namespace ns_std_Tree_Insert_nohint_long {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// A red-black tree node of a std::map-style container keyed by a 64-bit unsigned value (the Visual C++ 2012 _Tree
// node layout: left, parent, right, colour, nil flag, then the value).
struct TreeValue
{
	unsigned long long m_key;
};

struct std__Tree_node_std_pair_char_std_pair_long_double_void_ptr
{
	std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Left;    // 00
	std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Parent;  // 08
	std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Right;   // 10
	char                _Color;   // 18
	char                _Isnil;   // 19
	TreeValue _Myval_first;   // 20
};

struct std__Tree_iterator
{
	std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Ptr;

	std__Tree_iterator(std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* a_node) : _Ptr(a_node) {}

	void Decrement()
	{
		if (_Ptr->_Isnil)
			_Ptr = _Ptr->_Right;
		else if (!_Ptr->_Left->_Isnil)
		{
			std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* node = _Ptr->_Left;
			while (!node->_Right->_Isnil)
				node = node->_Right;
			_Ptr = node;
		}
		else
		{
			std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* parent;
			while (!(parent = _Ptr->_Parent)->_Isnil && _Ptr == parent->_Left)
				_Ptr = parent;
			if (!_Ptr->_Isnil)
				_Ptr = parent;
		}
	}
};

struct TreeInsertResult
{
	std__Tree_iterator m_where;
	bool                   m_inserted;

	TreeInsertResult(const std__Tree_iterator& a_where, bool a_inserted) :
		m_where(a_where), m_inserted(a_inserted) {}
};

// The tree itself: the head (sentinel) node, then the element count.
struct std__Tree
{
	std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Myhead;  // 00
	unsigned long long  _Mysize;  // 08

	std__Tree_iterator std_Tree_Insert_at_long(bool a_addLeft, std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* a_where, TreeValue& a_value,
		std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* a_node);

	void FreeNode(std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* a_node)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(a_node, false);
	}

	TreeInsertResult std_Tree_Insert_nohint_long(bool a_leftish, TreeValue& a_value, std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* a_node);
};

// Inserts a node unless its key is already present (std::_Tree::_Insert_nohint of a unique-key tree); a duplicate's
// node is freed through the memory manager.
TreeInsertResult std__Tree::std_Tree_Insert_nohint_long(bool _Leftish, TreeValue& _Val,
	std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Newnode)
{
	std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* tryNode = _Myhead->_Parent;
	std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* whereNode = _Myhead;
	bool addLeft = true;

	while (!tryNode->_Isnil)
	{
		whereNode = tryNode;
		if (_Leftish)
			addLeft = !(tryNode->_Myval_first.m_key < _Val.m_key);
		else
			addLeft = _Val.m_key < tryNode->_Myval_first.m_key;
		tryNode = addLeft ? tryNode->_Left : tryNode->_Right;
	}

	std__Tree_iterator where(whereNode);
	if (!addLeft)
		;
	else if (where._Ptr == _Myhead->_Left)
		return TreeInsertResult(std_Tree_Insert_at_long(true, whereNode, _Val, _Newnode), true);
	else
		where.Decrement();

	if (where._Ptr->_Myval_first.m_key < _Val.m_key)
		return TreeInsertResult(std_Tree_Insert_at_long(addLeft, whereNode, _Val, _Newnode), true);

	FreeNode(_Newnode);
	return TreeInsertResult(where, false);
}
}   // namespace ns_std_Tree_Insert_nohint_long

// @f4 0x140259800  VC/xmemory0:907
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_List_node_pair_double_CollisionGeometryCache()
{
}

// @f4 0x140259810  VC/xmemory0:621
// Does nothing (an empty override or callback).
void std_allocator_destroy_List_node_pair_double_CollisionGeometryCache()
{
}

// @f4 0x140259820  VC/xmemory0:755
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_List_node_pair_double_CollisionGeometryCache()
{
}

// @f4 0x140259830  VC/xmemory0:907
namespace ns_std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache()
{
}
}   // namespace ns_std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache

// @f4 0x140259840  VC/xmemory0:621
// Does nothing (an empty override or callback).
void std_allocator_destroy_Tree_node_pair_char_CollisionGeometryCache()
{
}

// @f4 0x140259850  VC/xmemory0:755
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_Tree_node_pair_char_CollisionGeometryCache()
{
}

// @f4 0x140259860  VC/xmemory0:907
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache_2()
{
}

// @f4 0x140259870  VC/xmemory0:621
namespace ns_std_allocator_destroy_Tree_node_pair_char_CollisionGeometryCache_2 {
// Does nothing (an empty override or callback).
void std_allocator_destroy_Tree_node_pair_char_CollisionGeometryCache_2()
{
}
}   // namespace ns_std_allocator_destroy_Tree_node_pair_char_CollisionGeometryCache_2

// @f4 0x140259880  VC/xmemory0:755
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_Tree_node_pair_char_CollisionGeometryCache_2()
{
}

// @f4 0x140259890  VC/xmemory0:907
void std_Wrap_alloc_destroy_List_node_pair_double_CollisionGeometryCache_2()
{
}

// @f4 0x1402598a0  VC/xmemory0:621
// Does nothing (an empty override or callback).
void std_allocator_destroy_List_node_pair_double_CollisionGeometryCache_2()
{
}

// @f4 0x1402598b0  VC/xmemory0:755
namespace ns_std_allocator_traits_destroy_List_node_pair_double_CollisionGeometryCache_2 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_List_node_pair_double_CollisionGeometryCache_2()
{
}
}   // namespace ns_std_allocator_traits_destroy_List_node_pair_double_CollisionGeometryCache_2

// @f4 0x1402598c0  VC/xmemory0:907
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache_3()
{
}

// @f4 0x1402598d0  VC/xmemory0:621
// Does nothing (an empty override or callback).
void std_allocator_destroy_Tree_node_pair_char_CollisionGeometryCache_3()
{
}

// @f4 0x1402598e0  VC/xmemory0:755
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_Tree_node_pair_char_CollisionGeometryCache_3()
{
}

// @f4 0x1402598f0  VC/xmemory0:907
namespace ns_std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache_4 {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache_4()
{
}
}   // namespace ns_std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache_4

// @f4 0x140259900  VC/xmemory0:621
// Does nothing (an empty override or callback).
void std_allocator_destroy_Tree_node_pair_char_CollisionGeometryCache_4()
{
}

// @f4 0x140259910  VC/xmemory0:755
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_Tree_node_pair_char_CollisionGeometryCache_4()
{
}

// @f4 0x140259920  Havok/common/base/container/array/hkArrayUtil.inl:61
// Does nothing (an empty override or callback).
void hkArrayUtil_destruct_hkHandle()
{
}

// @f4 0x140259930  VC/type_traits:1775
namespace ns_std_forward_double_CollisionGeometryCache {
// Returns the object itself.
void* std_forward_double_CollisionGeometryCache(void* _Arg) { return _Arg; }
}   // namespace ns_std_forward_double_CollisionGeometryCache

// @f4 0x140259940  VC/type_traits:1775
// Returns the object itself.
void* std_forward_std_List_node_std_pair_double_double_void(void* self) { return self; }

// @f4 0x140259950  VC/type_traits:1775
// Returns the object itself.
void* std_forward_std_Tree_node_std_pair_char_double_void(void* self) { return self; }

// @f4 0x140259960  VC/type_traits:1775
// Returns the object itself.
void* std_forward_std_Tree_node_std_pair_char_std_pair_long_double_void(void* self) { return self; }

// @f4 0x140259970  VC/type_traits:1775
namespace ns_std_forward_std_pair_char_double_CollisionGeometryCache {
void *std_forward_std_pair_char_double_CollisionGeometryCache(void *_Arg)
{
    return _Arg;
}
}   // namespace ns_std_forward_std_pair_char_double_CollisionGeometryCache

// @f4 0x140259980  VC/type_traits:1775
void *std_forward_std_pair_char_std_pair_long_double_CollisionGeometryCache(void *self)
{
    return self;
}

// @f4 0x140259990  VC/type_traits:1775
void *std_forward_Tree_iterator_Tree_val_Tree_simple_types_CollisionGeometryCache(void *self)
{
    return self;
}

// @f4 0x1402599a0  VC/type_traits:1775
// Returns the object itself.
void* std_forward_Tree_iterator_Tree_val_Tree_simple_types_CollisionGeometryCache_2(void* self) { return self; }

// @f4 0x1402599b0  VC/type_traits:1775
namespace ns_std_forward_char {
// Returns the object itself.
void* std_forward_char(void* _Arg) { return _Arg; }
}   // namespace ns_std_forward_char

// @f4 0x1402599c0  VC/type_traits:1775
// Returns the object itself.
void* std_forward_long(void* self) { return self; }

// @f4 0x1402599d0  VC/type_traits:1775
// Returns the object itself.
void* std_forward_double_CollisionGeometryCache_2(void* self) { return self; }

// @f4 0x1402599e0  VC/type_traits:1775
// Returns the object itself.
void* std_forward_std_pair_long_double(void* self) { return self; }

// @f4 0x1402599f0  VC/type_traits:1775
namespace ns_std_forward_std_pair_double_double {
// Returns the object itself.
void* std_forward_std_pair_double_double(void* _Arg) { return _Arg; }
}   // namespace ns_std_forward_std_pair_double_double

// @f4 0x140259a00  VC/type_traits:1775
// Returns the object itself.
void* std_forward_std_pair_char_double_CollisionGeometryCache_2(void* self) { return self; }

// @f4 0x140259a10  VC/type_traits:1775
// Returns the object itself.
void* std_forward_std_pair_char_std_pair_long_double_CollisionGeometryCache_2(void* self) { return self; }

// @f4 0x140259a20  VC/type_traits:1775
// Returns the object itself.
void* std_forward_Tree_iterator_Tree_val_Tree_simple_types_CollisionGeometryCache_3(void* self) { return self; }

// @f4 0x140259a30  VC/type_traits:1775
namespace ns_std_forward_Tree_iterator_Tree_val_Tree_simple_types_CollisionGeometryCache_4 {
// Returns the object itself.
void* std_forward_Tree_iterator_Tree_val_Tree_simple_types_CollisionGeometryCache_4(void* _Arg) { return _Arg; }
}   // namespace ns_std_forward_Tree_iterator_Tree_val_Tree_simple_types_CollisionGeometryCache_4

// @f4 0x140259a40  VC/type_traits:1775
// Returns the object itself.
void* std_forward_bool(void* self) { return self; }

// @f4 0x140259a50  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint16_t Elem;

Elem* hkAllocateStack_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant(int n) {
    hkMemoryRouter* mem = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = mem->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= mem->m_stack.m_slabSize && next <= mem->m_stack.m_end) {
        mem->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&mem->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant

// @f4 0x140259aa0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadScratchAllocator;
extern void hkLifoAllocator_slowBlockFree(ThreadScratchAllocator* allocator, void* memory, int alignedBytes);

struct ThreadScratchAllocator
{
    void* owner;
    void* backingAllocator;
    int smallAllocationLimit;
    unsigned int flags;
    char* top;
    void* storage;
    char* base;

    void Release(void* memory, int bytes)
    {
        int alignedBytes = (bytes + 15) & ~15;
        if (bytes <= smallAllocationLimit &&
            static_cast<char*>(memory) + alignedBytes == top &&
            base != memory) {
            top = static_cast<char*>(memory);
            return;
        }
        hkLifoAllocator_slowBlockFree(this, memory, alignedBytes);
    }
};

// src: reasoned name; returns the latest rounded wide-character allocation to thread scratch storage.
void ReleaseWideCharacterScratch(void* ptr, int n)
{
    int bytes = (n * 2 + 127) & ~127;
    ThreadScratchAllocator* allocator = static_cast<ThreadScratchAllocator*>(
        TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->Release(ptr, bytes);
}
}   // namespace ns_hkDeallocateStack_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant

// @f4 0x140259b80  VC/xtree:1157
namespace ns_std_Tree_insert_long {
// The 0x18-byte value copied into a fresh node.  src: reasoned name
typedef struct
{
    void* p0;       // 0x00
    uint32_t v8;    // 0x08
    void* p10;      // 0x10
} NodeBlock;

// A source entry handed to the insert helper.  src: reasoned name
typedef struct
{
    void* v;        // 0x00
} SourceEntry;

typedef struct
{
    char pad0[0x18];
    uint8_t flag18;   // 0x18
    uint8_t flag19;   // 0x19
    char pad1[6];
    NodeBlock block;  // 0x20
} Node;

void* std_Tree_buy_Buynode0_long(void* a, void* b, SourceEntry c);
void std_Tree_Insert_hint_long(void* a, void* b, SourceEntry c, void* d, void* e);

// Creates a node, fills in its copied value and links it through the helper.
// src: reasoned name - the table it builds is not identified yet
void* LinkNode(void* a, void* b, SourceEntry _Where, NodeBlock* _Val)
{
    Node* node = (Node*)std_Tree_buy_Buynode0_long(a, b, _Where);
    node->flag18 = 0;
    node->flag19 = 0;
    NodeBlock* blk = &node->block;
    if (blk != 0)
    {
        blk->p0 = _Val->p0;
        blk->v8 = _Val->v8;
        blk->p10 = _Val->p10;
    }
    std_Tree_Insert_hint_long(a, b, _Where, blk, node);
    return b;
}
}   // namespace ns_std_Tree_insert_long

// @f4 0x140259cd0  shared/nvflex/timer.h:64
namespace ns_NVFlex_Timer_NVFlex_timer_CPU_ctor {
extern uint8_t NVFlex_timerOff;
extern uint8_t NVFlex_timerInitialized;
extern int MemoryManager_Instance_uiinitFence;

struct Node {
    Node* prev;
    Node* next;
    double accumulated;
    double timestamp;
};

extern Node* NVFlex_timeStack;
extern uint64_t NVFlex_timeStack_Mysize;
extern CRITICAL_SECTION NVFlex_critSec;

extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
double NVFlex_getTimeDouble();
void NVFlex_setupTimer();

extern "C" __declspec(dllimport) void nvtxRangePushA(const char* name);

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();
    __declspec(dllimport, noreturn) void _Xlength_error(const char* message);
}

struct NVFlex_Timer_NVFlex_timer_CPU {
    const char* name;
    double enterTime;
    uint8_t myTimerOff;
};

// src: PC_PDB_2019 0x140259cd0
NVFlex_Timer_NVFlex_timer_CPU* NVFlex_Timer_NVFlex_timer_CPU_ctor(NVFlex_Timer_NVFlex_timer_CPU* scope, const char* _name)
{
    scope->name = _name;
    scope->myTimerOff = NVFlex_timerOff;
    nvtxRangePushA(_name);

    if (scope->myTimerOff == 0)
    {
        scope->enterTime = NVFlex_getTimeDouble();
        if (NVFlex_timerInitialized == 0)
        {
            NVFlex_setupTimer();
            NVFlex_timerInitialized = 1;
        }
        if (NVFlex_timeStack_Mysize != 0)
        {
            Node* head = NVFlex_timeStack;
            double value = scope->enterTime;
            Node* node = head->next;
            node->accumulated += value - node->timestamp;
        }

        EnterCriticalSection(&NVFlex_critSec);

        Node* head = NVFlex_timeStack;
        double value = scope->enterTime;
        Node* oldNext = head->next;

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        Node* node = static_cast<Node*>(MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false));
        if (node == 0)
            std::_Xbad_alloc();

        Node** nextSlot = &node->next;
        node->prev = head;
        if (nextSlot != 0)
            *nextSlot = oldNext;

        double* valueSlot = &node->accumulated;
        if (valueSlot != 0)
        {
            valueSlot[1] = value;
            valueSlot[0] = 0.0;
        }

        if (0x7fffffffffffffeULL - NVFlex_timeStack_Mysize < 1)
            std::_Xlength_error("list<T> too long");
        ++NVFlex_timeStack_Mysize;

        head->next = node;
        node->next->prev = node;

        LeaveCriticalSection(&NVFlex_critSec);
    }
    return scope;
}
}   // namespace ns_NVFlex_Timer_NVFlex_timer_CPU_ctor

// @f4 0x140259f10  VC/xmemory0:830
// Returns the object it is given, unchanged.
void* std_Wrap_alloc_ctor_List_node(void* object)
{
    return object;
}

// @f4 0x140259f20  VC/xmemory0:830
// Returns the object itself.
void* std_Wrap_alloc_ctor_Tree_node_char(void* self) { return self; }

// @f4 0x140259f30  VC/xmemory0:830
namespace ns_std_Wrap_alloc_ctor_long {
uint64_t std_Wrap_alloc_ctor_long(uint64_t value)
{
    return value;
}
}   // namespace ns_std_Wrap_alloc_ctor_long

// @f4 0x140259f40  VC/xmemory0:565
// Returns the object itself.
void* std_allocator_std_List_node_std_pair_double_double_void_ctor(void* self) { return self; }

// @f4 0x140259f50  VC/xmemory0:565
// Returns the object itself.
void* std_allocator_std_Tree_node_std_pair_char_double_void_ctor(void* self) { return self; }

// @f4 0x140259f60  VC/xmemory0:565
// Returns the object itself.
void* std_allocator_std_Tree_node_std_pair_char_std_pair_long_double_void_ctor(void* self) { return self; }

// @f4 0x140259f70  Havok/common/base/container/array/hkarray.h:308
namespace ns_hkArray_ctor_short {
struct hkArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern "C" hkArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant* hkArray_ctor_short(hkArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->m_size = 0;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace ns_hkArray_ctor_short

// @f4 0x140259f90  Havok/common/base/container/array/hkarray.inl:114
namespace ns_hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_ctor {
struct hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern "C" hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant* hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_ctor(hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->m_size = 0;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace ns_hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_ctor

// @f4 0x140259fb0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_ctor {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

// src: PC_PDB_2019 0x140259fb0 (hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>)
typedef short hknpShapeInstanceId;

// src: PC_PDB_2019 0x140259fb0 (hkLocalArray<...>, 32 bytes)
struct hkLocalArray {
    hknpShapeInstanceId* m_data;          // src: reasoned (hkArray)
    int m_size;                                     // src: reasoned (hkArray)
    int m_capacityAndFlags;                         // src: reasoned (hkArray)
    hknpShapeInstanceId* m_localMemory;   // src: PC_PDB_2019 0x140259fb0
    int m_initialCapacity;                          // src: PC_PDB_2019 0x140259fb0

    hkLocalArray* hkLocalArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_ctor(int capacity);
};

// src: PC_PDB_2019 0x140259fb0 (hkLocalArray<...>::hkLocalArray(capacity))
hkLocalArray* hkLocalArray::hkLocalArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_ctor(int capacity) {
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = (int)0x80000000;
    m_initialCapacity = capacity;
    hknpShapeInstanceId* memory = 0;
    if (capacity) {
        hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        memory = (hknpShapeInstanceId*)stack->fastBlockAlloc(capacity * (int)sizeof(hknpShapeInstanceId));
    }
    m_data = memory;
    m_localMemory = memory;
    m_capacityAndFlags = capacity | (int)0x80000000;
    return this;
}
}   // namespace ns_hkLocalArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_ctor

// @f4 0x14025a0f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_dtor {
class BSTArray_int_NVFlex_PinnedArrayAllocator {
public:
    void* pBuffer;
};

void NVFlex_PinnedArrayAllocator_Deallocate(BSTArray_int_NVFlex_PinnedArrayAllocator* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_int_NVFlex_PinnedArrayAllocator_dtor(BSTArray_int_NVFlex_PinnedArrayAllocator* apArg1)
{
    if (apArg1->pBuffer) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_dtor

// @f4 0x14025a120  bscore/BSTArray.inl:155
namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_dtor {
class BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator {
public:
    void* pBuffer;
};

void NVFlex_PinnedArrayAllocator_Deallocate(BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_dtor(BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator* apArg1)
{
    if (apArg1->pBuffer) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_dtor

// @f4 0x14025a150  bscore/BSTArray.inl:155
namespace ns_BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_dtor {
struct NVFlex_CollisionObjectInfo;  // NVFlex::CollisionObjectInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>
struct NVFlex_CollisionObjectInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_CollisionObjectInfoArray::BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_dtor

// @f4 0x14025a190  bscore/BSTArray.inl:155
namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_dtor {
class BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator {
public:
    void* pBuffer;
};

void NVFlex_PinnedArrayAllocator_Deallocate(BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_dtor(BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator* apArg1)
{
    if (apArg1->pBuffer) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_dtor

// @f4 0x14025a1c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_dtor {
class BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator {
public:
    void* pBuffer;
};

void NVFlex_PinnedArrayAllocator_Deallocate(BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_dtor(BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator* apArg1)
{
    if (apArg1->pBuffer) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace ns_BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_dtor

// @f4 0x14025a1f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_dtor {
class BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator {
public:
    void* pBuffer;
};

void NVFlex_PinnedArrayAllocator_Deallocate(BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_dtor(BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator* apArg1)
{
    if (apArg1->pBuffer) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace ns_BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_dtor

// @f4 0x14025a220  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_dtor {
class BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator {
public:
    void* pBuffer;
};

void NVFlex_PinnedArrayAllocator_Deallocate(BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_dtor(BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator* apArg1)
{
    if (apArg1->pBuffer) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_dtor

// @f4 0x14025a320  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CachedShape {
struct BSTScatterTableEntry_FlexTriangleMesh;
struct BSTScatterTableBase   // the members used here
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    char pad10[0x10];
    BSTScatterTableEntry_FlexTriangleMesh* pTable;   // 0x20
};

extern "C" {
void BSTScatterTableKernel_NoOpFunctor_CachedShape(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_CachedShape(BSTScatterTableBase* self)
{
    uint8_t* entries = reinterpret_cast<uint8_t*>(self->pTable);
    if (entries) {
        uint32_t count = self->uiSize;
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_CachedShape(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = self->pTable;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        self->uiSize = 0;
        self->uiFree = 0;
        self->pTable = nullptr;
        self->uiLastFree = 0;
    } else {
        self->uiSize = 0;
        self->uiFree = 0;
        self->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_CachedShape

// @f4 0x14025a3e0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ShapeRef {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_ShapeRef(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_ShapeRef(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        for (uint32_t count = object->size; count-- != 0;) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_ShapeRef(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_ShapeRef

// @f4 0x14025a4a0  bscore/BSTScatterTable.h:1024
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_hknpBodyId_uint(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_hknpBodyId_uint(layout::BSTScatterTableBase_hknpBodyId_unsigned_int* self) {
    uint8_t* table = reinterpret_cast<uint8_t*>(self->pTable);
    if (table != nullptr) {
        uint32_t i = self->uiSize;
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_hknpBodyId_uint(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(self->pTable);
        self->uiSize = 0;
        self->uiFree = 0;
        self->pTable = nullptr;
        self->uiLastFree = 0;
        return;
    }
    self->uiSize = 0;
    self->uiFree = 0;
    self->uiLastFree = 0;
}

// @f4 0x14025a770  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpShapeInstanceIdDiscriminant {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void hkArray_dtor_hknpShapeInstanceIdDiscriminant(hkArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_dtor_hknpShapeInstanceIdDiscriminant

// @f4 0x14025a7e0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_dtor {
// hkLocalArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_dtor: releases a temporary buffer allocated from the Havok
// per-thread stack allocator, then releases the heap block of a two-byte
// element array.  src: reasoned name (Havok allocator idioms).

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkThreadMemory thread-local index

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkThreadMemory;

void hkLifoAllocator_slowBlockFree(hkThreadMemory* memory, void* p, int numBytes);

struct hkThreadMemory
{
    void* m_allocator;    // 0x00
    hkMemoryAllocator* m_allocator2;   // 0x08
    int m_stackSize;      // 0x10
    char* m_stack;        // 0x18
    void* m_unknown;      // 0x20
    char* m_stackBase;    // 0x28

    void deallocate(void* p, int numBytes)
    {
        int aligned = (numBytes + 0xf) & ~0xf;
        if (numBytes <= m_stackSize
            && (char*)p + aligned == m_stack
            && m_stackBase != p)
        {
            m_stack = (char*)p;
        }
        else
        {
            hkLifoAllocator_slowBlockFree(this, p, aligned);
        }
    }
};

struct hkMemoryAllocator
{
    virtual void blockAlloc();             // 0x00
    virtual void blockFree();              // 0x08
    virtual void bufAlloc();               // 0x10
    virtual void bufFree();                // 0x18
    virtual void freeBlock(void* p, int numBytes);  // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::Allocator

struct hkArrayBase
{
    uint16_t* m_data;            // 0x00
    int m_size;                  // 0x08
    int m_capacityAndFlags;      // 0x0c

    void deallocate()
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        if (!(m_capacityAndFlags & 0x80000000))
        {
            allocator->freeBlock(m_data, (m_capacityAndFlags & 0x3fffffff) * 2);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    void clearAndDeallocate()
    {
        m_size = 0;
        deallocate();
    }
};

struct hkLocalArray
{
    hkArrayBase m_array;      // 0x00
    void* m_localMemory;             // 0x10
    int m_initialCapacity;          // 0x18
};

void hkLocalArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_dtor(hkLocalArray* self)
{
    void* temp = self->m_localMemory;

    if (temp == self->m_array.m_data)
    {
        self->m_array.m_size = 0;
    }

    int count = self->m_initialCapacity;
    int numBytes = (count * 2 + 0x7f) & ~0x7f;
    hkThreadMemory* memory = (hkThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    memory->deallocate(temp, numBytes);

    self->m_array.clearAndDeallocate();
}
}   // namespace ns_hkLocalArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_dtor

// @f4 0x14025aa20  VC/map:191
namespace ns_std_map_operator_index_char_double {
typedef std::pair<const uint64_t, void*> MapEntry;

struct std__Tree_node_std_pair_char_double_void_ptr
{
    std__Tree_node_std_pair_char_double_void_ptr* _Left;
    std__Tree_node_std_pair_char_double_void_ptr* _Parent;
    std__Tree_node_std_pair_char_double_void_ptr* _Right;
    uint8_t _Color;
    bool _Isnil;
    MapEntry _Myval;
};

struct MapIterator
{
    std__Tree_node_std_pair_char_double_void_ptr* node;

    explicit MapIterator(std__Tree_node_std_pair_char_double_void_ptr* current) : node(current) {}

    const uint64_t& Key() const { return node->_Myval.first; }
    void*& Value() const { return node->_Myval.second; }
};

struct std_map_char_ptr_double_std_less_char
{
    std__Tree_node_std_pair_char_double_void_ptr* _Myhead;
    size_t _Mysize;

    MapIterator LowerBound(const uint64_t& key) const;
};

std__Tree_node_std_pair_char_double_void_ptr* std_Tree_buy_Buynode0_char_double(std_map_char_ptr_double_std_less_char* map);
void std_Tree_Insert_hint_char_double(std_map_char_ptr_double_std_less_char* map, std__Tree_node_std_pair_char_double_void_ptr** inserted, MapIterator hint, const MapEntry& entry, std__Tree_node_std_pair_char_double_void_ptr* node);

inline MapIterator std_map_char_ptr_double_std_less_char::LowerBound(const uint64_t& key) const
{
    std__Tree_node_std_pair_char_double_void_ptr* candidate = _Myhead;
    for (std__Tree_node_std_pair_char_double_void_ptr* current = _Myhead->_Parent; !current->_Isnil; )
    {
        if (current->_Myval.first < key)
        {
            current = current->_Right;
        }
        else
        {
            candidate = current;
            current = current->_Left;
        }
    }
    return MapIterator(candidate);
}

void*& std_map_operator_index(std_map_char_ptr_double_std_less_char* map, const uint64_t& _Keyval)
{
    MapIterator hint = map->LowerBound(_Keyval);
    if (hint.node != map->_Myhead && !(_Keyval < hint.Key()))
    {
        return hint.Value();
    }

    uint64_t newKey = _Keyval;
    std__Tree_node_std_pair_char_double_void_ptr* node = std_Tree_buy_Buynode0_char_double(map);
    node->_Color = 0;
    node->_Isnil = false;
    new (&node->_Myval) MapEntry(newKey, 0);

    std__Tree_node_std_pair_char_double_void_ptr* inserted;
    std_Tree_Insert_hint_char_double(map, &inserted, hint, node->_Myval, node);
    return inserted->_Myval.second;
}
}   // namespace ns_std_map_operator_index_char_double

// @f4 0x14025ae20  VC/xtree:283
namespace ns_std_Tree_const_iterator_operator_dec_char_double {
void std_Tree_unchecked_const_iterator_operator_dec_char_double(void* apThis);

void* std_Tree_const_iterator_operator_dec_char_double(void* apThis)
{
	std_Tree_unchecked_const_iterator_operator_dec_char_double(apThis);
	return apThis;
}
}   // namespace ns_std_Tree_const_iterator_operator_dec_char_double

// @f4 0x14025ae40  VC/xtree:283
namespace ns_std_Tree_const_iterator_operator_dec_long {
void std_Tree_unchecked_const_iterator_operator_dec_long(void* apThis);

void* std_Tree_const_iterator_operator_dec_long(void* apThis)
{
	std_Tree_unchecked_const_iterator_operator_dec_long(apThis);
	return apThis;
}
}   // namespace ns_std_Tree_const_iterator_operator_dec_long

// @f4 0x14025ae60  VC/xtree:424
namespace ns_std_Tree_iterator_operator_dec_char_double {
void std_Tree_unchecked_const_iterator_operator_dec_char_double(void* apThis);

void* std_Tree_iterator_operator_dec_char_double(void* apThis)
{
	std_Tree_unchecked_const_iterator_operator_dec_char_double(apThis);
	return apThis;
}
}   // namespace ns_std_Tree_iterator_operator_dec_char_double

// @f4 0x14025ae80  VC/xtree:424
namespace ns_std_Tree_iterator_operator_dec_long {
void std_Tree_unchecked_const_iterator_operator_dec_long(void* apThis);

void* std_Tree_iterator_operator_dec_long(void* apThis)
{
	std_Tree_unchecked_const_iterator_operator_dec_long(apThis);
	return apThis;
}
}   // namespace ns_std_Tree_iterator_operator_dec_long

// @f4 0x14025af20  VC/xtree:84
namespace ns_std_Tree_unchecked_const_iterator_operator_dec_long {
// A red-black tree node of a std::map (VS2012 layout).
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator {
    TreeNode* ptr;

    TreeIterator& operator--();
};

// src: reasoned name (std::_Tree iterator operator--: steps to the in-order predecessor)
TreeIterator& TreeIterator::operator--()
{
    if (ptr->isNil) {
        ptr = ptr->right;
    } else if (!ptr->left->isNil) {
        TreeNode* node = ptr->left;
        while (!node->right->isNil)
            node = node->right;
        ptr = node;
    } else {
        TreeNode* node;
        while (!(node = ptr->parent)->isNil && ptr == node->left)
            ptr = node;
        if (!ptr->isNil)
            ptr = node;
    }
    return *this;
}
}   // namespace ns_std_Tree_unchecked_const_iterator_operator_dec_long

// @f4 0x14025afa0  VC/xstddef:179
// Comparator: true when the first 64-bit key is below the second (unsigned). The first argument is not read.
bool std_less_char_operator_call(void* a_unused, const unsigned __int64& a_left, const unsigned __int64& a_right)
{
	return a_left < a_right;
}

// @f4 0x14025afb0  bscore/BSTScatterTable.h:128
// Always true (a trivial override).
bool BSTScatterTableKernel_AlwaysMatchFunctor_operator_call_NVFlex()
{
    return true;
}

// @f4 0x14025afc0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CachedShape {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct BSTScatterTableEntry
{
    uint8_t pad0[0x18];
    void* pNext;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_CachedShape(BSTScatterTableEntry* apObject, unsigned char apArg2)
{
    apObject->pNext = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apObject, 0);
    }
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CachedShape

// @f4 0x14025b010
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ShapeRef {
struct BSTScatterTableEntry
{
    uint8_t unknown000[0x10];
    void* pNext;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, BSTScatterTableEntry* object, void* context);

BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_ShapeRef(BSTScatterTableEntry* object, unsigned int flags)
{
    object->pNext = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, NULL);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ShapeRef

// @f4 0x14025b060
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hknpBodyId_BSTScatterTableDefaultKVStorage {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<hknpBodyId, uint>: one slot of the hash table.
struct BSTScatterTableEntry_hknpBodyId_unsigned_int {
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry_hknpBodyId_unsigned_int* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_hknpBodyId_unsigned_int* BSTScatterTableEntry_scalar_deleting_dtor_hknpBodyId_BSTScatterTableDefaultKVStorage(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry_hknpBodyId_unsigned_int* BSTScatterTableEntry_hknpBodyId_unsigned_int::BSTScatterTableEntry_scalar_deleting_dtor_hknpBodyId_BSTScatterTableDefaultKVStorage(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hknpBodyId_BSTScatterTableDefaultKVStorage

// @f4 0x14025b0b0  bscore/BSTArray.inl:616
namespace ns_BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_Add {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_Add();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_Add()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 28);
}
}   // namespace ns_BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_Add

// @f4 0x14025b0f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CollisionObjectInfo {
struct NVFlex_CollisionObjectInfo;  // NVFlex::CollisionObjectInfo

// BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>
struct NVFlex_CollisionObjectInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_CollisionObjectInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 28  /* sizeof(NVFlex::CollisionObjectInfo) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CollisionObjectInfo

// @f4 0x14025b130  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CachedShape {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_FlexTriangleMesh(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(auiCount) * 32, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CachedShape

// @f4 0x14025b180  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ShapeRef {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(auiCount) * 24, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ShapeRef

// @f4 0x14025b1d0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_hknpBodyId_BSTScatterTableDefaultKVStorage {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_hknpBodyId_BSTScatterTableDefaultKVStorage(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(auiCount) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_hknpBodyId_BSTScatterTableDefaultKVStorage

// @f4 0x14025b2a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_Clear {
struct BSTArray_int_NVFlex_PinnedArrayAllocator { void* pBuffer; };   // the members used here

void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_int_NVFlex_PinnedArrayAllocator_Clear(BSTArray_int_NVFlex_PinnedArrayAllocator* array, bool abFreeMemory) {
    if (array->pBuffer) {
        if (abFreeMemory) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = reinterpret_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_Clear

// @f4 0x14025b2d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_Clear {
struct BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator { void* pBuffer; };   // the members used here

void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_Clear(BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator* array, bool abFreeMemory) {
    if (array->pBuffer) {
        if (abFreeMemory) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = reinterpret_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_Clear

// @f4 0x14025b300  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_Clear {
struct NVFlex_CollisionObjectInfo;  // NVFlex::CollisionObjectInfo

// BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>
struct NVFlex_CollisionObjectInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_CollisionObjectInfoArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_Clear

// @f4 0x14025b330  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_Clear {
struct BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator { void* pBuffer; };   // the members used here

void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_Clear(BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator* array, bool abFreeMemory) {
    if (array->pBuffer) {
        if (abFreeMemory) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = reinterpret_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_Clear

// @f4 0x14025b360  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_Clear {
struct BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator { void* pBuffer; };   // the members used here

void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_Clear(BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator* array, bool abFreeMemory) {
    if (array->pBuffer) {
        if (abFreeMemory) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = reinterpret_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_Clear

// @f4 0x14025b390  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_Clear {
struct BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator { void* pBuffer; };   // the members used here

void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_Clear(BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator* array, bool abFreeMemory) {
    if (array->pBuffer) {
        if (abFreeMemory) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = reinterpret_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_Clear

// @f4 0x14025b3c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_Clear {
struct BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator { void* pBuffer; };   // the members used here

void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_Clear(BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator* array, bool abFreeMemory) {
    if (array->pBuffer) {
        if (abFreeMemory) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = reinterpret_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_Clear

// @f4 0x14025b4f0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CachedShape {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CachedShape(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CachedShape

// @f4 0x14025b530  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ShapeRef {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ShapeRef(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ShapeRef

// @f4 0x14025b570  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_hknpBodyId_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_hknpBodyId_uint(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_hknpBodyId_uint

// @f4 0x14025b730  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_CollisionGeometryCache_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_CollisionGeometryCache_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_CollisionGeometryCache_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CollisionGeometryCache_2

// @f4 0x14025b7e0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CachedShape {
struct BSTScatterTableEntry {
    uint64_t Key;
    uint64_t Value_ref;
    uint64_t second;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase {
    uint32_t reserved;
    uint32_t uiSize;
    uint64_t pad;
    BSTScatterTableEntry* pTerminator;
    uint64_t reserved2;
    BSTScatterTableEntry* pTable;
};

struct CachedShape {
    uint64_t ref;
    uint64_t second;
};

struct BSTScatterTableBase_GetAtImpl_CachedShape_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(BSTScatterTableBase_GetAtImpl_CachedShape_Hash* result, uint64_t key, int seed);

// Hashes the key, finds its entry in the table and copies the stored pair to the output; false when absent.
bool BSTScatterTableBase_GetAtImpl_CachedShape(BSTScatterTableBase* table, const uint64_t* aKey, CachedShape* aValue)
{
    BSTScatterTableBase_GetAtImpl_CachedShape_Hash hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableEntry* result = 0;
    if (table->pTable) {
        BSTScatterTableEntry* entry = &table->pTable[(table->uiSize - 1) & hash.value];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    bool found = result != 0;
    if (found) {
        aValue->ref = result->Value_ref;
        aValue->second = result->second;
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CachedShape

// @f4 0x14025b880  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ShapeRef {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct BSTScatterTableEntry {
    const void *Key;    // +0x00
    uint64_t Value;     // +0x08
    BSTScatterTableEntry *pNext;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct BSTScatterTableBase {
    uint32_t unk000;      // +0x00
    uint32_t uiSize;        // +0x04
    uint32_t uiFree;      // +0x08
    uint32_t uiLastFree;      // +0x0c
    BSTScatterTableEntry *pTerminator;       // +0x10
    uint64_t unk018;      // +0x18
    BSTScatterTableEntry *pTable;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_ShapeRef(BSTScatterTableBase *table, const layout::CollisionGeometryCache_ShapeRef* aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey->shape, 0);

    BSTScatterTableEntry *found = 0;
    BSTScatterTableEntry *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == reinterpret_cast<const void*>(aKey->shape)) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->Value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ShapeRef

// @f4 0x14025b920  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_hknpBodyId_uint {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_hknpBodyId_uint(const layout::BSTScatterTableBase_hknpBodyId_unsigned_int* table, const layout::hknpBodyId* aKey, uint32_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey->m_value, 0);

    const layout::BSTScatterTableBase_hknpBodyId_unsigned_int* base = table;
    layout::BSTScatterTableEntry_hknpBodyId* entries = base->pTable;
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = base->uiSize;
        const uint8_t* entry = reinterpret_cast<uint8_t*>(entries) + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == aKey->m_value) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != reinterpret_cast<uint8_t*>(base->pTerminator));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_hknpBodyId_uint

// @f4 0x14025b9b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CachedShape {
struct BSTScatterTableEntry {
    uint64_t Key, Value_ref, u10;
    BSTScatterTableEntry* pNext;
};
struct BSTScatterTableKernel {
    uint32_t u0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
};
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_CachedShape(BSTScatterTableKernel* t, BSTScatterTableEntry* apTable) {
    BSTScatterTableEntry* presult = 0;
    if (t->uiFree) {
        uint32_t mask = t->uiSize - 1;
        do {
            t->uiLastFree = (t->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[t->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        t->uiFree--;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CachedShape

// @f4 0x14025ba00  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ShapeRef {


HashEntry* BSTScatterTableKernel_GetNewEntry_ShapeRef(HashTable* table, HashEntry* apTable)
{
    HashEntry* presult = nullptr;
    if (table->freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* pentry = &apTable[index];
            presult = pentry->next == nullptr ? pentry : presult;
        }
        while (presult == nullptr);
        --table->freeCount;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ShapeRef

// @f4 0x14025ba60  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_hknpBodyId_uint {
struct BSTScatterTableEntry_hknpBodyId_unsigned_int
{
    uint64_t value;     // 00
    BSTScatterTableEntry_hknpBodyId_unsigned_int* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry_hknpBodyId_unsigned_int* BSTScatterTableKernel_GetNewEntry_hknpBodyId_uint(BSTScatterTableKernel* table, BSTScatterTableEntry_hknpBodyId_unsigned_int* apTable)
{
    BSTScatterTableEntry_hknpBodyId_unsigned_int* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_hknpBodyId_unsigned_int* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_hknpBodyId_uint

// @f4 0x14025bab0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_FlexTriangleMesh {
// BSTScatterTableKernel_GetOccupied_FlexTriangleMesh: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry {
    uint64_t Key;  // 00
    uint64_t Value_ref;  // 08
    uint64_t unk10;  // 10
    void*    pNext;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry* a_it, const BSTScatterTableEntry* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_FlexTriangleMesh(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_FlexTriangleMesh

// @f4 0x14025bad0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_FlexTriangleMesh_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_FlexTriangleMesh_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_FlexTriangleMesh_Hash

// @f4 0x14025baf0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_Hash_NVFlex {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_NVFlex(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Hash_NVFlex

// @f4 0x14025bb10  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_hknpBodyId_Hash {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_hknpBodyId_Hash(void* apThis, int* aKey)
{
	int iResult;
	BSCRC32_GenerateCRC_2(&iResult, *aKey, 0);
	return iResult;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_hknpBodyId_Hash

// @f4 0x14025bc80  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CachedShape {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CachedShape()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CachedShape

// @f4 0x14025bc90  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ShapeRef {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ShapeRef()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ShapeRef

// @f4 0x14025bca0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_hknpBodyId_uint {
void BSTScatterTableKernel_NoOpFunctor_hknpBodyId_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_hknpBodyId_uint

// @f4 0x14025bcb0  shared/nvflex/CollisionGeometryCache.h:121
namespace ns_NVFlex_CollisionGeometryCache_NumShapes {
struct CollisionGeometryCache {
    char m_pad[0x100];
    int shapeFlags_iSize;
    int NumShapes();
};

int CollisionGeometryCache::NumShapes() { return shapeFlags_iSize; }
}   // namespace ns_NVFlex_CollisionGeometryCache_NumShapes

// @f4 0x14025bcc0  shared/nvflex/PinnedArrayAllocator.h:27
int32_t NVFlex_PinnedArrayAllocator_QAllocSize(const char *self)
{
    return *reinterpret_cast<const int32_t *>(self + 8);
}

// @f4 0x14025bcd0  shared/nvflex/PinnedArrayAllocator.h:34
namespace ns_NVFlex_PinnedArrayAllocator_QBuffer {
// Stand-in for the pointed-to type until include/ defines it.
struct PinnedArrayAllocator {
    uint64_t pBuffer;
    uint64_t QBuffer();
};

// Reads the value through argument 1.
uint64_t PinnedArrayAllocator::QBuffer() { return pBuffer; }
}   // namespace ns_NVFlex_PinnedArrayAllocator_QBuffer

// @f4 0x14025bce0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_CachedShape(void* self) { return self; }

// @f4 0x14025bcf0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_ShapeRef(void* self) { return self; }

// @f4 0x14025bd00  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_hknpBodyId_unsigned_int_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_hknpBodyId_unsigned_int_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_hknpBodyId_unsigned_int_QKey

// @f4 0x14025bd10  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_CachedShape(void* self) { return self; }

// @f4 0x14025bd20  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_ShapeRef(void* self) { return self; }

// @f4 0x14025bd30  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_hknpBodyId(void* self) { return self; }

// @f4 0x14025bd40  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_CachedShape {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x10];
};

void* BSTScatterTableDefaultKVStorage_QValue_CachedShape(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_CachedShape

// @f4 0x14025bd50  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_ShapeRef {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_ShapeRef(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_ShapeRef

// @f4 0x14025bd60  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_hknpBodyId_unsigned_int_QValue {
struct UnkObject {
    uint32_t Key;
    uint32_t Value;
};

void* BSTScatterTableDefaultKVStorage_hknpBodyId_unsigned_int_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_hknpBodyId_unsigned_int_QValue

// @f4 0x14025bd70  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_CachedShape {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x10];
};

void* BSTScatterTableEntry_QValue_CachedShape(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CachedShape

// @f4 0x14025bd80  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_ShapeRef {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_ShapeRef(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_ShapeRef

// @f4 0x14025bd90  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_hknpBodyId {
struct UnkObject {
    uint32_t Key;
    uint32_t Value;
};

void* BSTScatterTableEntry_QValue_hknpBodyId(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_hknpBodyId

// @f4 0x14025bda0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_CachedShape {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_CachedShape(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 24> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* poldTable = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * uinewsize, 0, false));
    counts.capacity = uinewsize;
    counts.freeCount = uinewsize;
    entries = allocated;
    counts.freeOffset = uinewsize;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = uinewsize; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (poldTable) {
        Slot* slot = poldTable;
        for (uint32_t uioldsize = oldCapacity; uioldsize--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CachedShape
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14025beb0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_ShapeRef {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_CollisionGeometryCache_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_ShapeRef(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* poldTable = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * uinewsize, 0, false));
    counts.capacity = uinewsize;
    counts.freeCount = uinewsize;
    entries = allocated;
    counts.freeOffset = uinewsize;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = uinewsize; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (poldTable) {
        Slot* slot = poldTable;
        for (uint32_t uioldsize = oldCapacity; uioldsize--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_CollisionGeometryCache_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ShapeRef
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14025bfc0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_hknpBodyId_uint {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_hknpBodyId_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_hknpBodyId_uint(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* poldTable = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * uinewsize, 0, false));
    counts.capacity = uinewsize;
    counts.freeCount = uinewsize;
    entries = allocated;
    counts.freeOffset = uinewsize;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = uinewsize; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (poldTable) {
        Slot* slot = poldTable;
        for (uint32_t uioldsize = oldCapacity; uioldsize--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_hknpBodyId_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_hknpBodyId_uint
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14025c0d0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_CollisionGeometryCache {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ShapeRef_FlexTriangleMesh_ptr_ConditionalRemoveAt_AlwaysMatchFunctor(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_CollisionGeometryCache(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ShapeRef_FlexTriangleMesh_ptr_ConditionalRemoveAt_AlwaysMatchFunctor(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_CollisionGeometryCache

// @f4 0x14025c120  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_CollisionGeometryCache {
// Scatter-table header the kernel statics operate on (uiCapacity at +4). This is the
// BSTScatterTableKernel<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh*,
// BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache::ShapeRef>,
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh*,
// BSTScatterTableDefaultKVStorage> >, 8> instantiation. // src: PDB 1.10.155
struct ShapeRefTableKernel;

// Entry of the same table: key (ShapeRef), value (FlexTriangleMesh*), pNext chain link. // src: PDB 1.10.155
struct ShapeRefTableEntry;

namespace NVFlex
{
	namespace CollisionGeometryCache
	{
		// Hash-map key, compared as one qword by the kernel. // src: PDB 1.10.155
		struct ShapeRef;
	}
}

// ConditionalRemoveAt<AlwaysMatchFunctor> of the same kernel. // src: PDB 1.10.155
bool BSTScatterTableKernel_ShapeRef_FlexTriangleMesh_ptr_ConditionalRemoveAt_AlwaysMatchFunctor(ShapeRefTableKernel* aThis, ShapeRefTableEntry* apTable, unsigned int auiHashValue,
                   const NVFlex::CollisionGeometryCache::ShapeRef& aKey, const AlwaysMatchFunctor& aMatchFunctor);

// Removes the entry matching aKey from the table's bucket chain found with auiHashValue.
// Forwards to ConditionalRemoveAt with the always-match functor. // src: PDB 1.10.155
bool BSTScatterTableKernel_Remove_CollisionGeometryCache(ShapeRefTableKernel* aThis, ShapeRefTableEntry* apTable, unsigned int auiHashValue,
                   const NVFlex::CollisionGeometryCache::ShapeRef& aKey)
{
	AlwaysMatchFunctor functor;
	return BSTScatterTableKernel_ShapeRef_FlexTriangleMesh_ptr_ConditionalRemoveAt_AlwaysMatchFunctor(aThis, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_CollisionGeometryCache

// @f4 0x14025c140  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_FlexTriangleMesh {
extern "C" {
    void __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

struct BSTScatterTableEntry {
    uint64_t Key;
    uint64_t Value_ref;
    uint64_t v1;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase_Iterator {
    BSTScatterTableEntry* pCurr;
    BSTScatterTableEntry* pEnd;
    __forceinline BSTScatterTableBase_Iterator(BSTScatterTableEntry* c, BSTScatterTableEntry* e) : pCurr(c), pEnd(e) {}
};

struct BSTScatterTableBase {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t pad0c;
    BSTScatterTableEntry* pTerminator;
    uint64_t pad18;
    BSTScatterTableEntry* pTable;

    // Removes the scatter-table entry at the given iterator and returns the next valid iterator.
    // src: PC_PDB_2019 0x14025c140
    BSTScatterTableBase_Iterator RemoveAtImpl(const BSTScatterTableBase_Iterator& it);
};

BSTScatterTableBase_Iterator BSTScatterTableBase::RemoveAtImpl(const BSTScatterTableBase_Iterator& aWhere) {
    BSTScatterTableEntry* cur = aWhere.pCurr;
    if (cur) {
        BSTScatterTableEntry* next = cur->pNext;
        if (next) {
            BSTScatterTableEntry* toFree;
            if (next == pTerminator) {
                uint32_t h;
                BSCRC32_GenerateCRC_uint64(&h, cur->Key, 0);
                BSTScatterTableEntry* pprev = &pTable[h & (uiSize - 1)];
                if (pprev != cur) {
                    while (pprev->pNext != cur) {
                        pprev = pprev->pNext;
                    }
                    pprev->pNext = pTerminator;
                }
                toFree = cur;
                ++cur;
            } else {
                cur->Key = next->Key;
                cur->Value_ref = next->Value_ref;
                cur->v1 = next->v1;
                cur->pNext = next->pNext;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->pNext = 0;
            ++uiFree;
        }
        BSTScatterTableEntry* end = aWhere.pEnd;
        bool go = true;
        while (go) {
            if (cur >= end || cur->pNext) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    return BSTScatterTableBase_Iterator(cur, aWhere.pEnd);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_FlexTriangleMesh

// @f4 0x14025c240  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_CollisionGeometryCache {
struct BSTScatterTableBase
{
    void* header[4];
    void* pTable;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ShapeRef_FlexTriangleMesh_ptr_ConditionalRemoveAt_AlwaysMatchFunctor(BSTScatterTableBase* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName(BSTScatterTableBase* table, const char** aKey)
{
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    bool inserted;
    BSTScatterTableKernel_ShapeRef_FlexTriangleMesh_ptr_ConditionalRemoveAt_AlwaysMatchFunctor(table, table->pTable, hash, aKey, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_CollisionGeometryCache

// @f4 0x14025c300  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache_2 {
struct BSTScatterTableEntry
{
    uint64_t Key;
    uint64_t Value[2];
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline BSTScatterTableEntry* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry* entries)
{
    BSTScatterTableEntry* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache_2(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSTScatterTableEntry* apEntry)
{
    if (entries) {
    BSTScatterTableEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
    BSTScatterTableEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache_2

// @f4 0x14025c4a0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_CollisionGeometryCache_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_ShapeRef(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_CollisionGeometryCache_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_ShapeRef(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CollisionGeometryCache_2

// @f4 0x14025c5f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_hknpBodyId_BSTScatterTableHeapAllocator {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_hknpBodyId_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!phead->next) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
    SetEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = phead->next;
        phead->next = freeEntry;
    } else {
        while (pcoll->next != phead) {
            pcoll = pcoll->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->next = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_hknpBodyId_BSTScatterTableHeapAllocator

// @f4 0x14025c780  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_CachedShape(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_CachedShape(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_FlexTriangleMesh_NVFlex_CollisionGeometryCache_2

// @f4 0x14025c810  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_CollisionGeometryCache_2 {
// The key and value object types are opaque here: only their addresses are used.
struct hknpShape;                            // src: PDB 1.10.155
struct FlexTriangleMesh;                     // src: PDB 1.10.155

// src: PDB 1.10.155 (NVFlex::CollisionGeometryCache::ShapeRef)
struct ShapeRef
{
    const hknpShape* shape;
};

// src: PDB 1.10.155 (BSTScatterTableBase for ShapeRef keys)
struct BSTScatterTableBase
{
    char reserved[0x20];
    void* pTable;                            // +0x20
};

unsigned int* BSCRC32_GenerateCRC_uint64(unsigned int* out, unsigned __int64 data, unsigned int seed);  // src: PDB 1.10.155 (BSCRC32::GenerateCRC)
bool BSTScatterTableKernel_SetAt_CollisionGeometryCache(BSTScatterTableBase* self, void* table, unsigned int crc,
                   const hknpShape** key, FlexTriangleMesh** value,
                   NoOpPreviousValueFunctor* functor);  // src: PDB 1.10.155 (SetAt)
void BSTScatterTableBase_Rehash_ShapeRef(BSTScatterTableBase* self);   // src: PDB 1.10.155 (Rehash)

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtImpl_CollisionGeometryCache_2(BSTScatterTableBase* self, const hknpShape** aKey,
                   FlexTriangleMesh** aValue)
{
    unsigned int aiCRC;
    BSCRC32_GenerateCRC_uint64(&aiCRC, (unsigned __int64)*aKey, 0);
    unsigned int v6 = aiCRC;
    NoOpPreviousValueFunctor functor;
    bool result = BSTScatterTableKernel_SetAt_CollisionGeometryCache(self, self->pTable, v6, aKey, aValue, &functor);
    while ( !result )
    {
        BSTScatterTableBase_Rehash_ShapeRef(self);
        result = BSTScatterTableKernel_SetAt_CollisionGeometryCache(self, self->pTable, v6, aKey, aValue, &functor);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_CollisionGeometryCache_2

// @f4 0x14025c8a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_hknpBodyId_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_hknpBodyId_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_hknpBodyId_uint(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_hknpBodyId_uint_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_hknpBodyId_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_hknpBodyId_uint(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_hknpBodyId_uint_BSTScatterTableHeapAllocator

// @f4 0x14025c930  bscore/BSTArray.inl:380
namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_SetSize {
struct EntryArray
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;
};

bool NVFlex_PinnedArrayAllocator_Allocate(EntryArray* array, uint32_t capacity, uint32_t entrySize);
bool NVFlex_PinnedArrayAllocator_Reallocate(EntryArray* array, uint32_t capacity, uint32_t oldSize,
                    uint32_t firstEntry, uint32_t flags, uint32_t entrySize);

bool BSTArray_int_NVFlex_PinnedArrayAllocator_SetSize(EntryArray* array, uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0)
    {
        if (array->entries)
            array->size = 0;
    }
    else if (aiNewSize == array->size)
    {
        bres = true;
        goto commit;
    }
    else if (aiNewSize > array->capacity)
    {
        if (array->capacity == 0)
            bres = NVFlex_PinnedArrayAllocator_Allocate(array, aiNewSize, sizeof(*array->entries));
        else
            bres = NVFlex_PinnedArrayAllocator_Reallocate(array, aiNewSize, array->size, 0, 0, sizeof(*array->entries));
    }

    if (bres)
    {
    commit:
        array->size = aiNewSize;
    }

    return bres;
}
}   // namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_SetSize

// @f4 0x14025c9c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_SetSize {
struct RecordArrayStorage { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
extern bool NVFlex_PinnedArrayAllocator_Allocate(RecordArrayStorage* array, unsigned int count, unsigned int itemSize);
extern bool NVFlex_PinnedArrayAllocator_Reallocate(RecordArrayStorage* array, unsigned int count, unsigned int oldCount,
    unsigned int frontCount, unsigned int backCount, unsigned int itemSize);
// src: reasoned name; resizes storage for sixteen-byte records while retaining its allocation.
bool ResizeSixteenByteRecordArray(RecordArrayStorage* array, unsigned int aiNewSize)
{
    bool bres = true;
    if (!aiNewSize) {
        if (array->allocator.data)
            array->base.size = 0;
    } else {
        if (aiNewSize == array->base.size) {
            bres = true;
        }
        else if (aiNewSize > array->allocator.capacity) {
        if (!array->allocator.capacity)
            bres = NVFlex_PinnedArrayAllocator_Allocate(array, aiNewSize, 16);
        else
            bres = NVFlex_PinnedArrayAllocator_Reallocate(array, aiNewSize, array->base.size, 0, 0, 16);
    }
    }
    if (bres)
        array->base.size = aiNewSize;
    return bres;
}
}   // namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_SetSize

// @f4 0x14025ca50  bscore/BSTArray.inl:380
namespace ns_BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_SetSize {
struct NVFlex_CollisionObjectInfo;  // NVFlex::CollisionObjectInfo
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>
struct NVFlex_CollisionObjectInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NVFlex_CollisionObjectInfoArray::SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 28  /* sizeof(NVFlex::CollisionObjectInfo) */);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 28  /* sizeof(NVFlex::CollisionObjectInfo) */);
        }
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_SetSize

// @f4 0x14025cae0  bscore/BSTArray.inl:380
namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_SetSize {
// addr: 0x14025cae0
// src: public symbol name, PC_PDB_2019 0x14025cae0

inline void* operator new(size_t, void* apPlace) throw() { return apPlace; }
inline void operator delete(void*, void*) throw() {}

// NVFlex::Quaternion
struct LocalQuaternion
{
    LocalQuaternion() : q0(0), q1(0) {}
    uint64_t q0;
    uint64_t q1;
};

// NVFlex::PinnedArrayAllocator
struct LocalPinnedArrayAllocator
{
    // Allocate
    bool NVFlex_PinnedArrayAllocator_Allocate(unsigned int auiCount, unsigned int auiElemSize);
    // Reallocate
    bool NVFlex_PinnedArrayAllocator_Reallocate(unsigned int auiCount, unsigned int auiOldSize, unsigned int auiStart, unsigned int auiShift, unsigned int auiElemSize);
    void* pData;
    unsigned int uiCapacity;
};

// BSTArray of NVFlex::Quaternion with NVFlex::PinnedArrayAllocator
struct BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator : public LocalPinnedArrayAllocator
{
    unsigned int iSize;

    // SetSize
    bool BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_SetSize(unsigned int aiNewSize);
};

static inline void ConstructItems(LocalQuaternion* apItems, unsigned int auiCount)
{
    if (auiCount)
    {
        size_t uiLeft = auiCount;
        do
        {
            new (apItems) LocalQuaternion;
            ++apItems;
        } while (--uiLeft);
    }
}

bool BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator::BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_SetSize(unsigned int aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0)
    {
        if (pData)
        {
            iSize = 0;
        }
    }
    else
    {
        unsigned int uiOldSize = iSize;
        if (aiNewSize == uiOldSize)
        {
            bres = true;
        }
        else
        {
            unsigned int uiOldCapacity = uiCapacity;
            if (aiNewSize > uiOldCapacity)
            {
                if (uiOldCapacity == 0)
                {
                    bres = NVFlex_PinnedArrayAllocator_Allocate(aiNewSize, sizeof(LocalQuaternion));
                }
                else
                {
                    bres = NVFlex_PinnedArrayAllocator_Reallocate(aiNewSize, uiOldSize, 0, 0, sizeof(LocalQuaternion));
                }
                if (bres)
                {
                    ConstructItems((LocalQuaternion*)pData + iSize, aiNewSize - iSize);
                }
            }
            else if (aiNewSize >= uiOldSize)
            {
                ConstructItems((LocalQuaternion*)pData + uiOldSize, aiNewSize - uiOldSize);
            }
        }
    }
    if (bres)
    {
        iSize = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_SetSize

// @f4 0x14025cbd0  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_SetSize {
struct BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator
{
	void* pBuffer;			// 0x00
	uint32_t uiAllocSize;	// 0x08
	char pad0c[4];
	uint32_t iSize;		// 0x10
};

bool NVFlex_PinnedArrayAllocator_Allocate(BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator* a, uint32_t count, uint32_t itemSize);
bool NVFlex_PinnedArrayAllocator_Reallocate(BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator* a, uint32_t count, uint32_t oldSize, uint32_t front, uint32_t back, uint32_t itemSize);

bool BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_SetSize(BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator* a, uint32_t aiNewSize)
{
	bool bres = true;
	if (aiNewSize == 0) {
		if (a->pBuffer)
			a->iSize = 0;
	}
	else {
		uint32_t size = a->iSize;
		if (aiNewSize == size) {
			bres = true;
		}
		else {
			uint32_t capacity = a->uiAllocSize;
			if (aiNewSize > capacity) {
				if (capacity == 0)
					bres = NVFlex_PinnedArrayAllocator_Allocate(a, aiNewSize, 0x10);
				else
					bres = NVFlex_PinnedArrayAllocator_Reallocate(a, aiNewSize, size, 0, 0, 0x10);
			}
		}
	}
	if (bres)
		a->iSize = aiNewSize;
	return bres;
}
}   // namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_SetSize

// @f4 0x14025cd80  VC/xtree:897
namespace ns_std_Tree_buy_Buynode0_char_double {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);                           // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int align, bool zeroed);  // src: PDB 1.10.155

// Tree node links: the head sentinel is stored in each of the three link slots.
struct LinkNode
{
    LinkNode* _Left;   // 0x00
    LinkNode* _Parent;  // 0x08
    LinkNode* _Right; // 0x10
};

struct std__Tree_buy_std_pair_char_double
{
    LinkNode* _Myhead; // 0x00 (_Myhead)  // src: PDB 1.10.155
};

// Allocate a node for a std::map<char const*, double> tree and link it to the head.  // src: PDB 1.10.155
LinkNode* std_Tree_buy_Buynode0_char_double(std__Tree_buy_std_pair_char_double* self)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    LinkNode** node = (LinkNode**)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30, 0, false);
    if (node == nullptr)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    *node = self->_Myhead;
    LinkNode** right = node + 1;
    if (right != nullptr)
        *right = self->_Myhead;
    LinkNode** parent = node + 2;
    if (parent != nullptr)
        *parent = self->_Myhead;
    return (LinkNode*)node;
}
}   // namespace ns_std_Tree_buy_Buynode0_char_double

// @f4 0x14025ce00  VC/xtree:897
namespace ns_std_Tree_buy_Buynode0_long {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct Entry
{
    void* value;
};

Entry* std_Tree_buy_Buynode0_long(const Entry& initialValue)
{
    const size_t capacity = 7;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry* entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    if (!entries)
        std::_Xbad_alloc();

    new (entries) Entry(initialValue);
    new (entries + 1) Entry(initialValue);
    new (entries + 2) Entry(initialValue);
    return entries;
}
}   // namespace ns_std_Tree_buy_Buynode0_long

// @f4 0x14025cea0  VC/xtree:1651
namespace ns_std_Tree_Destroy_if_not_nil_char_double {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_Destroy_if_not_nil_char_double(void*, void* _Newnode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Newnode, false);
}
}   // namespace ns_std_Tree_Destroy_if_not_nil_char_double

// @f4 0x14025cee0  VC/xtree:1651
namespace ns_std_Tree_Destroy_if_not_nil_long {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_Destroy_if_not_nil_long(void*, void* _Newnode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Newnode, false);
}
}   // namespace ns_std_Tree_Destroy_if_not_nil_long

// @f4 0x14025cf20  VC/xtree:916
namespace ns_std_Tree_buy_Freenode0_char_double {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_Freenode0_char_double(void*, void* _Pnode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Pnode, false);
}
}   // namespace ns_std_Tree_buy_Freenode0_char_double

// @f4 0x14025cf60  VC/xtree:916
namespace ns_std_Tree_buy_Freenode0_long {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_Freenode0_long(void*, void* _Pnode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Pnode, false);
}
}   // namespace ns_std_Tree_buy_Freenode0_long

// @f4 0x14025cfa0  VC/list:854
namespace ns_std_List_buy_Freenode {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_List_buy_Freenode(void*, void* _Pnode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Pnode, false);
}
}   // namespace ns_std_List_buy_Freenode

// @f4 0x14025d030  VC/list:1949
namespace ns_std_list_Incsize {

uint64_t std_list_Incsize(layout::std_list_pair_double* self, uint64_t _Count)
{
    const uint64_t value1 = self->_Mysize;
    if (!((0x7fffffffffffffeULL - value1) >= _Count)) {
        std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>("list<T> too long")));
    }
    self->_Mysize = value1 + _Count;
    return value1 + _Count;
}
}   // namespace ns_std_list_Incsize

// @f4 0x14025d170  VC/xtree:2113
namespace ns_std_Tree_Lrotate_char_double {
struct std__Tree_node_std_pair_char_double_void_ptr {
    std__Tree_node_std_pair_char_double_void_ptr* _Left;
    std__Tree_node_std_pair_char_double_void_ptr* _Parent;
    std__Tree_node_std_pair_char_double_void_ptr* _Right;
    uint8_t _Color;
    uint8_t _Isnil;
};

struct std__Tree {
    std__Tree_node_std_pair_char_double_void_ptr* _Myhead;
};

extern "C" void std_Tree_Lrotate_char_double(std__Tree* self, std__Tree_node_std_pair_char_double_void_ptr* _Wherenode)
{
    std__Tree_node_std_pair_char_double_void_ptr* successor = _Wherenode->_Right;
    _Wherenode->_Right = successor->_Left;
    std__Tree_node_std_pair_char_double_void_ptr* child = successor->_Left;
    if (child->_Isnil == 0) {
        child->_Parent = _Wherenode;
    }
    successor->_Parent = _Wherenode->_Parent;
    std__Tree_node_std_pair_char_double_void_ptr* root = self->_Myhead;
    if (_Wherenode == root->_Parent) {
        root->_Parent = successor;
        successor->_Left = _Wherenode;
        _Wherenode->_Parent = successor;
        return;
    }
    std__Tree_node_std_pair_char_double_void_ptr* parent = _Wherenode->_Parent;
    if (_Wherenode == parent->_Left) {
        parent->_Left = successor;
        successor->_Left = _Wherenode;
        _Wherenode->_Parent = successor;
        return;
    }
    parent->_Right = successor;
    successor->_Left = _Wherenode;
    _Wherenode->_Parent = successor;
}
}   // namespace ns_std_Tree_Lrotate_char_double

// @f4 0x14025d1d0  VC/xtree:2113
namespace ns_std_Tree_Lrotate_long {
struct std__Tree_node_std_pair_char_std_pair_long_double_void_ptr {
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Left;
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Parent;
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Right;
    uint8_t _Color;
    uint8_t _Isnil;
};

struct std__Tree {
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Myhead;
};

extern "C" void std_Tree_Lrotate_long(std__Tree* self, std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Wherenode)
{
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* successor = _Wherenode->_Right;
    _Wherenode->_Right = successor->_Left;
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* child = successor->_Left;
    if (child->_Isnil == 0) {
        child->_Parent = _Wherenode;
    }
    successor->_Parent = _Wherenode->_Parent;
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* root = self->_Myhead;
    if (_Wherenode == root->_Parent) {
        root->_Parent = successor;
        successor->_Left = _Wherenode;
        _Wherenode->_Parent = successor;
        return;
    }
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* parent = _Wherenode->_Parent;
    if (_Wherenode == parent->_Left) {
        parent->_Left = successor;
        successor->_Left = _Wherenode;
        _Wherenode->_Parent = successor;
        return;
    }
    parent->_Right = successor;
    successor->_Left = _Wherenode;
    _Wherenode->_Parent = successor;
}
}   // namespace ns_std_Tree_Lrotate_long

// @f4 0x14025d230  VC/list:1156
unsigned __int64* std_list_Make_iter(const void* context, unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}

// @f4 0x14025d240  VC/xtree:612
namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Max {
struct std__Tree_node_std_pair_char_double_void_ptr
{
    uint8_t unknown000[0x10];
    std__Tree_node_std_pair_char_double_void_ptr* _Right;
    uint8_t unknown018[1];
    uint8_t _Isnil;
};

std__Tree_node_std_pair_char_double_void_ptr* std_Tree_val_std_Tree_simple_types_std_pair_char_double_Max(std__Tree_node_std_pair_char_double_void_ptr* _Pnode)
{
    std__Tree_node_std_pair_char_double_void_ptr* result = _Pnode;
    for (std__Tree_node_std_pair_char_double_void_ptr* node = _Pnode->_Right; node->_Isnil == 0; node = node->_Right)
    {
        result = node;
    }
    return result;
}
}   // namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Max

// @f4 0x14025d270  VC/xtree:612
namespace ns_std_Tree_val_Max_char {
struct std__Tree_node_std_pair_char_std_pair_long_double_void_ptr
{
    uint8_t unknown000[0x10];
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Right;
    uint8_t unknown018[1];
    uint8_t _Isnil;
};

std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* std_Tree_val_Max_char(std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Pnode)
{
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* result = _Pnode;
    for (std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* node = _Pnode->_Right; node->_Isnil == 0; node = node->_Right)
    {
        result = node;
    }
    return result;
}
}   // namespace ns_std_Tree_val_Max_char

// @f4 0x14025d2a0  VC/xtree:619
namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Min {
struct std__Tree_node_std_pair_char_double_void_ptr
{
    std__Tree_node_std_pair_char_double_void_ptr* _Left;
    uint8_t unknown008[0x11];
    uint8_t _Isnil;
};

std__Tree_node_std_pair_char_double_void_ptr* std_Tree_val_std_Tree_simple_types_std_pair_char_double_Min(std__Tree_node_std_pair_char_double_void_ptr* _Pnode)
{
    while (_Pnode->_Left->_Isnil == 0)
        _Pnode = _Pnode->_Left;
    return _Pnode;
}
}   // namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Min

// @f4 0x14025d2c0  VC/xtree:619
namespace ns_std_Tree_val_Min_char {
// A node of the engine's ordered tree container. The head node is embedded in the
// owning container and doubles as the "end" marker: its isNil byte is set.
struct std__Tree_node_std_pair_char_std_pair_long_double_void_ptr {
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Left;    // 0x00
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Parent;  // 0x08
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Right;   // 0x10
    uint8_t unused;    // 0x18
    bool _Isnil;        // 0x19
};

struct TreeContainer {
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Left;  // 0x00
};

// Returns the leftmost (smallest) element of the tree, or the head node when the
// tree is empty.  src: reasoned name (leftmost lookup of an ordered tree)
std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* std_Tree_val_Min_char(TreeContainer* _Pnode) {
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* result = (std__Tree_node_std_pair_char_std_pair_long_double_void_ptr*)_Pnode;
    for (std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* node = _Pnode->_Left; !node->_Isnil; node = node->_Left) {
        result = node;
    }
    return result;
}
}   // namespace ns_std_Tree_val_Min_char

// @f4 0x14025d2e0  VC/list:95
namespace ns_std_List_unchecked_const_iterator_Mynode {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t _Ptr;
};

// Reads the value through argument 1.
uint64_t std_List_unchecked_const_iterator_Mynode(Owner* p) { return p->_Ptr; }
}   // namespace ns_std_List_unchecked_const_iterator_Mynode

// @f4 0x14025d2f0  VC/xtree:122
namespace ns_std_Tree_unchecked_const_iterator_Mynode_char_double {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t _Ptr;
};

// Reads the value through argument 1.
uint64_t std_Tree_unchecked_const_iterator_Mynode_char_double(Owner* p) { return p->_Ptr; }
}   // namespace ns_std_Tree_unchecked_const_iterator_Mynode_char_double

// @f4 0x14025d300  VC/xtree:122
namespace ns_std_Tree_unchecked_const_iterator_Mynode_long {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t _Ptr;
};

// Reads the value through argument 1.
uint64_t std_Tree_unchecked_const_iterator_Mynode_long(Owner* p) { return p->_Ptr; }
}   // namespace ns_std_Tree_unchecked_const_iterator_Mynode_long

// @f4 0x14025d310  VC/list:546
char* std_List_val_std_List_simple_types_std_pair_double_double_Myval(char* block)
{
    return block + 16;
}

// @f4 0x14025d320  VC/xtree:607
namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Myval {
struct UnkObject {
    uint64_t _Left;
    uint64_t _Parent;
    uint64_t _Right;
    uint64_t unk18;
    unsigned char _Myval[0x10];
};

void* std_Tree_val_std_Tree_simple_types_std_pair_char_double_Myval(UnkObject* _Pnode) {
    return _Pnode->_Myval;
}
}   // namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Myval

// @f4 0x14025d330  VC/xtree:607
namespace ns_std_Tree_val_Myval_char {
struct UnkObject {
    uint64_t _Left;
    uint64_t _Parent;
    uint64_t _Right;
    uint64_t unk18;
    unsigned char _Myval[0x18];
};

void* std_Tree_val_Myval_char(UnkObject* _Pnode) {
    return _Pnode->_Myval;
}
}   // namespace ns_std_Tree_val_Myval_char

// @f4 0x14025d340  VC/list:536
// Returns the object itself.
void* std_List_val_std_List_simple_types_std_pair_double_double_Nextnode(void* self) { return self; }

// @f4 0x14025d350  VC/xtree:597
namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Parent {
struct UnkObject {
    uint64_t _Left;
    void* _Parent;
};

void* std_Tree_val_std_Tree_simple_types_std_pair_char_double_Parent(UnkObject* _Pnode) {
    return &_Pnode->_Parent;
}
}   // namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Parent

// @f4 0x14025d360  VC/xtree:597
namespace ns_std_Tree_val_Parent_char {
struct UnkObject {
    uint64_t _Left;
    void* _Parent;
};

void* std_Tree_val_Parent_char(UnkObject* _Pnode) {
    return &_Pnode->_Parent;
}
}   // namespace ns_std_Tree_val_Parent_char

// @f4 0x14025d370  VC/list:541
namespace ns_std_List_val_std_List_simple_types_std_pair_double_double_Prevnode {
struct UnkObject {
    uint64_t _Next;
    void* _Prev;
};

void* std_List_val_std_List_simple_types_std_pair_double_double_Prevnode(UnkObject* _Pnode) {
    return &_Pnode->_Prev;
}
}   // namespace ns_std_List_val_std_List_simple_types_std_pair_double_double_Prevnode

// @f4 0x14025d380  VC/xtree:602
namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Right {
struct UnkObject {
    uint64_t _Left;
    uint64_t _Parent;
    void* _Right;
};

void* std_Tree_val_std_Tree_simple_types_std_pair_char_double_Right(UnkObject* _Pnode) {
    return &_Pnode->_Right;
}
}   // namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Right

// @f4 0x14025d390  VC/xtree:602
namespace ns_std_Tree_val_Right_pair {
struct UnkObject {
    uint64_t _Left;
    uint64_t _Parent;
    void* _Right;
};

void* std_Tree_val_Right_pair(UnkObject* _Pnode) {
    return &_Pnode->_Right;
}
}   // namespace ns_std_Tree_val_Right_pair

// @f4 0x14025d3a0  VC/xtree:2133
namespace ns_std_Tree_Rmost_Tmap_traits_char {
struct Target
{
    uint8_t unk00[0x10];
    uint8_t member; // 0x10
};

struct std__Tree
{
    uint8_t* std_Tree_Rmost_Tmap_traits_char() const;

    Target* _Myhead; // 0x00
};

// The address of the target's member at 0x10.
uint8_t* std__Tree::std_Tree_Rmost_Tmap_traits_char() const
{
    return &_Myhead->member;
}
}   // namespace ns_std_Tree_Rmost_Tmap_traits_char

// @f4 0x14025d3b0  VC/xtree:2133
namespace ns_std_Tree_Rmost_long {
struct Target
{
    uint8_t unk00[0x10];
    uint8_t member; // 0x10
};

struct std__Tree
{
    uint8_t* std_Tree_Rmost_long() const;

    Target* _Myhead; // 0x00
};

// The address of the target's member at 0x10.
uint8_t* std__Tree::std_Tree_Rmost_long() const
{
    return &_Myhead->member;
}
}   // namespace ns_std_Tree_Rmost_long

// @f4 0x14025d3c0  VC/xtree:2138
namespace ns_std_Tree_Root_Tmap_traits_char {
struct Target
{
    uint8_t unk00[0x8];
    uint8_t member; // 0x08
};

struct std__Tree
{
    uint8_t* std_Tree_Root_Tmap_traits_char() const;

    Target* _Myhead; // 0x00
};

// The address of the target's member at 0x8.
uint8_t* std__Tree::std_Tree_Root_Tmap_traits_char() const
{
    return &_Myhead->member;
}
}   // namespace ns_std_Tree_Root_Tmap_traits_char

// @f4 0x14025d3d0  VC/xtree:2138
namespace ns_std_Tree_Root_long {
struct Target
{
    uint8_t unk00[0x8];
    uint8_t member; // 0x08
};

struct std__Tree
{
    uint8_t* std_Tree_Root_long() const;

    Target* _Myhead; // 0x00
};

// The address of the target's member at 0x8.
uint8_t* std__Tree::std_Tree_Root_long() const
{
    return &_Myhead->member;
}
}   // namespace ns_std_Tree_Root_long

// @f4 0x14025d3e0  VC/xtree:2143
namespace ns_std_Tree_Rrotate_char_double {
struct std__Tree_node_std_pair_char_double_void_ptr
{
    std__Tree_node_std_pair_char_double_void_ptr* _Left;
    std__Tree_node_std_pair_char_double_void_ptr* _Parent;
    std__Tree_node_std_pair_char_double_void_ptr* _Right;
    uint8_t unknown018[1];
    uint8_t _Isnil;
};

struct std__Tree
{
    std__Tree_node_std_pair_char_double_void_ptr* _Myhead;
};

void std_Tree_Rrotate_char_double(std__Tree* list, std__Tree_node_std_pair_char_double_void_ptr* _Wherenode)
{
    std__Tree_node_std_pair_char_double_void_ptr* node = _Wherenode->_Left;
    _Wherenode->_Left = node->_Right;
    if (node->_Right->_Isnil == 0)
        node->_Right->_Parent = _Wherenode;
    node->_Parent = _Wherenode->_Parent;
    std__Tree_node_std_pair_char_double_void_ptr* head = list->_Myhead;
    if (_Wherenode == head->_Parent)
    {
        head->_Parent = node;
        node->_Right = _Wherenode;
        _Wherenode->_Parent = node;
        return;
    }
    if (_Wherenode == _Wherenode->_Parent->_Right)
    {
        _Wherenode->_Parent->_Right = node;
        node->_Right = _Wherenode;
        _Wherenode->_Parent = node;
        return;
    }
    _Wherenode->_Parent->_Left = node;
    node->_Right = _Wherenode;
    _Wherenode->_Parent = node;
}
}   // namespace ns_std_Tree_Rrotate_char_double

// @f4 0x14025d440  VC/xtree:2143
namespace ns_std_Tree_Rrotate_long {
struct std__Tree_node_std_pair_char_std_pair_long_double_void_ptr
{
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Left;
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Parent;
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Right;
    uint8_t unknown018[1];
    uint8_t _Isnil;
};

struct std__Tree
{
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Myhead;
};

void std_Tree_Rrotate_long(std__Tree* list, std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* _Wherenode)
{
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* node = _Wherenode->_Left;
    _Wherenode->_Left = node->_Right;
    if (node->_Right->_Isnil == 0)
        node->_Right->_Parent = _Wherenode;
    node->_Parent = _Wherenode->_Parent;
    std__Tree_node_std_pair_char_std_pair_long_double_void_ptr* head = list->_Myhead;
    if (_Wherenode == head->_Parent)
    {
        head->_Parent = node;
        node->_Right = _Wherenode;
        _Wherenode->_Parent = node;
        return;
    }
    if (_Wherenode == _Wherenode->_Parent->_Right)
    {
        _Wherenode->_Parent->_Right = node;
        node->_Right = _Wherenode;
        _Wherenode->_Parent = node;
        return;
    }
    _Wherenode->_Parent->_Left = node;
    node->_Right = _Wherenode;
    _Wherenode->_Parent = node;
}
}   // namespace ns_std_Tree_Rrotate_long

// @f4 0x14025d4a0  VC/list:1146
namespace ns_std_list_Unchecked_end {
void* std_list_Unchecked_end(layout::std_list_pair_double* src, void* dst)
{
    *(void**)dst = src->_Myhead;
    return dst;
}
}   // namespace ns_std_list_Unchecked_end

// @f4 0x14025d4b0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_short {
typedef unsigned short Element;

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, unsigned);
};
struct hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant
{
    Element* m_data;
    int m_size;
    unsigned m_capacityAndFlags;
    void hkArrayBase_clearAndDeallocate_short(hkMemoryAllocator* allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant::hkArrayBase_clearAndDeallocate_short(hkMemoryAllocator* alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0)
        alloc->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 2);
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_short

// @f4 0x14025d510  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_reserve {
extern "C" void hkArrayUtil_reserve(void* self, void* param_rdx, void* param_r8, uint32_t param_r9, uint32_t param_stack);

struct hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_reserve_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_reserve_Struct* hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_reserve(hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_reserve_Struct* self, hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_reserve_Struct* out, void* alloc, uint32_t n)
{
    int capacity = self->unk0c & 0x3fffffff;
    if (capacity < (int32_t)n)
    {
        int cap2 = capacity + capacity;
        if ((int32_t)n < cap2)
        {
            n = cap2;
        }
        hkArrayUtil_reserve(out, alloc, self, n, 2);
        return out;
    }
    *(uint32_t*)out = 0;
    return out;
}
}   // namespace ns_hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_reserve

// @f4 0x14025d560  VC/xmemory0:875
namespace ns_std_Wrap_alloc_allocate_List_node {
// std_Wrap_alloc_allocate_List_node: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t _Next;  // 00
    uint64_t _Prev;  // 08
    double _Myval_first;  // 10
    double _Myval_second;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_Wrap_alloc_allocate_List_node(size_t a_count);
};

Item* Allocator::std_Wrap_alloc_allocate_List_node(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Wrap_alloc_allocate_List_node

// @f4 0x14025d5d0  VC/xmemory0:875
namespace ns_std_Wrap_alloc_allocate_char_double {
// src: reasoned name; allocates a run of 48-byte blocks from the engine global pool.

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern "C" {
    void MemoryManager_UpdateInitState(void* allocator, BSSpinLock* state);
    void* MemoryManager_Allocate(void* allocator, size_t bytes, unsigned int a3, unsigned int a4);
    extern BSSpinLock MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;
}

void* std_Wrap_alloc_allocate_char_double(void* owner, size_t _Count) {
    (void)owner;
    void* block = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / 48) {
            if (MemoryManager_Instance_uiinitFence.owningThread != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            block = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * 48, 0, 0);
        }
        if (block == nullptr) {
            std::_Xbad_alloc();
        }
    }
    return block;
}
}   // namespace ns_std_Wrap_alloc_allocate_char_double

// @f4 0x14025d640  VC/xmemory0:875
namespace ns_std_Wrap_alloc_allocate_long {
struct MemoryManager;
struct RecordAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

const size_t recordSize = 56;

inline void* AllocateRecords(size_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * recordSize, 0, false);
}

void* std_Wrap_alloc_allocate_long(RecordAllocator* allocator, size_t _Count)
{
    void* records = 0;
    if (_Count)
    {
        if (_Count > static_cast<size_t>(-1) / recordSize || !(records = AllocateRecords(_Count)))
            std::_Xbad_alloc();
    }
    return records;
}
}   // namespace ns_std_Wrap_alloc_allocate_long

// @f4 0x14025d6b0  VC/xmemory0:590
namespace ns_std_allocator_std_List_node_std_pair_double_double_void_allocate {
// std_allocator_std_List_node_std_pair_double_double_void_allocate: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t _Next;  // 00
    uint64_t _Prev;  // 08
    double _Myval_first;  // 10
    double _Myval_second;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_std_List_node_std_pair_double_double_void_allocate(size_t a_count);
};

Item* Allocator::std_allocator_std_List_node_std_pair_double_double_void_allocate(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_std_List_node_std_pair_double_double_void_allocate

// @f4 0x14025d720  VC/xmemory0:590
namespace ns_std_allocator_std_Tree_node_std_pair_char_double_void_allocate {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Allocates storage for the given number of 48-byte elements; throws std::bad_alloc when too large or out of memory.
void* std_allocator_std_Tree_node_std_pair_char_double_void_allocate(void* unused, size_t _Count)
{
    void* result = 0;
    if (_Count) {
        if (_Count <= 0x555555555555555) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            result = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * 48, 0, 0);
        }
        if (!result) {
            std::_Xbad_alloc();
        }
    }
    return result;
}
}   // namespace ns_std_allocator_std_Tree_node_std_pair_char_double_void_allocate

// @f4 0x14025d790  VC/xmemory0:590
namespace ns_std_allocator_allocate_long {
// std_allocator_allocate_long: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t _Left;  // 00
    uint64_t _Parent;  // 08
    uint64_t _Right;  // 10
    uint64_t unk18;  // 18
    uint64_t _Myval_first;  // 20
    uint64_t unk28;  // 28
    double _Myval_second_second;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_long(size_t a_count);
};

Item* Allocator::std_allocator_allocate_long(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_long

// @f4 0x14025d870  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpShapeInstanceIdDiscriminant {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void hkArray_clearAndDeallocate_short(hkArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpShapeInstanceIdDiscriminant

// @f4 0x14025d8d0  VC/xmemory0:886
namespace ns_std_Wrap_alloc_deallocate_List_node {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_List_node(void*, void* _Ptr, unsigned __int64 _Count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_Wrap_alloc_deallocate_List_node

// @f4 0x14025d910  VC/xmemory0:886
namespace ns_std_Wrap_alloc_deallocate_Tree_node_char {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_Tree_node_char(void*, void* _Ptr, unsigned __int64 _Count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_Wrap_alloc_deallocate_Tree_node_char

// @f4 0x14025d950  VC/xmemory0:886
namespace ns_std_Wrap_alloc_deallocate_long {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_long(void*, void* _Ptr, unsigned __int64 _Count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_Wrap_alloc_deallocate_long

// @f4 0x14025d990  VC/xmemory0:585
namespace ns_std_allocator_std_List_node_std_pair_double_double_void_deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_std_List_node_std_pair_double_double_void_deallocate(void*, void* _Ptr, unsigned __int64)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_std_List_node_std_pair_double_double_void_deallocate

// @f4 0x14025d9d0  VC/xmemory0:585
namespace ns_std_allocator_std_Tree_node_std_pair_char_double_void_deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_std_Tree_node_std_pair_char_double_void_deallocate(void*, void* _Ptr, unsigned __int64)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_std_Tree_node_std_pair_char_double_void_deallocate

// @f4 0x14025da10  VC/xmemory0:585
namespace ns_std_allocator_deallocate_long {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_long(void*, void* _Ptr, unsigned __int64)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_long

// @f4 0x14025dad0  VC/list:1416
namespace ns_std_list_erase {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct std__List_node_std_pair_double_double_void_ptr
{
    std__List_node_std_pair_double_double_void_ptr* _Next;
    std__List_node_std_pair_double_double_void_ptr* _Prev;
};

struct std__List_const_iterator
{
    std__List_node_std_pair_double_double_void_ptr* _Ptr;

    std__List_const_iterator(std__List_node_std_pair_double_double_void_ptr* where) : _Ptr(where) {}
    std__List_const_iterator& operator++()
    {
        _Ptr = _Ptr->_Next;
        return *this;
    }
    std__List_const_iterator operator++(int)
    {
        std__List_const_iterator previous = *this;
        ++*this;
        return previous;
    }
};

struct std_list_std_pair_double_double
{
    std__List_node_std_pair_double_double_void_ptr* _Myhead;
    size_t _Mysize;

    std__List_const_iterator std_list_erase(std__List_const_iterator where);
};

// Unlinks and frees the node at where, returning the node after it.
std__List_const_iterator std_list_std_pair_double_double::std_list_erase(std__List_const_iterator _Where)
{
    std__List_node_std_pair_double_double_void_ptr* node = (_Where++)._Ptr;
    if (node != _Myhead)
    {
        node->_Prev->_Next = node->_Next;
        node->_Next->_Prev = node->_Prev;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(node, false);
        --_Mysize;
    }
    return _Where;
}
}   // namespace ns_std_list_erase

// @f4 0x14025db80  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.inl:30
namespace ns_hknpCompoundShape_getAllInstanceIds {
struct Element
{
    char pad00[0x60];
    uint8_t flag;               // 0x60
    char pad61[0x80 - 0x61];
};

struct hkArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant
{
    int16_t* m_data;              // 0x00
    int m_size;                   // 0x08
    uint32_t m_capacityAndFlags;  // 0x0c
};

struct hknpCompoundShape
{
    char pad00[0x60];
    Element* m_instances_m_elements_m_data;    // 0x60
    int m_instances_m_elements_m_size;                      // 0x68

    void hknpCompoundShape_getAllInstanceIds(hkArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant* out);
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(void* result, void* info, hkArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant* self, int newCapacity, int mode);

void hknpCompoundShape::hknpCompoundShape_getAllInstanceIds(hkArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant* instanceIdsOut)
{
    int n = m_instances_m_elements_m_size;
    int capacity = instanceIdsOut->m_capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        int grown = capacity * 2;
        int wanted = n;
        if (n < grown)
            wanted = grown;
        char result[8];
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, instanceIdsOut, wanted, 2);
    }
    for (int i = 0; i < n; ++i)
    {
        if (m_instances_m_elements_m_data[(int16_t)i].flag == 0)
            instanceIdsOut->m_data[instanceIdsOut->m_size++] = (int16_t)i;
    }
}
}   // namespace ns_hknpCompoundShape_getAllInstanceIds

// @f4 0x14025ddb0  VC/list:1291
namespace ns_std_list_pop_back {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct std__List_node_std_pair_double_double_void_ptr {
    std__List_node_std_pair_double_double_void_ptr* _Next;
    std__List_node_std_pair_double_double_void_ptr* _Prev;
};

struct std_list_std_pair_double_double {
    std__List_node_std_pair_double_double_void_ptr* _Myhead;
    uint64_t _Mysize;
};

extern "C" void std_list_pop_back(std_list_std_pair_double_double* self)
{
    std__List_node_std_pair_double_double_void_ptr* sentinel = self->_Myhead;
    std__List_node_std_pair_double_double_void_ptr* node = sentinel->_Prev;
    if (node != sentinel) {
        node->_Prev->_Next = node->_Next;
        node->_Next->_Prev = node->_Prev;
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        --self->_Mysize;
    }
}
}   // namespace ns_std_list_pop_back

// @f4 0x14025de40  VC/list:1036
namespace ns_std_list_push_back {
// A list element: two pointer-sized values copied as a unit into each new node.
struct ListValue {
    void* first;
    void* second;
};

// One node of a doubly linked list. The links come first; the element follows at offset 0x10.
struct std__List_node_std_pair_double_double_void_ptr {
    std__List_node_std_pair_double_double_void_ptr* _Next;
    std__List_node_std_pair_double_double_void_ptr* _Prev;
    ListValue _Myval;
};

// The list object: head sentinel and element count.
struct std_list_std_pair_double_double {
    std__List_node_std_pair_double_double_void_ptr* _Myhead;
    uint64_t _Mysize;
};

// Allocates and links a bare node; the element itself is filled in by the caller.
std__List_node_std_pair_double_double_void_ptr* std_List_alloc_Buynode0(void* owner, std__List_node_std_pair_double_double_void_ptr* next, std__List_node_std_pair_double_double_void_ptr* prev);

// src: reasoned name - the body is an inlined push_back of a std::list whose nodes hold a two-word element.
void ListPushBack(std_list_std_pair_double_double* self, const ListValue* _Val)
{
    std__List_node_std_pair_double_double_void_ptr* head = self->_Myhead;
    std__List_node_std_pair_double_double_void_ptr* prev = head->_Prev;
    std__List_node_std_pair_double_double_void_ptr* node = std_List_alloc_Buynode0(self, head, prev);

    ListValue* slot = &node->_Myval;
    if (slot) {
        slot->first = _Val->first;
        slot->second = _Val->second;
    }

    const uint64_t maxSize = 0x07FFFFFFFFFFFFFFULL;
    uint64_t count = self->_Mysize;
    if (maxSize - count - 1 < 1)
        std::_Xlength_error("list<T> too long");
    self->_Mysize = count + 1;

    head->_Prev = node;
    node->_Prev->_Next = node;
}
}   // namespace ns_std_list_push_back

// @f4 0x14025ded0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_short {
struct hkArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant {
    char pad00[0xc];
    uint32_t m_capacityAndFlags;   // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(uint32_t* result, void* info, hkArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant* self, int newCapacity, int mode);

uint32_t* hkArray_reserve_short(hkArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant* self, uint32_t* result, int size)
{
    int capacity = self->m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int grown = capacity * 2;
        if (size < grown)
            size = grown;
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, self, size, 2);
        return result;
    }
    *result = 0;
    return result;
}
}   // namespace ns_hkArray_reserve_short

// @f4 0x1429bd2d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CollisionGeometryCache {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CollisionGeometryCache;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CollisionGeometryCache(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CollisionGeometryCache);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CollisionGeometryCache

// @f4 0x1429bd2e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CollisionGeometryCache {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CollisionGeometryCache;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CollisionGeometryCache(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CollisionGeometryCache);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CollisionGeometryCache

// @f4 0x1429bd2f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CollisionGeometryCache[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CollisionGeometryCache()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CollisionGeometryCache, 0);
}

// @f4 0x1429bd300  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CollisionGeometryCache {
extern float fHk2BSScaleSC_CollisionGeometryCache;
extern float fBS2HkScaleSC_CollisionGeometryCache;

float init_bhkConvert_fBS2HkScaleSC_CollisionGeometryCache()
{
    fBS2HkScaleSC_CollisionGeometryCache = 1.0f / fHk2BSScaleSC_CollisionGeometryCache;
    return 1.0f / fHk2BSScaleSC_CollisionGeometryCache;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CollisionGeometryCache

// @f4 0x1429bd320  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CollisionGeometryCache {
extern "C" float fBS2HkScaleSC_CollisionGeometryCache;
extern "C" float vBS2HkScaleSC_CollisionGeometryCache;
extern "C" float vBS2HkScaleSC_m128_f32_1_CollisionGeometryCache;
extern "C" float vBS2HkScaleSC_m128_f32_2_CollisionGeometryCache;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_CollisionGeometryCache()
{
    float v = fBS2HkScaleSC_CollisionGeometryCache;
    vBS2HkScaleSC_CollisionGeometryCache = v;
    vBS2HkScaleSC_m128_f32_1_CollisionGeometryCache = v;
    vBS2HkScaleSC_m128_f32_2_CollisionGeometryCache = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CollisionGeometryCache

// @f4 0x1429bd350  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CollisionGeometryCache {
extern "C" float fHk2BSScaleSC_CollisionGeometryCache;
extern "C" float vHk2BSScaleSC_CollisionGeometryCache;
extern "C" float vHk2BSScaleSC_m128_f32_1_CollisionGeometryCache;
extern "C" float vHk2BSScaleSC_m128_f32_2_CollisionGeometryCache;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_CollisionGeometryCache()
{
    float v = fHk2BSScaleSC_CollisionGeometryCache;
    vHk2BSScaleSC_CollisionGeometryCache = v;
    vHk2BSScaleSC_m128_f32_1_CollisionGeometryCache = v;
    vHk2BSScaleSC_m128_f32_2_CollisionGeometryCache = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CollisionGeometryCache

// @f4 0x142b60bb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CollisionGeometryCache {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CollisionGeometryCache()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CollisionGeometryCache

// @f4 0x142b60bc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CollisionGeometryCache {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CollisionGeometryCache()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CollisionGeometryCache
