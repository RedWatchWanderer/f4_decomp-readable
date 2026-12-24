// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <stdlib.h>
#include "MemoryManager.h"

// @f4 0x140d4bab0
namespace ns_BSTObjectArena_Clear_Main_2 {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_Main_2(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_Main_2

// @f4 0x140d4bc00
namespace ns_SettingCollectionMap_Setting_Clear {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x120];
    uint8_t m120;
};

struct Object2
{
    uint32_t m0;
    uint8_t pad4[0x4];
    Object3* m8;
    void* m10;
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40;
    uint8_t pad48[0x20];
    uint32_t m68;
};

void BSTBTreePolicy_ClearNode_BGSProcedureRange(Object2*, void*, void*, int);
void BSFixedString_dtor(Object3*);

void SettingCollectionMap_Setting_Clear(Object* apArg1)
{
    void* allocatorUD;
    Object2* tree = (Object2*)((uint8_t*)apArg1 + 0x120);
    Object3* root = tree->m8;
    if (root != 0)
    {
        uint32_t count = root->m68;
        if (count != 0)
        {
            void** child = (void**)((uint8_t*)root + 0x40);
            Object3* key = root;
            do
            {
                BSTBTreePolicy_ClearNode_BGSProcedureRange(tree, child, &allocatorUD, 0);
                BSFixedString_dtor(key);
                key = (Object3*)((uint8_t*)key + 0x10);
                child = (void**)((uint8_t*)child + 8);
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_BGSProcedureRange(tree, child, &allocatorUD, 0);
        }
        root->m40 = tree->m10;
        root->m68 = 0;
        tree->m10 = root;
        (&tree->m8)[0] = 0;
        tree->m0 = 0;
    }
    else
    {
        (&tree->m8)[0] = 0;
        tree->m0 = 0;
    }
}
}   // namespace ns_SettingCollectionMap_Setting_Clear

// @f4 0x140d4bcd0
namespace ns_BSTObjectArena_ClearFront_Main {
// BSTObjectArena_ClearFront_Main: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_Main(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_Main(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_Main

// @f4 0x140d4bd60
namespace ns_BSTObjectArena_ClearFront_Main_2 {
struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem(ChunkQueue* q, bool freePages)
{
    q->curItem += 1;
    Page* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(cur) + 0x80)) {
        Page* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_Main_2

// @f4 0x140d4be80
namespace ns_FileFinder_Close {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* FileFinder_pFinder;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void FileFinder_dtor(void*);

void FileFinder_Close()
{
    void* value = FileFinder_pFinder;
    if (value != 0) {
        FileFinder_dtor(value);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    }
}
}   // namespace ns_FileFinder_Close

// @f4 0x140d4bfb0
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create {
// src: PC_PDB_2019 0x140d4bfb0
// BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Create: builds the range-formations singleton in its
// static buffer (a lock and two empty handle-keyed maps) and records it as the instance.

class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();

    volatile int iWriterThread;
    volatile int iLockCount;
};

template <class K, class V>
class BSTHashMap
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    explicit BSTHashMap(const uint32_t* apSentinel) : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(apSentinel), pEntries(0) {}

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t pad20;
    Entry* pEntries;

};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    static T* Create();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM
{
    static T* pSingleton;
};

extern const uint32_t BSTScatterTableKernel_deadbeef_235;  // deadbeef sentinel
extern const uint32_t BSTScatterTableKernel_deadbeef_236;  // deadbeef sentinel

struct RangeFollowerInfo;
struct RangeLeaderInfo;

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    uint32_t pad00;
    BSReadWriteLock MapsLock;
    BSTHashMap<uint32_t, RangeFollowerInfo*> FollowerInfoMap;
    BSTHashMap<uint32_t, RangeLeaderInfo*> LeaderInfoMap;

    BGSRangeFormationsSingleton() : FollowerInfoMap(&BSTScatterTableKernel_deadbeef_235), LeaderInfoMap(&BSTScatterTableKernel_deadbeef_236) {}
};

extern char BSTSingletonSDMOpStaticBuffer_cBuffer_169[sizeof(BGSRangeFormationsSingleton)];  // cBuffer
extern BGSRangeFormationsSingleton* BSTSingletonSDMBase_pinstanceS_5;  // pinstanceS

template <>
BGSRangeFormationsSingleton* BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Create()
{
    BGSRangeFormationsSingleton* pSingleton = (BGSRangeFormationsSingleton*)BSTSingletonSDMOpStaticBuffer_cBuffer_169;
    BSTSingletonSDMBase_pinstanceS_5 = pSingleton;
    new (pSingleton) BGSRangeFormationsSingleton;
    return pSingleton;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create

// @f4 0x140d4c030
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_Create {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main[];
extern unsigned char cBuffer_24_Main[];
extern void* BSTSingletonSDMBase_pinstanceS_93;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_Create()
{
    BSTSingletonSDMBase_pinstanceS_93 = BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
    BSTArrayHeapAllocator_ctor(cBuffer_8_Main);
    BSTArrayBase_ctor(cBuffer_24_Main);
    return BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_Create

// @f4 0x140d4c240
namespace ns_BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create {
extern unsigned char BSTSingletonSDMOpStaticBuffer_Explosion_Manager_QBuffer_cBuffer[];
union LockStorage {
    volatile uint64_t whole;
    volatile uint32_t parts[2];
};
extern LockStorage cBuffer_4_Main;
extern volatile uint32_t cBuffer_8_Main_2;
extern unsigned char cBuffer_16_Main[];
extern unsigned char cBuffer_32_Main[];
extern unsigned char cBuffer_40_Main[];
extern unsigned char cBuffer_56_Main[];
extern volatile void* BSTSingletonSDMBase_pinstanceS_262;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create(void)
{
    uint8_t* buffer = (uint8_t*)BSTSingletonSDMOpStaticBuffer_Explosion_Manager_QBuffer_cBuffer;
    cBuffer_4_Main.parts[0] = 0;
    BSTSingletonSDMBase_pinstanceS_262 = buffer;
    cBuffer_8_Main_2 = 0;
    (void)cBuffer_4_Main.whole;
    BSTArrayHeapAllocator_ctor((void*)cBuffer_16_Main);
    BSTArrayBase_ctor((void*)cBuffer_32_Main);
    BSTArrayHeapAllocator_ctor((void*)cBuffer_40_Main);
    BSTArrayBase_ctor((void*)cBuffer_56_Main);
    return buffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create

// @f4 0x140d4c2b0
namespace ns_BSTSingletonSDMOpStaticBuffer_Hazard_Manager_Create {
extern unsigned char BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main_3[];
extern unsigned char cBuffer_24_Main_2[];
extern void* BSTSingletonSDMBase_pinstanceS_264;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_Hazard_Manager_Create()
{
    BSTSingletonSDMBase_pinstanceS_264 = BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
    BSTArrayHeapAllocator_ctor(cBuffer_8_Main_3);
    BSTArrayBase_ctor(cBuffer_24_Main_2);
    return BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Hazard_Manager_Create

// @f4 0x140d4c400
namespace ns_BSTSingletonSDMOpStaticBuffer_SubtitleManager_Create {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int cBuffer_32_Main_2;
extern unsigned char BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main_4[];
extern unsigned char cBuffer_24_Main_3[];
extern unsigned char cBuffer_40_Main_2[];
extern void* BSTSingletonSDMBase_pinstanceS_38;
void BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_SubtitleManager_Create()
{
    BSTSingletonSDMBase_pinstanceS_38 = BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
    BSTArrayHeapAllocator_ctor(cBuffer_8_Main_4);
    BSTArrayBase_ctor(cBuffer_24_Main_3);
    cBuffer_32_Main_2 = BSUntypedPointerHandle_21_5_hNull;
    BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(cBuffer_40_Main_2);
    return BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_SubtitleManager_Create

// @f4 0x140d4c490
namespace ns_BGSTerrainManager_DeallocateStaticNodes {
// A reference-counted engine object: the vtable, then the shared count.
// src: reasoned name (??_7NiRefObject@@6B@: deleting destructor, DeleteThis)
struct NiRefObject {
    virtual void Unknown0();
    virtual void Release();
    long refCount;  // 0x08
};

// The module singletons cleared at shutdown.  src: reasoned name
extern "C" NiRefObject* BGSTerrainManager_spTreeNode;
extern "C" NiRefObject* BGSTerrainManager_spLODLandRoot;
extern "C" NiRefObject* BGSTerrainManager_spLODObjectRoot;
extern "C" NiRefObject* BGSTerrainManager_spWaterNode;

// Drops the global's reference and clears the slot.  src: reasoned name
static inline void ReleaseSlot(NiRefObject*& slot)
{
    NiRefObject* object = slot;
    if (object != NULL) {
        slot = NULL;
        long count = _InterlockedDecrement(&object->refCount);
        if (count == 0)
            object->Release();
    }
}

void BGSTerrainManager_DeallocateStaticNodes()
{
    ReleaseSlot(BGSTerrainManager_spTreeNode);
    ReleaseSlot(BGSTerrainManager_spLODLandRoot);
    ReleaseSlot(BGSTerrainManager_spLODObjectRoot);
    ReleaseSlot(BGSTerrainManager_spWaterNode);
}
}   // namespace ns_BGSTerrainManager_DeallocateStaticNodes

// @f4 0x140d4c530
namespace ns_Sky_DeleteInstance {
// Reference: saved FNV singleton material teardown. Target singleton independently bound; concrete type unknown.
struct Child {virtual ~Child();};extern Child* Sky_pInstance;
void Sky_DeleteInstance(){delete Sky_pInstance;Sky_pInstance=0;}
}   // namespace ns_Sky_DeleteInstance

// @f4 0x140d4c570
namespace ns_BSTSingletonSDMOpStaticBuffer_ActorEquipManager_Destroy {
extern "C" void BSTEventSource_ActorEquipManagerEvent_Event_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_71;
}

extern "C" void BSTSingletonSDMOpStaticBuffer_ActorEquipManager_Destroy(void* self)
{

    BSTEventSource_ActorEquipManagerEvent_Event_dtor((uint8_t*)self + 8);
    BSTSingletonSDMBase_pinstanceS_71 = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_ActorEquipManager_Destroy

// @f4 0x140d4c630
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Destroy {
void BSTScatterTableBase_dtor_Main(char*);
void BSTScatterTableBase_dtor_Main_2(char*);
extern char* BSTSingletonSDMBase_pinstanceS_5;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Destroy(char* arg0)
{
    BSTScatterTableBase_dtor_Main_2((arg0 + 0x48));
    BSTScatterTableBase_dtor_Main((arg0 + 0x18));
    BSTSingletonSDMBase_pinstanceS_5 = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Destroy

// @f4 0x140d4c660
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_Destroy {
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_93;

struct SubObj {
    BSTArrayHeapAllocator alloc;     // 0x00
    uint32_t lock;                   // 0x10
};

struct AllocatorPool {
    char pad0[8];                    // 0x00
    SubObj sub;                      // 0x08
};

void BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_Destroy(AllocatorPool* pool) {
    SubObj* s = &pool->sub;
    if (s->alloc.data != nullptr) {
        s->alloc.Deallocate();
        s->lock = 0;
    }
    BSTArrayBase_dtor(&s->lock);
    BSTArrayHeapAllocator_dtor(&s->alloc);
    BSTSingletonSDMBase_pinstanceS_93 = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_Destroy

// @f4 0x140d4c870
namespace ns_BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_Destroy {
extern "C" void BSTEventSource_LooksMenuEvent_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_255;
}

extern "C" void BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_Destroy(void* self)
{

    BSTEventSource_LooksMenuEvent_dtor((uint8_t*)self + 8);
    BSTSingletonSDMBase_pinstanceS_255 = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_Destroy

// @f4 0x140d4c8b0
namespace ns_BSTSingletonSDMOpStaticBuffer_Hazard_Manager_Destroy {
// Resets the array's size field.  src: reasoned name
void BSTArrayBase_dtor(uint32_t* size);

// Destroys the array allocator.  src: reasoned name
void BSTArrayHeapAllocator_dtor(void* array);

// Global array pointer cleared when the array is released.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_264;

// Heap array of pointers.  src: reasoned name
struct PointerArray {
    BSTArrayHeapAllocator allocator;   // +0
    uint32_t size;                     // +0x10
    uint32_t pad014;
};

// Object holding the array at +8.  src: reasoned name
struct ArrayOwner {
    char pad000[8];
    PointerArray array;     // +8
};

// Releases the object's array and clears the global.  src: reasoned name
void BSTSingletonSDMOpStaticBuffer_Hazard_Manager_Destroy(ArrayOwner* self)
{
    PointerArray* array = &self->array;
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(&array->size);
    BSTArrayHeapAllocator_dtor(array);
    BSTSingletonSDMBase_pinstanceS_264 = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Hazard_Manager_Destroy

// @f4 0x140d4c900
namespace ns_BSTSingletonSDMOpStaticBuffer_NonActorMagicCaster_Manager_Destroy {
// BSTSingletonSDMOpStaticBuffer_NonActorMagicCaster_Manager_Destroy: tears down the given object, the one BSTSingletonSDMBase_pinstanceS_261 points to: destroys it in place (its array's block
// goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* BSTSingletonSDMBase_pinstanceS_261;

void BSTSingletonSDMOpStaticBuffer_NonActorMagicCaster_Manager_Destroy(ItemRegistry* registry)
{
    registry->~ItemRegistry();
    BSTSingletonSDMBase_pinstanceS_261 = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_NonActorMagicCaster_Manager_Destroy

// @f4 0x140d4ca50
namespace ns_BSTSingletonSDMOpStaticBuffer_SubtitleManager_Destroy {
struct SubtitleEntry;

struct SubtitleArray
{
    SubtitleEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

struct SubtitleDisplayEventSource
{
    const void* dispatch;
};

struct SubtitleManager
{
    const void* dispatch;
    SubtitleArray subtitles;
    void* displayContext;
    SubtitleDisplayEventSource displayEvents;
};

extern SubtitleManager* BSTSingletonSDMBase_pinstanceS_38;
void BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(SubtitleDisplayEventSource* events);
void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(SubtitleArray* subtitles);

void BSTSingletonSDMOpStaticBuffer_SubtitleManager_Destroy(SubtitleManager* manager)
{
    BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(&manager->displayEvents);
    BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(&manager->subtitles);
    BSTSingletonSDMBase_pinstanceS_38 = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_SubtitleManager_Destroy

// @f4 0x140d4cb00
namespace ns_BSTList_DestroyList_Main {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_DestroyList_Main(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace ns_BSTList_DestroyList_Main

// @f4 0x140d4cbb0
namespace ns_BSTArray_DestructItems_Main {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);

class BSFixedString {
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
private:
    const char* data;
};

class MovementControllerActiveSetDescription {
public:
    struct Description {
        BSFixedString firstName;
        BSFixedString secondName;
        unsigned char remainingData[16];
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140d4cbb0
void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256> >::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    typedef MovementControllerActiveSetDescription::Description Item;
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    Item* first = static_cast<Item*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace ns_BSTArray_DestructItems_Main

// @f4 0x140d4cc10
namespace ns_BSTArray_DestructItems_Main_2 {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);

class BSFixedString {
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
private:
    const char* data;
};

class MovementControllerActiveSetDescription {
public:
    struct Description {
        BSFixedString firstName;
        BSFixedString secondName;
        unsigned char remainingData[16];
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140d4cc10
void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024> >::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    typedef MovementControllerActiveSetDescription::Description Item;
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    Item* first = static_cast<Item*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace ns_BSTArray_DestructItems_Main_2

// @f4 0x140d4cc70
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_DestructItems {
void BSFixedStringCS_dtor(void* str); // destroys a fixed string

// src: reasoned (a 32-byte entry named at 0x08)
struct Entry
{
    uint64_t key;     // 0x00
    uint8_t  name[8]; // 0x08
    uint64_t unk10[2];
};

// src: reasoned
struct EntryArray
{
    void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_DestructItems(uint32_t start, uint32_t count);

    Entry* data; // 0x00
};

// Destroys the names of count entries from the start index.
void EntryArray::BSTArray_SubtitleInfo_BSTArrayHeapAllocator_DestructItems(uint32_t start, uint32_t count)
{
    Entry* entry = &data[start];
    for (uint32_t i = 0; i < count; ++i, ++entry)
    {
        BSFixedStringCS_dtor(entry->name);
    }
}
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_DestructItems

// @f4 0x140d4cce0
namespace ns_BSTArray_DestructItems_Main_3 {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);

class BSInputEnableLayer {
public:
    unsigned DecRef();

    static void operator delete(void* ptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy>
class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && previous->DecRef() == 0)
            delete previous;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template <class T, class Allocator>
// src: PC_PDB_2019 0x140d4cce0
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~T();
}

template void BSTArray<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>,
                       BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace ns_BSTArray_DestructItems_Main_3

// @f4 0x140d4cd60
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_DestructItems {
class BSFixedString {
public:
    ~BSFixedString();

    void* handle;
};

void BSFixedString_dtor(BSFixedString* item);

class BSFixedStringArray {
public:
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_DestructItems(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_DestructItems(uint32_t first, uint32_t count)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = first;
    BSFixedString* item = &base[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            BSFixedString_dtor(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_DestructItems

// @f4 0x140d4cdb0
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_DestructItems {
class BSFixedString {
public:
    ~BSFixedString();

    void* handle;
};

void BSFixedString_dtor(BSFixedString* item);

class BSFixedStringArray {
public:
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_DestructItems(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_DestructItems(uint32_t first, uint32_t count)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = first;
    BSFixedString* item = &base[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            BSFixedString_dtor(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_DestructItems

// @f4 0x140d4ce00
namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_DestructItems {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);

class BSFixedString {
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
private:
    const char* data;
};

class HelpMessageManager {
public:
    class Data {
        unsigned char prefix[8];
        BSFixedString firstString;
        BSFixedString secondString;
        BSFixedString thirdString;
        unsigned char suffix[32];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140d4ce00
void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    typedef HelpMessageManager::Data Item;
    Item* first = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_DestructItems

// @f4 0x140d4ce70
namespace ns_BSAudioCallbacks_DoNothingPostProcessFunc {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSAudioCallbacks_DoNothingPostProcessFunc()
{
}
}   // namespace ns_BSAudioCallbacks_DoNothingPostProcessFunc

// @f4 0x140d4ce80
namespace ns_BSTCommonMessageQueue_BSPackedTask_DoTryPop {
struct BSPackedTask;

template <class T> class BSTCommonMessageQueue;

// src: RTTI (slot 6 of BSTCommonMessageQueue<BSPackedTask>'s vtable); the function's name is not known. It returns false.
bool BSTCommonMessageQueue_BSPackedTask_DoTryPop(BSTCommonMessageQueue<BSPackedTask>* object)
{
    return false;
}
}   // namespace ns_BSTCommonMessageQueue_BSPackedTask_DoTryPop

// @f4 0x140d4ce90
namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_DoTryPop {
class ScrapHeap
{
public:
    void Deallocate(void* memory);
};

struct BSPackedTask
{
    uint64_t data[16];
};

struct BSPackedTaskNode
{
    BSPackedTaskNode* next;  // 00
    BSPackedTask value;      // 08
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& message);
    virtual bool TryPush(const T& message);
    virtual bool Pop(T& message);
    virtual bool TryPop(T& message);
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    BSSpinLock lock;  // 08
};

template <class T>
class BSTCommonScrapHeapMessageQueue : public BSTCommonMessageQueue<T>
{
public:
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    ScrapHeap* scrapHeap;     // 10
    BSPackedTaskNode* head;   // 18
};

// Takes the first queued task, if any, and returns its node to the scrap heap.
// src: RTTI (vtable slot 6 of BSTCommonScrapHeapMessageQueue<BSPackedTask>); DoTryPop is a reasoned name, the
// non-locking pop that TryPop forwards to.
template <>
bool BSTCommonScrapHeapMessageQueue<BSPackedTask>::DoTryPop(BSPackedTask& message)
{
    BSPackedTaskNode* node = head;
    if (node) {
        message = node->value;
        head = node->next;
        scrapHeap->Deallocate(node);
        return true;
    }
    return false;
}
}   // namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_DoTryPop

// @f4 0x140d4cf50
namespace ns_BSTCommonMessageQueue_BSPackedTask_DoTryPush {
struct BSPackedTask;

template <class T> class BSTCommonMessageQueue;

// src: RTTI (slot 5 of BSTCommonMessageQueue<BSPackedTask>'s vtable); the function's name is not known. It returns false.
bool BSTCommonMessageQueue_BSPackedTask_DoTryPush(BSTCommonMessageQueue<BSPackedTask>* object)
{
    return false;
}
}   // namespace ns_BSTCommonMessageQueue_BSPackedTask_DoTryPush

// @f4 0x140d4cf60
namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_DoTryPush {
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* self, uint32_t size, uint32_t align);
extern "C" void* memset_2(void* dst, int val, size_t size);

struct Cls {
    uint8_t unk00[0x10];
    void* unk10;
    void* unk18;
    void* unk20;
};

struct Node {
    Node* next;
    uint8_t data[0x80];
};

extern "C" bool BSTCommonScrapHeapMessageQueue_BSPackedTask_DoTryPush(Cls* self, const void* src)
{
    Node* node = static_cast<Node*>(ScrapHeap_Allocate_u_int64_u_int64(self->unk10, 0x88, 8));
    if (node != nullptr) {
        node->next = nullptr;
        memset_2(node->data, 0, 0x80);
    }
    memcpy(node->data, src, 0x80);
    if (self->unk18 == nullptr) {
        self->unk20 = &self->unk18;
    }
    void** tail = static_cast<void**>(self->unk20);
    *tail = node;
    node->next = nullptr;
    self->unk20 = node;
    return true;
}
}   // namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_DoTryPush

// @f4 0x140d4d110
namespace ns_BSParticleSystemManager_FreeMasterParticleSystemManager {
class RefCounted
{
public:
    virtual void Unk00();
    virtual void DeleteThis();          // 0x08

    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            DeleteThis();
    }

    uint32_t refCount;                  // 0x08
};

extern RefCounted* BSParticleSystemManager_spInstance;

void NiAVObject_AttachParent(RefCounted* object, void* arg);

void BSParticleSystemManager_FreeMasterParticleSystemManager()
{
    NiAVObject_AttachParent(BSParticleSystemManager_spInstance, 0);
    RefCounted* old = BSParticleSystemManager_spInstance;
    if (old)
    {
        BSParticleSystemManager_spInstance = 0;
        old->DecRef();
    }
}
}   // namespace ns_BSParticleSystemManager_FreeMasterParticleSystemManager

// @f4 0x140d4d170
namespace ns_MainCullingCamera_GetCamera {
extern "C" void* Main_spWorldRoot;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* MainCullingCamera_GetCamera() { return ((Obj*)Main_spWorldRoot)->m_v; }
}   // namespace ns_MainCullingCamera_GetCamera

// @f4 0x140d4d180
namespace ns_ScreenSplatter_GetCamera {
extern void* ScreenSplatter_spCamera;

void* ScreenSplatter_GetCamera()
{
    return ScreenSplatter_spCamera;
}
}   // namespace ns_ScreenSplatter_GetCamera

// @f4 0x140d4d190
namespace ns_BSPathingRequest_GetCenter {
struct Obj { char m_pad[1]; };
Obj* BSPathingRequest_GetCenter(Obj* self) { return (Obj*)((char*)self + 0xa0); }
}   // namespace ns_BSPathingRequest_GetCenter

// @f4 0x140d4d1a0
namespace ns_Sun_GetCloudSunLight {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* Sun_GetCloudSunLight(UnkObject* self) {
    return &self->unk40;
}
}   // namespace ns_Sun_GetCloudSunLight

// @f4 0x140d4d1b0
namespace ns_BSSceneGraph_GetCullingProcess {
struct Obj {
    char m_pad_0x0[0x150];
    void* m_value;
};

void* BSSceneGraph_GetCullingProcess(Obj* self) { return self->m_value; }
}   // namespace ns_BSSceneGraph_GetCullingProcess

// @f4 0x140d4d1c0
namespace ns_TESImageSpaceModifier_GetEnable {
extern uint8_t TESImageSpaceModifier_bEnable;

uint32_t TESImageSpaceModifier_GetEnable()
{
    return TESImageSpaceModifier_bEnable;
}
}   // namespace ns_TESImageSpaceModifier_GetEnable

// @f4 0x140d4d1d0
namespace ns_Main_GetFreezeNextFrame {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint8_t unk2A;
    uint8_t unk2B;
};

unsigned int Main_GetFreezeNextFrame(UnkObject* self) {
    return self->unk2B;
}
}   // namespace ns_Main_GetFreezeNextFrame

// @f4 0x140d4d1e0
namespace ns_IAnimationGraphManagerHolder_GetGraphVariable_u_int_bool {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
};


void IAnimationGraphManagerHolder_GetGraphVariable_u_int_bool(Object* apArg1)
{
    apArg1->vf17();
}
}   // namespace ns_IAnimationGraphManagerHolder_GetGraphVariable_u_int_bool

// @f4 0x140d4d1f0
namespace ns_IOManager_GetPaused {
// movzx eax, byte ptr [rcx + 0x1438]. // src: reasoned name

unsigned char IOManager_GetPaused(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x1438);
}
}   // namespace ns_IOManager_GetPaused

// @f4 0x140d4d200
namespace ns_MenuCursor_GetShouldForceOSCursor {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t MenuCursor_GetShouldForceOSCursor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x54));
    *reinterpret_cast<uint8_t*>((arg0 + 0x54)) = 0x0;
    return value1;
}
}   // namespace ns_MenuCursor_GetShouldForceOSCursor

// @f4 0x140d4d210
namespace ns_TESObjectCELL_GetSkyLightShadows {
// TESObjectCELL_GetSkyLightShadows: tests two status bits packed into the 16-bit word at offset 0x40.
// src: reasoned name (the word holds flag bits 8 and 11 of the object's status).
bool TESObjectCELL_GetSkyLightShadows(const void* object) {
    uint16_t flags = *reinterpret_cast<const uint16_t*>(
        static_cast<const char*>(object) + 0x40);

    uint8_t first = static_cast<uint8_t>(flags >> 8);
    uint8_t second = static_cast<uint8_t>(flags >> 11);
    return (first & 1) && (second & 1);
}
}   // namespace ns_TESObjectCELL_GetSkyLightShadows

// @f4 0x140d4d230
namespace ns_Sun_GetSunQueryGeo {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* Sun_GetSunQueryGeo(UnkObject* self) {
    return &self->unk28;
}
}   // namespace ns_Sun_GetSunQueryGeo

// @f4 0x140d4d270
namespace ns_BSFadeNode_IncFadeCounter {
extern unsigned int BSFadeNode_iFadeCounter;
void BSFadeNode_IncFadeCounter()
{
    ++BSFadeNode_iFadeCounter;
}
}   // namespace ns_BSFadeNode_IncFadeCounter

// @f4 0x140d4d280
namespace ns_BSSearchPath_InitCallback {
extern char BSSearchPath_GetBSSearchPath[];
extern char* NiSearchPath_spSearchPathCreateCallback;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSSearchPath_InitCallback()
{
    NiSearchPath_spSearchPathCreateCallback = BSSearchPath_GetBSSearchPath;
}
}   // namespace ns_BSSearchPath_InitCallback

// @f4 0x140d4d290
namespace ns_SettingT_RegSettingCollection_InitCollection {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void* SettingT_RegSettingCollection_pCollection;
extern "C" uint8_t RegSettingCollection_vftable[];

struct RegSettingCollection {
    void* vftable;
    uint8_t unk08;
    uint8_t unk09[0x107];
    void* unk110;
    void* unk118;
    void* unk120;
};

extern "C" void SettingT_RegSettingCollection_InitCollection()
{
    if (SettingT_RegSettingCollection_pCollection != nullptr) {
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    RegSettingCollection* obj = static_cast<RegSettingCollection*>(
        MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x128, false, false));
    if (obj != nullptr) {
        obj->unk110 = nullptr;
        obj->unk08 = 0;
        obj->unk118 = nullptr;
        obj->unk120 = nullptr;
        obj->vftable = RegSettingCollection_vftable;
        SettingT_RegSettingCollection_pCollection = obj;
    } else {
        SettingT_RegSettingCollection_pCollection = nullptr;
    }
}
}   // namespace ns_SettingT_RegSettingCollection_InitCollection

// @f4 0x140d4d320
namespace ns_BSPointerHandleManager_BSUntypedPointerHandle_21_5_InitSDM {
extern uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead;
extern uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail;
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
void memset_2(uint64_t, uint64_t, uint64_t);

void BSPointerHandleManager_BSUntypedPointerHandle_21_5_InitSDM(void)

{
  uint32_t value1;
  uint32_t value2;
  uint32_t *destination3;

  BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead = 0;
  memset_2((uint64_t)(reinterpret_cast<uintptr_t>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries)),(uint64_t)(0),(uint64_t)(0x2000000));
  destination3 = (uint32_t *)reinterpret_cast<uintptr_t>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries);
  value2 = 0;
  do {
    value1 = value2 + 1;
    if (value1 < 0x200000) {
      value2 = value1;
    }
    *destination3 = *destination3 & 0xffe00000;
    *destination3 = *destination3 | value2 & 0x1fffff;
    destination3 = destination3 + 4;
    value2 = value1;
  } while (value1 < 0x200000);
  BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail = 0x1fffff;
  return;
}
}   // namespace ns_BSPointerHandleManager_BSUntypedPointerHandle_21_5_InitSDM

// @f4 0x140d4d390
namespace ns_BSTSingletonSDM_InitSDM_Main {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_290;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_170;
Singleton* MovementControllerSetDescriptions_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main()
{
    if (!BSTSingletonSDMBase_pinstanceS_290)
        BSTSingletonSDMBase_pinstanceS_290 = MovementControllerSetDescriptions_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_170);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main

// @f4 0x140d4d3c0
namespace ns_BSTSingletonSDM_ActorEquipManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_71;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ActorEquipManager_QBuffer_cBuffer;
Singleton* ActorEquipManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_ActorEquipManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_71)
        BSTSingletonSDMBase_pinstanceS_71 = ActorEquipManager_ctor(&BSTSingletonSDMOpStaticBuffer_ActorEquipManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_ActorEquipManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d3f0
namespace ns_BSTSingletonSDM_ActorMediator_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_287;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ActorMediator_QBuffer_cBuffer;
Singleton* ActorMediator_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_ActorMediator_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_287)
        BSTSingletonSDMBase_pinstanceS_287 = ActorMediator_ctor(&BSTSingletonSDMOpStaticBuffer_ActorMediator_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_ActorMediator_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d420
namespace ns_BSTSingletonSDM_AnimationObjects_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_70;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AnimationObjects_QBuffer_cBuffer;
Singleton* AnimationObjects_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_AnimationObjects_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_70)
        BSTSingletonSDMBase_pinstanceS_70 = AnimationObjects_ctor(&BSTSingletonSDMOpStaticBuffer_AnimationObjects_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_AnimationObjects_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d450
namespace ns_BSTSingletonSDM_InitSDM_Main_2 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_110;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AttractionObjectLOSManager_QBuffer_cBuffer;
Singleton* AttractionObjectLOSManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_2()
{
    if (!BSTSingletonSDMBase_pinstanceS_110)
        BSTSingletonSDMBase_pinstanceS_110 = AttractionObjectLOSManager_ctor(&BSTSingletonSDMOpStaticBuffer_AttractionObjectLOSManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_2

// @f4 0x140d4d480
namespace ns_BSTSingletonSDM_InitSDM_Main_3 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_92;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSAIOperationsMeter_QBuffer_cBuffer;
Singleton* BGSAIOperationsMeter_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_3()
{
    if (!BSTSingletonSDMBase_pinstanceS_92)
        BSTSingletonSDMBase_pinstanceS_92 = BGSAIOperationsMeter_ctor(&BSTSingletonSDMOpStaticBuffer_BGSAIOperationsMeter_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_3

// @f4 0x140d4d4b0
namespace ns_BSTSingletonSDM_InitSDM_Main_4 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_21;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSCreatedObjectManager_QBuffer_cBuffer;
Singleton* BGSCreatedObjectManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_4()
{
    if (!BSTSingletonSDMBase_pinstanceS_21)
        BSTSingletonSDMBase_pinstanceS_21 = BGSCreatedObjectManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSCreatedObjectManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_4

// @f4 0x140d4d4e0
namespace ns_BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_48;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSDecalManager_QBuffer_cBuffer;
Singleton* BGSDecalManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_48)
        BSTSingletonSDMBase_pinstanceS_48 = BGSDecalManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSDecalManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d510
namespace ns_BSTSingletonSDM_InitSDM_Main_5 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_50;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSDismembermentManager_QBuffer_cBuffer;
Singleton* BGSDismembermentManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_5()
{
    if (!BSTSingletonSDMBase_pinstanceS_50)
        BSTSingletonSDMBase_pinstanceS_50 = BGSDismembermentManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSDismembermentManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_5

// @f4 0x140d4d540
namespace ns_BSTSingletonSDM_BGSFootstepManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_288;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSFootstepManager_QBuffer_cBuffer;
Singleton* BGSFootstepManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BGSFootstepManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_288)
        BSTSingletonSDMBase_pinstanceS_288 = BGSFootstepManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSFootstepManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BGSFootstepManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d570
namespace ns_BSTSingletonSDM_BGSGrassManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_29;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSGrassManager_QBuffer_cBuffer;
Singleton* BGSGrassManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BGSGrassManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_29)
        BSTSingletonSDMBase_pinstanceS_29 = BGSGrassManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSGrassManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BGSGrassManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d5a0
namespace ns_BSTSingletonSDM_BGSImpactManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_79;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSImpactManager_QBuffer_cBuffer;
Singleton* BGSImpactManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BGSImpactManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_79)
        BSTSingletonSDMBase_pinstanceS_79 = BGSImpactManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSImpactManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BGSImpactManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d5d0
namespace ns_BSTSingletonSDM_InitSDM_Main_6 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_49;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSInventoryInterface_QBuffer_cBuffer;
Singleton* BGSInventoryInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_6()
{
    if (!BSTSingletonSDMBase_pinstanceS_49)
        BSTSingletonSDMBase_pinstanceS_49 = BGSInventoryInterface_ctor(&BSTSingletonSDMOpStaticBuffer_BGSInventoryInterface_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_6

// @f4 0x140d4d600
namespace ns_BSTSingletonSDM_InitSDM_Main_7 {
extern void* BSTSingletonSDMBase_pinstanceS_5;
void* BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create();

void BSTSingletonSDM_InitSDM_Main_7()
{
    if (BSTSingletonSDMBase_pinstanceS_5 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_5 = BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create();
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_7

// @f4 0x140d4d620
namespace ns_BSTSingletonSDM_InitSDM_Main_8 {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main[];
extern unsigned char cBuffer_24_Main[];
extern void* BSTSingletonSDMBase_pinstanceS_93;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDM_InitSDM_Main_8()
{
    if (BSTSingletonSDMBase_pinstanceS_93 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_93 = BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(cBuffer_8_Main);
        BSTArrayBase_ctor(cBuffer_24_Main);
        BSTSingletonSDMBase_pinstanceS_93 = BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_8

// @f4 0x140d4d670
namespace ns_BSTSingletonSDM_BGSStoryManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_43;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSStoryManager_QBuffer_cBuffer;
Singleton* BGSStoryManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BGSStoryManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_43)
        BSTSingletonSDMBase_pinstanceS_43 = BGSStoryManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSStoryManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BGSStoryManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d6a0
namespace ns_BSTSingletonSDM_BGSStoryTeller_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_19;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSStoryTeller_QBuffer_cBuffer;
Singleton* BGSStoryTeller_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BGSStoryTeller_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_19)
        BSTSingletonSDMBase_pinstanceS_19 = BGSStoryTeller_ctor(&BSTSingletonSDMOpStaticBuffer_BGSStoryTeller_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BGSStoryTeller_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d6d0
namespace ns_BSTSingletonSDM_BSFaceGenManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_24;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSFaceGenManager_QBuffer_cBuffer;
Singleton* BSFaceGenManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BSFaceGenManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_24)
        BSTSingletonSDMBase_pinstanceS_24 = BSFaceGenManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSFaceGenManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BSFaceGenManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d700
namespace ns_BSTSingletonSDM_BSGFxEventBuffer_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_284;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSGFxEventBuffer_QBuffer_cBuffer;
Singleton* BSGFxEventBuffer_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BSGFxEventBuffer_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_284)
        BSTSingletonSDMBase_pinstanceS_284 = BSGFxEventBuffer_ctor(&BSTSingletonSDMOpStaticBuffer_BSGFxEventBuffer_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BSGFxEventBuffer_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d730
namespace ns_BSTSingletonSDM_BSIdleInputWatcher_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_111;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSIdleInputWatcher_QBuffer_cBuffer;
Singleton* BSIdleInputWatcher_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BSIdleInputWatcher_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_111)
        BSTSingletonSDMBase_pinstanceS_111 = BSIdleInputWatcher_ctor(&BSTSingletonSDMOpStaticBuffer_BSIdleInputWatcher_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BSIdleInputWatcher_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d760
namespace ns_BSTSingletonSDM_InitSDM_Main_9 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_116;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSInputDeviceManager_QBuffer_cBuffer;
Singleton* BSInputDeviceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_9()
{
    if (!BSTSingletonSDMBase_pinstanceS_116)
        BSTSingletonSDMBase_pinstanceS_116 = BSInputDeviceManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSInputDeviceManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_9

// @f4 0x140d4d790
namespace ns_BSTSingletonSDM_BSPathEventManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_285;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSPathEventManager_QBuffer_cBuffer;
Singleton* BSPathEventManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BSPathEventManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_285)
        BSTSingletonSDMBase_pinstanceS_285 = BSPathEventManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSPathEventManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BSPathEventManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d7c0
namespace ns_BSTSingletonSDM_InitSDM_Main_10 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_286;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSResourceReloadManager_QBuffer_cBuffer;
Singleton* BSResourceReloadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_10()
{
    if (!BSTSingletonSDMBase_pinstanceS_286)
        BSTSingletonSDMBase_pinstanceS_286 = BSResourceReloadManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSResourceReloadManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_10

// @f4 0x140d4d7f0
namespace ns_BSTSingletonSDM_BSScaleformManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_52;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSScaleformManager_QBuffer_cBuffer;
Singleton* BSScaleformManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BSScaleformManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_52)
        BSTSingletonSDMBase_pinstanceS_52 = BSScaleformManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSScaleformManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BSScaleformManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d820
namespace ns_BSTSingletonSDM_BSTreeManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_25;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSTreeManager_QBuffer_cBuffer;
Singleton* BSTreeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BSTreeManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_25)
        BSTSingletonSDMBase_pinstanceS_25 = BSTreeManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSTreeManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BSTreeManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d850
namespace ns_BSTSingletonSDM_InitSDM_Main_11 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_119;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BackgroundScreenModel_QBuffer_cBuffer;
Singleton* BackgroundScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_11()
{
    if (!BSTSingletonSDMBase_pinstanceS_119)
        BSTSingletonSDMBase_pinstanceS_119 = BackgroundScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_BackgroundScreenModel_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_11

// @f4 0x140d4d880
namespace ns_BSTSingletonSDM_InitSDM_Main_12 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_289;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_CharacterCollisionHandler_QBuffer_cBuffer;
Singleton* CharacterCollisionHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_12()
{
    if (!BSTSingletonSDMBase_pinstanceS_289)
        BSTSingletonSDMBase_pinstanceS_289 = CharacterCollisionHandler_ctor(&BSTSingletonSDMOpStaticBuffer_CharacterCollisionHandler_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_12

// @f4 0x140d4d8b0
namespace ns_BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_75;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_CombatManager_QBuffer_cBuffer;
Singleton* CombatManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_75)
        BSTSingletonSDMBase_pinstanceS_75 = CombatManager_ctor(&BSTSingletonSDMOpStaticBuffer_CombatManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d910
namespace ns_BSTSingletonSDM_ControlMap_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_84;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ControlMap_QBuffer_cBuffer;
Singleton* ControlMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_ControlMap_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_84)
        BSTSingletonSDMBase_pinstanceS_84 = ControlMap_ctor(&BSTSingletonSDMOpStaticBuffer_ControlMap_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_ControlMap_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d940
namespace ns_BSTSingletonSDM_DynamicNavmesh_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_55;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DynamicNavmesh_QBuffer_cBuffer;
Singleton* DynamicNavmesh_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_DynamicNavmesh_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_55)
        BSTSingletonSDMBase_pinstanceS_55 = DynamicNavmesh_ctor(&BSTSingletonSDMOpStaticBuffer_DynamicNavmesh_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_DynamicNavmesh_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d970
namespace ns_BSTSingletonSDM_InitSDM_Main_13 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_36;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_FOCollisionListener_QBuffer_cBuffer;
Singleton* FOCollisionListener_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_13()
{
    if (!BSTSingletonSDMBase_pinstanceS_36)
        BSTSingletonSDMBase_pinstanceS_36 = FOCollisionListener_ctor(&BSTSingletonSDMOpStaticBuffer_FOCollisionListener_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_13

// @f4 0x140d4d9a0
namespace ns_BSTSingletonSDM_FavoritesManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_121;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_FavoritesManager_QBuffer_cBuffer;
Singleton* FavoritesManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_FavoritesManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_121)
        BSTSingletonSDMBase_pinstanceS_121 = FavoritesManager_ctor(&BSTSingletonSDMOpStaticBuffer_FavoritesManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_FavoritesManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d9d0
namespace ns_BSTSingletonSDM_FlatScreenModel_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_FlatScreenModel_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_124;
void* FlatScreenModel_ctor(void*);

void BSTSingletonSDM_FlatScreenModel_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_124 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_124 = FlatScreenModel_ctor(BSTSingletonSDMOpStaticBuffer_FlatScreenModel_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_FlatScreenModel_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4da00
namespace ns_BSTSingletonSDM_GameUIModel_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct GameUIModel;

extern GameUIModel* BSTSingletonSDMBase_pinstanceS_172;
extern GameUIModel BSTSingletonSDMOpStaticBuffer_GameUIModel_QBuffer_cBuffer;
GameUIModel* GameUIModel_ctor(GameUIModel* storage);

void BSTSingletonSDM_GameUIModel_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_172 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_172 = GameUIModel_ctor(&BSTSingletonSDMOpStaticBuffer_GameUIModel_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_GameUIModel_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4da30
namespace ns_BSTSingletonSDM_GameVM_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_45;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_GameVM_QBuffer_cBuffer;
Singleton* GameVM_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_GameVM_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_45)
        BSTSingletonSDMBase_pinstanceS_45 = GameVM_ctor(&BSTSingletonSDMOpStaticBuffer_GameVM_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_GameVM_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4da60
namespace ns_BSTSingletonSDM_HUDScreenModel_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_126;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_HUDScreenModel_QBuffer_cBuffer;
Singleton* HUDScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_HUDScreenModel_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_126)
        BSTSingletonSDMBase_pinstanceS_126 = HUDScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_HUDScreenModel_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_HUDScreenModel_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4da90
namespace ns_BSTSingletonSDM_HelpMessageManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
// BSTSingletonSDM_HelpMessageManager_BSTSingletonSDMOpStaticBuffer_InitSDM: lazily creates the cached singleton the first time it is needed.

struct SingletonStorage
{
    unsigned char pad00[0x8];
};

extern SingletonStorage BSTSingletonSDMOpStaticBuffer_HelpMessageManager_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_78;

void* HelpMessageManager_ctor(SingletonStorage* a_storage);

void BSTSingletonSDM_HelpMessageManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_78) {
        BSTSingletonSDMBase_pinstanceS_78 = HelpMessageManager_ctor(&BSTSingletonSDMOpStaticBuffer_HelpMessageManager_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_HelpMessageManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dac0
namespace ns_BSTSingletonSDM_InitSDM_Main_14 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_257;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_HolotapeDataManager_QBuffer_cBuffer;
Singleton* HolotapeDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_14()
{
    if (!BSTSingletonSDMBase_pinstanceS_257)
        BSTSingletonSDMBase_pinstanceS_257 = HolotapeDataManager_ctor(&BSTSingletonSDMOpStaticBuffer_HolotapeDataManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_14

// @f4 0x140d4daf0
namespace ns_BSTSingletonSDM_InitSDM_Main_15 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_255;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_QBuffer_cBuffer;
Singleton* LooksMenuEventHelper_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_15()
{
    if (!BSTSingletonSDMBase_pinstanceS_255)
        BSTSingletonSDMBase_pinstanceS_255 = LooksMenuEventHelper_ctor(&BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_15

// @f4 0x140d4db50
namespace ns_BSTSingletonSDM_Explosion_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern void* BSTSingletonSDMBase_pinstanceS_262;
void* BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create();

void BSTSingletonSDM_Explosion_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_262 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_262 = BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create();
    }
}
}   // namespace ns_BSTSingletonSDM_Explosion_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4db70
namespace ns_BSTSingletonSDM_Hazard_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main_3[];
extern unsigned char cBuffer_24_Main_2[];
extern void* BSTSingletonSDMBase_pinstanceS_264;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDM_Hazard_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_264 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_264 = BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(cBuffer_8_Main_3);
        BSTArrayBase_ctor(cBuffer_24_Main_2);
        BSTSingletonSDMBase_pinstanceS_264 = BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
    }
}
}   // namespace ns_BSTSingletonSDM_Hazard_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dbc0
namespace ns_BSTSingletonSDM_InitSDM_Main_16 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_261;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_171;
Singleton* NonActorMagicCaster_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_16()
{
    if (!BSTSingletonSDMBase_pinstanceS_261)
        BSTSingletonSDMBase_pinstanceS_261 = NonActorMagicCaster_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_171);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_16

// @f4 0x140d4dbf0
namespace ns_BSTSingletonSDM_Projectile_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_42;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_Projectile_Manager_QBuffer_cBuffer;
Singleton* Projectile_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_Projectile_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_42)
        BSTSingletonSDMBase_pinstanceS_42 = Projectile_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_Projectile_Manager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_Projectile_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dc20
namespace ns_BSTSingletonSDM_MenuControls_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_37;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MenuControls_QBuffer_cBuffer;
Singleton* MenuControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_MenuControls_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_37)
        BSTSingletonSDMBase_pinstanceS_37 = MenuControls_ctor(&BSTSingletonSDMOpStaticBuffer_MenuControls_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_MenuControls_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dc50
namespace ns_BSTSingletonSDM_MenuCursor_BSTSingletonSDMOpStaticBuffer_InitSDM {
// One-time initializer for the MenuCursor singleton: constructs it into the
// static buffer on first use.  // src: PDB 1.10.155
// MenuCursor::MenuCursor(buffer)  // src: PDB 1.10.155

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_254;
extern unsigned char BSTSingletonSDMOpStaticBuffer_MenuCursor_QBuffer_cBuffer[];
extern unsigned char* MenuCursor_ctor(unsigned char* buffer);

void BSTSingletonSDM_MenuCursor_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
	if (BSTSingletonSDMBase_pinstanceS_254 == 0)
		BSTSingletonSDMBase_pinstanceS_254 = (unsigned __int64)MenuCursor_ctor(BSTSingletonSDMOpStaticBuffer_MenuCursor_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_MenuCursor_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dc80
namespace ns_BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_7;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MenuTopicManager_QBuffer_cBuffer;
Singleton* MenuTopicManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_7)
        BSTSingletonSDMBase_pinstanceS_7 = MenuTopicManager_ctor(&BSTSingletonSDMOpStaticBuffer_MenuTopicManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dcb0
namespace ns_BSTSingletonSDM_MessageMenuManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_39;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MessageMenuManager_QBuffer_cBuffer;
Singleton* MessageMenuManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_MessageMenuManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_39)
        BSTSingletonSDMBase_pinstanceS_39 = MessageMenuManager_ctor(&BSTSingletonSDMOpStaticBuffer_MessageMenuManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_MessageMenuManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dce0
namespace ns_BSTSingletonSDM_InitSDM_Main_17 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_267;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MovementAvoidBoxManager_QBuffer_cBuffer;
Singleton* MovementAvoidBoxManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_17()
{
    if (!BSTSingletonSDMBase_pinstanceS_267)
        BSTSingletonSDMBase_pinstanceS_267 = MovementAvoidBoxManager_ctor(&BSTSingletonSDMOpStaticBuffer_MovementAvoidBoxManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_17

// @f4 0x140d4dd10
namespace ns_BSTSingletonSDM_InitSDM_Main_18 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_265;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MovementAvoidanceManager_QBuffer_cBuffer;
Singleton* MovementAvoidanceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_18()
{
    if (!BSTSingletonSDMBase_pinstanceS_265)
        BSTSingletonSDMBase_pinstanceS_265 = MovementAvoidanceManager_ctor(&BSTSingletonSDMOpStaticBuffer_MovementAvoidanceManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_18

// @f4 0x140d4dd40
namespace ns_BSTSingletonSDM_InitSDM_Main_19 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_268;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_168;
Singleton* MovementNavmeshBoundsManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_19()
{
    if (!BSTSingletonSDMBase_pinstanceS_268)
        BSTSingletonSDMBase_pinstanceS_268 = MovementNavmeshBoundsManager_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_168);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_19

// @f4 0x140d4dd70
namespace ns_BSTSingletonSDM_InitSDM_Main_20 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_221;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MultiActivateManager_QBuffer_cBuffer;
Singleton* MultiActivateManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_20()
{
    if (!BSTSingletonSDMBase_pinstanceS_221)
        BSTSingletonSDMBase_pinstanceS_221 = MultiActivateManager_ctor(&BSTSingletonSDMOpStaticBuffer_MultiActivateManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_20

// @f4 0x140d4dda0
namespace ns_BSTSingletonSDM_InitSDM_Main_21 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_41;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_NavMeshObstacleManager_QBuffer_cBuffer;
Singleton* NavMeshObstacleManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_21()
{
    if (!BSTSingletonSDMBase_pinstanceS_41)
        BSTSingletonSDMBase_pinstanceS_41 = NavMeshObstacleManager_ctor(&BSTSingletonSDMOpStaticBuffer_NavMeshObstacleManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_21

// @f4 0x140d4ddd0
namespace ns_BSTSingletonSDM_Pathing_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_3;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_Pathing_QBuffer_cBuffer;
Singleton* Pathing_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_Pathing_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_3)
        BSTSingletonSDMBase_pinstanceS_3 = Pathing_ctor(&BSTSingletonSDMOpStaticBuffer_Pathing_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_Pathing_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4de00
namespace ns_BSTSingletonSDM_PipboyDataManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_40;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PipboyDataManager_QBuffer_cBuffer;
Singleton* PipboyDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_PipboyDataManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_40)
        BSTSingletonSDMBase_pinstanceS_40 = PipboyDataManager_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyDataManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_PipboyDataManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4de30
namespace ns_BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_76;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PipboyManager_QBuffer_cBuffer;
Singleton* PipboyManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_76)
        BSTSingletonSDMBase_pinstanceS_76 = PipboyManager_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4de60
namespace ns_BSTSingletonSDM_PlayerControls_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_85;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PlayerControls_QBuffer_cBuffer;
Singleton* PlayerControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_PlayerControls_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_85)
        BSTSingletonSDMBase_pinstanceS_85 = PlayerControls_ctor(&BSTSingletonSDMOpStaticBuffer_PlayerControls_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_PlayerControls_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4de90
namespace ns_BSTSingletonSDM_ProcessLists_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_15;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ProcessLists_QBuffer_cBuffer;
Singleton* ProcessLists_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_ProcessLists_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_15)
        BSTSingletonSDMBase_pinstanceS_15 = ProcessLists_ctor(&BSTSingletonSDMOpStaticBuffer_ProcessLists_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_ProcessLists_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dec0
namespace ns_BSTSingletonSDM_InitSDM_Main_22 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_115;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_StaticAvoidNodeManager_QBuffer_cBuffer;
Singleton* StaticAvoidNodeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Main_22()
{
    if (!BSTSingletonSDMBase_pinstanceS_115)
        BSTSingletonSDMBase_pinstanceS_115 = StaticAvoidNodeManager_ctor(&BSTSingletonSDMOpStaticBuffer_StaticAvoidNodeManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Main_22

// @f4 0x140d4def0
namespace ns_BSTSingletonSDM_SubtitleManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int cBuffer_32_Main_2;
extern unsigned char BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main_4[];
extern unsigned char cBuffer_24_Main_3[];
extern unsigned char cBuffer_40_Main_2[];
extern void* BSTSingletonSDMBase_pinstanceS_38;
void BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDM_SubtitleManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_38 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_38 = BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(cBuffer_8_Main_4);
        BSTArrayBase_ctor(cBuffer_24_Main_3);
        cBuffer_32_Main_2 = BSUntypedPointerHandle_21_5_hNull;
        BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(cBuffer_40_Main_2);
        BSTSingletonSDMBase_pinstanceS_38 = BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
    }
}
}   // namespace ns_BSTSingletonSDM_SubtitleManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4df60
namespace ns_BSTSingletonSDM_UI3DSceneManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_291;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_UI3DSceneManager_QBuffer_cBuffer;
Singleton* UI3DSceneManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_UI3DSceneManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_291)
        BSTSingletonSDMBase_pinstanceS_291 = UI3DSceneManager_ctor(&BSTSingletonSDMOpStaticBuffer_UI3DSceneManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_UI3DSceneManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4df90
namespace ns_BSTSingletonSDM_UIBlurManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_270;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_UIBlurManager_QBuffer_cBuffer;
Singleton* UIBlurManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_UIBlurManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_270)
        BSTSingletonSDMBase_pinstanceS_270 = UIBlurManager_ctor(&BSTSingletonSDMOpStaticBuffer_UIBlurManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_UIBlurManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dfc0
namespace ns_BSTSingletonSDM_UISaveLoadManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_83;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_UISaveLoadManager_QBuffer_cBuffer;
Singleton* UISaveLoadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_UISaveLoadManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_83)
        BSTSingletonSDMBase_pinstanceS_83 = UISaveLoadManager_ctor(&BSTSingletonSDMOpStaticBuffer_UISaveLoadManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_UISaveLoadManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dff0
namespace ns_BSTSingletonSDM_VATS_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_57;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_VATS_QBuffer_cBuffer;
Singleton* VATS_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_VATS_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_57)
        BSTSingletonSDMBase_pinstanceS_57 = VATS_ctor(&BSTSingletonSDMOpStaticBuffer_VATS_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_VATS_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4e020
namespace ns_BSTSingletonSDMBase_InitSDM_Main {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_290;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_170;
Singleton* MovementControllerSetDescriptions_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main()
{
    if (!BSTSingletonSDMBase_pinstanceS_290)
        BSTSingletonSDMBase_pinstanceS_290 = MovementControllerSetDescriptions_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_170);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main

// @f4 0x140d4e050
namespace ns_BSTSingletonSDMBase_InitSDM_Main_2 {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_71;
extern unsigned char BSTSingletonSDMOpStaticBuffer_ActorEquipManager_QBuffer_cBuffer[];

// Constructs the singleton object in the supplied static buffer, returning it.
extern unsigned __int64 ActorEquipManager_ctor(unsigned char* buffer);

// BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, ...> >::InitSDM  // src: PDB 1.10.155
void BSTSingletonSDMBase_InitSDM_Main_2()
{
    if (BSTSingletonSDMBase_pinstanceS_71 == 0)
        BSTSingletonSDMBase_pinstanceS_71 = ActorEquipManager_ctor(BSTSingletonSDMOpStaticBuffer_ActorEquipManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_2

// @f4 0x140d4e080
namespace ns_BSTSingletonSDMBase_InitSDM_Main_3 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_287;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ActorMediator_QBuffer_cBuffer;
Singleton* ActorMediator_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_3()
{
    if (!BSTSingletonSDMBase_pinstanceS_287)
        BSTSingletonSDMBase_pinstanceS_287 = ActorMediator_ctor(&BSTSingletonSDMOpStaticBuffer_ActorMediator_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_3

// @f4 0x140d4e0b0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_4 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_70;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AnimationObjects_QBuffer_cBuffer;
Singleton* AnimationObjects_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_4()
{
    if (!BSTSingletonSDMBase_pinstanceS_70)
        BSTSingletonSDMBase_pinstanceS_70 = AnimationObjects_ctor(&BSTSingletonSDMOpStaticBuffer_AnimationObjects_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_4

// @f4 0x140d4e0e0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_5 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_110;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AttractionObjectLOSManager_QBuffer_cBuffer;
Singleton* AttractionObjectLOSManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_5()
{
    if (!BSTSingletonSDMBase_pinstanceS_110)
        BSTSingletonSDMBase_pinstanceS_110 = AttractionObjectLOSManager_ctor(&BSTSingletonSDMOpStaticBuffer_AttractionObjectLOSManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_5

// @f4 0x140d4e110
namespace ns_BSTSingletonSDMBase_InitSDM_Main_6 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_92;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSAIOperationsMeter_QBuffer_cBuffer;
Singleton* BGSAIOperationsMeter_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_6()
{
    if (!BSTSingletonSDMBase_pinstanceS_92)
        BSTSingletonSDMBase_pinstanceS_92 = BGSAIOperationsMeter_ctor(&BSTSingletonSDMOpStaticBuffer_BGSAIOperationsMeter_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_6

// @f4 0x140d4e140
namespace ns_BSTSingletonSDMBase_InitSDM_Main_7 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_21;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSCreatedObjectManager_QBuffer_cBuffer;
Singleton* BGSCreatedObjectManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_7()
{
    if (!BSTSingletonSDMBase_pinstanceS_21)
        BSTSingletonSDMBase_pinstanceS_21 = BGSCreatedObjectManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSCreatedObjectManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_7

// @f4 0x140d4e170
namespace ns_BSTSingletonSDMBase_InitSDM_Main_8 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_48;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSDecalManager_QBuffer_cBuffer;
Singleton* BGSDecalManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_8()
{
    if (!BSTSingletonSDMBase_pinstanceS_48)
        BSTSingletonSDMBase_pinstanceS_48 = BGSDecalManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSDecalManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_8

// @f4 0x140d4e1a0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_9 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_50;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSDismembermentManager_QBuffer_cBuffer;
Singleton* BGSDismembermentManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_9()
{
    if (!BSTSingletonSDMBase_pinstanceS_50)
        BSTSingletonSDMBase_pinstanceS_50 = BGSDismembermentManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSDismembermentManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_9

// @f4 0x140d4e1d0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_10 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_288;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSFootstepManager_QBuffer_cBuffer;
Singleton* BGSFootstepManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_10()
{
    if (!BSTSingletonSDMBase_pinstanceS_288)
        BSTSingletonSDMBase_pinstanceS_288 = BGSFootstepManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSFootstepManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_10

// @f4 0x140d4e200
namespace ns_BSTSingletonSDMBase_InitSDM_Main_11 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_29;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSGrassManager_QBuffer_cBuffer;
Singleton* BGSGrassManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_11()
{
    if (!BSTSingletonSDMBase_pinstanceS_29)
        BSTSingletonSDMBase_pinstanceS_29 = BGSGrassManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSGrassManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_11

// @f4 0x140d4e230
namespace ns_BSTSingletonSDMBase_InitSDM_Main_12 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_79;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSImpactManager_QBuffer_cBuffer;
Singleton* BGSImpactManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_12()
{
    if (!BSTSingletonSDMBase_pinstanceS_79)
        BSTSingletonSDMBase_pinstanceS_79 = BGSImpactManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSImpactManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_12

// @f4 0x140d4e260
namespace ns_BSTSingletonSDMBase_InitSDM_Main_13 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_49;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSInventoryInterface_QBuffer_cBuffer;
Singleton* BGSInventoryInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_13()
{
    if (!BSTSingletonSDMBase_pinstanceS_49)
        BSTSingletonSDMBase_pinstanceS_49 = BGSInventoryInterface_ctor(&BSTSingletonSDMOpStaticBuffer_BGSInventoryInterface_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_13

// @f4 0x140d4e290
namespace ns_BSTSingletonSDMBase_InitSDM_Main_14 {
extern void* BSTSingletonSDMBase_pinstanceS_5;
void* BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create();

void BSTSingletonSDMBase_InitSDM_Main_14()
{
    if (BSTSingletonSDMBase_pinstanceS_5 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_5 = BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create();
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_14

// @f4 0x140d4e2b0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_15 {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main[];
extern unsigned char cBuffer_24_Main[];
extern void* BSTSingletonSDMBase_pinstanceS_93;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDMBase_InitSDM_Main_15()
{
    if (BSTSingletonSDMBase_pinstanceS_93 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_93 = BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(cBuffer_8_Main);
        BSTArrayBase_ctor(cBuffer_24_Main);
        BSTSingletonSDMBase_pinstanceS_93 = BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_15

// @f4 0x140d4e300
namespace ns_BSTSingletonSDMBase_InitSDM_Main_16 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_43;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSStoryManager_QBuffer_cBuffer;
Singleton* BGSStoryManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_16()
{
    if (!BSTSingletonSDMBase_pinstanceS_43)
        BSTSingletonSDMBase_pinstanceS_43 = BGSStoryManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSStoryManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_16

// @f4 0x140d4e330
namespace ns_BSTSingletonSDMBase_InitSDM_Main_17 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_19;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSStoryTeller_QBuffer_cBuffer;
Singleton* BGSStoryTeller_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_17()
{
    if (!BSTSingletonSDMBase_pinstanceS_19)
        BSTSingletonSDMBase_pinstanceS_19 = BGSStoryTeller_ctor(&BSTSingletonSDMOpStaticBuffer_BGSStoryTeller_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_17

// @f4 0x140d4e360
namespace ns_BSTSingletonSDMBase_InitSDM_Main_18 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_24;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSFaceGenManager_QBuffer_cBuffer;
Singleton* BSFaceGenManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_18()
{
    if (!BSTSingletonSDMBase_pinstanceS_24)
        BSTSingletonSDMBase_pinstanceS_24 = BSFaceGenManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSFaceGenManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_18

// @f4 0x140d4e390
namespace ns_BSTSingletonSDMBase_InitSDM_Main_19 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_284;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSGFxEventBuffer_QBuffer_cBuffer;
Singleton* BSGFxEventBuffer_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_19()
{
    if (!BSTSingletonSDMBase_pinstanceS_284)
        BSTSingletonSDMBase_pinstanceS_284 = BSGFxEventBuffer_ctor(&BSTSingletonSDMOpStaticBuffer_BSGFxEventBuffer_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_19

// @f4 0x140d4e3c0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_20 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_111;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSIdleInputWatcher_QBuffer_cBuffer;
Singleton* BSIdleInputWatcher_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_20()
{
    if (!BSTSingletonSDMBase_pinstanceS_111)
        BSTSingletonSDMBase_pinstanceS_111 = BSIdleInputWatcher_ctor(&BSTSingletonSDMOpStaticBuffer_BSIdleInputWatcher_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_20

// @f4 0x140d4e3f0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_21 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_116;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSInputDeviceManager_QBuffer_cBuffer;
Singleton* BSInputDeviceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_21()
{
    if (!BSTSingletonSDMBase_pinstanceS_116)
        BSTSingletonSDMBase_pinstanceS_116 = BSInputDeviceManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSInputDeviceManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_21

// @f4 0x140d4e420
namespace ns_BSTSingletonSDMBase_InitSDM_Main_22 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_285;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSPathEventManager_QBuffer_cBuffer;
Singleton* BSPathEventManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_22()
{
    if (!BSTSingletonSDMBase_pinstanceS_285)
        BSTSingletonSDMBase_pinstanceS_285 = BSPathEventManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSPathEventManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_22

// @f4 0x140d4e450
namespace ns_BSTSingletonSDMBase_InitSDM_Main_23 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_286;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSResourceReloadManager_QBuffer_cBuffer;
Singleton* BSResourceReloadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_23()
{
    if (!BSTSingletonSDMBase_pinstanceS_286)
        BSTSingletonSDMBase_pinstanceS_286 = BSResourceReloadManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSResourceReloadManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_23

// @f4 0x140d4e480
namespace ns_BSTSingletonSDMBase_InitSDM_Main_24 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_52;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSScaleformManager_QBuffer_cBuffer;
Singleton* BSScaleformManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_24()
{
    if (!BSTSingletonSDMBase_pinstanceS_52)
        BSTSingletonSDMBase_pinstanceS_52 = BSScaleformManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSScaleformManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_24

// @f4 0x140d4e4b0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_25 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_25;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSTreeManager_QBuffer_cBuffer;
Singleton* BSTreeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_25()
{
    if (!BSTSingletonSDMBase_pinstanceS_25)
        BSTSingletonSDMBase_pinstanceS_25 = BSTreeManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSTreeManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_25

// @f4 0x140d4e4e0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_26 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_119;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BackgroundScreenModel_QBuffer_cBuffer;
Singleton* BackgroundScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_26()
{
    if (!BSTSingletonSDMBase_pinstanceS_119)
        BSTSingletonSDMBase_pinstanceS_119 = BackgroundScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_BackgroundScreenModel_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_26

// @f4 0x140d4e510
namespace ns_BSTSingletonSDMBase_InitSDM_Main_27 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_289;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_CharacterCollisionHandler_QBuffer_cBuffer;
Singleton* CharacterCollisionHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_27()
{
    if (!BSTSingletonSDMBase_pinstanceS_289)
        BSTSingletonSDMBase_pinstanceS_289 = CharacterCollisionHandler_ctor(&BSTSingletonSDMOpStaticBuffer_CharacterCollisionHandler_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_27

// @f4 0x140d4e540
namespace ns_BSTSingletonSDMBase_InitSDM_Main_28 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_75;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_CombatManager_QBuffer_cBuffer;
Singleton* CombatManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_28()
{
    if (!BSTSingletonSDMBase_pinstanceS_75)
        BSTSingletonSDMBase_pinstanceS_75 = CombatManager_ctor(&BSTSingletonSDMOpStaticBuffer_CombatManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_28

// @f4 0x140d4e5a0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_29 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_84;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ControlMap_QBuffer_cBuffer;
Singleton* ControlMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_29()
{
    if (!BSTSingletonSDMBase_pinstanceS_84)
        BSTSingletonSDMBase_pinstanceS_84 = ControlMap_ctor(&BSTSingletonSDMOpStaticBuffer_ControlMap_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_29

// @f4 0x140d4e5d0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_30 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_55;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DynamicNavmesh_QBuffer_cBuffer;
Singleton* DynamicNavmesh_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_30()
{
    if (!BSTSingletonSDMBase_pinstanceS_55)
        BSTSingletonSDMBase_pinstanceS_55 = DynamicNavmesh_ctor(&BSTSingletonSDMOpStaticBuffer_DynamicNavmesh_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_30

// @f4 0x140d4e600
namespace ns_BSTSingletonSDMBase_InitSDM_Main_31 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_36;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_FOCollisionListener_QBuffer_cBuffer;
Singleton* FOCollisionListener_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_31()
{
    if (!BSTSingletonSDMBase_pinstanceS_36)
        BSTSingletonSDMBase_pinstanceS_36 = FOCollisionListener_ctor(&BSTSingletonSDMOpStaticBuffer_FOCollisionListener_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_31

// @f4 0x140d4e630
namespace ns_BSTSingletonSDMBase_InitSDM_Main_32 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_121;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_FavoritesManager_QBuffer_cBuffer;
Singleton* FavoritesManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_32()
{
    if (!BSTSingletonSDMBase_pinstanceS_121)
        BSTSingletonSDMBase_pinstanceS_121 = FavoritesManager_ctor(&BSTSingletonSDMOpStaticBuffer_FavoritesManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_32

// @f4 0x140d4e660
namespace ns_BSTSingletonSDMBase_InitSDM_Main_33 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_124;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_FlatScreenModel_QBuffer_cBuffer;
Singleton* FlatScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_33()
{
    if (!BSTSingletonSDMBase_pinstanceS_124)
        BSTSingletonSDMBase_pinstanceS_124 = FlatScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_FlatScreenModel_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_33

// @f4 0x140d4e690
namespace ns_BSTSingletonSDMBase_InitSDM_Main_34 {
struct GameUIModel;

extern GameUIModel* BSTSingletonSDMBase_pinstanceS_172;
extern GameUIModel BSTSingletonSDMOpStaticBuffer_GameUIModel_QBuffer_cBuffer;
GameUIModel* GameUIModel_ctor(GameUIModel* storage);

void BSTSingletonSDMBase_InitSDM_Main_34()
{
    if (BSTSingletonSDMBase_pinstanceS_172 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_172 = GameUIModel_ctor(&BSTSingletonSDMOpStaticBuffer_GameUIModel_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_34

// @f4 0x140d4e6c0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_35 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_45;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_GameVM_QBuffer_cBuffer;
Singleton* GameVM_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_35()
{
    if (!BSTSingletonSDMBase_pinstanceS_45)
        BSTSingletonSDMBase_pinstanceS_45 = GameVM_ctor(&BSTSingletonSDMOpStaticBuffer_GameVM_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_35

// @f4 0x140d4e6f0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_36 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_126;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_HUDScreenModel_QBuffer_cBuffer;
Singleton* HUDScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_36()
{
    if (!BSTSingletonSDMBase_pinstanceS_126)
        BSTSingletonSDMBase_pinstanceS_126 = HUDScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_HUDScreenModel_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_36

// @f4 0x140d4e720
namespace ns_BSTSingletonSDMBase_InitSDM_Main_37 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_78;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_HelpMessageManager_QBuffer_cBuffer;
Singleton* HelpMessageManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_37()
{
    if (!BSTSingletonSDMBase_pinstanceS_78)
        BSTSingletonSDMBase_pinstanceS_78 = HelpMessageManager_ctor(&BSTSingletonSDMOpStaticBuffer_HelpMessageManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_37

// @f4 0x140d4e750
namespace ns_BSTSingletonSDMBase_InitSDM_Main_38 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_257;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_HolotapeDataManager_QBuffer_cBuffer;
Singleton* HolotapeDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_38()
{
    if (!BSTSingletonSDMBase_pinstanceS_257)
        BSTSingletonSDMBase_pinstanceS_257 = HolotapeDataManager_ctor(&BSTSingletonSDMOpStaticBuffer_HolotapeDataManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_38

// @f4 0x140d4e780
namespace ns_BSTSingletonSDMBase_InitSDM_Main_39 {
struct LookupTable;
struct LookupEntry;

extern LookupEntry* BSTSingletonSDMBase_pinstanceS_255;
extern LookupTable BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_QBuffer_cBuffer;

LookupEntry* LooksMenuEventHelper_ctor(LookupTable* table);

// Fetches the cached entry from the table the first time it is needed.
void BSTSingletonSDMBase_InitSDM_Main_39()
{
    if (!BSTSingletonSDMBase_pinstanceS_255)
        BSTSingletonSDMBase_pinstanceS_255 = LooksMenuEventHelper_ctor(&BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_39

// @f4 0x140d4e7e0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_40 {
extern void* BSTSingletonSDMBase_pinstanceS_262;
void* BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create();

void BSTSingletonSDMBase_InitSDM_Main_40()
{
    if (BSTSingletonSDMBase_pinstanceS_262 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_262 = BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create();
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_40

// @f4 0x140d4e800
namespace ns_BSTSingletonSDMBase_InitSDM_Main_41 {
extern unsigned char BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main_3[];
extern unsigned char cBuffer_24_Main_2[];
extern void* BSTSingletonSDMBase_pinstanceS_264;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDMBase_InitSDM_Main_41()
{
    if (BSTSingletonSDMBase_pinstanceS_264 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_264 = BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(cBuffer_8_Main_3);
        BSTArrayBase_ctor(cBuffer_24_Main_2);
        BSTSingletonSDMBase_pinstanceS_264 = BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_41

// @f4 0x140d4e850
namespace ns_BSTSingletonSDMBase_InitSDM_Main_42 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_261;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_171;
Singleton* NonActorMagicCaster_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_42()
{
    if (!BSTSingletonSDMBase_pinstanceS_261)
        BSTSingletonSDMBase_pinstanceS_261 = NonActorMagicCaster_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_171);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_42

// @f4 0x140d4e880
namespace ns_BSTSingletonSDMBase_InitSDM_Main_43 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_42;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_Projectile_Manager_QBuffer_cBuffer;
Singleton* Projectile_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_43()
{
    if (!BSTSingletonSDMBase_pinstanceS_42)
        BSTSingletonSDMBase_pinstanceS_42 = Projectile_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_Projectile_Manager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_43

// @f4 0x140d4e8b0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_44 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_37;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MenuControls_QBuffer_cBuffer;
Singleton* MenuControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_44()
{
    if (!BSTSingletonSDMBase_pinstanceS_37)
        BSTSingletonSDMBase_pinstanceS_37 = MenuControls_ctor(&BSTSingletonSDMOpStaticBuffer_MenuControls_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_44

// @f4 0x140d4e8e0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_45 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_254;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MenuCursor_QBuffer_cBuffer;
Singleton* MenuCursor_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_45()
{
    if (!BSTSingletonSDMBase_pinstanceS_254)
        BSTSingletonSDMBase_pinstanceS_254 = MenuCursor_ctor(&BSTSingletonSDMOpStaticBuffer_MenuCursor_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_45

// @f4 0x140d4e910
namespace ns_BSTSingletonSDMBase_InitSDM_Main_46 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_7;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MenuTopicManager_QBuffer_cBuffer;
Singleton* MenuTopicManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_46()
{
    if (!BSTSingletonSDMBase_pinstanceS_7)
        BSTSingletonSDMBase_pinstanceS_7 = MenuTopicManager_ctor(&BSTSingletonSDMOpStaticBuffer_MenuTopicManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_46

// @f4 0x140d4e940
namespace ns_BSTSingletonSDMBase_InitSDM_Main_47 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_39;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MessageMenuManager_QBuffer_cBuffer;
Singleton* MessageMenuManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_47()
{
    if (!BSTSingletonSDMBase_pinstanceS_39)
        BSTSingletonSDMBase_pinstanceS_39 = MessageMenuManager_ctor(&BSTSingletonSDMOpStaticBuffer_MessageMenuManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_47

// @f4 0x140d4e970
namespace ns_BSTSingletonSDMBase_InitSDM_Main_48 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_267;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MovementAvoidBoxManager_QBuffer_cBuffer;
Singleton* MovementAvoidBoxManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_48()
{
    if (!BSTSingletonSDMBase_pinstanceS_267)
        BSTSingletonSDMBase_pinstanceS_267 = MovementAvoidBoxManager_ctor(&BSTSingletonSDMOpStaticBuffer_MovementAvoidBoxManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_48

// @f4 0x140d4e9a0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_49 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_265;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MovementAvoidanceManager_QBuffer_cBuffer;
Singleton* MovementAvoidanceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_49()
{
    if (!BSTSingletonSDMBase_pinstanceS_265)
        BSTSingletonSDMBase_pinstanceS_265 = MovementAvoidanceManager_ctor(&BSTSingletonSDMOpStaticBuffer_MovementAvoidanceManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_49

// @f4 0x140d4e9d0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_50 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_268;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_168;
Singleton* MovementNavmeshBoundsManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_50()
{
    if (!BSTSingletonSDMBase_pinstanceS_268)
        BSTSingletonSDMBase_pinstanceS_268 = MovementNavmeshBoundsManager_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_168);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_50

// @f4 0x140d4ea00
namespace ns_BSTSingletonSDMBase_InitSDM_Main_51 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_221;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MultiActivateManager_QBuffer_cBuffer;
Singleton* MultiActivateManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_51()
{
    if (!BSTSingletonSDMBase_pinstanceS_221)
        BSTSingletonSDMBase_pinstanceS_221 = MultiActivateManager_ctor(&BSTSingletonSDMOpStaticBuffer_MultiActivateManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_51

// @f4 0x140d4ea30
namespace ns_BSTSingletonSDMBase_InitSDM_Main_52 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_41;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_NavMeshObstacleManager_QBuffer_cBuffer;
Singleton* NavMeshObstacleManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_52()
{
    if (!BSTSingletonSDMBase_pinstanceS_41)
        BSTSingletonSDMBase_pinstanceS_41 = NavMeshObstacleManager_ctor(&BSTSingletonSDMOpStaticBuffer_NavMeshObstacleManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_52

// @f4 0x140d4ea60
namespace ns_BSTSingletonSDMBase_InitSDM_Main_53 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_3;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_Pathing_QBuffer_cBuffer;
Singleton* Pathing_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_53()
{
    if (!BSTSingletonSDMBase_pinstanceS_3)
        BSTSingletonSDMBase_pinstanceS_3 = Pathing_ctor(&BSTSingletonSDMOpStaticBuffer_Pathing_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_53

// @f4 0x140d4ea90
namespace ns_BSTSingletonSDMBase_InitSDM_Main_54 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_40;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PipboyDataManager_QBuffer_cBuffer;
Singleton* PipboyDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_54()
{
    if (!BSTSingletonSDMBase_pinstanceS_40)
        BSTSingletonSDMBase_pinstanceS_40 = PipboyDataManager_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyDataManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_54

// @f4 0x140d4eac0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_55 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_76;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PipboyManager_QBuffer_cBuffer;
Singleton* PipboyManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_55()
{
    if (!BSTSingletonSDMBase_pinstanceS_76)
        BSTSingletonSDMBase_pinstanceS_76 = PipboyManager_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_55

// @f4 0x140d4eaf0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_56 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_85;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PlayerControls_QBuffer_cBuffer;
Singleton* PlayerControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_56()
{
    if (!BSTSingletonSDMBase_pinstanceS_85)
        BSTSingletonSDMBase_pinstanceS_85 = PlayerControls_ctor(&BSTSingletonSDMOpStaticBuffer_PlayerControls_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_56

// @f4 0x140d4eb20
namespace ns_BSTSingletonSDMBase_InitSDM_Main_57 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_15;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ProcessLists_QBuffer_cBuffer;
Singleton* ProcessLists_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_57()
{
    if (!BSTSingletonSDMBase_pinstanceS_15)
        BSTSingletonSDMBase_pinstanceS_15 = ProcessLists_ctor(&BSTSingletonSDMOpStaticBuffer_ProcessLists_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_57

// @f4 0x140d4eb50
namespace ns_BSTSingletonSDMBase_InitSDM_Main_58 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_115;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_StaticAvoidNodeManager_QBuffer_cBuffer;
Singleton* StaticAvoidNodeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_58()
{
    if (!BSTSingletonSDMBase_pinstanceS_115)
        BSTSingletonSDMBase_pinstanceS_115 = StaticAvoidNodeManager_ctor(&BSTSingletonSDMOpStaticBuffer_StaticAvoidNodeManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_58

// @f4 0x140d4eb80
namespace ns_BSTSingletonSDMBase_InitSDM_Main_59 {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int cBuffer_32_Main_2;
extern unsigned char BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main_4[];
extern unsigned char cBuffer_24_Main_3[];
extern unsigned char cBuffer_40_Main_2[];
extern void* BSTSingletonSDMBase_pinstanceS_38;
void BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDMBase_InitSDM_Main_59()
{
    if (BSTSingletonSDMBase_pinstanceS_38 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_38 = BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(cBuffer_8_Main_4);
        BSTArrayBase_ctor(cBuffer_24_Main_3);
        cBuffer_32_Main_2 = BSUntypedPointerHandle_21_5_hNull;
        BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(cBuffer_40_Main_2);
        BSTSingletonSDMBase_pinstanceS_38 = BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_59

// @f4 0x140d4ebf0
namespace ns_BSTSingletonSDMBase_InitSDM_Main_60 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_291;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_UI3DSceneManager_QBuffer_cBuffer;
Singleton* UI3DSceneManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_60()
{
    if (!BSTSingletonSDMBase_pinstanceS_291)
        BSTSingletonSDMBase_pinstanceS_291 = UI3DSceneManager_ctor(&BSTSingletonSDMOpStaticBuffer_UI3DSceneManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_60

// @f4 0x140d4ec20
namespace ns_BSTSingletonSDMBase_InitSDM_Main_61 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_270;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_UIBlurManager_QBuffer_cBuffer;
Singleton* UIBlurManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_61()
{
    if (!BSTSingletonSDMBase_pinstanceS_270)
        BSTSingletonSDMBase_pinstanceS_270 = UIBlurManager_ctor(&BSTSingletonSDMOpStaticBuffer_UIBlurManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_61

// @f4 0x140d4ec50
namespace ns_BSTSingletonSDMBase_InitSDM_Main_62 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_83;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_UISaveLoadManager_QBuffer_cBuffer;
Singleton* UISaveLoadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_62()
{
    if (!BSTSingletonSDMBase_pinstanceS_83)
        BSTSingletonSDMBase_pinstanceS_83 = UISaveLoadManager_ctor(&BSTSingletonSDMOpStaticBuffer_UISaveLoadManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_62

// @f4 0x140d4ec80
namespace ns_BSTSingletonSDMBase_InitSDM_Main_63 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_57;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_VATS_QBuffer_cBuffer;
Singleton* VATS_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Main_63()
{
    if (!BSTSingletonSDMBase_pinstanceS_57)
        BSTSingletonSDMBase_pinstanceS_57 = VATS_ctor(&BSTSingletonSDMOpStaticBuffer_VATS_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Main_63

// @f4 0x140d4ecc0
namespace ns_BSAwardsSystemUtility_Initialize {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSAwardsSystemUtility_Initialize(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[3](arg0);
    char* value3 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[1](arg0);
}
}   // namespace ns_BSAwardsSystemUtility_Initialize

// @f4 0x140d4ed10
namespace ns_InitGameDataThread_IsActive {
void BSThread_Close(char*);
extern char* InitGameDataThread_pInstance;
extern void* imp_WaitForSingleObject;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool InitGameDataThread_IsActive()
{
    char* value1 = InitGameDataThread_pInstance;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x50));
        uint32_t result3 = reinterpret_cast<uint32_t (*)(char*, uint32_t)>(imp_WaitForSingleObject)(value2, 0);
        if (result3 == 0) {
            char* value4 = InitGameDataThread_pInstance;
            BSThread_Close(value4);
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace ns_InitGameDataThread_IsActive

// @f4 0x140d4ed80
namespace ns_BSPackedTaskQueue_Kill {
class Enumerator {
public:
    virtual ~Enumerator();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual bool Next(void* item);

    void BSPackedTaskQueue_Kill();
};

// Steps the enumerator to its end, discarding every item.
void Enumerator::BSPackedTaskQueue_Kill()
{
    char item[0x80];
    memset(item, 0, sizeof(item));
    while (Next(item)) {
    }
}
}   // namespace ns_BSPackedTaskQueue_Kill

// @f4 0x140d4edc0
namespace ns_BSTSingletonSDM_KillSDM_Main {
extern void* BSTSingletonSDMBase_pinstanceS_290;
void MovementControllerSetDescriptions_dtor(void*);

void BSTSingletonSDM_KillSDM_Main()
{
    if (BSTSingletonSDMBase_pinstanceS_290 != 0)
    {
        MovementControllerSetDescriptions_dtor(BSTSingletonSDMBase_pinstanceS_290);
        BSTSingletonSDMBase_pinstanceS_290 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main

// @f4 0x140d4edf0
namespace ns_BSTSingletonSDM_ActorEquipManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern "C" {
    void BSTEventSource_ActorEquipManagerEvent_Event_dtor(void* arg1);
}

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_71;
}

void BSTSingletonSDM_ActorEquipManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    uint64_t val = BSTSingletonSDMBase_pinstanceS_71;

    if (val != 0)
    {
        BSTEventSource_ActorEquipManagerEvent_Event_dtor((void*)((uint8_t*)val + 8));
        BSTSingletonSDMBase_pinstanceS_71 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_ActorEquipManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4ee20
namespace ns_BSTSingletonSDM_ActorMediator_BSTSingletonSDMOpStaticBuffer_KillSDM {
// ActorMediator: the singleton object (destroyed through its virtual destructor).
class ActorMediator {
public:
    virtual ~ActorMediator();
};

extern ActorMediator* BSTSingletonSDMBase_pinstanceS_287_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<ActorMediator,BSTSingletonSDMOpStaticBuffer>
struct ActorMediatorSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ActorMediatorSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_287_global) {
        BSTSingletonSDMBase_pinstanceS_287_global->~ActorMediator();
        BSTSingletonSDMBase_pinstanceS_287_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_ActorMediator_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4ee50
namespace ns_BSTSingletonSDM_AnimationObjects_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_70;
void AnimationObjects_dtor(void*);

void BSTSingletonSDM_AnimationObjects_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_70 != 0)
    {
        AnimationObjects_dtor(BSTSingletonSDMBase_pinstanceS_70);
        BSTSingletonSDMBase_pinstanceS_70 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_AnimationObjects_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4ee80
namespace ns_BSTSingletonSDM_KillSDM_Main_2 {
extern void* BSTSingletonSDMBase_pinstanceS_110;
void AttractionObjectLOSManager_dtor(void*);

void BSTSingletonSDM_KillSDM_Main_2()
{
    if (BSTSingletonSDMBase_pinstanceS_110 != 0)
    {
        AttractionObjectLOSManager_dtor(BSTSingletonSDMBase_pinstanceS_110);
        BSTSingletonSDMBase_pinstanceS_110 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_2

// @f4 0x140d4eec0
namespace ns_BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_48;
void BGSDecalManager_dtor(void*);

void BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_48 != 0)
    {
        BGSDecalManager_dtor(BSTSingletonSDMBase_pinstanceS_48);
        BSTSingletonSDMBase_pinstanceS_48 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4eef0
namespace ns_BSTSingletonSDM_KillSDM_Main_3 {
extern void* BSTSingletonSDMBase_pinstanceS_50;
void BGSDismembermentManager_dtor(void*);

void BSTSingletonSDM_KillSDM_Main_3()
{
    if (BSTSingletonSDMBase_pinstanceS_50 != 0)
    {
        BGSDismembermentManager_dtor(BSTSingletonSDMBase_pinstanceS_50);
        BSTSingletonSDMBase_pinstanceS_50 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_3

// @f4 0x140d4ef20
namespace ns_BSTSingletonSDM_BGSFootstepManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
// BGSFootstepManager: the singleton object (destroyed through its virtual destructor).
class BGSFootstepManager {
public:
    virtual ~BGSFootstepManager();
};

extern BGSFootstepManager* BSTSingletonSDMBase_pinstanceS_288_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer>
struct BGSFootstepManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSFootstepManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_288_global) {
        BSTSingletonSDMBase_pinstanceS_288_global->~BGSFootstepManager();
        BSTSingletonSDMBase_pinstanceS_288_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BGSFootstepManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4ef50
namespace ns_BSTSingletonSDM_BGSGrassManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_29;
void BGSGrassManager_dtor(void*);

void BSTSingletonSDM_BGSGrassManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_29 != 0)
    {
        BGSGrassManager_dtor(BSTSingletonSDMBase_pinstanceS_29);
        BSTSingletonSDMBase_pinstanceS_29 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_BGSGrassManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4ef80
namespace ns_BSTSingletonSDM_BGSImpactManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
// BGSImpactManager: the singleton object (destroyed through its virtual destructor).
class BGSImpactManager {
public:
    virtual ~BGSImpactManager();
};

extern BGSImpactManager* BSTSingletonSDMBase_pinstanceS_79_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSImpactManager,BSTSingletonSDMOpStaticBuffer>
struct BGSImpactManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSImpactManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_79_global) {
        BSTSingletonSDMBase_pinstanceS_79_global->~BGSImpactManager();
        BSTSingletonSDMBase_pinstanceS_79_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BGSImpactManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4efb0
namespace ns_BSTSingletonSDM_KillSDM_Main_4 {
extern void* BSTSingletonSDMBase_pinstanceS_49;
void BGSInventoryInterface_dtor(void*);

void BSTSingletonSDM_KillSDM_Main_4()
{
    if (BSTSingletonSDMBase_pinstanceS_49 != 0)
    {
        BGSInventoryInterface_dtor(BSTSingletonSDMBase_pinstanceS_49);
        BSTSingletonSDMBase_pinstanceS_49 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_4

// @f4 0x140d4efe0
namespace ns_BSTSingletonSDM_KillSDM_Main_5 {
extern "C" void BSTScatterTableBase_dtor_Main_2(void* self);
extern "C" void BSTScatterTableBase_dtor_Main(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_5;

extern "C" void BSTSingletonSDM_KillSDM_Main_5()
{
    void* p = BSTSingletonSDMBase_pinstanceS_5;
    if (p != nullptr) {
        BSTScatterTableBase_dtor_Main_2(reinterpret_cast<uint8_t*>(p) + 0x48);
        BSTScatterTableBase_dtor_Main(reinterpret_cast<uint8_t*>(p) + 0x18);
        BSTSingletonSDMBase_pinstanceS_5 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_5

// @f4 0x140d4f020
namespace ns_BSTSingletonSDM_KillSDM_Main_6 {
// BSTSingletonSDM_KillSDM_Main_6: tears down the object that BSTSingletonSDMBase_pinstanceS_93 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* BSTSingletonSDMBase_pinstanceS_93;

void BSTSingletonSDM_KillSDM_Main_6()
{
    if (BSTSingletonSDMBase_pinstanceS_93)
    {
        BSTSingletonSDMBase_pinstanceS_93->~ItemRegistry();
        BSTSingletonSDMBase_pinstanceS_93 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_6

// @f4 0x140d4f070
namespace ns_BSTSingletonSDM_BGSStoryManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
// BGSStoryManager: the singleton object (destroyed through its virtual destructor).
class BGSStoryManager {
public:
    virtual ~BGSStoryManager();
};

extern BGSStoryManager* BSTSingletonSDMBase_pinstanceS_43;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSStoryManager,BSTSingletonSDMOpStaticBuffer>
struct BGSStoryManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_43) {
        BSTSingletonSDMBase_pinstanceS_43->~BGSStoryManager();
        BSTSingletonSDMBase_pinstanceS_43 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BGSStoryManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f0a0
namespace ns_BSTSingletonSDM_BGSStoryTeller_BSTSingletonSDMOpStaticBuffer_KillSDM {
// BGSStoryTeller: the singleton object (destroyed through its virtual destructor).
class BGSStoryTeller {
public:
    virtual ~BGSStoryTeller();
};

extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_19;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer>
struct BGSStoryTellerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryTellerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_19) {
        BSTSingletonSDMBase_pinstanceS_19->~BGSStoryTeller();
        BSTSingletonSDMBase_pinstanceS_19 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BGSStoryTeller_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f0d0
namespace ns_BSTSingletonSDM_BSFaceGenManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_24;
void BSFaceGenManager_dtor(void*);

void BSTSingletonSDM_BSFaceGenManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_24 != 0)
    {
        BSFaceGenManager_dtor(BSTSingletonSDMBase_pinstanceS_24);
        BSTSingletonSDMBase_pinstanceS_24 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_BSFaceGenManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f110
namespace ns_BSTSingletonSDM_BSIdleInputWatcher_BSTSingletonSDMOpStaticBuffer_KillSDM {
struct SubObject
{
    virtual void unknown000(bool value);
};

struct Container
{
    uint8_t unknown000[0x10];
    SubObject unknown010;
};

extern Container* BSTSingletonSDMBase_pinstanceS_111;

void BSTSingletonSDM_BSIdleInputWatcher_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    Container* object = BSTSingletonSDMBase_pinstanceS_111;
    if (object != NULL)
    {
        object->unknown010.unknown000(false);
        BSTSingletonSDMBase_pinstanceS_111 = NULL;
    }
}
}   // namespace ns_BSTSingletonSDM_BSIdleInputWatcher_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f140
namespace ns_BSTSingletonSDM_KillSDM_Main_7 {
extern void* BSTSingletonSDMBase_pinstanceS_116;
void BSInputDeviceManager_dtor(void*);

void BSTSingletonSDM_KillSDM_Main_7()
{
    if (BSTSingletonSDMBase_pinstanceS_116 != 0)
    {
        BSInputDeviceManager_dtor(BSTSingletonSDMBase_pinstanceS_116);
        BSTSingletonSDMBase_pinstanceS_116 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_7

// @f4 0x140d4f170
namespace ns_BSTSingletonSDM_KillSDM_Main_8 {
extern void* BSTSingletonSDMBase_pinstanceS_20;
void BSInputEnableManager_dtor(void*);

void BSTSingletonSDM_KillSDM_Main_8()
{
    if (BSTSingletonSDMBase_pinstanceS_20 != 0)
    {
        BSInputEnableManager_dtor(BSTSingletonSDMBase_pinstanceS_20);
        BSTSingletonSDMBase_pinstanceS_20 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_8

// @f4 0x140d4f1a0
namespace ns_BSTSingletonSDM_BSMaterialManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_74;
void BSMaterialManager_dtor(void*);

void BSTSingletonSDM_BSMaterialManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_74 != 0)
    {
        BSMaterialManager_dtor(BSTSingletonSDMBase_pinstanceS_74);
        BSTSingletonSDMBase_pinstanceS_74 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_BSMaterialManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f1d0
namespace ns_BSTSingletonSDM_BSPathEventManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
// BSPathEventManager: the singleton object (destroyed through its virtual destructor).
class BSPathEventManager {
public:
    virtual ~BSPathEventManager();
};

extern BSPathEventManager* BSTSingletonSDMBase_pinstanceS_285;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSPathEventManager,BSTSingletonSDMOpStaticBuffer>
struct BSPathEventManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPathEventManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_285) {
        BSTSingletonSDMBase_pinstanceS_285->~BSPathEventManager();
        BSTSingletonSDMBase_pinstanceS_285 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BSPathEventManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f200
namespace ns_BSTSingletonSDM_KillSDM_Main_9 {
extern void* BSTSingletonSDMBase_pinstanceS_286;
void BSResourceReloadManager_dtor(void*);

void BSTSingletonSDM_KillSDM_Main_9()
{
    if (BSTSingletonSDMBase_pinstanceS_286 != 0)
    {
        BSResourceReloadManager_dtor(BSTSingletonSDMBase_pinstanceS_286);
        BSTSingletonSDMBase_pinstanceS_286 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_9

// @f4 0x140d4f230
namespace ns_BSTSingletonSDM_BSScaleformManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
// BSScaleformManager: the singleton object (destroyed through its virtual destructor).
class BSScaleformManager {
public:
    virtual ~BSScaleformManager();
};

extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_52;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSScaleformManager,BSTSingletonSDMOpStaticBuffer>
struct BSScaleformManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSScaleformManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_52) {
        BSTSingletonSDMBase_pinstanceS_52->~BSScaleformManager();
        BSTSingletonSDMBase_pinstanceS_52 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BSScaleformManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f260
namespace ns_BSTSingletonSDM_KillSDM_Main_10 {
extern void* BSTSingletonSDMBase_pinstanceS_266;
void BSThreadStagesManager_dtor(void*);

void BSTSingletonSDM_KillSDM_Main_10()
{
    if (BSTSingletonSDMBase_pinstanceS_266 != 0)
    {
        BSThreadStagesManager_dtor(BSTSingletonSDMBase_pinstanceS_266);
        BSTSingletonSDMBase_pinstanceS_266 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_10

// @f4 0x140d4f290
namespace ns_BSTSingletonSDM_BSTreeManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_25;
void BSTreeManager_dtor(void*);

void BSTSingletonSDM_BSTreeManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_25 != 0)
    {
        BSTreeManager_dtor(BSTSingletonSDMBase_pinstanceS_25);
        BSTSingletonSDMBase_pinstanceS_25 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_BSTreeManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f2c0
namespace ns_BSTSingletonSDM_KillSDM_Main_11 {
extern void* BSTSingletonSDMBase_pinstanceS_119;
void BackgroundScreenModel_dtor(void*);

void BSTSingletonSDM_KillSDM_Main_11()
{
    if (BSTSingletonSDMBase_pinstanceS_119 != 0)
    {
        BackgroundScreenModel_dtor(BSTSingletonSDMBase_pinstanceS_119);
        BSTSingletonSDMBase_pinstanceS_119 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_11

// @f4 0x140d4f2f0
namespace ns_BSTSingletonSDM_Calendar_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_34;
void Calendar_dtor(void*);

void BSTSingletonSDM_Calendar_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_34 != 0)
    {
        Calendar_dtor(BSTSingletonSDMBase_pinstanceS_34);
        BSTSingletonSDMBase_pinstanceS_34 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_Calendar_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f320
namespace ns_BSTSingletonSDM_KillSDM_Main_12 {
// CharacterCollisionHandler: the singleton object (destroyed through its virtual destructor).
class CharacterCollisionHandler {
public:
    virtual ~CharacterCollisionHandler();
};

extern CharacterCollisionHandler* BSTSingletonSDMBase_pinstanceS_289;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer>
struct CharacterCollisionHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CharacterCollisionHandlerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_289) {
        BSTSingletonSDMBase_pinstanceS_289->~CharacterCollisionHandler();
        BSTSingletonSDMBase_pinstanceS_289 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_12

// @f4 0x140d4f350
namespace ns_BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_75;
void CombatManager_dtor(void*);

void BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_75 != 0)
    {
        CombatManager_dtor(BSTSingletonSDMBase_pinstanceS_75);
        BSTSingletonSDMBase_pinstanceS_75 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f380
namespace ns_BSTSingletonSDM_ConsoleLog_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_54;
void ConsoleLog_dtor(void*);

void BSTSingletonSDM_ConsoleLog_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_54 != 0)
    {
        ConsoleLog_dtor(BSTSingletonSDMBase_pinstanceS_54);
        BSTSingletonSDMBase_pinstanceS_54 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_ConsoleLog_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f3b0
namespace ns_BSTSingletonSDM_ControlMap_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_84;
void ControlMap_dtor(void*);

void BSTSingletonSDM_ControlMap_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_84 != 0)
    {
        ControlMap_dtor(BSTSingletonSDMBase_pinstanceS_84);
        BSTSingletonSDMBase_pinstanceS_84 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_ControlMap_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f3e0
namespace ns_BSTSingletonSDM_DynamicNavmesh_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_55;
void DynamicNavmesh_dtor(void*);

void BSTSingletonSDM_DynamicNavmesh_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_55 != 0)
    {
        DynamicNavmesh_dtor(BSTSingletonSDMBase_pinstanceS_55);
        BSTSingletonSDMBase_pinstanceS_55 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_DynamicNavmesh_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f410
namespace ns_BSTSingletonSDM_KillSDM_Main_13 {
// FOCollisionListener: the singleton object (destroyed through its virtual destructor).
class FOCollisionListener {
public:
    virtual ~FOCollisionListener();
};

extern FOCollisionListener* BSTSingletonSDMBase_pinstanceS_36;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<FOCollisionListener,BSTSingletonSDMOpStaticBuffer>
struct FOCollisionListenerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FOCollisionListenerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_36) {
        BSTSingletonSDMBase_pinstanceS_36->~FOCollisionListener();
        BSTSingletonSDMBase_pinstanceS_36 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_13

// @f4 0x140d4f440
namespace ns_BSTSingletonSDM_FavoritesManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_121;

void BSTSingletonSDM_FavoritesManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
	if (BSTSingletonSDMBase_pinstanceS_121)
	{
		reinterpret_cast<Virtual1*>(BSTSingletonSDMBase_pinstanceS_121 + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_121 = 0;
	}
}
}   // namespace ns_BSTSingletonSDM_FavoritesManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f470
namespace ns_BSTSingletonSDM_FlatScreenModel_BSTSingletonSDMOpStaticBuffer_KillSDM {
// FlatScreenModel: the singleton object (destroyed through its virtual destructor).
class FlatScreenModel {
public:
    virtual ~FlatScreenModel();
};

extern FlatScreenModel* BSTSingletonSDMBase_pinstanceS_124;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<FlatScreenModel,BSTSingletonSDMOpStaticBuffer>
struct FlatScreenModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FlatScreenModelSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_124) {
        BSTSingletonSDMBase_pinstanceS_124->~FlatScreenModel();
        BSTSingletonSDMBase_pinstanceS_124 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_FlatScreenModel_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f4a0
namespace ns_BSTSingletonSDM_GameUIModel_BSTSingletonSDMOpStaticBuffer_KillSDM {
// GameUIModel: the singleton object (destroyed through its virtual destructor).
class GameUIModel {
public:
    virtual ~GameUIModel();
};

extern GameUIModel* BSTSingletonSDMBase_pinstanceS_172;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameUIModel,BSTSingletonSDMOpStaticBuffer>
struct GameUIModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameUIModelSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_172) {
        BSTSingletonSDMBase_pinstanceS_172->~GameUIModel();
        BSTSingletonSDMBase_pinstanceS_172 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_GameUIModel_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f4d0
namespace ns_BSTSingletonSDM_GameVM_BSTSingletonSDMOpStaticBuffer_KillSDM {
// GameVM: the singleton object (destroyed through its virtual destructor).
class GameVM {
public:
    virtual ~GameVM();
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_45;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameVM,BSTSingletonSDMOpStaticBuffer>
struct GameVMSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameVMSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_45) {
        BSTSingletonSDMBase_pinstanceS_45->~GameVM();
        BSTSingletonSDMBase_pinstanceS_45 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_GameVM_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f500
namespace ns_BSTSingletonSDM_HUDScreenModel_BSTSingletonSDMOpStaticBuffer_KillSDM {
// HUDScreenModel: the singleton object (destroyed through its virtual destructor).
class HUDScreenModel {
public:
    virtual ~HUDScreenModel();
};

extern HUDScreenModel* BSTSingletonSDMBase_pinstanceS_126;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<HUDScreenModel,BSTSingletonSDMOpStaticBuffer>
struct HUDScreenModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HUDScreenModelSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_126) {
        BSTSingletonSDMBase_pinstanceS_126->~HUDScreenModel();
        BSTSingletonSDMBase_pinstanceS_126 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_HUDScreenModel_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f530
namespace ns_BSTSingletonSDM_HelpMessageManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_78;

void BSTSingletonSDM_HelpMessageManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
	if (BSTSingletonSDMBase_pinstanceS_78)
	{
		reinterpret_cast<Virtual1*>(BSTSingletonSDMBase_pinstanceS_78 + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_78 = 0;
	}
}
}   // namespace ns_BSTSingletonSDM_HelpMessageManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f560
namespace ns_BSTSingletonSDM_KillSDM_Main_14 {
// HolotapeDataManager: the singleton object (destroyed through its virtual destructor).
class HolotapeDataManager {
public:
    virtual ~HolotapeDataManager();
};

extern HolotapeDataManager* BSTSingletonSDMBase_pinstanceS_257;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer>
struct HolotapeDataManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HolotapeDataManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_257) {
        BSTSingletonSDMBase_pinstanceS_257->~HolotapeDataManager();
        BSTSingletonSDMBase_pinstanceS_257 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_14

// @f4 0x140d4f590
namespace ns_BSTSingletonSDM_KillSDM_Main_15 {
extern "C" {
    void BSTEventSource_LooksMenuEvent_dtor(void* arg1);
}

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_255;
}

void BSTSingletonSDM_KillSDM_Main_12()
{
    uint64_t val = BSTSingletonSDMBase_pinstanceS_255;

    if (val != 0)
    {
        BSTEventSource_LooksMenuEvent_dtor((void*)((uint8_t*)val + 8));
        BSTSingletonSDMBase_pinstanceS_255 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_15

// @f4 0x140d4f5c0
namespace ns_BSTSingletonSDM_MainCullingCamera_BSTSingletonSDMOpStaticBuffer_KillSDM {
// `anonymous_namespace'::MainCullingCamera: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_MainCullingCamera {
public:
    virtual ~Anonymous_namespace_MainCullingCamera();
};

extern Anonymous_namespace_MainCullingCamera* BSTSingletonSDMBase_pinstanceS_292;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::MainCullingCamera,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_MainCullingCameraSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_MainCullingCameraSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_292) {
        BSTSingletonSDMBase_pinstanceS_292->~Anonymous_namespace_MainCullingCamera();
        BSTSingletonSDMBase_pinstanceS_292 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_MainCullingCamera_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f5f0
namespace ns_BSTSingletonSDM_Explosion_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_262;
void Explosion_Manager_dtor(void*);

void BSTSingletonSDM_Explosion_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_262 != 0)
    {
        Explosion_Manager_dtor(BSTSingletonSDMBase_pinstanceS_262);
        BSTSingletonSDMBase_pinstanceS_262 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_Explosion_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f620
namespace ns_BSTSingletonSDM_Hazard_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct ArrayOwner {
    void* unk00;
    PointerArray items;
};

extern ArrayOwner* BSTSingletonSDMBase_pinstanceS_264;

// Tears down the owner's array and clears the global pointer to it.
void BSTSingletonSDM_Hazard_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    ArrayOwner* owner = BSTSingletonSDMBase_pinstanceS_264;
    if (owner) {
        owner->items.Destroy();
        BSTSingletonSDMBase_pinstanceS_264 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_Hazard_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f670
namespace ns_BSTSingletonSDM_KillSDM_Main_16 {
// BSTSingletonSDM_KillSDM_Main_13: tears down the object that BSTSingletonSDMBase_pinstanceS_261 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* BSTSingletonSDMBase_pinstanceS_261;

void BSTSingletonSDM_KillSDM_Main_13()
{
    if (BSTSingletonSDMBase_pinstanceS_261)
    {
        BSTSingletonSDMBase_pinstanceS_261->~ItemRegistry();
        BSTSingletonSDMBase_pinstanceS_261 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_16

// @f4 0x140d4f6c0
namespace ns_BSTSingletonSDM_Projectile_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_42;
void Projectile_Manager_dtor(void*);

void BSTSingletonSDM_Projectile_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_42 != 0)
    {
        Projectile_Manager_dtor(BSTSingletonSDMBase_pinstanceS_42);
        BSTSingletonSDMBase_pinstanceS_42 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_Projectile_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f6f0
namespace ns_BSTSingletonSDM_MenuControls_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_37;
void MenuControls_dtor(void*);

void BSTSingletonSDM_MenuControls_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_37 != 0)
    {
        MenuControls_dtor(BSTSingletonSDMBase_pinstanceS_37);
        BSTSingletonSDMBase_pinstanceS_37 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_MenuControls_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f720
namespace ns_BSTSingletonSDM_MenuCursor_BSTSingletonSDMOpStaticBuffer_KillSDM {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_254;

void BSTSingletonSDM_MenuCursor_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
	if (BSTSingletonSDMBase_pinstanceS_254)
	{
		reinterpret_cast<Virtual1*>(BSTSingletonSDMBase_pinstanceS_254 + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_254 = 0;
	}
}
}   // namespace ns_BSTSingletonSDM_MenuCursor_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f750
namespace ns_BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
// MenuTopicManager: the singleton object (destroyed through its virtual destructor).
class MenuTopicManager {
public:
    virtual ~MenuTopicManager();
};

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_7;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<MenuTopicManager,BSTSingletonSDMOpStaticBuffer>
struct MenuTopicManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MenuTopicManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_7) {
        BSTSingletonSDMBase_pinstanceS_7->~MenuTopicManager();
        BSTSingletonSDMBase_pinstanceS_7 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f780
namespace ns_BSTSingletonSDM_MessageMenuManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_39;
void MessageMenuManager_dtor(void*);

void BSTSingletonSDM_MessageMenuManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_39 != 0)
    {
        MessageMenuManager_dtor(BSTSingletonSDMBase_pinstanceS_39);
        BSTSingletonSDMBase_pinstanceS_39 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_MessageMenuManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f7b0
namespace ns_BSTSingletonSDM_KillSDM_Main_17 {
extern void* BSTSingletonSDMBase_pinstanceS_267;
void MovementAvoidBoxManager_dtor(void*);

void BSTSingletonSDM_KillSDM_Main_14()
{
    if (BSTSingletonSDMBase_pinstanceS_267 != 0)
    {
        MovementAvoidBoxManager_dtor(BSTSingletonSDMBase_pinstanceS_267);
        BSTSingletonSDMBase_pinstanceS_267 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_17

// @f4 0x140d4f7e0
namespace ns_BSTSingletonSDM_KillSDM_Main_18 {
// MovementAvoidanceManager: the singleton object (destroyed through its virtual destructor).
class MovementAvoidanceManager {
public:
    virtual ~MovementAvoidanceManager();
};

extern MovementAvoidanceManager* BSTSingletonSDMBase_pinstanceS_265;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer>
struct MovementAvoidanceManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MovementAvoidanceManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_265) {
        BSTSingletonSDMBase_pinstanceS_265->~MovementAvoidanceManager();
        BSTSingletonSDMBase_pinstanceS_265 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_18

// @f4 0x140d4f810
namespace ns_BSTSingletonSDM_KillSDM_Main_19 {
extern void* BSTSingletonSDMBase_pinstanceS_268;
void MovementNavmeshBoundsManager_dtor(void*);

void BSTSingletonSDM_KillSDM_Main_15()
{
    if (BSTSingletonSDMBase_pinstanceS_268 != 0)
    {
        MovementNavmeshBoundsManager_dtor(BSTSingletonSDMBase_pinstanceS_268);
        BSTSingletonSDMBase_pinstanceS_268 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_19

// @f4 0x140d4f840
namespace ns_BSTSingletonSDM_KillSDM_Main_20 {
// MultiActivateManager: the singleton object (destroyed through its virtual destructor).
class MultiActivateManager {
public:
    virtual ~MultiActivateManager();
};

extern MultiActivateManager* BSTSingletonSDMBase_pinstanceS_221;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<MultiActivateManager,BSTSingletonSDMOpStaticBuffer>
struct MultiActivateManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MultiActivateManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_221) {
        BSTSingletonSDMBase_pinstanceS_221->~MultiActivateManager();
        BSTSingletonSDMBase_pinstanceS_221 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_20

// @f4 0x140d4f870
namespace ns_BSTSingletonSDM_KillSDM_Main_21 {
extern void* BSTSingletonSDMBase_pinstanceS_41;
void NavMeshObstacleManager_dtor(void*);

void BSTSingletonSDM_KillSDM_Main_16()
{
    if (BSTSingletonSDMBase_pinstanceS_41 != 0)
    {
        NavMeshObstacleManager_dtor(BSTSingletonSDMBase_pinstanceS_41);
        BSTSingletonSDMBase_pinstanceS_41 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_21

// @f4 0x140d4f8a0
namespace ns_BSTSingletonSDM_Pathing_BSTSingletonSDMOpStaticBuffer_KillSDM {
// Pathing: the singleton object (destroyed through its virtual destructor).
class Pathing {
public:
    virtual ~Pathing();
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_3;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<Pathing,BSTSingletonSDMOpStaticBuffer>
struct PathingSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PathingSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_3) {
        BSTSingletonSDMBase_pinstanceS_3->~Pathing();
        BSTSingletonSDMBase_pinstanceS_3 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_Pathing_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f8d0
namespace ns_BSTSingletonSDM_PipboyDataManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_40;
void PipboyDataManager_dtor(void*);

void BSTSingletonSDM_PipboyDataManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_40 != 0)
    {
        PipboyDataManager_dtor(BSTSingletonSDMBase_pinstanceS_40);
        BSTSingletonSDMBase_pinstanceS_40 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_PipboyDataManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f900
namespace ns_BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
// PipboyManager: the singleton object (destroyed through its virtual destructor).
class PipboyManager {
public:
    virtual ~PipboyManager();
};

extern PipboyManager* BSTSingletonSDMBase_pinstanceS_76;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PipboyManager,BSTSingletonSDMOpStaticBuffer>
struct PipboyManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_76) {
        BSTSingletonSDMBase_pinstanceS_76->~PipboyManager();
        BSTSingletonSDMBase_pinstanceS_76 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f930
namespace ns_BSTSingletonSDM_PlayerControls_BSTSingletonSDMOpStaticBuffer_KillSDM {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_85;

void BSTSingletonSDM_PlayerControls_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
	if (BSTSingletonSDMBase_pinstanceS_85)
	{
		reinterpret_cast<Virtual1*>(BSTSingletonSDMBase_pinstanceS_85 + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_85 = 0;
	}
}
}   // namespace ns_BSTSingletonSDM_PlayerControls_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f960
namespace ns_BSTSingletonSDM_ProcessLists_BSTSingletonSDMOpStaticBuffer_KillSDM {
// ProcessLists: the singleton object (destroyed through its virtual destructor).
class ProcessLists {
public:
    virtual ~ProcessLists();
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<ProcessLists,BSTSingletonSDMOpStaticBuffer>
struct ProcessListsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ProcessListsSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_15) {
        BSTSingletonSDMBase_pinstanceS_15->~ProcessLists();
        BSTSingletonSDMBase_pinstanceS_15 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_ProcessLists_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f990
namespace ns_BSTSingletonSDM_KillSDM_Main_22 {
// StaticAvoidNodeManager: the singleton object (destroyed through its virtual destructor).
class StaticAvoidNodeManager {
public:
    virtual ~StaticAvoidNodeManager();
};

extern StaticAvoidNodeManager* BSTSingletonSDMBase_pinstanceS_115;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer>
struct StaticAvoidNodeManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void StaticAvoidNodeManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_115) {
        BSTSingletonSDMBase_pinstanceS_115->~StaticAvoidNodeManager();
        BSTSingletonSDMBase_pinstanceS_115 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Main_22

// @f4 0x140d4f9c0
namespace ns_BSTSingletonSDM_SubtitleManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern "C" void* BSTSingletonSDMBase_pinstanceS_38;
extern "C" void BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(void* self);
extern "C" void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(void* self);

extern "C" void BSTSingletonSDM_SubtitleManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    void* p = BSTSingletonSDMBase_pinstanceS_38;
    if (p != nullptr) {
        BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(reinterpret_cast<uint8_t*>(p) + 0x28);
        BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(reinterpret_cast<uint8_t*>(p) + 8);
        BSTSingletonSDMBase_pinstanceS_38 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_SubtitleManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4fa00
namespace ns_BSTSingletonSDM_UI3DSceneManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_291;
void UI3DSceneManager_dtor(void*);

void BSTSingletonSDM_UI3DSceneManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_291 != 0)
    {
        UI3DSceneManager_dtor(BSTSingletonSDMBase_pinstanceS_291);
        BSTSingletonSDMBase_pinstanceS_291 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_UI3DSceneManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4fa30
namespace ns_BSTSingletonSDM_UI_BSTSingletonSDMOpStaticBuffer_KillSDM {
struct Object
{
    virtual void unknown000();
    virtual void unknown008(bool value);
};

extern Object* BSTSingletonSDMBase_pinstanceS_26;

void BSTSingletonSDM_UI_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    Object* object = BSTSingletonSDMBase_pinstanceS_26;
    if (object != NULL)
    {
        object->unknown008(false);
        BSTSingletonSDMBase_pinstanceS_26 = NULL;
    }
}
}   // namespace ns_BSTSingletonSDM_UI_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4fa60
namespace ns_BSTSingletonSDM_UIBlurManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
// UIBlurManager: the singleton object (destroyed through its virtual destructor).
class UIBlurManager {
public:
    virtual ~UIBlurManager();
};

extern UIBlurManager* BSTSingletonSDMBase_pinstanceS_270;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<UIBlurManager,BSTSingletonSDMOpStaticBuffer>
struct UIBlurManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UIBlurManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_270) {
        BSTSingletonSDMBase_pinstanceS_270->~UIBlurManager();
        BSTSingletonSDMBase_pinstanceS_270 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_UIBlurManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4fa90
namespace ns_BSTSingletonSDM_UIMessageQueue_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_35;
void UIMessageQueue_dtor(void*);

void BSTSingletonSDM_UIMessageQueue_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_35 != 0)
    {
        UIMessageQueue_dtor(BSTSingletonSDMBase_pinstanceS_35);
        BSTSingletonSDMBase_pinstanceS_35 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_UIMessageQueue_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4fac0
namespace ns_BSTSingletonSDM_UISaveLoadManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
// UISaveLoadManager: the singleton object (destroyed through its virtual destructor).
class UISaveLoadManager {
public:
    virtual ~UISaveLoadManager();
};

extern UISaveLoadManager* BSTSingletonSDMBase_pinstanceS_83;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer>
struct UISaveLoadManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UISaveLoadManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_83) {
        BSTSingletonSDMBase_pinstanceS_83->~UISaveLoadManager();
        BSTSingletonSDMBase_pinstanceS_83 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_UISaveLoadManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4faf0
namespace ns_BSTSingletonSDM_VATS_BSTSingletonSDMOpStaticBuffer_KillSDM {
// VATS: the singleton object (destroyed through its virtual destructor).
class VATS {
public:
    virtual ~VATS();
};

extern VATS* BSTSingletonSDMBase_pinstanceS_57;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>
struct VATSSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void VATSSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_57) {
        BSTSingletonSDMBase_pinstanceS_57->~VATS();
        BSTSingletonSDMBase_pinstanceS_57 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_VATS_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4fb20
namespace ns_BSTSingletonSDMBase_KillSDM_Main {
extern void* BSTSingletonSDMBase_pinstanceS_290;
void MovementControllerSetDescriptions_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main()
{
    if (BSTSingletonSDMBase_pinstanceS_290 != 0)
    {
        MovementControllerSetDescriptions_dtor(BSTSingletonSDMBase_pinstanceS_290);
        BSTSingletonSDMBase_pinstanceS_290 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main

// @f4 0x140d4fb50
namespace ns_BSTSingletonSDMBase_KillSDM_Main_2 {
extern "C" {
    void BSTEventSource_ActorEquipManagerEvent_Event_dtor(void* arg1);
}

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_71;
}

void BSTSingletonSDMBase_KillSDM_Main_2()
{
    uint64_t val = BSTSingletonSDMBase_pinstanceS_71;

    if (val != 0)
    {
        BSTEventSource_ActorEquipManagerEvent_Event_dtor((void*)((uint8_t*)val + 8));
        BSTSingletonSDMBase_pinstanceS_71 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_2

// @f4 0x140d4fb80
namespace ns_BSTSingletonSDMBase_KillSDM_Main_3 {
// ActorMediator: the singleton object (destroyed through its virtual destructor).
class ActorMediator {
public:
    virtual ~ActorMediator();
};

extern ActorMediator* BSTSingletonSDMBase_pinstanceS_287;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<ActorMediator,BSTSingletonSDMOpStaticBuffer<ActorMediator>>>
struct ActorMediatorSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ActorMediatorSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_287) {
        BSTSingletonSDMBase_pinstanceS_287->~ActorMediator();
        BSTSingletonSDMBase_pinstanceS_287 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_3

// @f4 0x140d4fbb0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_4 {
extern void* BSTSingletonSDMBase_pinstanceS_70;
void AnimationObjects_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_3()
{
    if (BSTSingletonSDMBase_pinstanceS_70 != 0)
    {
        AnimationObjects_dtor(BSTSingletonSDMBase_pinstanceS_70);
        BSTSingletonSDMBase_pinstanceS_70 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_4

// @f4 0x140d4fbe0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_5 {
extern void* BSTSingletonSDMBase_pinstanceS_110;
void AttractionObjectLOSManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_4()
{
    if (BSTSingletonSDMBase_pinstanceS_110 != 0)
    {
        AttractionObjectLOSManager_dtor(BSTSingletonSDMBase_pinstanceS_110);
        BSTSingletonSDMBase_pinstanceS_110 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_5

// @f4 0x140d4fc20
namespace ns_BSTSingletonSDMBase_KillSDM_Main_6 {
extern void* BSTSingletonSDMBase_pinstanceS_48;
void BGSDecalManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_5()
{
    if (BSTSingletonSDMBase_pinstanceS_48 != 0)
    {
        BGSDecalManager_dtor(BSTSingletonSDMBase_pinstanceS_48);
        BSTSingletonSDMBase_pinstanceS_48 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_6

// @f4 0x140d4fc50
namespace ns_BSTSingletonSDMBase_KillSDM_Main_7 {
extern void* BSTSingletonSDMBase_pinstanceS_50;
void BGSDismembermentManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_6()
{
    if (BSTSingletonSDMBase_pinstanceS_50 != 0)
    {
        BGSDismembermentManager_dtor(BSTSingletonSDMBase_pinstanceS_50);
        BSTSingletonSDMBase_pinstanceS_50 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_7

// @f4 0x140d4fc80
namespace ns_BSTSingletonSDMBase_KillSDM_Main_8 {
// BGSFootstepManager: the singleton object (destroyed through its virtual destructor).
class BGSFootstepManager {
public:
    virtual ~BGSFootstepManager();
};

extern BGSFootstepManager* BSTSingletonSDMBase_pinstanceS_288;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>
struct BGSFootstepManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSFootstepManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_288) {
        BSTSingletonSDMBase_pinstanceS_288->~BGSFootstepManager();
        BSTSingletonSDMBase_pinstanceS_288 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_8

// @f4 0x140d4fcb0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_9 {
extern void* BSTSingletonSDMBase_pinstanceS_29;
void BGSGrassManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_7()
{
    if (BSTSingletonSDMBase_pinstanceS_29 != 0)
    {
        BGSGrassManager_dtor(BSTSingletonSDMBase_pinstanceS_29);
        BSTSingletonSDMBase_pinstanceS_29 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_9

// @f4 0x140d4fce0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_10 {
// BGSImpactManager: the singleton object (destroyed through its virtual destructor).
class BGSImpactManager {
public:
    virtual ~BGSImpactManager();
};

extern BGSImpactManager* BSTSingletonSDMBase_pinstanceS_79;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager,BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>
struct BGSImpactManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSImpactManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_79) {
        BSTSingletonSDMBase_pinstanceS_79->~BGSImpactManager();
        BSTSingletonSDMBase_pinstanceS_79 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_10

// @f4 0x140d4fd10
namespace ns_BSTSingletonSDMBase_KillSDM_Main_11 {
extern void* BSTSingletonSDMBase_pinstanceS_49;
void BGSInventoryInterface_dtor(void* arg);

void BSTSingletonSDMBase_KillSDM_Main_8()
{
    void* p = BSTSingletonSDMBase_pinstanceS_49;
    if (p) {
        BGSInventoryInterface_dtor(p);
        BSTSingletonSDMBase_pinstanceS_49 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_11

// @f4 0x140d4fd40
namespace ns_BSTSingletonSDMBase_KillSDM_Main_12 {
void BSTScatterTableBase_dtor_Main_2(char*);
void BSTScatterTableBase_dtor_Main(char*);
extern char* BSTSingletonSDMBase_pinstanceS_5;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMBase_KillSDM_Main_9()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_5;
    if (value1 != 0) {
        BSTScatterTableBase_dtor_Main_2((value1 + 0x48));
        BSTScatterTableBase_dtor_Main((value1 + 0x18));
        BSTSingletonSDMBase_pinstanceS_5 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_12

// @f4 0x140d4fd80
namespace ns_BSTSingletonSDMBase_KillSDM_Main_13 {
// BSTSingletonSDMBase_KillSDM_Main_10: tears down the object that BSTSingletonSDMBase_pinstanceS_93 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* BSTSingletonSDMBase_pinstanceS_93;

void BSTSingletonSDMBase_KillSDM_Main_10()
{
    if (BSTSingletonSDMBase_pinstanceS_93)
    {
        BSTSingletonSDMBase_pinstanceS_93->~ItemRegistry();
        BSTSingletonSDMBase_pinstanceS_93 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_13

// @f4 0x140d4fdd0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_14 {
// BGSStoryManager: the singleton object (destroyed through its virtual destructor).
class BGSStoryManager {
public:
    virtual ~BGSStoryManager();
};

extern BGSStoryManager* BSTSingletonSDMBase_pinstanceS_43;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryManager,BSTSingletonSDMOpStaticBuffer<BGSStoryManager>>>
struct BGSStoryManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_43) {
        BSTSingletonSDMBase_pinstanceS_43->~BGSStoryManager();
        BSTSingletonSDMBase_pinstanceS_43 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_14

// @f4 0x140d4fe00
namespace ns_BSTSingletonSDMBase_KillSDM_Main_15 {
// BGSStoryTeller: the singleton object (destroyed through its virtual destructor).
class BGSStoryTeller {
public:
    virtual ~BGSStoryTeller();
};

extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_19;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>>>
struct BGSStoryTellerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryTellerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_19) {
        BSTSingletonSDMBase_pinstanceS_19->~BGSStoryTeller();
        BSTSingletonSDMBase_pinstanceS_19 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_15

// @f4 0x140d4fe30
namespace ns_BSTSingletonSDMBase_KillSDM_Main_16 {
extern void* BSTSingletonSDMBase_pinstanceS_24;
void BSFaceGenManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_11()
{
    if (BSTSingletonSDMBase_pinstanceS_24 != 0)
    {
        BSFaceGenManager_dtor(BSTSingletonSDMBase_pinstanceS_24);
        BSTSingletonSDMBase_pinstanceS_24 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_16

// @f4 0x140d4fe70
namespace ns_BSTSingletonSDMBase_KillSDM_Main_17 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_111;

void BSTSingletonSDMBase_KillSDM_Main_12()
{
	if (BSTSingletonSDMBase_pinstanceS_111)
	{
		reinterpret_cast<Virtual1*>(BSTSingletonSDMBase_pinstanceS_111 + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_111 = 0;
	}
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_17

// @f4 0x140d4fea0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_18 {
extern void* BSTSingletonSDMBase_pinstanceS_116;
void BSInputDeviceManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_13()
{
    if (BSTSingletonSDMBase_pinstanceS_116 != 0)
    {
        BSInputDeviceManager_dtor(BSTSingletonSDMBase_pinstanceS_116);
        BSTSingletonSDMBase_pinstanceS_116 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_18

// @f4 0x140d4fed0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_19 {
extern void* BSTSingletonSDMBase_pinstanceS_20;
void BSInputEnableManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_14()
{
    if (BSTSingletonSDMBase_pinstanceS_20 != 0)
    {
        BSInputEnableManager_dtor(BSTSingletonSDMBase_pinstanceS_20);
        BSTSingletonSDMBase_pinstanceS_20 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_19

// @f4 0x140d4ff00
namespace ns_BSTSingletonSDMBase_KillSDM_Main_20 {
extern void* BSTSingletonSDMBase_pinstanceS_74;
void BSMaterialManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_15()
{
    if (BSTSingletonSDMBase_pinstanceS_74 != 0)
    {
        BSMaterialManager_dtor(BSTSingletonSDMBase_pinstanceS_74);
        BSTSingletonSDMBase_pinstanceS_74 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_20

// @f4 0x140d4ff30
namespace ns_BSTSingletonSDMBase_KillSDM_Main_21 {
// BSPathEventManager: the singleton object (destroyed through its virtual destructor).
class BSPathEventManager {
public:
    virtual ~BSPathEventManager();
};

extern BSPathEventManager* BSTSingletonSDMBase_pinstanceS_285;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSPathEventManager,BSTSingletonSDMOpStaticBuffer<BSPathEventManager>>>
struct BSPathEventManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPathEventManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_285) {
        BSTSingletonSDMBase_pinstanceS_285->~BSPathEventManager();
        BSTSingletonSDMBase_pinstanceS_285 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_21

// @f4 0x140d4ff60
namespace ns_BSTSingletonSDMBase_KillSDM_Main_22 {
extern void* BSTSingletonSDMBase_pinstanceS_286;
void BSResourceReloadManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_16()
{
    if (BSTSingletonSDMBase_pinstanceS_286 != 0)
    {
        BSResourceReloadManager_dtor(BSTSingletonSDMBase_pinstanceS_286);
        BSTSingletonSDMBase_pinstanceS_286 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_22

// @f4 0x140d4ff90
namespace ns_BSTSingletonSDMBase_KillSDM_Main_23 {
// BSScaleformManager: the singleton object (destroyed through its virtual destructor).
class BSScaleformManager {
public:
    virtual ~BSScaleformManager();
};

extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_52;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager,BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>
struct BSScaleformManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSScaleformManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_52) {
        BSTSingletonSDMBase_pinstanceS_52->~BSScaleformManager();
        BSTSingletonSDMBase_pinstanceS_52 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_23

// @f4 0x140d4ffc0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_24 {
extern void* BSTSingletonSDMBase_pinstanceS_266;
void BSThreadStagesManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_17()
{
    if (BSTSingletonSDMBase_pinstanceS_266 != 0)
    {
        BSThreadStagesManager_dtor(BSTSingletonSDMBase_pinstanceS_266);
        BSTSingletonSDMBase_pinstanceS_266 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_24

// @f4 0x140d4fff0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_25 {
extern void* BSTSingletonSDMBase_pinstanceS_25;
void BSTreeManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_18()
{
    if (BSTSingletonSDMBase_pinstanceS_25 != 0)
    {
        BSTreeManager_dtor(BSTSingletonSDMBase_pinstanceS_25);
        BSTSingletonSDMBase_pinstanceS_25 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_25

// @f4 0x140d50020
namespace ns_BSTSingletonSDMBase_KillSDM_Main_26 {
extern void* BSTSingletonSDMBase_pinstanceS_119;
void BackgroundScreenModel_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_19()
{
    if (BSTSingletonSDMBase_pinstanceS_119 != 0)
    {
        BackgroundScreenModel_dtor(BSTSingletonSDMBase_pinstanceS_119);
        BSTSingletonSDMBase_pinstanceS_119 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_26

// @f4 0x140d50050
namespace ns_BSTSingletonSDMBase_KillSDM_Main_27 {
extern void* BSTSingletonSDMBase_pinstanceS_34;
void Calendar_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_20()
{
    if (BSTSingletonSDMBase_pinstanceS_34 != 0)
    {
        Calendar_dtor(BSTSingletonSDMBase_pinstanceS_34);
        BSTSingletonSDMBase_pinstanceS_34 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_27

// @f4 0x140d50080
namespace ns_BSTSingletonSDMBase_KillSDM_Main_28 {
// CharacterCollisionHandler: the singleton object (destroyed through its virtual destructor).
class CharacterCollisionHandler {
public:
    virtual ~CharacterCollisionHandler();
};

extern CharacterCollisionHandler* BSTSingletonSDMBase_pinstanceS_289;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>
struct CharacterCollisionHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CharacterCollisionHandlerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_289) {
        BSTSingletonSDMBase_pinstanceS_289->~CharacterCollisionHandler();
        BSTSingletonSDMBase_pinstanceS_289 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_28

// @f4 0x140d500b0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_29 {
extern void* BSTSingletonSDMBase_pinstanceS_75;
void CombatManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_21()
{
    if (BSTSingletonSDMBase_pinstanceS_75 != 0)
    {
        CombatManager_dtor(BSTSingletonSDMBase_pinstanceS_75);
        BSTSingletonSDMBase_pinstanceS_75 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_29

// @f4 0x140d500e0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_30 {
extern void* BSTSingletonSDMBase_pinstanceS_54;
void ConsoleLog_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_22()
{
    if (BSTSingletonSDMBase_pinstanceS_54 != 0)
    {
        ConsoleLog_dtor(BSTSingletonSDMBase_pinstanceS_54);
        BSTSingletonSDMBase_pinstanceS_54 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_30

// @f4 0x140d50110
namespace ns_BSTSingletonSDMBase_KillSDM_Main_31 {
extern void* BSTSingletonSDMBase_pinstanceS_84;
void ControlMap_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_23()
{
    if (BSTSingletonSDMBase_pinstanceS_84 != 0)
    {
        ControlMap_dtor(BSTSingletonSDMBase_pinstanceS_84);
        BSTSingletonSDMBase_pinstanceS_84 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_31

// @f4 0x140d50140
namespace ns_BSTSingletonSDMBase_KillSDM_Main_32 {
extern void* BSTSingletonSDMBase_pinstanceS_55;
void DynamicNavmesh_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_24()
{
    if (BSTSingletonSDMBase_pinstanceS_55 != 0)
    {
        DynamicNavmesh_dtor(BSTSingletonSDMBase_pinstanceS_55);
        BSTSingletonSDMBase_pinstanceS_55 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_32

// @f4 0x140d50170
namespace ns_BSTSingletonSDMBase_KillSDM_Main_33 {
// FOCollisionListener: the singleton object (destroyed through its virtual destructor).
class FOCollisionListener {
public:
    virtual ~FOCollisionListener();
};

extern FOCollisionListener* BSTSingletonSDMBase_pinstanceS_36;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener,BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>
struct FOCollisionListenerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FOCollisionListenerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_36) {
        BSTSingletonSDMBase_pinstanceS_36->~FOCollisionListener();
        BSTSingletonSDMBase_pinstanceS_36 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_33

// @f4 0x140d501a0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_34 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_121;

void BSTSingletonSDMBase_KillSDM_Main_25()
{
	if (BSTSingletonSDMBase_pinstanceS_121)
	{
		reinterpret_cast<Virtual1*>(BSTSingletonSDMBase_pinstanceS_121 + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_121 = 0;
	}
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_34

// @f4 0x140d501d0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_35 {
// FlatScreenModel: the singleton object (destroyed through its virtual destructor).
class FlatScreenModel {
public:
    virtual ~FlatScreenModel();
};

extern FlatScreenModel* BSTSingletonSDMBase_pinstanceS_124;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel,BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>
struct FlatScreenModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FlatScreenModelSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_124) {
        BSTSingletonSDMBase_pinstanceS_124->~FlatScreenModel();
        BSTSingletonSDMBase_pinstanceS_124 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_35

// @f4 0x140d50200
namespace ns_BSTSingletonSDMBase_KillSDM_Main_36 {
// GameUIModel: the singleton object (destroyed through its virtual destructor).
class GameUIModel {
public:
    virtual ~GameUIModel();
};

extern GameUIModel* BSTSingletonSDMBase_pinstanceS_172;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameUIModel,BSTSingletonSDMOpStaticBuffer<GameUIModel>>>
struct GameUIModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameUIModelSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_172) {
        BSTSingletonSDMBase_pinstanceS_172->~GameUIModel();
        BSTSingletonSDMBase_pinstanceS_172 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_36

// @f4 0x140d50230
namespace ns_BSTSingletonSDMBase_KillSDM_Main_37 {
// GameVM: the singleton object (destroyed through its virtual destructor).
class GameVM {
public:
    virtual ~GameVM();
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_45;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameVM,BSTSingletonSDMOpStaticBuffer<GameVM>>>
struct GameVMSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameVMSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_45) {
        BSTSingletonSDMBase_pinstanceS_45->~GameVM();
        BSTSingletonSDMBase_pinstanceS_45 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_37

// @f4 0x140d50260
namespace ns_BSTSingletonSDMBase_KillSDM_Main_38 {
// HUDScreenModel: the singleton object (destroyed through its virtual destructor).
class HUDScreenModel {
public:
    virtual ~HUDScreenModel();
};

extern HUDScreenModel* BSTSingletonSDMBase_pinstanceS_126;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel,BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>
struct HUDScreenModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HUDScreenModelSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_126) {
        BSTSingletonSDMBase_pinstanceS_126->~HUDScreenModel();
        BSTSingletonSDMBase_pinstanceS_126 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_38

// @f4 0x140d50290
namespace ns_BSTSingletonSDMBase_KillSDM_Main_39 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_78;

void BSTSingletonSDMBase_KillSDM_Main_26()
{
	if (BSTSingletonSDMBase_pinstanceS_78)
	{
		reinterpret_cast<Virtual1*>(BSTSingletonSDMBase_pinstanceS_78 + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_78 = 0;
	}
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_39

// @f4 0x140d502c0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_40 {
// HolotapeDataManager: the singleton object (destroyed through its virtual destructor).
class HolotapeDataManager {
public:
    virtual ~HolotapeDataManager();
};

extern HolotapeDataManager* BSTSingletonSDMBase_pinstanceS_257;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>
struct HolotapeDataManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HolotapeDataManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_257) {
        BSTSingletonSDMBase_pinstanceS_257->~HolotapeDataManager();
        BSTSingletonSDMBase_pinstanceS_257 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_40

// @f4 0x140d502f0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_41 {
extern void* BSTSingletonSDMBase_pinstanceS_255;
void BSTEventSource_LooksMenuEvent_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_27()
{
    if (BSTSingletonSDMBase_pinstanceS_255 != 0)
    {
        void* v1 = (void*)((uintptr_t)BSTSingletonSDMBase_pinstanceS_255 + 8);
        BSTEventSource_LooksMenuEvent_dtor(v1);
        BSTSingletonSDMBase_pinstanceS_255 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_41

// @f4 0x140d50320
namespace ns_BSTSingletonSDMBase_KillSDM_Main_42 {
// `anonymous_namespace'::MainCullingCamera: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_MainCullingCamera {
public:
    virtual ~Anonymous_namespace_MainCullingCamera();
};

extern Anonymous_namespace_MainCullingCamera* BSTSingletonSDMBase_pinstanceS_292;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::MainCullingCamera,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::MainCullingCamera>>>
struct Anonymous_namespace_MainCullingCameraSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_MainCullingCameraSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_292) {
        BSTSingletonSDMBase_pinstanceS_292->~Anonymous_namespace_MainCullingCamera();
        BSTSingletonSDMBase_pinstanceS_292 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_42

// @f4 0x140d50350
namespace ns_BSTSingletonSDMBase_KillSDM_Main_43 {
extern void* BSTSingletonSDMBase_pinstanceS_262;
void Explosion_Manager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_28()
{
    if (BSTSingletonSDMBase_pinstanceS_262 != 0)
    {
        Explosion_Manager_dtor(BSTSingletonSDMBase_pinstanceS_262);
        BSTSingletonSDMBase_pinstanceS_262 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_43

// @f4 0x140d50380
namespace ns_BSTSingletonSDMBase_KillSDM_Main_44 {
// BSTSingletonSDMBase_KillSDM_Main_29: tears down the object that BSTSingletonSDMBase_pinstanceS_264 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* BSTSingletonSDMBase_pinstanceS_264;

void BSTSingletonSDMBase_KillSDM_Main_29()
{
    if (BSTSingletonSDMBase_pinstanceS_264)
    {
        BSTSingletonSDMBase_pinstanceS_264->~ItemRegistry();
        BSTSingletonSDMBase_pinstanceS_264 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_44

// @f4 0x140d503d0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_45 {
// BSTSingletonSDMBase_KillSDM_Main_30: tears down the object that BSTSingletonSDMBase_pinstanceS_261 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* BSTSingletonSDMBase_pinstanceS_261;

void BSTSingletonSDMBase_KillSDM_Main_30()
{
    if (BSTSingletonSDMBase_pinstanceS_261)
    {
        BSTSingletonSDMBase_pinstanceS_261->~ItemRegistry();
        BSTSingletonSDMBase_pinstanceS_261 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_45

// @f4 0x140d50420
namespace ns_BSTSingletonSDMBase_KillSDM_Main_46 {
extern void* BSTSingletonSDMBase_pinstanceS_42;
void Projectile_Manager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_31()
{
    if (BSTSingletonSDMBase_pinstanceS_42 != 0)
    {
        Projectile_Manager_dtor(BSTSingletonSDMBase_pinstanceS_42);
        BSTSingletonSDMBase_pinstanceS_42 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_46

// @f4 0x140d50450
namespace ns_BSTSingletonSDMBase_KillSDM_Main_47 {
extern void* BSTSingletonSDMBase_pinstanceS_37;
void MenuControls_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_32()
{
    if (BSTSingletonSDMBase_pinstanceS_37 != 0)
    {
        MenuControls_dtor(BSTSingletonSDMBase_pinstanceS_37);
        BSTSingletonSDMBase_pinstanceS_37 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_47

// @f4 0x140d50480
namespace ns_BSTSingletonSDMBase_KillSDM_Main_48 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_254;

void BSTSingletonSDMBase_KillSDM_Main_33()
{
	if (BSTSingletonSDMBase_pinstanceS_254)
	{
		reinterpret_cast<Virtual1*>(BSTSingletonSDMBase_pinstanceS_254 + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_254 = 0;
	}
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_48

// @f4 0x140d504b0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_49 {
// MenuTopicManager: the singleton object (destroyed through its virtual destructor).
class MenuTopicManager {
public:
    virtual ~MenuTopicManager();
};

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_7;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager,BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>
struct MenuTopicManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MenuTopicManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_7) {
        BSTSingletonSDMBase_pinstanceS_7->~MenuTopicManager();
        BSTSingletonSDMBase_pinstanceS_7 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_49

// @f4 0x140d504e0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_50 {
extern void* BSTSingletonSDMBase_pinstanceS_39;
void MessageMenuManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_34()
{
    if (BSTSingletonSDMBase_pinstanceS_39 != 0)
    {
        MessageMenuManager_dtor(BSTSingletonSDMBase_pinstanceS_39);
        BSTSingletonSDMBase_pinstanceS_39 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_50

// @f4 0x140d50510
namespace ns_BSTSingletonSDMBase_KillSDM_Main_51 {
extern void* BSTSingletonSDMBase_pinstanceS_267;
void MovementAvoidBoxManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_35()
{
    if (BSTSingletonSDMBase_pinstanceS_267 != 0)
    {
        MovementAvoidBoxManager_dtor(BSTSingletonSDMBase_pinstanceS_267);
        BSTSingletonSDMBase_pinstanceS_267 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_51

// @f4 0x140d50540
namespace ns_BSTSingletonSDMBase_KillSDM_Main_52 {
// MovementAvoidanceManager: the singleton object (destroyed through its virtual destructor).
class MovementAvoidanceManager {
public:
    virtual ~MovementAvoidanceManager();
};

extern MovementAvoidanceManager* BSTSingletonSDMBase_pinstanceS_265;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>>>
struct MovementAvoidanceManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MovementAvoidanceManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_265) {
        BSTSingletonSDMBase_pinstanceS_265->~MovementAvoidanceManager();
        BSTSingletonSDMBase_pinstanceS_265 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_52

// @f4 0x140d50570
namespace ns_BSTSingletonSDMBase_KillSDM_Main_53 {
extern void* BSTSingletonSDMBase_pinstanceS_268;
void MovementNavmeshBoundsManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_36()
{
    if (BSTSingletonSDMBase_pinstanceS_268 != 0)
    {
        MovementNavmeshBoundsManager_dtor(BSTSingletonSDMBase_pinstanceS_268);
        BSTSingletonSDMBase_pinstanceS_268 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_53

// @f4 0x140d505a0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_54 {
// MultiActivateManager: the singleton object (destroyed through its virtual destructor).
class MultiActivateManager {
public:
    virtual ~MultiActivateManager();
};

extern MultiActivateManager* BSTSingletonSDMBase_pinstanceS_221;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<MultiActivateManager,BSTSingletonSDMOpStaticBuffer<MultiActivateManager>>>
struct MultiActivateManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MultiActivateManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_221) {
        BSTSingletonSDMBase_pinstanceS_221->~MultiActivateManager();
        BSTSingletonSDMBase_pinstanceS_221 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_54

// @f4 0x140d505d0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_55 {
extern void* BSTSingletonSDMBase_pinstanceS_41;
void NavMeshObstacleManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_37()
{
    if (BSTSingletonSDMBase_pinstanceS_41 != 0)
    {
        NavMeshObstacleManager_dtor(BSTSingletonSDMBase_pinstanceS_41);
        BSTSingletonSDMBase_pinstanceS_41 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_55

// @f4 0x140d50600
namespace ns_BSTSingletonSDMBase_KillSDM_Main_56 {
// Pathing: the singleton object (destroyed through its virtual destructor).
class Pathing {
public:
    virtual ~Pathing();
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_3;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<Pathing,BSTSingletonSDMOpStaticBuffer<Pathing>>>
struct PathingSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PathingSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_3) {
        BSTSingletonSDMBase_pinstanceS_3->~Pathing();
        BSTSingletonSDMBase_pinstanceS_3 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_56

// @f4 0x140d50630
namespace ns_BSTSingletonSDMBase_KillSDM_Main_57 {
extern void* BSTSingletonSDMBase_pinstanceS_40;
void PipboyDataManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_38()
{
    if (BSTSingletonSDMBase_pinstanceS_40 != 0)
    {
        PipboyDataManager_dtor(BSTSingletonSDMBase_pinstanceS_40);
        BSTSingletonSDMBase_pinstanceS_40 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_57

// @f4 0x140d50660
namespace ns_BSTSingletonSDMBase_KillSDM_Main_58 {
// PipboyManager: the singleton object (destroyed through its virtual destructor).
class PipboyManager {
public:
    virtual ~PipboyManager();
};

extern PipboyManager* BSTSingletonSDMBase_pinstanceS_76;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PipboyManager,BSTSingletonSDMOpStaticBuffer<PipboyManager>>>
struct PipboyManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_76) {
        BSTSingletonSDMBase_pinstanceS_76->~PipboyManager();
        BSTSingletonSDMBase_pinstanceS_76 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_58

// @f4 0x140d50690
namespace ns_BSTSingletonSDMBase_KillSDM_Main_59 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_85;

void BSTSingletonSDMBase_KillSDM_Main_39()
{
	if (BSTSingletonSDMBase_pinstanceS_85)
	{
		reinterpret_cast<Virtual1*>(BSTSingletonSDMBase_pinstanceS_85 + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_85 = 0;
	}
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_59

// @f4 0x140d506c0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_60 {
// ProcessLists: the singleton object (destroyed through its virtual destructor).
class ProcessLists {
public:
    virtual ~ProcessLists();
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<ProcessLists,BSTSingletonSDMOpStaticBuffer<ProcessLists>>>
struct ProcessListsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ProcessListsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_15) {
        BSTSingletonSDMBase_pinstanceS_15->~ProcessLists();
        BSTSingletonSDMBase_pinstanceS_15 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_60

// @f4 0x140d506f0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_61 {
// StaticAvoidNodeManager: the singleton object (destroyed through its virtual destructor).
class StaticAvoidNodeManager {
public:
    virtual ~StaticAvoidNodeManager();
};

extern StaticAvoidNodeManager* BSTSingletonSDMBase_pinstanceS_115;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>>>
struct StaticAvoidNodeManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void StaticAvoidNodeManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_115) {
        BSTSingletonSDMBase_pinstanceS_115->~StaticAvoidNodeManager();
        BSTSingletonSDMBase_pinstanceS_115 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_61

// @f4 0x140d50720
namespace ns_BSTSingletonSDMBase_KillSDM_Main_62 {
void BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(char*);
void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(char*);
extern char* BSTSingletonSDMBase_pinstanceS_38;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMBase_KillSDM_Main_40()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_38;
    if (value1 != 0) {
        BSTValueEventSource_HUDSubtitleDisplayEvent_dtor((value1 + 0x28));
        BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor((value1 + 0x8));
        BSTSingletonSDMBase_pinstanceS_38 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_62

// @f4 0x140d50760
namespace ns_BSTSingletonSDMBase_KillSDM_Main_63 {
extern void* BSTSingletonSDMBase_pinstanceS_291;
void UI3DSceneManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_41()
{
    if (BSTSingletonSDMBase_pinstanceS_291 != 0)
    {
        UI3DSceneManager_dtor(BSTSingletonSDMBase_pinstanceS_291);
        BSTSingletonSDMBase_pinstanceS_291 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_63

// @f4 0x140d50790
namespace ns_BSTSingletonSDMBase_KillSDM_Main_64 {
extern char* BSTSingletonSDMBase_pinstanceS_26;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMBase_KillSDM_Main_42()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_26;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[1](value1, 0);
        BSTSingletonSDMBase_pinstanceS_26 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_64

// @f4 0x140d507c0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_65 {
// UIBlurManager: the singleton object (destroyed through its virtual destructor).
class UIBlurManager {
public:
    virtual ~UIBlurManager();
};

extern UIBlurManager* BSTSingletonSDMBase_pinstanceS_270;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager,BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>
struct UIBlurManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UIBlurManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_270) {
        BSTSingletonSDMBase_pinstanceS_270->~UIBlurManager();
        BSTSingletonSDMBase_pinstanceS_270 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_65

// @f4 0x140d507f0
namespace ns_BSTSingletonSDMBase_KillSDM_Main_66 {
extern void* BSTSingletonSDMBase_pinstanceS_35;
void UIMessageQueue_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Main_43()
{
    if (BSTSingletonSDMBase_pinstanceS_35 != 0)
    {
        UIMessageQueue_dtor(BSTSingletonSDMBase_pinstanceS_35);
        BSTSingletonSDMBase_pinstanceS_35 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_66

// @f4 0x140d50820
namespace ns_BSTSingletonSDMBase_KillSDM_Main_67 {
// UISaveLoadManager: the singleton object (destroyed through its virtual destructor).
class UISaveLoadManager {
public:
    virtual ~UISaveLoadManager();
};

extern UISaveLoadManager* BSTSingletonSDMBase_pinstanceS_83;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>>>
struct UISaveLoadManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UISaveLoadManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_83) {
        BSTSingletonSDMBase_pinstanceS_83->~UISaveLoadManager();
        BSTSingletonSDMBase_pinstanceS_83 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_67

// @f4 0x140d50850
namespace ns_BSTSingletonSDMBase_KillSDM_Main_68 {
// VATS: the singleton object (destroyed through its virtual destructor).
class VATS {
public:
    virtual ~VATS();
};

extern VATS* BSTSingletonSDMBase_pinstanceS_57;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<VATS,BSTSingletonSDMOpStaticBuffer<VATS>>>
struct VATSSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void VATSSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_57) {
        BSTSingletonSDMBase_pinstanceS_57->~VATS();
        BSTSingletonSDMBase_pinstanceS_57 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Main_68

// @f4 0x140d508c0
namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSFootstepEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSFootstepEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x140d508f0
namespace ns_BSTArray_MoveItems_Main {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMainStatus_StageEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMainStatus_StageEvent*));
}
}   // namespace ns_BSTArray_MoveItems_Main

// @f4 0x140d50920
namespace ns_BSTScatterTableKernel_NoOpFunctor_Main {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Main()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_Main

// @f4 0x140d50930
namespace ns_BSTScatterTableKernel_NoOpFunctor_Main_2 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Main_2()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_Main_2

// @f4 0x140d50940
namespace ns_BSTEventSource_DoBeforeNewOrLoadCompletedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_DoBeforeNewOrLoadCompletedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_DoBeforeNewOrLoadCompletedEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_DoBeforeNewOrLoadCompletedEvent_Notify

// @f4 0x140d50c40
namespace ns_BSTEventSource_PlayerUpdateEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PlayerUpdateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PlayerUpdateEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerUpdateEvent_Notify

// @f4 0x140d50f40
namespace ns_BSTEventSource_MainStatus_StageEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_MainStatus_StageEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_MainStatus_StageEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_MainStatus_StageEvent_Notify

// @f4 0x140d51240
namespace ns_BSTEventSource_HUDSubtitleDisplayEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_HUDSubtitleDisplayEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HUDSubtitleDisplayEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_HUDSubtitleDisplayEvent_Notify

// @f4 0x140d51590
namespace ns_BSTCommonMessageQueue_BSPackedTask_Pop {
struct LockedCaller;
typedef bool (*Fn_140d51590)(LockedCaller* self, void* arg);
struct LockedCaller { Fn_140d51590* vtable; volatile long lock; bool CallLocked(void* arg); };
bool LockedCaller::CallLocked(void* arg) { for (;;) { bool got = _InterlockedCompareExchange(&lock, 1, 0) == 0; if (got) break; } _mm_mfence(); bool r = vtable[6](this, arg); _mm_mfence(); _InterlockedCompareExchange(&lock, 0, 1); return r; }
}   // namespace ns_BSTCommonMessageQueue_BSPackedTask_Pop

// @f4 0x140d516d0
namespace ns_CharacterCollisionMessagePlayerAdapter_ProcessEvent {
// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS_2;

// Files the allocations of its scope under one memory context.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~Unknown_ContextScope() { etMemContextS_2 = saved; }

    uint32_t saved;
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// Sent when the player is moved.  src: PC_PDB_2019 (PositionPlayerEvent)
struct PositionPlayerEvent {
    // The real value names are not known; 0 is sent before the move and 3 after it.
    enum EVENT_TYPE {
        EVENT_TYPE_0 = 0,
        EVENT_TYPE_3 = 3
    };

    EVENT_TYPE eType;
    bool bNoLoadScreen;
};

// The character collision message handler; the class is not identified yet.
struct Unknown_Handler {
    uint64_t unk00;
    uint16_t unk08;
    bool unk0a;
};

extern Unknown_Handler* BSTSingletonSDMBase_pinstanceS_289;

// Pauses character collision messages while the player is repositioned.  src: PC_PDB_2019
class CharacterCollisionMessagePlayerAdapter : public BSTEventSink<PositionPlayerEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*);
};

// src: PC_PDB_2019 0x140d516d0
BSEventNotifyControl CharacterCollisionMessagePlayerAdapter::ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*)
{
    Unknown_ContextScope scope(0x47);
    if (arEvent.eType == PositionPlayerEvent::EVENT_TYPE_0) {
        BSTSingletonSDMBase_pinstanceS_289->unk0a = false;
    } else if (arEvent.eType == PositionPlayerEvent::EVENT_TYPE_3) {
        BSTSingletonSDMBase_pinstanceS_289->unk0a = true;
    }
    return BSEventNotify_Continue;
}
}   // namespace ns_CharacterCollisionMessagePlayerAdapter_ProcessEvent

// @f4 0x140d51810
namespace ns_MovementAvoidBoxEventAdapter_ProcessEvent {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Event
{
    uint32_t type;
};

struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_267;
void MovementAvoidBoxManager_RemoveAllPendingOperations(Manager* manager, uint32_t flag) throw();

// src: RTTI (class name)
class MovementAvoidBoxEventAdapter
{
public:
    virtual void Slot0();
    virtual uint32_t ProcessEvent(const Event* event);
};

uint32_t MovementAvoidBoxEventAdapter::ProcessEvent(const Event* event)
{
    ScopedMemoryContext scope(0x47);
    if (event->type == 3)
        MovementAvoidBoxManager_RemoveAllPendingOperations(BSTSingletonSDMBase_pinstanceS_267, 1);
    return 0;
}
}   // namespace ns_MovementAvoidBoxEventAdapter_ProcessEvent

// @f4 0x140d51970
namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESSleepStartEvent_BSTEventSource_TESSleepStartEvent {
// src: PC_PDB_2019 0x140d51970

enum BSEventNotifyControl
{
    kControlContinue = 0
};

struct TESSleepStartEvent
{
    float fStartTime;
    float fDesiredEndTime;
    int   hBed;
};

class PositionPlayerEvent;
class TESSleepStopEvent;
class TESWaitStartEvent;
class TESWaitStopEvent;

template <class T>
class BSTEventSource
{
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSPathManager
{
public:
    BSPathManager() throw();
};

extern __declspec(thread) unsigned int etMemContextS_2;

extern "C" {
    extern unsigned int  BSPathManager_QInstance_local_static_guard;
    extern unsigned char instance_bForceImmediate;
    void atexit_BSPathManager_QInstance_instance_address(void);
}

extern BSPathManager BSPathManager_QInstance_instance;

struct TlsGuard
{
    unsigned int saved;
    TlsGuard() { saved = etMemContextS_2; etMemContextS_2 = 0x47; }
    ~TlsGuard() { etMemContextS_2 = saved; }
};

class PathManagerPositionPlayerAdapter
    : public BSTEventSink<PositionPlayerEvent>
    , public BSTEventSink<TESSleepStartEvent>
    , public BSTEventSink<TESSleepStopEvent>
    , public BSTEventSink<TESWaitStartEvent>
    , public BSTEventSink<TESWaitStopEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(TESSleepStartEvent const&, BSTEventSource<TESSleepStartEvent>*);
};

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(TESSleepStartEvent const&, BSTEventSource<TESSleepStartEvent>*)
{
    {
        TlsGuard guard;
        if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
        {
            BSPathManager_QInstance_local_static_guard |= 1;
            ::new (&BSPathManager_QInstance_instance) BSPathManager();
            atexit(atexit_BSPathManager_QInstance_instance_address);
        }
    }
    instance_bForceImmediate = 1;
    return kControlContinue;
}
}   // namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESSleepStartEvent_BSTEventSource_TESSleepStartEvent

// @f4 0x140d519e0
namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESSleepStopEvent_BSTEventSource_TESSleepStopEvent {
// src: PC_PDB_2019 0x140d519e0

extern "C" __declspec(thread) unsigned int etMemContextS_2;
extern "C" unsigned int BSPathManager_QInstance_local_static_guard;
extern "C" unsigned char instance_bForceImmediate;
extern "C" char BSPathManager_QInstance_instance[];
extern "C" void* BSPathManager_ctor(void*);
extern "C" void atexit_BSPathManager_QInstance_instance_address(void);

enum BSEventNotifyControl { kBSEventNotifyControl_Continue = 0 };

struct TESSleepStopEvent;
template <class T> class BSTEventSource;

class PathManagerPositionPlayerAdapter {
public:
    virtual BSEventNotifyControl ProcessEvent(TESSleepStopEvent const& arEvent,
                                              BSTEventSource<TESSleepStopEvent>* apSource);
};

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(
    TESSleepStopEvent const& arEvent, BSTEventSource<TESSleepStopEvent>* apSource)
{
    typedef struct { unsigned int v; } Saved;

    Saved saved;
    saved.v = etMemContextS_2;
    etMemContextS_2 = 0x47;

    unsigned int flags = BSPathManager_QInstance_local_static_guard;
    if ((flags & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard = flags | 1;
        BSPathManager_ctor(BSPathManager_QInstance_instance);
        atexit(atexit_BSPathManager_QInstance_instance_address);
    }

    etMemContextS_2 = saved.v;
    instance_bForceImmediate = 0;
    return kBSEventNotifyControl_Continue;
}
}   // namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESSleepStopEvent_BSTEventSource_TESSleepStopEvent

// @f4 0x140d51a50
namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESWaitStartEvent_BSTEventSource_TESWaitStartEvent {
struct RegistryState
{
    void* entries;
    size_t count;
    size_t capacity;
    bool initialized;
    bool ready;
};

extern __declspec(thread) int32_t etMemContextS_2;
extern RegistryState BSPathManager_QInstance_instance;
extern uint32_t BSPathManager_QInstance_local_static_guard;

RegistryState* BSPathManager_ctor(RegistryState* registry);
int atexit_atonexit(void (*cleanup)());
void atexit_BSPathManager_QInstance_instance();

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t current)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = current;
    }

    void Leave()
    {
        etMemContextS_2 = previous;
    }
};

int32_t PathManagerPositionPlayerAdapter_ProcessEvent()
{
    AllocationContext context;
    context.Enter(0x47);
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard |= 1;
        BSPathManager_ctor(&BSPathManager_QInstance_instance);
        atexit_atonexit(atexit_BSPathManager_QInstance_instance);
    }
    context.Leave();
    BSPathManager_QInstance_instance.ready = true;
    return 0;
}
}   // namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESWaitStartEvent_BSTEventSource_TESWaitStartEvent

// @f4 0x140d51ac0
namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESWaitStopEvent_BSTEventSource_TESWaitStopEvent {
// src: PC_PDB_2019 0x140d51ac0

enum BSEventNotifyControl
{
    kControlContinue = 0
};

struct TESSleepStartEvent
{
    float fStartTime;
    float fDesiredEndTime;
    int   hBed;
};

class PositionPlayerEvent;
class TESSleepStopEvent;
class TESWaitStartEvent;
struct TESWaitStopEvent
{
    bool bInterrupted;
};

template <class T>
class BSTEventSource
{
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSPathManager
{
public:
    BSPathManager() throw();
};

extern __declspec(thread) unsigned int etMemContextS_2;

extern "C" {
    extern unsigned int  BSPathManager_QInstance_local_static_guard;
    extern unsigned char instance_bForceImmediate;
    void atexit_BSPathManager_QInstance_instance_address(void);
}

extern BSPathManager BSPathManager_QInstance_instance;

struct TlsGuard
{
    unsigned int saved;
    TlsGuard() { saved = etMemContextS_2; etMemContextS_2 = 0x47; }
    ~TlsGuard() { etMemContextS_2 = saved; }
};

class PathManagerPositionPlayerAdapter
    : public BSTEventSink<PositionPlayerEvent>
    , public BSTEventSink<TESSleepStartEvent>
    , public BSTEventSink<TESSleepStopEvent>
    , public BSTEventSink<TESWaitStartEvent>
    , public BSTEventSink<TESWaitStopEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(TESWaitStopEvent const&, BSTEventSource<TESWaitStopEvent>*);
};

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(TESWaitStopEvent const&, BSTEventSource<TESWaitStopEvent>*)
{
    {
        TlsGuard guard;
        if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
        {
            BSPathManager_QInstance_local_static_guard |= 1;
            ::new (&BSPathManager_QInstance_instance) BSPathManager();
            atexit(atexit_BSPathManager_QInstance_instance_address);
        }
    }
    instance_bForceImmediate = 0;
    return kControlContinue;
}
}   // namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESWaitStopEvent_BSTEventSource_TESWaitStopEvent

// @f4 0x140d51b30
namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_PositionPlayerEvent_BSTEventSource_PositionPlayerEvent {
struct Message
{
    int type;
};

class __declspec(novtable) Functor_IMovementControllerNPCFunctor_dtor
{
public:
    ~Functor_IMovementControllerNPCFunctor_dtor() throw();
    virtual void Call() = 0;
};

extern void* BSTSingletonSDMBase_pinstanceS_15;
void ProcessLists_ForEachMovementController(void* owner, Functor_IMovementControllerNPCFunctor_dtor* functor) throw();
void PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSet(void* self) throw();

class PlayerSleepWaitMovementControllerAdapter
{
public:
    class SwitchToUnloadedSetControllerFunctor : public Functor_IMovementControllerNPCFunctor_dtor
    {
    public:
        SwitchToUnloadedSetControllerFunctor() throw() {}
        ~SwitchToUnloadedSetControllerFunctor() throw() {}
        virtual void Call();
    };

    virtual void v0();
    virtual int ProcessEvent(Message* msg);
};

int PlayerSleepWaitMovementControllerAdapter::ProcessEvent(Message* msg)
{
    int type = msg->type;
    if (type == 1)
    {
        SwitchToUnloadedSetControllerFunctor functor;
        ProcessLists_ForEachMovementController(BSTSingletonSDMBase_pinstanceS_15, &functor);
    }
    else if (type == 2)
    {
        PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSet((char*)this - 0x20);
    }
    return 0;
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_PositionPlayerEvent_BSTEventSource_PositionPlayerEvent

// @f4 0x140d51b90
namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStartEvent_BSTEventSource_TESSleepStartEvent {
extern "C" const unsigned char PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable[];
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_15;

void ProcessLists_ForEachMovementController(unsigned __int64 instance, const unsigned char** functor);  // ProcessLists::ForEachMovementController  // src: PDB 1.10.155
void IMovementControllerNPCFunctor_dtor(const unsigned char** functor);  // IMovementControllerNPCFunctor::~IMovementControllerNPCFunctor  // src: PDB 1.10.155

// PlayerSleepWaitMovementControllerAdapter::ProcessEvent  // src: PDB 1.10.155
__int64 PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStartEvent_BSTEventSource_TESSleepStartEvent(void* self, void* event, void* source)
{
    const unsigned char* functor = PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable;
    ProcessLists_ForEachMovementController(BSTSingletonSDMBase_pinstanceS_15, &functor);
    functor = PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable;
    IMovementControllerNPCFunctor_dtor(&functor);
    return 0;
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStartEvent_BSTEventSource_TESSleepStartEvent

// @f4 0x140d51bd0
namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStopEvent_BSTEventSource_TESSleepStopEvent {
// src: RTTI (PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor)
struct PlayerSleepWaitMovementControllerAdapter
{
    class SwitchToLoadedSetControllerFunctor
    {
    public:
        virtual bool operator()(const uint32_t& handle);
    };
};

// Reasoned: the list of actor handles the functor runs over (BSTArray: data at 0x40, size at 0x50).
struct PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStopEvent_BSTEventSource_TESSleepStopEvent_Manager
{
    uint8_t   unk00[0x40];
    uint32_t* handles; // 0x40
    uint64_t  unk48;
    uint32_t  count;   // 0x50
};

extern PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStopEvent_BSTEventSource_TESSleepStopEvent_Manager* BSTSingletonSDMBase_pinstanceS_15;

// A callback (its three arguments are not used). Switches every listed actor to its loaded-set movement controller, stopping when the functor says so.
int32_t PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStopEvent_BSTEventSource_TESSleepStopEvent(void*, void*, void*)
{
    PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStopEvent_BSTEventSource_TESSleepStopEvent_Manager* manager = BSTSingletonSDMBase_pinstanceS_15;
    PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor functor;
    bool keepGoing = true;
    for (uint32_t i = 0; i < manager->count && keepGoing; ++i)
    {
        uint32_t handle = manager->handles[i];
        keepGoing = functor(handle);
    }
    return 0;
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStopEvent_BSTEventSource_TESSleepStopEvent

// @f4 0x140d51c30
namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESWaitStartEvent_BSTEventSource_TESWaitStartEvent {
// The movement controller manager pointer.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_15;

// The functor's vtable.  src: RTTI (SwitchToUnloadedSetControllerFunctor)
extern "C" char PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable[];

// Applies the functor to the manager.  src: traced callee
extern "C" void ProcessLists_ForEachMovementController(void* pManager, void* pFunctor);

// The functor's base destructor.  src: traced callee
extern "C" void IMovementControllerNPCFunctor_dtor(void* pFunctor);

// The functor object; only its vtable pointer is stored.  src: RTTI
struct SwitchToUnloadedSetControllerFunctor {
    void* m_pVTable;   // +0x00
};

// Applies the switch-to-unloaded functor and destroys it.
// src: RTTI (PlayerSleepWaitMovementControllerAdapter, virtual slot 1)
uint32_t PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESWaitStartEvent_BSTEventSource_TESWaitStartEvent(void* self, void* pArg1, void* pArg2)
{
    SwitchToUnloadedSetControllerFunctor functor;
    functor.m_pVTable = PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable;

    ProcessLists_ForEachMovementController(BSTSingletonSDMBase_pinstanceS_15, &functor);

    functor.m_pVTable = PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable;
    IMovementControllerNPCFunctor_dtor(&functor);
    return 0;
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESWaitStartEvent_BSTEventSource_TESWaitStartEvent

// @f4 0x140d51c70
namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESWaitStopEvent_BSTEventSource_TESWaitStopEvent {
class Actor;

// A handle to a reference: index and age bits.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}

    uint32_t iHandle;
};

// A typed reference handle.  src: PC_PDB_2019 (BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;
struct PositionPlayerEvent;

// A BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>.
struct Unknown_HandleArray {
    BSPointerHandle<Actor>& operator[](uint32_t index) { return static_cast<BSPointerHandle<Actor>*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The lists of actors by process level.  src: PC_PDB_2019 (ProcessLists, 536 bytes)
class ProcessLists {
public:
    // Calls the functor for each high-process actor until it returns false.
    template <class Functor>
    void ForEachHighActor(Functor& functor)
    {
        bool keepGoing = true;
        for (uint32_t i = 0; i < HighActorHandleArray.base.size && keepGoing; ++i) {
            keepGoing = functor(HighActorHandleArray[i]);
        }
    }

    void* vtable;
    uint64_t unk08;
    uint64_t MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    uint32_t hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    Unknown_HandleArray HighActorHandleArray;
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;

// Switches the player's movement controllers around sleeping and waiting.  src: PC_PDB_2019
class PlayerSleepWaitMovementControllerAdapter : public BSTEventSink<TESSleepStartEvent>,
                                                 public BSTEventSink<TESSleepStopEvent>,
                                                 public BSTEventSink<TESWaitStartEvent>,
                                                 public BSTEventSink<TESWaitStopEvent>,
                                                 public BSTEventSink<PositionPlayerEvent> {
public:
    // Moves an actor back to its loaded movement controller set.  src: RTTI
    struct SwitchToLoadedSetControllerFunctor {
        virtual bool operator()(BSPointerHandle<Actor> hActor);  // src: PC_PDB_2019 0x140d48da0
    };

    virtual BSEventNotifyControl ProcessEvent(const TESSleepStartEvent& arEvent, BSTEventSource<TESSleepStartEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESSleepStopEvent& arEvent, BSTEventSource<TESSleepStopEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESWaitStartEvent& arEvent, BSTEventSource<TESWaitStartEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESWaitStopEvent& arEvent, BSTEventSource<TESWaitStopEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*);
};

// src: PC_PDB_2019 0x140d51c70
BSEventNotifyControl PlayerSleepWaitMovementControllerAdapter::ProcessEvent(const TESWaitStopEvent&, BSTEventSource<TESWaitStopEvent>*)
{
    SwitchToLoadedSetControllerFunctor functor;
    BSTSingletonSDMBase_pinstanceS_15->ForEachHighActor(functor);
    return BSEventNotify_Continue;
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESWaitStopEvent_BSTEventSource_TESWaitStopEvent

// @f4 0x140d51cd0
#pragma push_macro("ENGINE_LOCKS_H")
namespace ns_BSTCommonMessageQueue_BSPackedTask_Push {
// engine-locks.h: the engine's scoped locks, written as the inline helpers the game's compiler expanded.
// Our own code, written to the layouts and names in the 2019 PC development build's symbols.
//
// What each part gives under VC2012 x64 /O2:
//   BSAutoLock<BSSpinLock>              lea rbx,[obj+off]; mov rcx,rbx; xor edx,edx; call 1400244d0 ... test rbx,rbx; je;
//                                       then BSSpinLock::Unlock inline (mov e?x,[rbx+4]; lea e?x,[r?x-1]; ... lock dec)
//   BSAutoReadLock / BSAutoWriteLock    call 141b10930 / 141b109b0 ... test reg,reg; je; call 141b10bf0 / 141b10c00
//   BSAutoLock<BSNonReentrantSpinLock>  CAS 0->1, Sleep(0) for up to 0x2710 tries then Sleep(1), mfence ...
//                                       test reg,reg; je; mfence; xchg [reg],zero
//   LockWord / UnlockWord               the bool try-lock spin (lock cmpxchg; sete cl; test cl,cl; je back), mfence ...
//                                       mfence; xor edx,edx; mov eax,1; lock cmpxchg [l],edx
// The `test reg,reg; je` before every unlock is BSAutoLock's destructor testing its pointer. Keep the guard a local
// object; a hand-written Lock()/Unlock() pair loses that test.
//
// Spelling rules found while proving it:
//   - BSSpinLock comes from the shared BSSpinLock.h (standards Q5); its inline Unlock is the release.
//   - Construct the guard from the lock object (reference): there is no null test before the lock call.
//   - When the lock is the first member (offset 0), read the guarded data through an inline accessor, as the game's
//     code did (map.size(), not map.capacity - map.free): read field by field in the same function, the compiler
//     proves the pointer non-null and drops the destructor's test.
//   - A try-lock must keep its result in a named bool (bool got = CAS == 0; return got;) to keep the game's sete.
//   - BSReadWriteLock is a class; the policies are struct templates over the mutex, and BSAutoLock takes the policy
//     as a template template argument, so BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> mangles as the
//     symbols' ?$BSAutoLock@VBSReadWriteLock@@UBSAutoLockReadLockPolicy@@.
#ifndef ENGINE_LOCKS_H
#define ENGINE_LOCKS_H


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);   // __imp_Sleep 0x142c175b8

// 8 bytes: the writing thread's id, then the reader count with the write flag 0x80000000. All four are calls.
class BSReadWriteLock {
public:
    void LockForRead();     // 0x141b10930
    void LockForWrite();    // 0x141b109b0
    void UnlockRead();      // 0x141b10bf0
    void UnlockWrite();     // 0x141b10c00

    uint32_t writerThread;
    uint32_t lockState;
};

// 4 bytes, one word: 0 free, 1 taken. Both halves are inline in the game; Lock below is byte for byte the
// out-of-line copy at 0x140004c90.
class BSNonReentrantSpinLock {
public:
    void Lock() {
        uint32_t tries = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) != 0) {
            if (tries < 10000) {
                ++tries;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&word), 0);
    }

    uint32_t word;
};

// The scoped guard BSAutoLock<T, Policy> and its BSAutoLockDefaultPolicy come from the shared BSSpinLock.h (kit
// 2026-11-23.3; Q5 refuses private copies). Its reference constructor locks without a test, its pointer constructor
// locks only a non-null lock, and its destructor unlocks only a non-null lock: the `test reg,reg; je` before every
// unlock. Construct from the lock object (reference) where the game shows no test before the lock call.
//
// The read and write policies over BSReadWriteLock (BSAutoLock*Policy<M>::Lock in the symbols) are ours.
template <class M>
struct BSAutoLockReadLockPolicy {
    static void Lock(M& m) { m.LockForRead(); }
    static void Unlock(M& m) { m.UnlockRead(); }
};

template <class M>
struct BSAutoLockWriteLockPolicy {
    static void Lock(M& m) { m.LockForWrite(); }
    static void Unlock(M& m) { m.UnlockWrite(); }
};

typedef BSAutoLock<BSSpinLock> BSSpinLockGuard;
typedef BSAutoLock<BSNonReentrantSpinLock> BSNonReentrantSpinLockGuard;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> BSAutoWriteLock;

// A plain lock word spun on through a bool try (BSTCommonMessageQueue<T>'s lock at +8). The named bool is what
// keeps the game's `sete cl; test cl,cl`: `return CAS(...) == 0;` folds into a jne and moves the base register.
inline bool TryLockWord(uint32_t& word) {
    bool got = _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) == 0;
    return got;
}
inline void LockWord(uint32_t& word) {
    while (!TryLockWord(word)) {
    }
    _mm_mfence();
}
inline void UnlockWord(uint32_t& word) {
    _mm_mfence();
    _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 0, 1);
}

#endif

struct BSPackedTask;

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& message) = 0;
    virtual bool TryPush(const T& message) = 0;
    virtual bool Pop(T& message) = 0;
    virtual bool TryPop(T& message) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    bool Push(const T& message);
    bool TryPush(const T& message);
    bool Pop(T& message);
    bool TryPop(T& message);
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    uint32_t queueLock;
};

template <class T>
bool BSTCommonMessageQueue<T>::Push(const T& message)
{
    LockWord(queueLock);
    bool pushed = DoTryPush(message);
    UnlockWord(queueLock);
    return pushed;
}

// src: PC_PDB_2019 0x140d51cd0
template bool BSTCommonMessageQueue<BSPackedTask>::Push(const BSPackedTask& message);
}   // namespace ns_BSTCommonMessageQueue_BSPackedTask_Push
#pragma pop_macro("ENGINE_LOCKS_H")

// @f4 0x140d53350
namespace ns_InitGameDataThread_Start {
extern __declspec(thread) uint32_t etMemContextS_2;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void* InitGameDataThread_pInstance;
extern const void* const InitGameDataThread_vftable[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void BSThread_ctor(void* thread) throw();
extern bool BSThread_Initialize(void* thread, uint32_t stackSize, const char* name) throw();

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* eventAttributes, int manualReset, int initialState, const char* name);

struct SavedContext {
    uint32_t saved;
};

struct InitGameDataThread_140d53350 {
    const void* const* vtable;
    char baseData[0x48];
    void* startEvent;
};

// addr: 0x140d53350
// src: RTTI InitGameDataThread, PC_PDB_2019 0x140d53350 InitGameDataThread::Start
void InitGameDataThread_Start()
{
    SavedContext context;
    context.saved = etMemContextS_2;
    etMemContextS_2 = 0x56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    InitGameDataThread_140d53350* thread = (InitGameDataThread_140d53350*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(InitGameDataThread_140d53350), 0, false);
    if (thread) {
        BSThread_ctor(thread);
        thread->vtable = InitGameDataThread_vftable;
        thread->startEvent = CreateEventA(nullptr, 1, 0, nullptr);
    } else {
        thread = nullptr;
    }
    InitGameDataThread_pInstance = thread;
    BSThread_Initialize(thread, 0x20000, "InitGameDataThread");
    etMemContextS_2 = context.saved;
}
}   // namespace ns_InitGameDataThread_Start

// @f4 0x140d53420
namespace ns_VMInitThread_Start {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// VMInitThread (anonymous namespace) vtable.  src: RTTI
extern const void* VMInitThread_vftable[];

struct InitThread
{
    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* event;
};

void BSThread_ctor(InitThread* thread);
void BSThread_Initialize(InitThread* thread, uint32_t stackSize, const char* name);

extern InitThread* VMInitThread_pInstance;

// Creates the VM initialisation thread and starts it.
void VMInitThread_Start()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(InitThread), 0, false);
    InitThread* thread;
    if (memory)
    {
        thread = static_cast<InitThread*>(memory);
        BSThread_ctor(thread);
        thread->vtable = VMInitThread_vftable;
        thread->event = CreateEventA(0, 0, 0, 0);
    }
    else
    {
        thread = 0;
    }
    VMInitThread_pInstance = thread;
    BSThread_Initialize(thread, 0x10000, "VMInitThread");
}
}   // namespace ns_VMInitThread_Start

// @f4 0x140d534e0
namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSet {
struct IdArray
{
    uint8_t pad00[0x40];
    uint32_t* data;         // 0x40
    uint8_t pad48[8];
    uint32_t size;          // 0x50
};

extern IdArray* BSTSingletonSDMBase_pinstanceS_15;

class PlayerSleepWaitMovementControllerAdapter
{
public:
    // src: RTTI (nested functor vtable)
    struct SwitchToLoadedSetControllerFunctor
    {
        virtual bool operator()(const uint32_t* id);
    };
};

void PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSet(void* unused)
{
    IdArray* array = BSTSingletonSDMBase_pinstanceS_15;
    PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor functor;
    bool keepGoing = true;
    for (uint32_t i = 0; i < array->size && keepGoing; ++i)
    {
        uint32_t id = array->data[i];
        keepGoing = functor(&id);
    }
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSet

// @f4 0x140d53540
namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSet {
extern const void* const PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_15;

struct Functor {
    const void* const* vtable;
};

void ProcessLists_ForEachMovementController(void* state, Functor* functor);
void IMovementControllerNPCFunctor_dtor(Functor* functor);

void PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSet(void* unused)
{
    Functor functor;
    functor.vtable = PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable;
    ProcessLists_ForEachMovementController(BSTSingletonSDMBase_pinstanceS_15, &functor);
    functor.vtable = PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable;
    IMovementControllerNPCFunctor_dtor(&functor);
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSet

// @f4 0x140d53580
namespace ns_InitGameDataThread_ThreadProc {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct Global;
struct Manager;
struct Queue;

extern Global BSGraphics_gRenderer;
extern Manager* BSTSingletonSDMBase_pinstanceS_17;

void BSGraphics_Renderer_SetContext(Global* global, int value);
void Main_InitGameData_void();
void ArchiveManager_SetStartupFinished();
void TESDataHandler_SetMasterFileLargeBuffer(Manager* manager, int value);
Queue* BSTSingletonImplicit_StageEventSource_QInstance();
void BSTEventSource_MainStatus_StageEvent_Notify(Queue* queue, const uint32_t* value);

class InitGameDataThread
{
public:
    uint32_t InitGameDataThread_ThreadProc();
    void BSThread_SetThreadProcessor(uint32_t value);

    char pad[0x50];
    void* doneEvent;        // 0x50
};

uint32_t InitGameDataThread::InitGameDataThread_ThreadProc()
{
    BSGraphics_Renderer_SetContext(&BSGraphics_gRenderer, 0);
    BSThread_SetThreadProcessor(2);
    Main_InitGameData_void();
    ArchiveManager_SetStartupFinished();
    TESDataHandler_SetMasterFileLargeBuffer(BSTSingletonSDMBase_pinstanceS_17, -1);
    SetEvent(doneEvent);
    uint32_t message = 2;
    BSTEventSource_MainStatus_StageEvent_Notify(BSTSingletonImplicit_StageEventSource_QInstance(), &message);
    return 0;
}
}   // namespace ns_InitGameDataThread_ThreadProc

// @f4 0x140d535f0
namespace ns_VMInitThread_ThreadProc {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern char MemoryManager_Instance_cbuffer;      // memory manager
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern void* BSTSingletonSDMBase_pinstanceS_45;
extern char BSTSingletonSDMOpStaticBuffer_GameVM_QBuffer_cBuffer;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_CleanCompactingStore(void* manager, uint32_t arg) throw();
void* GameVM_ctor(void* source) throw();

class InitThread
{
public:
    uint32_t VMInitThread_ThreadProc();

    char pad00[0x50];
    void* event;        // 0x50
};

void BSThread_SetThreadProcessor(InitThread* thread, uint32_t arg) throw();

// Thread body: sets up the shared state under memory context 0x12, then signals the event.
uint32_t InitThread::VMInitThread_ThreadProc()
{
    BSThread_SetThreadProcessor(this, 3);
    ScopedMemoryContext scope(0x12);
    if (!BSTSingletonSDMBase_pinstanceS_45)
        BSTSingletonSDMBase_pinstanceS_45 = GameVM_ctor(&BSTSingletonSDMOpStaticBuffer_GameVM_QBuffer_cBuffer);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_CleanCompactingStore(&MemoryManager_Instance_cbuffer, 0);
    SetEvent(event);
    return 0;
}
}   // namespace ns_VMInitThread_ThreadProc

// @f4 0x140d536c0
namespace ns_BSTCommonMessageQueue_BSPackedTask_TryPop {
struct BSPackedTask
{
    char pTaskDataA[128];
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
    virtual bool Pop(T& aMessage);
    virtual bool TryPop(T& aMessage);
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    virtual bool TryPop(T& aMessage);
    virtual bool PushInternal(const T& aMessage);
    virtual bool PopInternal(T& aMessage);

    unsigned int uiLock;    // 0x08
};

// src: PC_PDB_2019 0x140d536c0
template <>
bool BSTCommonMessageQueue<BSPackedTask>::TryPop(BSPackedTask& aMessage)
{
    bool result = false;
    bool locked = _InterlockedCompareExchange((long*)&uiLock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        result = PopInternal(aMessage);
        _mm_mfence();
        _InterlockedCompareExchange((long*)&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_BSTCommonMessageQueue_BSPackedTask_TryPop

// @f4 0x140d53720
namespace ns_BSTCommonMessageQueue_BSPackedTask_TryPush {
struct BSPackedTask;

// BSTCommonMessageQueue<BSPackedTask>: try-lock wrapper around the queue's locked pop (slot 5).
struct MessageQueue
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual bool DoTryPop(BSPackedTask& task);

    long lock;      // 0x08

    bool BSTCommonMessageQueue_BSPackedTask_TryPush(BSPackedTask& task);
};

bool MessageQueue::BSTCommonMessageQueue_BSPackedTask_TryPush(BSPackedTask& task)
{
    bool result = false;
    bool locked = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        result = DoTryPop(task);
        _mm_mfence();
        _InterlockedCompareExchange(&lock, 0, 1);
    }
    return result;
}
}   // namespace ns_BSTCommonMessageQueue_BSPackedTask_TryPush

// @f4 0x140d53790
namespace ns_BSTEventSource_BGSFootstepEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BGSFootstepEvent_UnregisterSink

// @f4 0x140d53930
namespace ns_BSTEventSource_MainStatus_StageEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_Main(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_Main(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_MainStatus_StageEvent_UnregisterSink

// @f4 0x140d53ad0
namespace ns_BSTEventSource_UnregisterSink_BSTEventSink_BSTValueRequestEvent_HUDSubtitleDisplayEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_HUDSubtitleText(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_HUDSubtitleText(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_BSTEventSink_BSTValueRequestEvent_HUDSubtitleDisplayEvent

// @f4 0x140d53cc0
namespace ns_VMInitThread_WaitEnd {
extern char* VMInitThread_pInstance;
extern void* imp_WaitForSingleObjectEx;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool VMInitThread_WaitEnd(char* arg0, uint32_t arg1)
{
    char* value1 = VMInitThread_pInstance;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x50));
        uint32_t value3 = arg1 | 0xffffffff;
        reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(imp_WaitForSingleObjectEx)(value2, value3, 0);
        char* value5 = VMInitThread_pInstance;
        if (value5 != 0) {
            char* value6 = *reinterpret_cast<char**>(value5);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value5))[0](value5, 1);
        }
        VMInitThread_pInstance = 0;
    }
    return true;
}
}   // namespace ns_VMInitThread_WaitEnd

// @f4 0x140d53d10
namespace ns_InitGameDataThread_WaitFinished {
struct tagPOINT {
    long x;
    long y;
};

struct tagMSG {
    void* hwnd;
    unsigned int message;
    uint64_t wParam;
    int64_t lParam;
    unsigned long time;
    tagPOINT pt;
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall PeekMessageA(tagMSG* message, void* hwnd, unsigned int filterMin, unsigned int filterMax, unsigned int removeMessage);
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(const tagMSG* message);
extern "C" __declspec(dllimport) int64_t __stdcall DispatchMessageA(const tagMSG* message);

// A worker whose completion event is waited on while the message pump keeps running.
class BackgroundTask {
public:
    virtual ~BackgroundTask();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* doneEvent;   // 0x50
};

extern BackgroundTask* InitGameDataThread_pInstance;
extern bool RecordRawInputFlag;

// Waits for the background task to finish, pumping window messages meanwhile, then deletes it.
bool InitGameDataThread_WaitFinished()
{
    if (InitGameDataThread_pInstance) {
        while (InitGameDataThread_pInstance && WaitForSingleObject(InitGameDataThread_pInstance->doneEvent, 0) != 0) {
            Sleep(0);
            tagMSG message;
            memset(&message, 0, sizeof(message));
            RecordRawInputFlag = false;
            while (PeekMessageA(&message, 0, 0, 0, 1)) {
                TranslateMessage(&message);
                DispatchMessageA(&message);
            }
            RecordRawInputFlag = true;
        }
        delete InitGameDataThread_pInstance;
        InitGameDataThread_pInstance = 0;
    }
    return true;
}
}   // namespace ns_InitGameDataThread_WaitFinished

// @f4 0x140d53eb0
namespace ns_BSTObjectArena_begin_Main {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin_void_Main(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_Main

// @f4 0x142a9f220
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Main {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Main();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Main() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Main);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Main

// @f4 0x142a9f250
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Main {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Main()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Main

// @f4 0x142a9f260
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Main {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Main

// @f4 0x142a9f2b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main

// @f4 0x142a9f2c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Main_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Main_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_2

// @f4 0x142a9f2d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Main_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Main_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_3

// @f4 0x142a9f2e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Main_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Main_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_4

// @f4 0x142a9f2f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Main_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Main_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_5

// @f4 0x142a9f300
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Main_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Main_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_6

// @f4 0x142a9f310
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_7 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_7();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Main_7()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Main_7);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_7

// @f4 0x142a9f320
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_8 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_8();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Main_8()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Main_8);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_8

// @f4 0x142a9f330
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_9 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_9();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Main_9()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Main_9);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_9

// @f4 0x142a9f340
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_10 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_10();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Main_10()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Main_10);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_10

// @f4 0x142a9f350
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_11 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_11();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Main_11()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Main_11);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_11

// @f4 0x142a9f360
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_12 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_12();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Main_12()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Main_12);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_12

// @f4 0x142a9f370
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_13 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_13();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Main_13()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Main_13);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_13

// @f4 0x142a9f380
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_14 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_14();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Main_14()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Main_14);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_14

// @f4 0x142a9f390
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_15 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_15();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Main_15()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Main_15);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Main_15

// @f4 0x142a9f3a0
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_Main {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor_void(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_Main();

void init_BGSProcedureTyped_ProcedureTypeName_Main()
{
    BSFixedString_ctor_void(BGSProcedureTyped_ProcedureTypeName);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_Main);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_Main

// @f4 0x142a9f3c0
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_Main_2 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_4[];
void BSFixedString_ctor_void(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_Main_2();

void init_BGSProcedureTyped_ProcedureTypeName_Main_2()
{
    BSFixedString_ctor_void(BGSProcedureTyped_ProcedureTypeName_4);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_Main_2);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_Main_2

// @f4 0x142a9f3e0
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_Main_3 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_7[];
void BSFixedString_ctor_void(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_Main_3();

void init_BGSProcedureTyped_ProcedureTypeName_Main_3()
{
    BSFixedString_ctor_void(BGSProcedureTyped_ProcedureTypeName_7);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_Main_3);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_Main_3

// @f4 0x142a9f400
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor_void(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main()
{
    BSFixedString_ctor_void(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main

// @f4 0x142a9f420
namespace ns_init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main {
extern unsigned char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor_void(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main();

void init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main()
{
    BSFixedString_ctor_void(BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main

// @f4 0x142a9f440
namespace ns_init_BGSTypedItem_TypeName_Main {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor_void(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_Main();

void init_BGSTypedItem_TypeName_Main()
{
    BSFixedString_ctor_void(BGSTypedItem_TypeName_11);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_Main);
}
}   // namespace ns_init_BGSTypedItem_TypeName_Main

// @f4 0x142a9f460
namespace ns_init_BGSTypedItem_TypeName_Main_2 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor_void(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_Main_2();

void init_BGSTypedItem_TypeName_Main_2()
{
    BSFixedString_ctor_void(BGSTypedItem_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_Main_2);
}
}   // namespace ns_init_BGSTypedItem_TypeName_Main_2

// @f4 0x142a9f480
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor_void(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main()
{
    BSFixedString_ctor_void(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main

// @f4 0x142a9f4a0
namespace ns_init_BGSTypedItem_TypeName_Main_3 {
// init_BGSTypedItem_TypeName_Main_3: runs the BSFixedString_ctor_void one-time setup over its singleton state at
// BGSTypedItem_TypeName_6, then forwards to atexit_atonexit whose result is the return value;
// the second singleton atexit_BGSTypedItem_TypeName_Main_3 travels to that callee in rcx.

extern unsigned char BGSTypedItem_TypeName_6; // singleton state consumed by BSFixedString_ctor_void
extern unsigned char atexit_BGSTypedItem_TypeName_Main_3; // singleton forwarded to atexit_atonexit

void BSFixedString_ctor_void(unsigned char* state);
int atexit_atonexit(unsigned char* singleton);

int init_BGSTypedItem_TypeName_Main_3()
{
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_6);
    return atexit_atonexit(&atexit_BGSTypedItem_TypeName_Main_3);
}
}   // namespace ns_init_BGSTypedItem_TypeName_Main_3

// @f4 0x142a9f4c0
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor_void(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main()
{
    BSFixedString_ctor_void(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main

// @f4 0x142a9f4e0
namespace ns_init_BGSTypedItem_TypeName_Main_4 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor_void(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_Main_4();

void init_BGSTypedItem_TypeName_Main_4()
{
    BSFixedString_ctor_void(BGSTypedItem_TypeName_2);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_Main_4);
}
}   // namespace ns_init_BGSTypedItem_TypeName_Main_4

// @f4 0x142a9f500
namespace ns_init_BGSTypedItem_TypeName_Main_5 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor_void(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_Main_5();

void init_BGSTypedItem_TypeName_Main_5()
{
    BSFixedString_ctor_void(BGSTypedItem_TypeName_4);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_Main_5);
}
}   // namespace ns_init_BGSTypedItem_TypeName_Main_5

// @f4 0x142a9f520
namespace ns_init_BGSTypedItem_TypeName_Main_6 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor_void(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_Main_6();

void init_BGSTypedItem_TypeName_Main_6()
{
    BSFixedString_ctor_void(BGSTypedItem_TypeName_5);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_Main_6);
}
}   // namespace ns_init_BGSTypedItem_TypeName_Main_6

// @f4 0x142a9f540
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Main {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor_void(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Main();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Main()
{
    BSFixedString_ctor_void(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Main);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Main

// @f4 0x142a9f560
namespace ns_init_BGSTypedItem_TypeName_Main_7 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor_void(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_Main_7();

void init_BGSTypedItem_TypeName_Main_7()
{
    BSFixedString_ctor_void(BGSTypedItem_TypeName_3);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_Main_7);
}
}   // namespace ns_init_BGSTypedItem_TypeName_Main_7

// @f4 0x142a9f580
namespace ns_init_Main_hDebugTextReference {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int Main_hDebugTextReference;

void init_Main_hDebugTextReference()
{
	Main_hDebugTextReference = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_Main_hDebugTextReference

// @f4 0x142a9f590
namespace ns_init_Main_sp3DMenuRoot {
void atexit_Main_sp3DMenuRoot();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Main_sp3DMenuRoot()
{
    atexit_atonexit(atexit_Main_sp3DMenuRoot);
}
}   // namespace ns_init_Main_sp3DMenuRoot

// @f4 0x142a9f5a0
namespace ns_init_Main_spFog {
void atexit_Main_spFog();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Main_spFog()
{
    atexit_atonexit(atexit_Main_spFog);
}
}   // namespace ns_init_Main_spFog

// @f4 0x142a9f5b0
namespace ns_init_Main_spMenuRoot {
void atexit_Main_spMenuRoot();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Main_spMenuRoot()
{
    atexit_atonexit(atexit_Main_spMenuRoot);
}
}   // namespace ns_init_Main_spMenuRoot

// @f4 0x142a9f5c0
namespace ns_init_Main_spSkyRoot {
void atexit_Main_spSkyRoot();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Main_spSkyRoot()
{
    atexit_atonexit(atexit_Main_spSkyRoot);
}
}   // namespace ns_init_Main_spSkyRoot

// @f4 0x142a9f5d0
namespace ns_init_Main_spWeatherRoot {
void atexit_Main_spWeatherRoot();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Main_spWeatherRoot()
{
    atexit_atonexit(atexit_Main_spWeatherRoot);
}
}   // namespace ns_init_Main_spWeatherRoot

// @f4 0x142a9f5e0
namespace ns_init_Main_spWorldRoot {
void atexit_Main_spWorldRoot();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Main_spWorldRoot()
{
    atexit_atonexit(atexit_Main_spWorldRoot);
}
}   // namespace ns_init_Main_spWorldRoot

// @f4 0x142a9f5f0
namespace ns_init_BSAttachTechniques_AttachTechniqueM_Main {
void atexit_BSAttachTechniques_AttachTechniqueM_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM_Main()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_Main);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_Main

// @f4 0x142a9f600
namespace ns_init_ComplexWatchRefsA {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char ComplexWatchRefsA[];
extern unsigned char ComplexWatchRefsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ComplexWatchRefsA();

void init_ComplexWatchRefsA()
{
    BSTArrayHeapAllocator_ctor(ComplexWatchRefsA);
    BSTArrayBase_ctor(ComplexWatchRefsA_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = ComplexWatchRefsA;
        BSTArrayBase_InitialReserve(ComplexWatchRefsA_iSize, &tmp, 8 + 2, 8);
    }
    atexit_atonexit(atexit_ComplexWatchRefsA);
}
}   // namespace ns_init_ComplexWatchRefsA

// @f4 0x142a9f660
namespace ns_init_DEG_15_Main {
extern float DEG_1_Main;
extern float real_41700000;
extern float DEG_15_Main;

void init_DEG_15_Main()
{
	DEG_15_Main = real_41700000 * DEG_1_Main;
}
}   // namespace ns_init_DEG_15_Main

// @f4 0x142a9f680
namespace ns_init_DEG_1_Main {
extern float DEG_TO_RAD_Main;
extern float DEG_1_Main;

void init_DEG_1_Main()
{
    DEG_1_Main = DEG_TO_RAD_Main;
}
}   // namespace ns_init_DEG_1_Main

// @f4 0x142a9f6a0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Main {
extern unsigned char EmptyIdentifierSC_Main[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Main()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_Main, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Main

// @f4 0x142a9f720
namespace ns_init_NiParticleSDMObject_Main {
extern unsigned char NiParticleSDMObject_Main[];
void NiParticleSDM_ctor(void*);

void init_NiParticleSDMObject_Main()
{
    NiParticleSDM_ctor(NiParticleSDMObject_Main);
}
}   // namespace ns_init_NiParticleSDMObject_Main

// @f4 0x142aa03f0
namespace ns_init_bPauseOnAltTab {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bPauseOnAltTab_2;   // INISetting "bPauseOnAltTab:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bPauseOnAltTab();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPauseOnAltTab:General": registers it with the INISettingCollection.
// src: STRING "bPauseOnAltTab:General" (the key of the setting at bPauseOnAltTab_2)
void InitINISetting_bPauseOnAltTab_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bPauseOnAltTab_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bPauseOnAltTab);
}
}   // namespace ns_init_bPauseOnAltTab

// @f4 0x142aa0b10
namespace ns_init_MainSinks_characterCollisionPlayerEventAdapter {
void atexit_MainSinks_characterCollisionPlayerEventAdapter();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MainSinks_characterCollisionPlayerEventAdapter is statically initialised with the CharacterCollisionMessagePlayerAdapter vtable)
// Registers the exit-time destructor of that CharacterCollisionMessagePlayerAdapter object.
int RegisterExitDestructor_CharacterCollisionMessagePlayerAdapter()
{
    return atexit_atonexit(atexit_MainSinks_characterCollisionPlayerEventAdapter);
}
}   // namespace ns_init_MainSinks_characterCollisionPlayerEventAdapter

// @f4 0x142aa0b20
namespace ns_init_dataHandlerPostBuildFileListSource {
struct FileListEventQueue
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

union FileListEventLock
{
    BSSpinLock fields;
    volatile uint64_t state;
};

struct FileListEventSource
{
    FileListEventLock lock;
    FileListEventQueue sinks;
    FileListEventQueue pendingRegistrations;
    FileListEventQueue pendingRemovals;
    uint8_t notifyDepth;
};

extern FileListEventSource dataHandlerPostBuildFileListSource;
extern FileListEventSource* BSTSingletonExplicit_pInstanceS_2;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* array);
void atexit_dataHandlerPostBuildFileListSource();
void atexit_atonexit(void (*destroy)());

// src: PC_PDB_2019 0x142aa0b20
void InitDataHandlerPostBuildFileListSource()
{
    FileListEventSource& source = dataHandlerPostBuildFileListSource;
    source.lock.fields.lockCount = 0;
    source.lock.state;
    BSTArrayHeapAllocator_ctor(&source.sinks.allocator);
    BSTArrayBase_ctor(&source.sinks.array);
    BSTArrayHeapAllocator_ctor(&source.pendingRegistrations.allocator);
    BSTArrayBase_ctor(&source.pendingRegistrations.array);
    BSTArrayHeapAllocator_ctor(&source.pendingRemovals.allocator);
    BSTArrayBase_ctor(&source.pendingRemovals.array);
    BSTSingletonExplicit_pInstanceS_2 = &source;
    source.notifyDepth = 0;
    atexit_atonexit(atexit_dataHandlerPostBuildFileListSource);
}
}   // namespace ns_init_dataHandlerPostBuildFileListSource

// @f4 0x142aa0bb0
namespace ns_init_MainSinks_doorObstacleAdapter {
void atexit_MainSinks_doorObstacleAdapter();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MainSinks_doorObstacleAdapter is statically initialised with the DoorObstacleAdapter vtable)
// Registers the exit-time destructor of that DoorObstacleAdapter object.
int RegisterExitDestructor_DoorObstacleAdapter()
{
    return atexit_atonexit(atexit_MainSinks_doorObstacleAdapter);
}
}   // namespace ns_init_MainSinks_doorObstacleAdapter

// @f4 0x142aa0c30
namespace ns_init_bhkConvert_fBS2HkScaleSC_Main {
extern float fHk2BSScaleSC_Main;
extern float fBS2HkScaleSC_Main;

float init_bhkConvert_fBS2HkScaleSC_Main()
{
    fBS2HkScaleSC_Main = 1.0f / fHk2BSScaleSC_Main;
    return 1.0f / fHk2BSScaleSC_Main;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Main
