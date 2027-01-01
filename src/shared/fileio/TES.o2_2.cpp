// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include <Windows.h>
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "types/BGSSaveLoadGame.h"
#include "layout/NiNode.h"
#include "layout/NiTObjectArray_NiAVObject.h"
#include "BSTArray.inl"
#include "NiPointer.h"
#include "shared/BSTTuple.h"

// @f4 0x140109010  bsresource/bsresourcestreamer.h:365
// A 64-byte node of the pool; nodes are chained through next.
struct PoolNode
{
    uint64_t data00;
    uint64_t data08;
    uint64_t data10;
    uint64_t data18;
    uint64_t data20;
    uint64_t data28;
    uint64_t data30;
    PoolNode* next;
};

void BSFixedString_operator_assign(uint64_t* destination, const uint64_t* source);

// Per-node record kept in a parallel table: a kind byte and a value.
struct PoolRecord
{
    uint8_t UserArgs;
    uint64_t NameText;

    void Assign(const PoolRecord& other)
    {
        UserArgs = other.UserArgs;
        BSFixedString_operator_assign(&NameText, &other.NameText);
    }
};

struct NodePool
{
    uint8_t pTableA[0x20000];
    PoolNode Queue[0x3010];
    PoolRecord records[1];

    PoolNode* BSResource_Streamer_AcquireEntry_BSShaderData(PoolNode* node, PoolRecord* out);
};

// Copies the node's record to out, unlinks the node and returns the node that followed it.
PoolNode* NodePool::BSResource_Streamer_AcquireEntry_BSShaderData(PoolNode* node, PoolRecord* out)
{
    PoolNode* presult = node->next;
    out->Assign(records[(uint32_t)(node - Queue)]);
    node->next = 0;
    return presult;
}

// @f4 0x140109070  bscore/BSTArray.inl:584
struct CellAttachDetachEvent;
template unsigned int BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<CellAttachDetachEvent>* const&);

// @f4 0x1401090d0  bscore/BSTArray.inl:584
namespace LoadingStatusChanged { struct Event; }
template unsigned int BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>::Add(BSTEventSink<LoadingStatusChanged::Event>* const&);

// @f4 0x140109130  bscore/BSTArray.inl:584
template unsigned int BSTArray<TESObjectCELL*, BSScrapArrayAllocator>::Add(TESObjectCELL* const&);

// @f4 0x140109190  bscore/BSTArray.inl:584
template unsigned int BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>::Add(TESObjectREFR* const&);

// @f4 0x1401091f0  bscore/BSTArray.inl:584
template unsigned int BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::Add(const NiPointer<TESObjectREFR>&);

// @f4 0x140109260  bscore/bstlocklessqueue.h:218
struct LockFreeQueue {
    void* QueueA[0x4000];
    volatile long uiQueueStart;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long uiQueueFetched;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long uiQueueEnd;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long uiQueueAlloced;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BSShaderData(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BSShaderData(void* item) {
    unsigned int i;
    for (i = uiQueueAlloced; ; i = uiQueueAlloced) {
        if (((uiQueueFetched ^ (i + 1)) & 0x3fff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&uiQueueAlloced, i + 1, i) == i) {
            break;
        }
    }
    QueueA[i & 0x3fff] = item;
    unsigned int j = uiQueueEnd;
    if (QueueA[j & 0x3fff]) {
        do {
            if (uiQueueEnd == uiQueueAlloced) {
                break;
            }
            if (_InterlockedCompareExchange(&uiQueueEnd, j + 1, j) != j) {
                break;
            }
            j = uiQueueEnd;
        } while (QueueA[j & 0x3fff]);
    }
}

// @f4 0x140109330  bscore/BSTArray.inl:731
struct CellAttachDetachEvent;
template unsigned int BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140109370  bscore/BSTArray.inl:731
namespace LoadingStatusChanged { struct Event; }
template unsigned int BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1401093b0  bscore/BSTArray.inl:731
template unsigned int BSTArray<TESObjectCELL*, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x1401093f0  bscore/BSTArray.inl:731
template unsigned int BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140109430  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSTTuple<TESActorBase*,unsigned short>, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140109470  bscore/BSTArray.inl:731
template unsigned int BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x1401094d0  bsresource/BSResourceEntryDB.h:615
// The record whose member at +0x20 is handed on.
struct Record094d0
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* pStream;     // 10
	void* pNext;     // 18
	void* Data;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Context094d0
{
	void* m_value;  // 00

	~Context094d0() {}
};

void BSMaterialDB_DBTraits_Create(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void BSResource_EntryDBBase_CallFactoryCreate_BSMaterialDB(Context094d0 a_context, void* arspCurr, void* apNameText, void* arUserArgs, Record094d0* apEntry)
{
	BSMaterialDB_DBTraits_Create(arspCurr, apNameText, arUserArgs, &apEntry->Data);
}

// @f4 0x140109540  bscore/BSTArray.inl:1188
struct CellAttachDetachEvent;
template void BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140109570  bscore/BSTArray.inl:1188
namespace LoadingStatusChanged { struct Event; }
template void BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1401095a0  bscore/BSTArray.inl:1188
class BGSDefaultObject;
template void BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1401095d0  bscore/BSTArray.inl:1188
template void BSTArray<TESObjectCELL*, BSScrapArrayAllocator>::Clear(bool);

// @f4 0x140109600  bscore/BSTArray.inl:1188
template void BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140109630  bscore/BSTArray.inl:1188
template void BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140109660  bscore/BSTArray.inl:1188
template void BSTArray<BSTTuple<TESActorBase*,unsigned short>, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140109690  bscore/BSTArray.inl:1188
template void BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::Clear(bool);

// @f4 0x140109950  bsresource/bsresourceentrycache.h:796
namespace ns_BSResource_REntryCache_Destroy_BGSDistantObjectBlock {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_BGSDistantObjectBlock(void* unused, void* apEntry)
{
    if (apEntry == nullptr)
        return;

    BSResource_EntryBase_dtor(apEntry);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apEntry, false);
}
}   // namespace ns_BSResource_REntryCache_Destroy_BGSDistantObjectBlock

// @f4 0x1401099a0  bsresource/bsresourceentrycache.h:796
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_BGSDistantTreeBlock(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSResource_EntryBase_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}

// @f4 0x1401099f0  bsresource/bsresourceentrycache.h:796
namespace ns_BSResource_REntryCache_Destroy_BGSTerrainChunk {
struct Resource;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(Resource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSResource_REntryCache_Destroy_BGSTerrainChunk(void*, Resource* apEntry)
{
    if (apEntry)
    {
        BSResource_EntryBase_dtor(apEntry);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apEntry, false);
    }
}
}   // namespace ns_BSResource_REntryCache_Destroy_BGSTerrainChunk

// @f4 0x140109a50  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace LoadingStatusChanged { struct Event; }
template void BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140109a60  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
class BGSDefaultObject;
template void BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140109a70  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
template void BSTArray<TESObjectCELL*, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140109a80  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
template void BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140109a90  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
template void BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140109aa0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
template void BSTArray<BSTTuple<TESActorBase*,unsigned short>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140109ab0  bscore/BSTArray.inl:1452
template void BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140109b20  shared/fileio/TES.h:170
// Does nothing (an empty override or callback).
void AddCellGrassTask_Finish()
{
}

// @f4 0x140109b30  bsmain/BSUtilities.h:163
namespace ns_FloatToInt {
int FloatToIntTruncate(float afFloat)
{
    return (int)afFloat;
}
}   // namespace ns_FloatToInt

// @f4 0x140109b40  bsmain/BSUtilities.h:155
int32_t FloatToIntTruncate(float afFloat)
{
    return (int32_t)afFloat;
}

// @f4 0x140109b50  bsresource/BSResourceEntryDB.h:1569
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_Force {
struct BSFixedString { void* pData; ~BSFixedString() throw(); };
void BSFixedString_ctor(BSFixedString*) throw();
struct BSResource_EntryDBTraits_CArgs { bool UserArgs; BSFixedString NameText; BSResource_EntryDBTraits_CArgs() throw() : UserArgs(false) { BSFixedString_ctor(&NameText); } };
struct Clip { char pad[0xc]; unsigned int Ctrl; };
struct Graph { void* BSResource_Streamer_PopMatchingEntry_BSShaderData(Clip*, BSResource_EntryDBTraits_CArgs*) throw(); };
struct Mgr {
    char pad[0x100]; Graph graph;
    void BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB(Clip*, BSResource_EntryDBTraits_CArgs*, void*) throw();
};
struct Caps {
    char pad[0x100]; Mgr mgr;
    int BSResource_EntryDB_BSMaterialDB_DBTraits_Force(Clip* const& clip);
};
int Caps::BSResource_EntryDB_BSMaterialDB_DBTraits_Force(Clip* const& arHandle) {
    Clip* pentry = arHandle;
    int result = 0;
    unsigned int state = pentry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        Mgr* m = &mgr;
        {
            BSResource_EntryDBTraits_CArgs info;
            if (m->graph.BSResource_Streamer_PopMatchingEntry_BSShaderData(pentry, &info)) m->BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB(pentry, &info, 0);
        }
        state = pentry->Ctrl & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000) result = 1;
    }
    return result;
}
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_Force

// @f4 0x140109c00  bsresource/BSResourceEntryDB.h:754
// src: PDB 1.10.155 name BSResource::EntryDBBase::ForceLoadEntry.
extern "C" {
void BSFixedString_ctor(uint64_t* scope);
void* BSResource_Streamer_PopMatchingEntry_BSShaderData(void* entries, const void* key, bool* found);
void BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB(void* owner, const void* key, bool* found, bool notify);
void BSFixedString_dtor(uint64_t* scope);
}

void BSResource_EntryDBBase_EntryDBTraits_DBTraits_ForceLoadEntry(uint8_t* owner, const void* key)
{
    struct {
        bool found;
        uint64_t scope;
    } state;

    state.found = false;
    BSFixedString_ctor(&state.scope);
    if (BSResource_Streamer_PopMatchingEntry_BSShaderData(owner + 0x100, key, &state.found)) {
        BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB(owner, key, &state.found, false);
    }
    BSFixedString_dtor(&state.scope);
}

// @f4 0x140109d10  shared/tesforms/world/TESObjectCELL.h:1272
// src: PDB 1.10.155 name TESObjectCELL::GetChildNode.
extern "C" layout::NiNode* TESObjectCELL_Get3D(void* owner);

void* TESObjectCELL_GetChildNode(void* owner, uint32_t aeIndex)
{
    layout::NiNode* pn = TESObjectCELL_Get3D(owner);
    if (pn && aeIndex < pn->m_kChildren.m_usSize)
        return reinterpret_cast<void**>(pn->m_kChildren.m_pBase)[aeIndex];

    return nullptr;
}

// @f4 0x140109f40  bsshader/BSShaderManager.h:607
class ShadowSceneNode;
extern ShadowSceneNode* BSShaderManager_St[];

// src: directional shadow-light caller and the shadow scene node table in BSShaderManager.
ShadowSceneNode* GetShadowSceneNode(int aiIndex)
{
    return BSShaderManager_St[aiIndex];
}

// @f4 0x140109f50  shared/tesforms/world/TESObjectCELL.h:694
// The object the accessor reads from. Only one access is visible, so only two things about
// the layout are claimed: the flag sits at +0x40, and it is the top bit of a 16-bit flag
// unit whose other seven bits are read elsewhere. A byte-wide unit would shift and be done;
// the shift-then-mask form needs the wider unit.
struct FlagWordOwner
{
    char reserved[0x40];
    unsigned short lowBits : 7;
    unsigned short highBit : 1;
};

// Reads bit 7 of the flag unit at +0x40 and returns it as 0 or 1. Nothing here says whether
// the caller treats that 0 or 1 as a flag, so the answer is left at the width it is read at.
unsigned char TESObjectCELL_GetShowSky(FlagWordOwner* owner)
{
    return owner->highBit;
}

// @f4 0x140109f60  gamebryo/corelibs/nimain/NiTArray.inl:53
struct WordField {
    void* unk00;      // 0x00
    void* m_pBase;      // 0x08
    uint16_t m_usMaxSize;   // 0x10
    uint16_t m_usSize;  // 0x12
};

uint16_t NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_GetSize(WordField* self)
{
    return self->m_usSize;
}

// @f4 0x140109f70  shared/fileio/TES.h:487
struct Obj {
    char m_pad_0x0[0x98];
    void* pSky;
};

void* TES_GetSky(Obj* self) { return self->pSky; }

// @f4 0x140109f80  bscore/bstintrusiverbtree.h:381
extern "C" void* BSTIntrusiveRBTree_Iterate_BSShaderData(void* self);
// src: PC_PDB_2019 0x140109f80
void* BSTIntrusiveRBTree_GetSuccessor_BSShaderData(void* apNode) { return BSTIntrusiveRBTree_Iterate_BSShaderData(apNode); }

// @f4 0x140109f90  shared/sky/Sky.h:450
struct Object {
    uint8_t pad0[0x80];
    void* pSun;
};

void* Sky_GetSun(Object* obj)
{
    return obj->pSun;
}

// @f4 0x140109fa0  shared/sky/Sun.h:101
struct UnkObject {
    uint64_t unk00;
    uint64_t spRoot;
    uint64_t spSunBaseNode;
    uint64_t spSunGlareNode;
    uint64_t spSunBase;
    uint64_t spSunQuery;
    uint64_t spSunGlare;
    void* spLight;
};

void* Sun_GetSunLight(UnkObject* self) {
    return &self->spLight;
}

// @f4 0x140109fb0  game/savegame/BGSSaveLoadGame.h:180
enum SaveLoadThreadFlags { kDisallowChanges = 1 };

// This query uses only the low byte of the thread's save/load flags.
extern __declspec(thread) unsigned char BGSSaveLoadGame_iThreadSpecificFlags;


// src: PC_PDB_2019 0x140109fb0
bool BGSSaveLoadGame::GetThreadAllowChanges() const {
    const bool allowed = (BGSSaveLoadGame_iThreadSpecificFlags & kDisallowChanges) == 0;
    return allowed;
}

// @f4 0x140109fe0  bsshader/BSShaderManager.h:297
extern "C" float BSShaderManager_St_fTimerValues_0[];

float BSShaderManager_GetTimer(int32_t iDelta)
{
    float val = BSShaderManager_St_fTimerValues_0[iDelta];
    return val;
}

// @f4 0x140109ff0  shared/tesforms/world/TESObjectCELL.h:551
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned int iFormFlags;
};
unsigned char TESObjectCELL_GetTransitionCell(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->iFormFlags >> 4);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
