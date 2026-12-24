// Functions of shared/nvflex/CollisionGeometryCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdio.h>
#include <string.h>
#include <memory>
#include "MemoryManager.h"
#include <vector>
#include <new>
#include <cstdint>
#include <utility>
#include <stdint.h>
#include <xutility>
#include "BSSpinLock.h"
#include <stdexcept>
#include <intrin.h>

// @f4 0x140256b70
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
  const char *label;
  double startTime;
  bool disabled;
};
void NVFlex_Timer_NVFlex_timer_CPU_ctor(ProfileRange *, const char *);
void NVFlex_Timer_NVFlex_timer_CPU_dtor(ProfileRange *);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned *, FlexMesh *, unsigned);
struct MeshState {
  void *deviceData;
  unsigned lastUsed;
  unsigned attributes;
};
struct MeshBucket {
  FlexMesh *key;
  MeshState state;
  MeshBucket *next;
};
struct OverwriteExisting {};
struct MeshMap {
  unsigned metadata, capacity, freeCount, freeIndex;
  MeshBucket *sentinel;
  void *allocation;
  MeshBucket *buckets;
  bool lookup(FlexMesh *key, MeshState &value) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    MeshBucket *found = 0;
    if (buckets) {
      MeshBucket *entry = buckets + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    bool present = found != 0;
    if (present)
      value = found->state;
    return present;
  }
};
bool BSTScatterTableKernel_SetAt_CollisionGeometryCache(MeshMap *, MeshBucket *, unsigned, FlexMesh *const *,
                   const MeshState *, const OverwriteExisting &);
void BSTScatterTableBase_Rehash_CollisionGeometryCache(MeshMap *);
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
  ShapeArray<FlexShapeGeometry> geometry;
  ShapeArray<unsigned> flags, indices;
  ShapeArray<FlexVector> boundsMin, boundsMax, positions, rotations,
      previousPositions, previousRotations;
  unsigned generation;
  void PushToDevice(FlexSolver *solver);
};

// src: STRING "NVFlex::CollisionGeometryCache::PushToDevice"
void CollisionGeometryCache::PushToDevice(FlexSolver *solver) {
  ProfileRange operation;
  NVFlex_Timer_NVFlex_timer_CPU_ctor(&operation, "NVFlex::CollisionGeometryCache::PushToDevice");
  if (flags.size) {
    for (unsigned i = 0; i < flags.size; ++i) {
      if (shapeType(flags[i]) == Convex) {
        FlexMesh *mesh = geometry[indices[i]].mesh;
        MeshMap &map = meshes;
        MeshState value;
        FlexMesh *key = mesh;
        if (map.lookup(mesh, value)) {
          value.lastUsed = generation;
          unsigned hash;
          BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, mesh, 0);
          unsigned savedHash = hash;
          OverwriteExisting overwrite;
          while (!BSTScatterTableKernel_SetAt_CollisionGeometryCache(&map, map.buckets, savedHash, &key, &value,
                                overwrite))
            BSTScatterTableBase_Rehash_CollisionGeometryCache(&map);
        } else {
          printf("Invalid mesh reference in shape geometries %p\n", mesh);
        }
      }
    }
    {
      ProfileRange upload;
      NVFlex_Timer_NVFlex_timer_CPU_ctor(&upload, "flexSetShapes");
      flexSetShapes(solver, geometry.items(), geometry.size, boundsMin.items(),
                    boundsMax.items(), indices.items(), positions.items(),
                    rotations.items(), previousPositions.items(),
                    previousRotations.items(), flags.items(), flags.size, 2);
      NVFlex_Timer_NVFlex_timer_CPU_dtor(&upload);
    }
  } else {
    ProfileRange clear;
    NVFlex_Timer_NVFlex_timer_CPU_ctor(&clear, "flexSetShapes0");
    flexSetShapes(solver, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);
    NVFlex_Timer_NVFlex_timer_CPU_dtor(&clear);
  }
  ++generation;
  NVFlex_Timer_NVFlex_timer_CPU_dtor(&operation);
}
} // namespace NVFlex
}   // namespace ns_NVFlex_CollisionGeometryCache_PushToDevice

// @f4 0x140256e80
namespace ns_NVFlex_CollisionGeometryCache_FindTriangleMesh {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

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
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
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
void* ScatterTableFindValue(Owner* table, uint64_t key)
{
    void* value = 0;
    Entry* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_NVFlex_CollisionGeometryCache_FindTriangleMesh

// @f4 0x140258150
namespace ns_BSTScatterTableKernel_SetAt_CollisionGeometryCache_2 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_CollisionGeometryCache_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_CollisionGeometryCache_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_CollisionGeometryCache_2(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CollisionGeometryCache_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CollisionGeometryCache_2

// @f4 0x1402582c0
namespace ns_BSTScatterTableKernel_SetAt_CollisionGeometryCache_3 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_CollisionGeometryCache_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_CollisionGeometryCache_3(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CollisionGeometryCache_3(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CollisionGeometryCache_3

// @f4 0x140258430
namespace ns_BSTScatterTableBase_SetAtImpl_CollisionGeometryCache {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_CollisionGeometryCache(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_CollisionGeometryCache(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_CollisionGeometryCache(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CollisionGeometryCache(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_CollisionGeometryCache(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_CollisionGeometryCache

// @f4 0x1402584c0
namespace ns_BSTScatterTableBase_SetAtImpl_CollisionGeometryCache_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_CollisionGeometryCache_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_CollisionGeometryCache_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_CollisionGeometryCache_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CollisionGeometryCache_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_CollisionGeometryCache_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_CollisionGeometryCache_2

// @f4 0x140258550
namespace ns_BSTScatterTableBase_SetAtImpl_CollisionGeometryCache_3 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_CollisionGeometryCache_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_CollisionGeometryCache_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_CollisionGeometryCache_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_CollisionGeometryCache_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_CollisionGeometryCache_3(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_CollisionGeometryCache_3

// @f4 0x1402585e0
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
Element32* std_Allocate_std_List_node_std_pair_double_double_void(size_t count)
{
    void* memory = 0;
    if (count == 0)
        ;
    else if (((size_t)-1 / sizeof(Element32) < count) || (memory = GameHeapAllocate(count * sizeof(Element32))) == 0)
        std::_Xbad_alloc();
    return static_cast<Element32*>(memory);
}
}   // namespace ns_std_Allocate_std_List_node_std_pair_double_double_void

// @f4 0x140258650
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

Item* std_Allocate_std_Tree_node_std_pair_char_double_void(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_std_Tree_node_std_pair_char_double_void

// @f4 0x1402586c0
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

Item* std_Allocate_std_Tree_node_std_pair_char_std_pair_long_double_void(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_std_Tree_node_std_pair_char_std_pair_long_double_void

// @f4 0x140258730
namespace ns_std_List_buy_Buynode {
struct PairedPointers {
  void *first;
  void *second;
};
extern uint8_t *std_List_alloc_Buynode0(void *owner, const void *key, uint64_t flags);

// src: reasoned append of a record containing a captured pointer pair.
void *AppendCapturedPointerPair(void *owner, const void *key, uint64_t flags,
                                const PairedPointers &value) {
  uint8_t *record = std_List_alloc_Buynode0(owner, key, flags);
  new (record + 0x10) PairedPointers(value);
  return record;
}
}   // namespace ns_std_List_buy_Buynode

// @f4 0x140258760
namespace ns_std_Tree_buy_Buynode_pair_char_double {
struct PairedPointers {
  void *first;
  void *second;
};
extern uint8_t *std_Tree_buy_Buynode0_CollisionGeometryCache(void *owner);

// src: reasoned append of a reset record containing a pointer pair.
void *AppendResetPointerPair(void *owner, const PairedPointers &value) {
  uint8_t *record = std_Tree_buy_Buynode0_CollisionGeometryCache(owner);
  PairedPointers *pair = reinterpret_cast<PairedPointers *>(record + 0x20);
  *reinterpret_cast<bool *>(record + 0x18) = false;
  *reinterpret_cast<bool *>(record + 0x19) = false;
  new (pair) PairedPointers(value);
  return record;
}
}   // namespace ns_std_Tree_buy_Buynode_pair_char_double

// @f4 0x1402587a0
namespace ns_std_Tree_buy_Buynode_pair_char_pair_long_double {
struct PointerIndexEntry {
  PointerIndexEntry(const PointerIndexEntry &source)
      : object(source.object), index(source.index), context(source.context) {}
  void *object;
  uint32_t index;
  void *context;
};
struct AllocatedPointerIndexEntry {
  uint8_t unknown00[0x18];
  bool firstFlag;
  bool secondFlag;
  uint8_t unknown1a[6];
  PointerIndexEntry value;
};
extern AllocatedPointerIndexEntry *std_Tree_buy_Buynode0_CollisionGeometryCache_2(void *owner);
// src: reasoned append of a copied pointer-index entry with reset flags.
AllocatedPointerIndexEntry *
AppendPointerIndexEntry(void *owner, const PointerIndexEntry &value) {
  AllocatedPointerIndexEntry *entry = std_Tree_buy_Buynode0_CollisionGeometryCache_2(owner);
  entry->firstFlag = false;
  entry->secondFlag = false;
  new (&entry->value) PointerIndexEntry(value);
  return entry;
}
}   // namespace ns_std_Tree_buy_Buynode_pair_char_pair_long_double

// @f4 0x140258b50
namespace ns_std_Tree_Insert_at_CollisionGeometryCache_2 {
// std::_Tree::_Insert_at (with custom MemoryManager allocator) // src: STRING "map/set<T> too long"
// Inserts a pre-allocated red-black tree node at the given position and rebalances the tree.

struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" __declspec(dllimport) __declspec(noreturn) void imp_Xlength_error_std_YAXPEBD_Z(const char* message);

struct RBTreeNode {
    RBTreeNode* left;
    RBTreeNode* parent;
    RBTreeNode* right;
    char color;
    char isNil;
    uint64_t payload[3];
};

struct RBTreeIterator {
    RBTreeNode* node;

    RBTreeIterator(RBTreeNode* ptr) : node(ptr) {}
};

class RBTree {
public:
    enum {
        RED = 0,
        BLACK = 1
    };

    RBTreeNode* head;
    size_t count;

    static size_t MaxSize() {
        return static_cast<size_t>(-1) / sizeof(RBTreeNode);
    }

    void RotateLeft(RBTreeNode* whereNode) {
        RBTreeNode* promoted = whereNode->right;
        whereNode->right = promoted->left;
        if (!promoted->left->isNil) {
            promoted->left->parent = whereNode;
        }
        promoted->parent = whereNode->parent;
        if (whereNode == head->parent) {
            head->parent = promoted;
        } else if (whereNode == whereNode->parent->left) {
            whereNode->parent->left = promoted;
        } else {
            whereNode->parent->right = promoted;
        }
        promoted->left = whereNode;
        whereNode->parent = promoted;
    }

    void RotateRight(RBTreeNode* whereNode) {
        RBTreeNode* promoted = whereNode->left;
        whereNode->left = promoted->right;
        if (!promoted->right->isNil) {
            promoted->right->parent = whereNode;
        }
        promoted->parent = whereNode->parent;
        if (whereNode == head->parent) {
            head->parent = promoted;
        } else if (whereNode == whereNode->parent->right) {
            whereNode->parent->right = promoted;
        } else {
            whereNode->parent->left = promoted;
        }
        promoted->right = whereNode;
        whereNode->parent = promoted;
    }

    RBTreeIterator std_Tree_Insert_at_CollisionGeometryCache_2(bool addLeft, RBTreeNode* whereNode, const void* valueRef, RBTreeNode* newNode);
};

RBTreeIterator RBTree::std_Tree_Insert_at_CollisionGeometryCache_2(bool addLeft, RBTreeNode* whereNode, const void* valueRef, RBTreeNode* newNode) {
    if (MaxSize() - 1 <= count) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, newNode, false);
        imp_Xlength_error_std_YAXPEBD_Z("map/set<T> too long");
    }

    ++count;
    newNode->parent = whereNode;

    if (whereNode == head) {
        head->parent = newNode;
        head->left = newNode;
        head->right = newNode;
    } else if (addLeft) {
        whereNode->left = newNode;
        if (whereNode == head->left) {
            head->left = newNode;
        }
    } else {
        whereNode->right = newNode;
        if (whereNode == head->right) {
            head->right = newNode;
        }
    }

    for (RBTreeNode* cur = newNode; cur->parent->color == RED;) {
        if (cur->parent == cur->parent->parent->left) {
            whereNode = cur->parent->parent->right;
            if (whereNode->color == RED) {
                cur->parent->color = BLACK;
                whereNode->color = BLACK;
                cur->parent->parent->color = RED;
                cur = cur->parent->parent;
            } else {
                if (cur == cur->parent->right) {
                    cur = cur->parent;
                    RotateLeft(cur);
                }
                cur->parent->color = BLACK;
                cur->parent->parent->color = RED;
                RotateRight(cur->parent->parent);
            }
        } else {
            whereNode = cur->parent->parent->left;
            if (whereNode->color == RED) {
                cur->parent->color = BLACK;
                whereNode->color = BLACK;
                cur->parent->parent->color = RED;
                cur = cur->parent->parent;
            } else {
                if (cur == cur->parent->left) {
                    cur = cur->parent;
                    RotateRight(cur);
                }
                cur->parent->color = BLACK;
                cur->parent->parent->color = RED;
                RotateLeft(cur->parent->parent);
            }
        }
    }

    head->parent->color = BLACK;
    return RBTreeIterator(newNode);
}
}   // namespace ns_std_Tree_Insert_at_CollisionGeometryCache_2

// @f4 0x14025a0f0
namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_dtor {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_int_NVFlex_PinnedArrayAllocator_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_dtor

// @f4 0x14025a120
namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_dtor {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_dtor

// @f4 0x14025a150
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

// @f4 0x14025a190
namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_dtor {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_dtor

// @f4 0x14025a1c0
namespace ns_BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_dtor {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace ns_BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_dtor

// @f4 0x14025a1f0
namespace ns_BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_dtor {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace ns_BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_dtor

// @f4 0x14025a220
namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_dtor {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_dtor

// @f4 0x14025a320
namespace ns_BSTScatterTableBase_dtor_CollisionGeometryCache {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_CollisionGeometryCache(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_CollisionGeometryCache

// @f4 0x14025a3e0
namespace ns_BSTScatterTableBase_dtor_CollisionGeometryCache_2 {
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

void BSTScatterTableKernel_NoOpFunctor_NVFlex_CollisionGeometryCache_ShapeRef_FlexTriangleMesh(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_CollisionGeometryCache_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_NVFlex_CollisionGeometryCache_ShapeRef_FlexTriangleMesh(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_CollisionGeometryCache_2

// @f4 0x14025a4a0
namespace ns_BSTScatterTableBase_dtor_CollisionGeometryCache_3 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_hknpBodyId_u_int(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_CollisionGeometryCache_3(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_hknpBodyId_u_int(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_CollisionGeometryCache_3

// @f4 0x14025a770
namespace ns_hkArray_dtor_CollisionGeometryCache {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void hkArray_dtor_CollisionGeometryCache(hkArrayBase* array)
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
}   // namespace ns_hkArray_dtor_CollisionGeometryCache

// @f4 0x14025a7e0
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
    void* m_allocator2;   // 0x08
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

struct hkTempArray
{
    hkArrayBase m_array;      // 0x00
    void* m_temp;             // 0x10
    int m_tempCount;          // 0x18
};

void hkLocalArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_dtor(hkTempArray* self)
{
    void* temp = self->m_temp;

    if (temp == self->m_array.m_data)
    {
        self->m_array.m_size = 0;
    }

    int count = self->m_tempCount;
    int numBytes = (count * 2 + 0x7f) & ~0x7f;
    hkThreadMemory* memory = (hkThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    memory->deallocate(temp, numBytes);

    self->m_array.clearAndDeallocate();
}
}   // namespace ns_hkLocalArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_dtor

// @f4 0x14025aa20
namespace ns_std_map_operator_index_CollisionGeometryCache {
typedef std::pair<const uint64_t, void*> MapEntry;

struct MapNode
{
    MapNode* left;
    MapNode* parent;
    MapNode* right;
    uint8_t color;
    bool sentinel;
    MapEntry entry;
};

struct MapIterator
{
    MapNode* node;

    explicit MapIterator(MapNode* current) : node(current) {}

    const uint64_t& Key() const { return node->entry.first; }
    void*& Value() const { return node->entry.second; }
};

struct OrderedMap
{
    MapNode* header;
    size_t size;

    MapIterator LowerBound(const uint64_t& key) const;
};

MapNode* std_Tree_buy_Buynode0_CollisionGeometryCache(OrderedMap* map);
void std_Tree_Insert_hint_CollisionGeometryCache(OrderedMap* map, MapNode** inserted, MapIterator hint, const MapEntry& entry, MapNode* node);

inline MapIterator OrderedMap::LowerBound(const uint64_t& key) const
{
    MapNode* candidate = header;
    for (MapNode* current = header->parent; !current->sentinel; )
    {
        if (current->entry.first < key)
        {
            current = current->right;
        }
        else
        {
            candidate = current;
            current = current->left;
        }
    }
    return MapIterator(candidate);
}

void*& std_map_operator_index(OrderedMap* map, const uint64_t& key)
{
    MapIterator hint = map->LowerBound(key);
    if (hint.node != map->header && !(key < hint.Key()))
    {
        return hint.Value();
    }

    uint64_t newKey = key;
    MapNode* node = std_Tree_buy_Buynode0_CollisionGeometryCache(map);
    node->color = 0;
    node->sentinel = false;
    new (&node->entry) MapEntry(newKey, static_cast<void*>(0));

    MapNode* inserted;
    std_Tree_Insert_hint_CollisionGeometryCache(map, &inserted, hint, node->entry, node);
    return inserted->entry.second;
}
}   // namespace ns_std_map_operator_index_CollisionGeometryCache

// @f4 0x14025ae20
namespace ns_std_Tree_const_iterator_operator_dec_CollisionGeometryCache {
void std_Tree_unchecked_const_iterator_operator_dec_CollisionGeometryCache(void* apThis);

void* std_Tree_const_iterator_operator_dec_CollisionGeometryCache(void* apThis)
{
	std_Tree_unchecked_const_iterator_operator_dec_CollisionGeometryCache(apThis);
	return apThis;
}
}   // namespace ns_std_Tree_const_iterator_operator_dec_CollisionGeometryCache

// @f4 0x14025ae40
namespace ns_std_Tree_const_iterator_operator_dec_CollisionGeometryCache_2 {
void std_Tree_unchecked_const_iterator_operator_dec_CollisionGeometryCache_2(void* apThis);

void* std_Tree_const_iterator_operator_dec_CollisionGeometryCache_2(void* apThis)
{
	std_Tree_unchecked_const_iterator_operator_dec_CollisionGeometryCache_2(apThis);
	return apThis;
}
}   // namespace ns_std_Tree_const_iterator_operator_dec_CollisionGeometryCache_2

// @f4 0x14025ae60
namespace ns_std_Tree_iterator_operator_dec_CollisionGeometryCache {
void std_Tree_unchecked_const_iterator_operator_dec_CollisionGeometryCache(void* apThis);

void* std_Tree_iterator_operator_dec_CollisionGeometryCache(void* apThis)
{
	std_Tree_unchecked_const_iterator_operator_dec_CollisionGeometryCache(apThis);
	return apThis;
}
}   // namespace ns_std_Tree_iterator_operator_dec_CollisionGeometryCache

// @f4 0x14025ae80
namespace ns_std_Tree_iterator_operator_dec_CollisionGeometryCache_2 {
void std_Tree_unchecked_const_iterator_operator_dec_CollisionGeometryCache_2(void* apThis);

void* std_Tree_iterator_operator_dec_CollisionGeometryCache_2(void* apThis)
{
	std_Tree_unchecked_const_iterator_operator_dec_CollisionGeometryCache_2(apThis);
	return apThis;
}
}   // namespace ns_std_Tree_iterator_operator_dec_CollisionGeometryCache_2

// @f4 0x14025af20
namespace ns_std_Tree_unchecked_const_iterator_operator_dec_CollisionGeometryCache_2 {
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
}   // namespace ns_std_Tree_unchecked_const_iterator_operator_dec_CollisionGeometryCache_2

// @f4 0x14025afa0
namespace ns_std_less_char_operator_call {
// Comparator: true when the first 64-bit key is below the second (unsigned). The first argument is not read.
bool std_less_char_operator_call(void* a_unused, const unsigned __int64& a_left, const unsigned __int64& a_right)
{
	return a_left < a_right;
}
}   // namespace ns_std_less_char_operator_call

// @f4 0x14025afb0
namespace ns_BSTScatterTableKernel_AlwaysMatchFunctor_operator_call_NVFlex_CollisionGeometryCache_ShapeRef_FlexTriangleMesh {
// Always true (a trivial override).
bool BSTScatterTableKernel_AlwaysMatchFunctor_operator_call_NVFlex_CollisionGeometryCache_ShapeRef_FlexTriangleMesh()
{
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchFunctor_operator_call_NVFlex_CollisionGeometryCache_ShapeRef_FlexTriangleMesh

// @f4 0x14025afc0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CollisionGeometryCache {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_CollisionGeometryCache(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CollisionGeometryCache

// @f4 0x14025b010
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CollisionGeometryCache_2 {
struct Object
{
    uint8_t unknown000[0x10];
    void* link;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, Object* object, void* context);

Object* BSTScatterTableEntry_scalar_deleting_dtor_CollisionGeometryCache_2(Object* object, unsigned int flags)
{
    object->link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, NULL);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CollisionGeometryCache_2

// @f4 0x14025b060
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CollisionGeometryCache_3 {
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
struct HknpBodyIdUintEntry {
    uint32_t key;
    uint32_t value;
    HknpBodyIdUintEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    HknpBodyIdUintEntry* BSTScatterTableEntry_scalar_deleting_dtor_CollisionGeometryCache_3(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
HknpBodyIdUintEntry* HknpBodyIdUintEntry::BSTScatterTableEntry_scalar_deleting_dtor_CollisionGeometryCache_3(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CollisionGeometryCache_3

// @f4 0x14025b0b0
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

// @f4 0x14025b0f0
namespace ns_BSTArray_AddUninitialized_CollisionGeometryCache {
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
}   // namespace ns_BSTArray_AddUninitialized_CollisionGeometryCache

// @f4 0x14025b130
namespace ns_BSTScatterTableHeapAllocator_Allocate_CollisionGeometryCache {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CollisionGeometryCache(void*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(count) * 32, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CollisionGeometryCache

// @f4 0x14025b180
namespace ns_BSTScatterTableHeapAllocator_Allocate_CollisionGeometryCache_2 {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries(void*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(count) * 24, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CollisionGeometryCache_2

// @f4 0x14025b1d0
namespace ns_BSTScatterTableHeapAllocator_Allocate_CollisionGeometryCache_3 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CollisionGeometryCache_2(void*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CollisionGeometryCache_3

// @f4 0x14025b2a0
namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_Clear {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_int_NVFlex_PinnedArrayAllocator_Clear(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_Clear

// @f4 0x14025b2d0
namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_Clear {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_Clear(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_Clear

// @f4 0x14025b300
namespace ns_BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_Clear {
struct NVFlex_CollisionObjectInfo;  // NVFlex::CollisionObjectInfo

// BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>
struct NVFlex_CollisionObjectInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_CollisionObjectInfoArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_Clear

// @f4 0x14025b330
namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_Clear {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_Clear(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_Clear

// @f4 0x14025b360
namespace ns_BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_Clear {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_Clear(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_Clear

// @f4 0x14025b390
namespace ns_BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_Clear {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_Clear(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_Clear

// @f4 0x14025b3c0
namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_Clear {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_Clear(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_Clear

// @f4 0x14025b4f0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CollisionGeometryCache {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CollisionGeometryCache(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CollisionGeometryCache

// @f4 0x14025b530
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CollisionGeometryCache_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CollisionGeometryCache_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CollisionGeometryCache_2

// @f4 0x14025b570
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CollisionGeometryCache_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CollisionGeometryCache_3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CollisionGeometryCache_3

// @f4 0x14025b730
namespace ns_BSTScatterTableKernel_GetAt_CollisionGeometryCache_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_CollisionGeometryCache_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_CollisionGeometryCache_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CollisionGeometryCache_2

// @f4 0x14025b7e0
namespace ns_BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape {
struct BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape_Entry {
    uint64_t key;
    uint64_t first;
    uint64_t second;
    BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape_Entry* next;
};

struct BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape_Entry* sentinel;
    uint64_t reserved2;
    BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape_Entry* entries;
};

struct BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape_Value {
    uint64_t first;
    uint64_t second;
};

struct BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape_Hash* result, uint64_t key, int seed);

// Hashes the key, finds its entry in the table and copies the stored pair to the output; false when absent.
bool BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape(BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape_Table* table, const uint64_t* key, BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape_Value* value)
{
    BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape_Hash hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape_Entry* result = 0;
    if (table->entries) {
        BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape_Entry* entry = &table->entries[(table->capacity - 1) & hash.value];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        value->first = result->first;
        value->second = result->second;
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape

// @f4 0x14025b880
namespace ns_BSTScatterTableBase_GetAtImpl_NVFlex_CollisionGeometryCache_ShapeRef_FlexTriangleMesh {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_NVFlex_CollisionGeometryCache_ShapeRef_FlexTriangleMesh(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NVFlex_CollisionGeometryCache_ShapeRef_FlexTriangleMesh

// @f4 0x14025b920
namespace ns_BSTScatterTableBase_GetAtImpl_hknpBodyId_u_int {
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_hknpBodyId_u_int(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_hknpBodyId_u_int

// @f4 0x14025b9b0
namespace ns_BSTScatterTableKernel_GetNewEntry_CollisionGeometryCache {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry_CollisionGeometryCache(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CollisionGeometryCache

// @f4 0x14025ba00
namespace ns_BSTScatterTableKernel_GetNewEntry_CollisionGeometryCache_2 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* BSTScatterTableKernel_GetNewEntry_CollisionGeometryCache_2(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    if (table->freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        --table->freeCount;
    }
    return freeEntry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CollisionGeometryCache_2

// @f4 0x14025ba60
namespace ns_BSTScatterTableKernel_GetNewEntry_CollisionGeometryCache_3 {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_CollisionGeometryCache_3(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CollisionGeometryCache_3

// @f4 0x14025bab0
namespace ns_BSTScatterTableKernel_GetOccupied_CollisionGeometryCache {
// BSTScatterTableKernel_GetOccupied_CollisionGeometryCache: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_CollisionGeometryCache(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_CollisionGeometryCache

// @f4 0x14025bad0
namespace ns_BSTScatterTableDefaultHashPolicy_FlexTriangleMesh_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_FlexTriangleMesh_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_FlexTriangleMesh_Hash

// @f4 0x14025baf0
namespace ns_BSTScatterTableDefaultHashPolicy_Hash_NVFlex_CollisionGeometryCache_ShapeRef {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_NVFlex_CollisionGeometryCache_ShapeRef(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Hash_NVFlex_CollisionGeometryCache_ShapeRef

// @f4 0x14025bb10
namespace ns_BSTScatterTableDefaultHashPolicy_hknpBodyId_Hash {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_hknpBodyId_Hash(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_hknpBodyId_Hash

// @f4 0x14025bc80
namespace ns_BSTScatterTableKernel_NoOpFunctor_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape

// @f4 0x14025bc90
namespace ns_BSTScatterTableKernel_NoOpFunctor_NVFlex_CollisionGeometryCache_ShapeRef_FlexTriangleMesh {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NVFlex_CollisionGeometryCache_ShapeRef_FlexTriangleMesh()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NVFlex_CollisionGeometryCache_ShapeRef_FlexTriangleMesh

// @f4 0x14025bca0
namespace ns_BSTScatterTableKernel_NoOpFunctor_hknpBodyId_u_int {
void BSTScatterTableKernel_NoOpFunctor_hknpBodyId_u_int()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_hknpBodyId_u_int

// @f4 0x14025bcb0
namespace ns_NVFlex_CollisionGeometryCache_NumShapes {
struct Obj {
    char m_pad[0x100];
    int m_value;
};

int NVFlex_CollisionGeometryCache_NumShapes(Obj* self) { return self->m_value; }
}   // namespace ns_NVFlex_CollisionGeometryCache_NumShapes

// @f4 0x14025bcc0
namespace ns_NVFlex_PinnedArrayAllocator_QAllocSize {
int32_t NVFlex_PinnedArrayAllocator_QAllocSize(const char *self)
{
    return *reinterpret_cast<const int32_t *>(self + 8);
}
}   // namespace ns_NVFlex_PinnedArrayAllocator_QAllocSize

// @f4 0x14025bcd0
namespace ns_NVFlex_PinnedArrayAllocator_QBuffer {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NVFlex_PinnedArrayAllocator_QBuffer(Owner* p) { return p->value; }
}   // namespace ns_NVFlex_PinnedArrayAllocator_QBuffer

// @f4 0x14025bce0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_CollisionGeometryCache {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_CollisionGeometryCache(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_CollisionGeometryCache

// @f4 0x14025bcf0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_CollisionGeometryCache_2 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_CollisionGeometryCache_2(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_CollisionGeometryCache_2

// @f4 0x14025bd00
namespace ns_BSTScatterTableDefaultKVStorage_hknpBodyId_unsigned_int_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_hknpBodyId_unsigned_int_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_hknpBodyId_unsigned_int_QKey

// @f4 0x14025bd10
namespace ns_BSTScatterTableEntry_QKey_CollisionGeometryCache {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_CollisionGeometryCache(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_CollisionGeometryCache

// @f4 0x14025bd20
namespace ns_BSTScatterTableEntry_QKey_CollisionGeometryCache_2 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_CollisionGeometryCache_2(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_CollisionGeometryCache_2

// @f4 0x14025bd30
namespace ns_BSTScatterTableEntry_QKey_CollisionGeometryCache_3 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_CollisionGeometryCache_3(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_CollisionGeometryCache_3

// @f4 0x14025bd40
namespace ns_BSTScatterTableDefaultKVStorage_QValue_CollisionGeometryCache {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_CollisionGeometryCache(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_CollisionGeometryCache

// @f4 0x14025bd50
namespace ns_BSTScatterTableDefaultKVStorage_QValue_CollisionGeometryCache_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_CollisionGeometryCache_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_CollisionGeometryCache_2

// @f4 0x14025bd60
namespace ns_BSTScatterTableDefaultKVStorage_hknpBodyId_unsigned_int_QValue {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableDefaultKVStorage_hknpBodyId_unsigned_int_QValue(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_hknpBodyId_unsigned_int_QValue

// @f4 0x14025bd70
namespace ns_BSTScatterTableEntry_QValue_CollisionGeometryCache {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_CollisionGeometryCache(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CollisionGeometryCache

// @f4 0x14025bd80
namespace ns_BSTScatterTableEntry_QValue_CollisionGeometryCache_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_CollisionGeometryCache_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CollisionGeometryCache_2

// @f4 0x14025bd90
namespace ns_BSTScatterTableEntry_QValue_CollisionGeometryCache_3 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue_CollisionGeometryCache_3(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CollisionGeometryCache_3

// @f4 0x14025bda0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_CollisionGeometryCache {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_CollisionGeometryCache_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_CollisionGeometryCache(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 24> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_CollisionGeometryCache_4(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CollisionGeometryCache
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14025beb0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_CollisionGeometryCache_2 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_CollisionGeometryCache_5(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_CollisionGeometryCache_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_CollisionGeometryCache_5(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CollisionGeometryCache_2
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14025bfc0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_CollisionGeometryCache_3 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_CollisionGeometryCache_6(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_CollisionGeometryCache_3(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_CollisionGeometryCache_6(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CollisionGeometryCache_3
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14025c0d0
namespace ns_BSTHashMapBase_Remove_NVFlex_CollisionGeometryCache_ShapeRef {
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

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_CollisionGeometryCache(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_NVFlex_CollisionGeometryCache_ShapeRef(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_CollisionGeometryCache(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_NVFlex_CollisionGeometryCache_ShapeRef

// @f4 0x14025c120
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

// Match functor of the kernel that accepts every entry; the key comparison in
// ConditionalRemoveAt decides the match on its own. // src: PDB 1.10.155
struct AlwaysMatchFunctor
{
};

// ConditionalRemoveAt<AlwaysMatchFunctor> of the same kernel. // src: PDB 1.10.155
bool BSTScatterTableKernel_ConditionalRemoveAt_CollisionGeometryCache(ShapeRefTableKernel* aThis, ShapeRefTableEntry* apTable, unsigned int auiHashValue,
                   const NVFlex::CollisionGeometryCache::ShapeRef& aKey, const AlwaysMatchFunctor& aMatchFunctor);

// Removes the entry matching aKey from the table's bucket chain found with auiHashValue.
// Forwards to ConditionalRemoveAt with the always-match functor. // src: PDB 1.10.155
bool BSTScatterTableKernel_Remove_CollisionGeometryCache(ShapeRefTableKernel* aThis, ShapeRefTableEntry* apTable, unsigned int auiHashValue,
                   const NVFlex::CollisionGeometryCache::ShapeRef& aKey)
{
	AlwaysMatchFunctor matchFunctor;
	return BSTScatterTableKernel_ConditionalRemoveAt_CollisionGeometryCache(aThis, apTable, auiHashValue, aKey, matchFunctor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_CollisionGeometryCache

// @f4 0x14025c140
namespace ns_BSTScatterTableBase_RemoveAtImpl_CollisionGeometryCache {
extern "C" {
    void __fastcall BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

struct Entry {
    uint64_t key;
    uint64_t v0;
    uint64_t v1;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;
    __forceinline Iter(Entry* c, Entry* e) : cur(c), end(e) {}
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;

    // Removes the scatter-table entry at the given iterator and returns the next valid iterator.
    // src: PC_PDB_2019 0x14025c140
    Iter RemoveAtImpl(const Iter& it);
};

Iter Table::RemoveAtImpl(const Iter& it) {
    Entry* cur = it.cur;
    if (cur) {
        Entry* next = cur->next;
        if (next) {
            Entry* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, cur->key, 0);
                Entry* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    while (bucket->next != cur) {
                        bucket = bucket->next;
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                cur->key = next->key;
                cur->v0 = next->v0;
                cur->v1 = next->v1;
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            ++freeCount;
        }
        Entry* end = it.end;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    return Iter(cur, it.end);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_CollisionGeometryCache

// @f4 0x14025c240
namespace ns_BSTScatterTableBase_RemoveImpl_NVFlex_CollisionGeometryCache_ShapeRef {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_CollisionGeometryCache(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_CollisionGeometryCache(table, table->buckets, hash, name, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_NVFlex_CollisionGeometryCache_ShapeRef

// @f4 0x14025c300
namespace ns_BSTScatterTableKernel_SetAt_CollisionGeometryCache_4 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_CollisionGeometryCache_4(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CollisionGeometryCache_4

// @f4 0x14025c4a0
namespace ns_BSTScatterTableKernel_SetAt_CollisionGeometryCache_5 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_CollisionGeometryCache_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_CollisionGeometryCache_5(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CollisionGeometryCache_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CollisionGeometryCache_5

// @f4 0x14025c5f0
namespace ns_BSTScatterTableKernel_SetAt_CollisionGeometryCache_6 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_CollisionGeometryCache_6(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CollisionGeometryCache_6

// @f4 0x14025c780
namespace ns_BSTScatterTableBase_SetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CollisionGeometryCache(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_CollisionGeometryCache(HashMap* map);

void BSTScatterTableBase_SetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CollisionGeometryCache(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_CollisionGeometryCache(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_FlexTriangleMesh_NVFlex_CollisionGeometryCache_CachedShape

// @f4 0x14025c810
namespace ns_BSTScatterTableBase_SetAtImpl_NVFlex_CollisionGeometryCache_ShapeRef_FlexTriangleMesh {
// The key and value object types are opaque here: only their addresses are used.
struct hknpShape;                            // src: PDB 1.10.155
struct FlexTriangleMesh;                     // src: PDB 1.10.155

// src: PDB 1.10.155 (NVFlex::CollisionGeometryCache::ShapeRef)
struct ShapeRef
{
    const hknpShape* shape;
};

// src: PDB 1.10.155 (BSTScatterTableBase for ShapeRef keys)
struct CollisionShapeScatterTable
{
    char reserved[0x20];
    void* pTable;                            // +0x20
};

struct NoOpPreviousValueFunctor {};          // src: PDB 1.10.155

unsigned int* BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* out, unsigned __int64 data, unsigned int seed);  // src: PDB 1.10.155 (BSCRC32::GenerateCRC)
bool BSTScatterTableKernel_SetAt_CollisionGeometryCache_2(CollisionShapeScatterTable* self, void* table, unsigned int crc,
                   const hknpShape** key, FlexTriangleMesh** value,
                   NoOpPreviousValueFunctor* functor);  // src: PDB 1.10.155 (SetAt)
void BSTScatterTableBase_Rehash_CollisionGeometryCache_2(CollisionShapeScatterTable* self);   // src: PDB 1.10.155 (Rehash)

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtImpl_NVFlex_CollisionGeometryCache_ShapeRef_FlexTriangleMesh(CollisionShapeScatterTable* self, const hknpShape** aKey,
                   FlexTriangleMesh** aValue)
{
    unsigned int aiCRC;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&aiCRC, (unsigned __int64)*aKey, 0);
    unsigned int v6 = aiCRC;
    NoOpPreviousValueFunctor functor;
    bool result = BSTScatterTableKernel_SetAt_CollisionGeometryCache_2(self, self->pTable, v6, aKey, aValue, &functor);
    while ( !result )
    {
        BSTScatterTableBase_Rehash_CollisionGeometryCache_2(self);
        result = BSTScatterTableKernel_SetAt_CollisionGeometryCache_2(self, self->pTable, v6, aKey, aValue, &functor);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NVFlex_CollisionGeometryCache_ShapeRef_FlexTriangleMesh

// @f4 0x14025c8a0
namespace ns_BSTScatterTableBase_SetAtImpl_hknpBodyId_u_int {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CollisionGeometryCache_3(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_CollisionGeometryCache_3(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_hknpBodyId_u_int(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_CollisionGeometryCache_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_CollisionGeometryCache_3(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_hknpBodyId_u_int

// @f4 0x14025c930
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

bool BSTArray_int_NVFlex_PinnedArrayAllocator_SetSize(EntryArray* array, uint32_t size)
{
    bool resized = true;
    if (size == 0)
    {
        if (array->entries)
            array->size = 0;
    }
    else if (size == array->size)
    {
        resized = true;
        goto commit;
    }
    else if (size > array->capacity)
    {
        if (array->capacity == 0)
            resized = NVFlex_PinnedArrayAllocator_Allocate(array, size, sizeof(*array->entries));
        else
            resized = NVFlex_PinnedArrayAllocator_Reallocate(array, size, array->size, 0, 0, sizeof(*array->entries));
    }

    if (resized)
    {
    commit:
        array->size = size;
    }

    return resized;
}
}   // namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_SetSize

// @f4 0x14025c9c0
namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_SetSize {
struct RecordArrayStorage { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
extern bool NVFlex_PinnedArrayAllocator_Allocate(RecordArrayStorage* array, unsigned int count, unsigned int itemSize);
extern bool NVFlex_PinnedArrayAllocator_Reallocate(RecordArrayStorage* array, unsigned int count, unsigned int oldCount,
    unsigned int frontCount, unsigned int backCount, unsigned int itemSize);
// src: reasoned name; resizes storage for sixteen-byte records while retaining its allocation.
bool ResizeSixteenByteRecordArray(RecordArrayStorage* array, unsigned int count)
{
    bool success = true;
    if (!count) {
        if (array->allocator.data)
            array->base.size = 0;
    } else {
        if (count == array->base.size) {
            success = true;
        }
        else if (count > array->allocator.capacity) {
        if (!array->allocator.capacity)
            success = NVFlex_PinnedArrayAllocator_Allocate(array, count, 16);
        else
            success = NVFlex_PinnedArrayAllocator_Reallocate(array, count, array->base.size, 0, 0, 16);
    }
    }
    if (success)
        array->base.size = count;
    return success;
}
}   // namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_SetSize

// @f4 0x14025ca50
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
bool NVFlex_CollisionObjectInfoArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 28  /* sizeof(NVFlex::CollisionObjectInfo) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 28  /* sizeof(NVFlex::CollisionObjectInfo) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_SetSize

// @f4 0x14025cae0
namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_SetSize {
// addr: 0x14025cae0
// src: public symbol name, PC_PDB_2019 0x14025cae0

inline void* operator new(size_t, void* apPlace) throw() { return apPlace; }
inline void operator delete(void*, void*) throw() {}

// NVFlex::Quaternion
struct Quaternion_14025cae0
{
    Quaternion_14025cae0() : q0(0), q1(0) {}
    uint64_t q0;
    uint64_t q1;
};

// NVFlex::PinnedArrayAllocator
struct PinnedArrayAllocator_14025cae0
{
    // Allocate
    bool NVFlex_PinnedArrayAllocator_Allocate(unsigned int auiCount, unsigned int auiElemSize);
    // Reallocate
    bool NVFlex_PinnedArrayAllocator_Reallocate(unsigned int auiCount, unsigned int auiOldSize, unsigned int auiStart, unsigned int auiShift, unsigned int auiElemSize);
    void* pData;
    unsigned int uiCapacity;
};

// BSTArray of NVFlex::Quaternion with NVFlex::PinnedArrayAllocator
struct QuatArray : public PinnedArrayAllocator_14025cae0
{
    unsigned int uiSize;

    // SetSize
    bool BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_SetSize(unsigned int aiNewSize);
};

static inline void ConstructItems(Quaternion_14025cae0* apItems, unsigned int auiCount)
{
    if (auiCount)
    {
        size_t uiLeft = auiCount;
        do
        {
            new (apItems) Quaternion_14025cae0;
            ++apItems;
        } while (--uiLeft);
    }
}

bool QuatArray::BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        if (pData)
        {
            uiSize = 0;
        }
    }
    else
    {
        unsigned int uiOldSize = uiSize;
        if (aiNewSize == uiOldSize)
        {
            bResult = true;
        }
        else
        {
            unsigned int uiOldCapacity = uiCapacity;
            if (aiNewSize > uiOldCapacity)
            {
                if (uiOldCapacity == 0)
                {
                    bResult = NVFlex_PinnedArrayAllocator_Allocate(aiNewSize, sizeof(Quaternion_14025cae0));
                }
                else
                {
                    bResult = NVFlex_PinnedArrayAllocator_Reallocate(aiNewSize, uiOldSize, 0, 0, sizeof(Quaternion_14025cae0));
                }
                if (bResult)
                {
                    ConstructItems((Quaternion_14025cae0*)pData + uiSize, aiNewSize - uiSize);
                }
            }
            else if (aiNewSize >= uiOldSize)
            {
                ConstructItems((Quaternion_14025cae0*)pData + uiOldSize, aiNewSize - uiOldSize);
            }
        }
    }
    if (bResult)
    {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_SetSize

// @f4 0x14025cbd0
namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_SetSize {
struct Array
{
	void* data;			// 0x00
	uint32_t capacity;	// 0x08
	char pad0c[4];
	uint32_t size;		// 0x10
};

bool NVFlex_PinnedArrayAllocator_Allocate(Array* a, uint32_t count, uint32_t itemSize);
bool NVFlex_PinnedArrayAllocator_Reallocate(Array* a, uint32_t count, uint32_t oldSize, uint32_t front, uint32_t back, uint32_t itemSize);

bool BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_SetSize(Array* a, uint32_t n)
{
	bool ok = true;
	if (n == 0) {
		if (a->data)
			a->size = 0;
	}
	else {
		uint32_t size = a->size;
		if (n == size) {
			ok = true;
		}
		else {
			uint32_t capacity = a->capacity;
			if (n > capacity) {
				if (capacity == 0)
					ok = NVFlex_PinnedArrayAllocator_Allocate(a, n, 0x10);
				else
					ok = NVFlex_PinnedArrayAllocator_Reallocate(a, n, size, 0, 0, 0x10);
			}
		}
	}
	if (ok)
		a->size = n;
	return ok;
}
}   // namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_SetSize

// @f4 0x14025cd80
namespace ns_std_Tree_buy_Buynode0_CollisionGeometryCache {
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
    LinkNode* left;   // 0x00
    LinkNode* right;  // 0x08
    LinkNode* parent; // 0x10
};

struct TreeBuy
{
    LinkNode* head; // 0x00 (_Myhead)  // src: PDB 1.10.155
};

// Allocate a node for a std::map<char const*, double> tree and link it to the head.  // src: PDB 1.10.155
LinkNode* std_Tree_buy_Buynode0_CollisionGeometryCache(TreeBuy* self)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    LinkNode** node = (LinkNode**)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30, 0, false);
    if (node == nullptr)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    *node = self->head;
    LinkNode** right = node + 1;
    if (right != nullptr)
        *right = self->head;
    LinkNode** parent = node + 2;
    if (parent != nullptr)
        *parent = self->head;
    return (LinkNode*)node;
}
}   // namespace ns_std_Tree_buy_Buynode0_CollisionGeometryCache

// @f4 0x14025ce00
namespace ns_std_Tree_buy_Buynode0_CollisionGeometryCache_2 {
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

Entry* std_Tree_buy_Buynode0_CollisionGeometryCache_2(const Entry& initialValue)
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
}   // namespace ns_std_Tree_buy_Buynode0_CollisionGeometryCache_2

// @f4 0x14025cea0
namespace ns_std_Tree_Destroy_if_not_nil_Tree_node_pair_char_double_void {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_Destroy_if_not_nil_Tree_node_pair_char_double_void(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_Destroy_if_not_nil_Tree_node_pair_char_double_void

// @f4 0x14025cee0
namespace ns_std_Tree_Destroy_if_not_nil_Tree_node_pair_char_pair_long_double_void {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_Destroy_if_not_nil_Tree_node_pair_char_pair_long_double_void(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_Destroy_if_not_nil_Tree_node_pair_char_pair_long_double_void

// @f4 0x14025cf20
namespace ns_std_Tree_buy_Freenode0_Tree_node_pair_char_double_void {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_Freenode0_Tree_node_pair_char_double_void(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_buy_Freenode0_Tree_node_pair_char_double_void

// @f4 0x14025cf60
namespace ns_std_Tree_buy_Freenode0_Tree_node_pair_char_pair_long_double_void {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_Freenode0_Tree_node_pair_char_pair_long_double_void(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_buy_Freenode0_Tree_node_pair_char_pair_long_double_void

// @f4 0x14025cfa0
namespace ns_std_List_buy_Freenode {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_List_buy_Freenode(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_List_buy_Freenode

// @f4 0x14025d030
namespace ns_std_list_Incsize {
extern unsigned char string_106[];

uint64_t std_list_Incsize(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!((0x7fffffffffffffeULL - value1) >= arg2)) {
        std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(string_106)));
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value1 + arg2;
    return value1 + arg2;
}
}   // namespace ns_std_list_Incsize

// @f4 0x14025d170
namespace ns_std_Tree_Lrotate_Tree_node_pair_char_double_void {
struct Node {
    Node* left;
    Node* parent;
    Node* right;
    uint8_t unk18;
    uint8_t color;
};

struct Tree {
    Node* root;
};

extern "C" void std_Tree_Lrotate_Tree_node_pair_char_double_void(Tree* self, Node* node)
{
    Node* successor = node->right;
    node->right = successor->left;
    Node* child = successor->left;
    if (child->color == 0) {
        child->parent = node;
    }
    successor->parent = node->parent;
    Node* root = self->root;
    if (node == root->parent) {
        root->parent = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    Node* parent = node->parent;
    if (node == parent->left) {
        parent->left = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    parent->right = successor;
    successor->left = node;
    node->parent = successor;
}
}   // namespace ns_std_Tree_Lrotate_Tree_node_pair_char_double_void

// @f4 0x14025d1d0
namespace ns_std_Tree_Lrotate_Tree_node_pair_char_pair_long_double_void {
struct Node {
    Node* left;
    Node* parent;
    Node* right;
    uint8_t unk18;
    uint8_t color;
};

struct Tree {
    Node* root;
};

extern "C" void std_Tree_Lrotate_Tree_node_pair_char_pair_long_double_void(Tree* self, Node* node)
{
    Node* successor = node->right;
    node->right = successor->left;
    Node* child = successor->left;
    if (child->color == 0) {
        child->parent = node;
    }
    successor->parent = node->parent;
    Node* root = self->root;
    if (node == root->parent) {
        root->parent = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    Node* parent = node->parent;
    if (node == parent->left) {
        parent->left = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    parent->right = successor;
    successor->left = node;
    node->parent = successor;
}
}   // namespace ns_std_Tree_Lrotate_Tree_node_pair_char_pair_long_double_void

// @f4 0x14025d230
namespace ns_std_list_Make_iter {
unsigned __int64* std_list_Make_iter(const void* context, unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}
}   // namespace ns_std_list_Make_iter

// @f4 0x14025d240
namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Max {
struct Node
{
    uint8_t unknown000[0x10];
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

Node* std_Tree_val_std_Tree_simple_types_std_pair_char_double_Max(Node* object)
{
    Node* result = object;
    Node* node = object->unknown010;
    if (node->unknown019 == 0)
    {
        do
        {
            result = node;
            node = node->unknown010;
        } while (node->unknown019 == 0);
    }
    return result;
}
}   // namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Max

// @f4 0x14025d270
namespace ns_std_Tree_val_Max_Tree_node_pair_char_pair_long_double_void {
struct Node
{
    uint8_t unknown000[0x10];
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

Node* std_Tree_val_Max_Tree_node_pair_char_pair_long_double_void(Node* object)
{
    Node* result = object;
    Node* node = object->unknown010;
    if (node->unknown019 == 0)
    {
        do
        {
            result = node;
            node = node->unknown010;
        } while (node->unknown019 == 0);
    }
    return result;
}
}   // namespace ns_std_Tree_val_Max_Tree_node_pair_char_pair_long_double_void

// @f4 0x14025d2a0
namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Min {
struct Node
{
    Node* unknown000;
    uint8_t unknown008[0x11];
    uint8_t unknown019;
};

Node* std_Tree_val_std_Tree_simple_types_std_pair_char_double_Min(Node* object)
{
    while (object->unknown000->unknown019 == 0)
        object = object->unknown000;
    return object;
}
}   // namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Min

// @f4 0x14025d2c0
namespace ns_std_Tree_val_Min_Tree_node_pair_char_pair_long_double_void {
// A node of the engine's ordered tree container. The head node is embedded in the
// owning container and doubles as the "end" marker: its isNil byte is set.
struct TreeNode {
    TreeNode* left;    // 0x00
    TreeNode* parent;  // 0x08
    TreeNode* right;   // 0x10
    uint8_t unused;    // 0x18
    bool isNil;        // 0x19
};

struct TreeContainer {
    TreeNode* root;  // 0x00
};

// Returns the leftmost (smallest) element of the tree, or the head node when the
// tree is empty.  src: reasoned name (leftmost lookup of an ordered tree)
TreeNode* std_Tree_val_Min_Tree_node_pair_char_pair_long_double_void(TreeContainer* self) {
    TreeNode* result = (TreeNode*)self;
    TreeNode* node = self->root;
    if (!node->isNil) {
        do {
            result = node;
            node = node->left;
        } while (!node->isNil);
    }
    return result;
}
}   // namespace ns_std_Tree_val_Min_Tree_node_pair_char_pair_long_double_void

// @f4 0x14025d2e0
namespace ns_std_List_unchecked_const_iterator_Mynode {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t std_List_unchecked_const_iterator_Mynode(Owner* p) { return p->value; }
}   // namespace ns_std_List_unchecked_const_iterator_Mynode

// @f4 0x14025d2f0
namespace ns_std_Tree_unchecked_const_iterator_Mynode_CollisionGeometryCache {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t std_Tree_unchecked_const_iterator_Mynode_CollisionGeometryCache(Owner* p) { return p->value; }
}   // namespace ns_std_Tree_unchecked_const_iterator_Mynode_CollisionGeometryCache

// @f4 0x14025d300
namespace ns_std_Tree_unchecked_const_iterator_Mynode_CollisionGeometryCache_2 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t std_Tree_unchecked_const_iterator_Mynode_CollisionGeometryCache_2(Owner* p) { return p->value; }
}   // namespace ns_std_Tree_unchecked_const_iterator_Mynode_CollisionGeometryCache_2

// @f4 0x14025d310
namespace ns_std_List_val_std_List_simple_types_std_pair_double_double_Myval {
char* std_List_val_std_List_simple_types_std_pair_double_double_Myval(char* block)
{
    return block + 16;
}
}   // namespace ns_std_List_val_std_List_simple_types_std_pair_double_double_Myval

// @f4 0x14025d320
namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Myval {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* std_Tree_val_std_Tree_simple_types_std_pair_char_double_Myval(UnkObject* self) {
    return &self->unk20;
}
}   // namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Myval

// @f4 0x14025d330
namespace ns_std_Tree_val_Myval_Tree_node_pair_char_pair_long_double_void {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* std_Tree_val_Myval_Tree_node_pair_char_pair_long_double_void(UnkObject* self) {
    return &self->unk20;
}
}   // namespace ns_std_Tree_val_Myval_Tree_node_pair_char_pair_long_double_void

// @f4 0x14025d340
namespace ns_std_List_val_std_List_simple_types_std_pair_double_double_Nextnode {
// Returns the object itself.
void* std_List_val_std_List_simple_types_std_pair_double_double_Nextnode(void* self) { return self; }
}   // namespace ns_std_List_val_std_List_simple_types_std_pair_double_double_Nextnode

// @f4 0x14025d350
namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Parent {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Tree_val_std_Tree_simple_types_std_pair_char_double_Parent(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Parent

// @f4 0x14025d360
namespace ns_std_Tree_val_Parent_Tree_node_pair_char_pair_long_double_void {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Tree_val_Parent_Tree_node_pair_char_pair_long_double_void(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Tree_val_Parent_Tree_node_pair_char_pair_long_double_void

// @f4 0x14025d370
namespace ns_std_List_val_std_List_simple_types_std_pair_double_double_Prevnode {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_List_val_std_List_simple_types_std_pair_double_double_Prevnode(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_List_val_std_List_simple_types_std_pair_double_double_Prevnode

// @f4 0x14025d380
namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Right {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* std_Tree_val_std_Tree_simple_types_std_pair_char_double_Right(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_std_Tree_val_std_Tree_simple_types_std_pair_char_double_Right

// @f4 0x14025d390
namespace ns_std_Tree_val_Right_Tree_node_pair_char_pair_long_double_void {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* std_Tree_val_Right_Tree_node_pair_char_pair_long_double_void(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_std_Tree_val_Right_Tree_node_pair_char_pair_long_double_void

// @f4 0x14025d3a0
namespace ns_std_Tree_Rmost_CollisionGeometryCache {
struct Target
{
    uint8_t unk00[0x10];
    uint8_t member; // 0x10
};

struct Object
{
    uint8_t* std_Tree_Rmost_CollisionGeometryCache() const;

    Target* target; // 0x00
};

// The address of the target's member at 0x10.
uint8_t* Object::std_Tree_Rmost_CollisionGeometryCache() const
{
    return &target->member;
}
}   // namespace ns_std_Tree_Rmost_CollisionGeometryCache

// @f4 0x14025d3b0
namespace ns_std_Tree_Rmost_CollisionGeometryCache_2 {
struct Target
{
    uint8_t unk00[0x10];
    uint8_t member; // 0x10
};

struct Object
{
    uint8_t* std_Tree_Rmost_CollisionGeometryCache_2() const;

    Target* target; // 0x00
};

// The address of the target's member at 0x10.
uint8_t* Object::std_Tree_Rmost_CollisionGeometryCache_2() const
{
    return &target->member;
}
}   // namespace ns_std_Tree_Rmost_CollisionGeometryCache_2

// @f4 0x14025d3c0
namespace ns_std_Tree_Root_CollisionGeometryCache {
struct Target
{
    uint8_t unk00[0x8];
    uint8_t member; // 0x08
};

struct Object
{
    uint8_t* std_Tree_Root_CollisionGeometryCache() const;

    Target* target; // 0x00
};

// The address of the target's member at 0x8.
uint8_t* Object::std_Tree_Root_CollisionGeometryCache() const
{
    return &target->member;
}
}   // namespace ns_std_Tree_Root_CollisionGeometryCache

// @f4 0x14025d3d0
namespace ns_std_Tree_Root_CollisionGeometryCache_2 {
struct Target
{
    uint8_t unk00[0x8];
    uint8_t member; // 0x08
};

struct Object
{
    uint8_t* std_Tree_Root_CollisionGeometryCache_2() const;

    Target* target; // 0x00
};

// The address of the target's member at 0x8.
uint8_t* Object::std_Tree_Root_CollisionGeometryCache_2() const
{
    return &target->member;
}
}   // namespace ns_std_Tree_Root_CollisionGeometryCache_2

// @f4 0x14025d3e0
namespace ns_std_Tree_Rrotate_Tree_node_pair_char_double_void {
struct Node
{
    Node* unknown000;
    Node* unknown008;
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

struct List
{
    Node* unknown000;
};

void std_Tree_Rrotate_Tree_node_pair_char_double_void(List* list, Node* entry)
{
    Node* node = entry->unknown000;
    entry->unknown000 = node->unknown010;
    if (node->unknown010->unknown019 == 0)
        node->unknown010->unknown008 = entry;
    node->unknown008 = entry->unknown008;
    Node* head = list->unknown000;
    if (entry == head->unknown008)
    {
        head->unknown008 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    if (entry == entry->unknown008->unknown010)
    {
        entry->unknown008->unknown010 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    entry->unknown008->unknown000 = node;
    node->unknown010 = entry;
    entry->unknown008 = node;
}
}   // namespace ns_std_Tree_Rrotate_Tree_node_pair_char_double_void

// @f4 0x14025d440
namespace ns_std_Tree_Rrotate_Tree_node_pair_char_pair_long_double_void {
struct Node
{
    Node* unknown000;
    Node* unknown008;
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

struct List
{
    Node* unknown000;
};

void std_Tree_Rrotate_Tree_node_pair_char_pair_long_double_void(List* list, Node* entry)
{
    Node* node = entry->unknown000;
    entry->unknown000 = node->unknown010;
    if (node->unknown010->unknown019 == 0)
        node->unknown010->unknown008 = entry;
    node->unknown008 = entry->unknown008;
    Node* head = list->unknown000;
    if (entry == head->unknown008)
    {
        head->unknown008 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    if (entry == entry->unknown008->unknown010)
    {
        entry->unknown008->unknown010 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    entry->unknown008->unknown000 = node;
    node->unknown010 = entry;
    entry->unknown008 = node;
}
}   // namespace ns_std_Tree_Rrotate_Tree_node_pair_char_pair_long_double_void

// @f4 0x14025d4a0
namespace ns_std_list_Unchecked_end {
void* std_list_Unchecked_end(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_list_Unchecked_end

// @f4 0x14025d4b0
namespace ns_hkArrayBase_clearAndDeallocate_CollisionGeometryCache {
typedef unsigned short Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, unsigned);
};
struct Array
{
    Element* data;
    int count;
    unsigned capacity;
    void hkArrayBase_clearAndDeallocate_CollisionGeometryCache(Allocator* allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_CollisionGeometryCache(Allocator* allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator->ReturnMemory(data, (capacity & 0x3fffffff) * 2);
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_CollisionGeometryCache

// @f4 0x14025d510
namespace ns_hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_reserve {
extern "C" void hkArrayUtil_reserve(void* self, void* param_rdx, void* param_r8, uint32_t param_r9, uint32_t param_stack);

struct hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_reserve_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_reserve_Struct* hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_reserve(hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_reserve_Struct* self, hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_reserve_Struct* out, void* param_r8, uint32_t param_r9)
{
    uint32_t capacity = self->unk0c & 0x3fffffff;
    if ((int32_t)capacity < (int32_t)param_r9)
    {
        uint32_t doubled = capacity + capacity;
        if ((int32_t)param_r9 < (int32_t)doubled)
        {
            param_r9 = doubled;
        }
        hkArrayUtil_reserve(out, param_r8, self, param_r9, 2);
        return out;
    }
    *(uint32_t*)out = 0;
    return out;
}
}   // namespace ns_hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_reserve

// @f4 0x14025d560
namespace ns_std_Wrap_alloc_allocate_CollisionGeometryCache {
// std_Wrap_alloc_allocate_CollisionGeometryCache: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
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
    Item* std_Wrap_alloc_allocate_CollisionGeometryCache(size_t a_count);
};

Item* Allocator::std_Wrap_alloc_allocate_CollisionGeometryCache(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Wrap_alloc_allocate_CollisionGeometryCache

// @f4 0x14025d5d0
namespace ns_std_Wrap_alloc_allocate_CollisionGeometryCache_2 {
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

void* std_Wrap_alloc_allocate_CollisionGeometryCache_2(void* owner, size_t count) {
    (void)owner;
    void* block = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / 48) {
            if (MemoryManager_Instance_uiinitFence.owningThread != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            block = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * 48, 0, 0);
        }
        if (block == nullptr) {
            std::_Xbad_alloc();
        }
    }
    return block;
}
}   // namespace ns_std_Wrap_alloc_allocate_CollisionGeometryCache_2

// @f4 0x14025d640
namespace ns_std_Wrap_alloc_allocate_CollisionGeometryCache_3 {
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

void* std_Wrap_alloc_allocate_CollisionGeometryCache_3(RecordAllocator* allocator, size_t count)
{
    void* records = 0;
    if (count)
    {
        if (count > static_cast<size_t>(-1) / recordSize || !(records = AllocateRecords(count)))
            std::_Xbad_alloc();
    }
    return records;
}
}   // namespace ns_std_Wrap_alloc_allocate_CollisionGeometryCache_3

// @f4 0x14025d6b0
namespace ns_std_allocator_std_List_node_std_pair_double_double_void_allocate {
// std_allocator_std_List_node_std_pair_double_double_void_allocate: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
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

Item* Allocator::std_allocator_std_List_node_std_pair_double_double_void_allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_std_List_node_std_pair_double_double_void_allocate

// @f4 0x14025d720
namespace ns_std_allocator_std_Tree_node_std_pair_char_double_void_allocate {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Allocates storage for the given number of 48-byte elements; throws std::bad_alloc when too large or out of memory.
void* std_allocator_std_Tree_node_std_pair_char_double_void_allocate(void* unused, size_t count)
{
    void* result = 0;
    if (count) {
        if (count <= 0x555555555555555) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            result = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * 48, 0, 0);
        }
        if (!result) {
            std::_Xbad_alloc();
        }
    }
    return result;
}
}   // namespace ns_std_allocator_std_Tree_node_std_pair_char_double_void_allocate

// @f4 0x14025d790
namespace ns_std_allocator_allocate_CollisionGeometryCache {
// std_allocator_allocate_CollisionGeometryCache: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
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

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_CollisionGeometryCache(size_t a_count);
};

Item* Allocator::std_allocator_allocate_CollisionGeometryCache(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_CollisionGeometryCache

// @f4 0x14025d870
namespace ns_hkArray_clearAndDeallocate_CollisionGeometryCache {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void hkArray_clearAndDeallocate_CollisionGeometryCache(hkArrayBase* array)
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
}   // namespace ns_hkArray_clearAndDeallocate_CollisionGeometryCache

// @f4 0x14025d8d0
namespace ns_std_Wrap_alloc_deallocate_List_node_pair_double_double_void_u_int64 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_List_node_pair_double_double_void_u_int64(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Wrap_alloc_deallocate_List_node_pair_double_double_void_u_int64

// @f4 0x14025d910
namespace ns_std_Wrap_alloc_deallocate_Tree_node_pair_char_double_void_u_int64 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_Tree_node_pair_char_double_void_u_int64(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Wrap_alloc_deallocate_Tree_node_pair_char_double_void_u_int64

// @f4 0x14025d950
namespace ns_std_Wrap_alloc_deallocate_Tree_node_pair_char_pair_long_double_void_u_int64 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_Tree_node_pair_char_pair_long_double_void_u_int64(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Wrap_alloc_deallocate_Tree_node_pair_char_pair_long_double_void_u_int64

// @f4 0x14025d990
namespace ns_std_allocator_std_List_node_std_pair_double_double_void_deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_std_List_node_std_pair_double_double_void_deallocate(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_std_List_node_std_pair_double_double_void_deallocate

// @f4 0x14025d9d0
namespace ns_std_allocator_std_Tree_node_std_pair_char_double_void_deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_std_Tree_node_std_pair_char_double_void_deallocate(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_std_Tree_node_std_pair_char_double_void_deallocate

// @f4 0x14025da10
namespace ns_std_allocator_deallocate_Tree_node_pair_char_pair_long_double_void_u_int64 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Tree_node_pair_char_pair_long_double_void_u_int64(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_Tree_node_pair_char_pair_long_double_void_u_int64

// @f4 0x14025dad0
namespace ns_std_list_erase {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListIterator
{
    ListNode* node;

    ListIterator(ListNode* where) : node(where) {}
    ListIterator& operator++()
    {
        node = node->next;
        return *this;
    }
    ListIterator operator++(int)
    {
        ListIterator previous = *this;
        ++*this;
        return previous;
    }
};

struct NodeList
{
    ListNode* head;
    size_t size;

    ListIterator std_list_erase(ListIterator where);
};

// Unlinks and frees the node at where, returning the node after it.
ListIterator NodeList::std_list_erase(ListIterator where)
{
    ListNode* node = (where++).node;
    if (node != head)
    {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(node, false);
        --size;
    }
    return where;
}
}   // namespace ns_std_list_erase

// @f4 0x14025db80
namespace ns_hknpCompoundShape_getAllInstanceIds {
struct Element
{
    char pad00[0x60];
    uint8_t flag;               // 0x60
    char pad61[0x80 - 0x61];
};

struct Int16Array
{
    int16_t* data;              // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c
};

struct Owner
{
    char pad00[0x60];
    Element* elements;    // 0x60
    int count;                      // 0x68

    void hknpCompoundShape_getAllInstanceIds(Int16Array* out);
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(void* result, void* info, Int16Array* self, int newCapacity, int mode);

void Owner::hknpCompoundShape_getAllInstanceIds(Int16Array* out)
{
    int n = count;
    int capacity = out->capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        int grown = capacity * 2;
        int wanted = n;
        if (n < grown)
            wanted = grown;
        char result[8];
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, out, wanted, 2);
    }
    for (int i = 0; i < n; ++i)
    {
        if (elements[(int16_t)i].flag == 0)
            out->data[out->size++] = (int16_t)i;
    }
}
}   // namespace ns_hknpCompoundShape_getAllInstanceIds

// @f4 0x14025ddb0
namespace ns_std_list_pop_back {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Node {
    Node* next;
    Node* prev;
};

struct List {
    Node* head;
    uint64_t count;
};

extern "C" void std_list_pop_back(List* self)
{
    Node* sentinel = self->head;
    Node* node = sentinel->prev;
    if (node != sentinel) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        --self->count;
    }
}
}   // namespace ns_std_list_pop_back

// @f4 0x14025de40
namespace ns_std_list_push_back {
// A list element: two pointer-sized values copied as a unit into each new node.
struct ListValue {
    void* first;
    void* second;
};

// One node of a doubly linked list. The links come first; the element follows at offset 0x10.
struct ListNode {
    ListNode* next;
    ListNode* prev;
    ListValue value;
};

// The list object: head sentinel and element count.
struct ListHead {
    ListNode* head;
    uint64_t size;
};

// Allocates and links a bare node; the element itself is filled in by the caller.
ListNode* std_List_alloc_Buynode0(void* owner, ListNode* next, ListNode* prev);

// src: reasoned name - the body is an inlined push_back of a std::list whose nodes hold a two-word element.
void ListPushBack(ListHead* self, const ListValue* value)
{
    ListNode* head = self->head;
    ListNode* prev = head->prev;
    ListNode* node = std_List_alloc_Buynode0(self, head, prev);

    ListValue* slot = &node->value;
    if (slot) {
        slot->first = value->first;
        slot->second = value->second;
    }

    const uint64_t maxSize = 0x07FFFFFFFFFFFFFFULL;
    uint64_t count = self->size;
    if (maxSize - count - 1 < 1)
        std::_Xlength_error("list<T> too long");
    self->size = count + 1;

    head->prev = node;
    node->prev->next = node;
}
}   // namespace ns_std_list_push_back

// @f4 0x14025ded0
namespace ns_hkArray_reserve_CollisionGeometryCache {
struct Container {
    char pad00[0xc];
    uint32_t capacityAndFlags;   // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(uint32_t* result, void* info, Container* self, int newCapacity, int mode);

uint32_t* hkArray_reserve_CollisionGeometryCache(Container* self, uint32_t* result, int wanted)
{
    int capacity = self->capacityAndFlags & 0x3fffffff;
    if (capacity < wanted)
    {
        int grown = capacity * 2;
        if (wanted < grown)
            wanted = grown;
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, self, wanted, 2);
        return result;
    }
    *result = 0;
    return result;
}
}   // namespace ns_hkArray_reserve_CollisionGeometryCache

// @f4 0x1429bd2d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache

// @f4 0x1429bd2e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache_2

// @f4 0x1429bd2f0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CollisionGeometryCache {
extern unsigned char EmptyIdentifierSC_CollisionGeometryCache[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CollisionGeometryCache()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CollisionGeometryCache, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CollisionGeometryCache

// @f4 0x1429bd300
namespace ns_init_bhkConvert_fBS2HkScaleSC_CollisionGeometryCache {
extern float fHk2BSScaleSC_CollisionGeometryCache;
extern float fBS2HkScaleSC_CollisionGeometryCache;

float init_bhkConvert_fBS2HkScaleSC_CollisionGeometryCache()
{
    fBS2HkScaleSC_CollisionGeometryCache = 1.0f / fHk2BSScaleSC_CollisionGeometryCache;
    return 1.0f / fHk2BSScaleSC_CollisionGeometryCache;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CollisionGeometryCache

// @f4 0x1429bd320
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

// @f4 0x1429bd350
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
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache

// @f4 0x142b60bc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CollisionGeometryCache_2
