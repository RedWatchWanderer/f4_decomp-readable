// Functions of shared/pathfinding/navmeshinfo/PrecomputedNavmeshInfoPath in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/BlockPool.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/EntryManager.h"
#include "shared/LookupKey.h"
#include "shared/ManagedObject.h"
#include "shared/NodeQueue.h"
#include "shared/OwnerStandIn.h"
#include "shared/PointerBlockPool.h"
#include "shared/PoolBlock.h"
#include "shared/QueueNode.h"
#include "shared/ForEachReferenceFunc.h"
#include "types/TESObjectCELL.h"
#include "enums/BSContainer.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "BSTArray.inl"
#include "BSScrapArray.inl"
#include "BSTObjectArena.h"

template <class L, class R> struct ArrayEqualFunctor;
class BSNavmeshInfo;

// @f4 0x140754f70  shared/pathfinding/navmeshinfo/PrecomputedNavmeshInfoPath.cpp:34
void BSPrecomputedNavmeshInfoPathMap_ctor();

void *PrecomputedNavmeshInfoPathMap_ctor(void *object) {
  BSPrecomputedNavmeshInfoPathMap_ctor();
  return object;
}

// @f4 0x140754f90  shared/pathfinding/navmeshinfo/PrecomputedNavmeshInfoPath.cpp:40
void BSPrecomputedNavmeshInfoPathMap_dtor(void*);
void BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths(void*);

void PrecomputedNavmeshInfoPathMap_dtor(void* apArg1)
{
    BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths(apArg1);
    BSPrecomputedNavmeshInfoPathMap_dtor(apArg1);
}

// @f4 0x140755390  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PrecomputedNavmeshInfoPath_lambda_bb642053_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PrecomputedNavmeshInfoPath_lambda_bb642053_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_PrecomputedNavmeshInfoPath_lambda_bb642053_operator_call

// @f4 0x140755410  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PrecomputedNavmeshInfoPath_lambda_dbf33b2a_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}

// @f4 0x1407554e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PrecomputedNavmeshInfoPath_lambda_de6c6672_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PrecomputedNavmeshInfoPath_lambda_de6c6672_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_PrecomputedNavmeshInfoPath_lambda_de6c6672_operator_call

// @f4 0x140755530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PrecomputedNavmeshInfoPath_lambda_de6c6672_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PrecomputedNavmeshInfoPath_lambda_de6c6672_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PrecomputedNavmeshInfoPath_lambda_de6c6672_helper_func_cdecl

// @f4 0x1407555b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PrecomputedNavmeshInfoPath_lambda_9f6f04dc_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PrecomputedNavmeshInfoPath_lambda_9f6f04dc_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PrecomputedNavmeshInfoPath_lambda_9f6f04dc_operator_call

// @f4 0x1407555d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PrecomputedNavmeshInfoPath_lambda_9f6f04dc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool PrecomputedNavmeshInfoPath_lambda_9f6f04dc_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PrecomputedNavmeshInfoPath_lambda_9f6f04dc_helper_func_cdecl

// @f4 0x140755630  bscore/bstarrayalg.h:364
namespace ns_AddUnique_TESObjectREFR_BSTObjectArenaScrapAlloc_32_PrecomputedNavmeshInfoPath {
struct TESObjectREFR;

// src: PC_PDB_2019 0x140755630 (BSTObjectArena<TESObjectREFR const*,BSTObjectArenaScrapAlloc,32>, size field only)
struct BSTObjectArena_TESObjectREFR_ptr_BSTObjectArenaScrapAlloc_32 {
    uint8_t pad[0x38];   // src: reasoned
    uint32_t Size;     // src: reasoned
};

// src: PC_PDB_2019 Find<TESObjectREFR const*,ArrayEqualFunctor,BSTObjectArenaScrapAlloc,...>
int Find_TESObjectREFR_ptr_ArrayEqualFunctor_TESObjectREFR_ptr(BSTObjectArena_TESObjectREFR_ptr_BSTObjectArenaScrapAlloc_32* arena, const TESObjectREFR* const* value, uint32_t* outIndex);
// src: PC_PDB_2019 BSTObjectArena<...>::Reserve
const TESObjectREFR** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_PrecomputedNavmeshInfoPath(BSTObjectArena_TESObjectREFR_ptr_BSTObjectArenaScrapAlloc_32* arena);

uint32_t AddUnique_TESObjectREFR_BSTObjectArenaScrapAlloc_32_PrecomputedNavmeshInfoPath(BSTObjectArena_TESObjectREFR_ptr_BSTObjectArenaScrapAlloc_32& arObjectArena, const TESObjectREFR* const& arValue) {
    uint32_t index;
    uint32_t uielementIndex = Find_TESObjectREFR_ptr_ArrayEqualFunctor_TESObjectREFR_ptr(&arObjectArena, &arValue, &index);
    if (uielementIndex == (uint32_t)-1) {
        uielementIndex = arObjectArena.Size;
        const TESObjectREFR** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_PrecomputedNavmeshInfoPath(&arObjectArena);
        if (slot) {
            *slot = arValue;
        }
    }
    return uielementIndex;
}
}   // namespace ns_AddUnique_TESObjectREFR_BSTObjectArenaScrapAlloc_32_PrecomputedNavmeshInfoPath

// @f4 0x1407556b0  bscore/bstarrayalg.h:197
int32_t Find_BSNavmeshInfo_PrecomputedNavmeshInfoPath(const void* arArray, const uint64_t* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSNavmeshInfo const*,BSNavmeshInfo const*>& arFunctor) {
    const uint32_t isize = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(arArray) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = aiStartIndex; i < isize && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(arArray) + 8);
        if (data[i] == *arValue) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x140755700  bscore/bstarrayalg.h:220
struct PointerArray {
    void* pScrapHeap;
    const void** pBuffer;
    signed char pad10[8];
    uint32_t iSize;
};

int Find_BSNavmeshInfo_BSScrapArrayAllocator_BSNavmeshInfo_PrecomputedNavmeshInfoPath(PointerArray* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->iSize; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->pBuffer + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}

// @f4 0x140755750  bscore/bstarrayalg.h:226
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: PDB 1.10.155 name Find; description (ours): layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// description (ours): (index of the element equal to *value in read order, -1 when absent)
int Find_TESObjectREFR_ptr_ArrayEqualFunctor_TESObjectREFR_ptr(SegmentedPointerArray* arObjectArena, void* const* arValue)
{
    unsigned int iretIndex = 0;
    SegmentIterator it = arObjectArena->Begin();
    void** end = arObjectArena->Normalize(arObjectArena->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *arValue)
            return iretIndex;
        ++current;
        ++iretIndex;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}

// @f4 0x140755830  shared/tesforms/world/TESWorldSpace.h:382
namespace ns_TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor {
namespace BSContainer {
enum ForEachResult {
    Stop,
    Continue
};
}

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    explicit BSTScatterTableIterator(E* apEnd) : entry(apEnd), last(apEnd) {}

    bool IsValid() const { return entry >= last || entry->next; }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->next);
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }

    E* entry;
    E* last;
};

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K, class V>
class BSTCellMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    typedef BSTScatterTableIterator<Entry> iterator;

    iterator begin() const { return iterator(entries, size); }
    iterator end() const { return iterator(entries ? entries + size : 0); }
    void GetAt(const iterator& aIter, V& aValue) const
    {
        if (aIter.entry)
            aValue = aIter.entry->second;
    }

    uint64_t unk00;
    uint32_t SourceFiles_pArray;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

namespace {
struct FindRoadMarkersFunctor;
}

class TESObjectCELL {
public:
    BSContainer::ForEachResult TESObjectCELL_ForEachReference_FindRoadMarkersFunctor(const FindRoadMarkersFunctor& aFunc);
};

template <class F>
struct ForEachReferenceFunc {
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        if (apCell)
            result = apCell->TESObjectCELL_ForEachReference_FindRoadMarkersFunctor(rFunc);
        return result;
    }

    const F& rFunc;
};

class TESWorldSpace {
public:
    TESObjectCELL* GetPersistentCell() const;

    template <class T>
    BSContainer::ForEachResult ForEachCell(T& aFunc, TESObjectCELL* apStartCell);

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t TextureName_pData;
    BSTCellMap<int, TESObjectCELL*> CellMap;
};

// src: PC_PDB_2019 0x140755830
template <>
BSContainer::ForEachResult TESWorldSpace::ForEachCell<const ForEachReferenceFunc<FindRoadMarkersFunctor> >(
    const ForEachReferenceFunc<FindRoadMarkersFunctor>& aFunc, TESObjectCELL* apStartCell)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    if (GetPersistentCell())
        result = aFunc(GetPersistentCell());

    BSTCellMap<int, TESObjectCELL*>::iterator iterEnd = CellMap.end();
    BSTCellMap<int, TESObjectCELL*>::iterator iter = CellMap.begin();
    if (apStartCell) {
        while (iter != iterEnd && result == BSContainer::Continue) {
            TESObjectCELL* pCell = 0;
            CellMap.GetAt(iter, pCell);
            ++iter;
            if (apStartCell == pCell) {
                result = aFunc(pCell);
                break;
            }
        }
    }
    while (iter != iterEnd && result == BSContainer::Continue) {
        TESObjectCELL* pCell = 0;
        CellMap.GetAt(iter, pCell);
        ++iter;
        result = aFunc(pCell);
    }
    return result;
}
}   // namespace ns_TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor

// @f4 0x140755980  shared/fileio/TES.h:603
namespace ns_TES_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor {
namespace BSContainer {
enum ForEachResult { Stop = 0, Continue = 1 };
}


struct FindRoadMarkersFunctor;


class TESWorldSpace {
public:
    BSContainer::ForEachResult TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor(const ForEachReferenceFunc<FindRoadMarkersFunctor>& arFunc, TESObjectCELL* apStartCell);   // TESWorldSpace::ForEachCell
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator() : pPosition(0) {}
        bool operator!=(const iterator& arOther) const { return pPosition != arOther.pPosition; }
        iterator& operator++() { ++pPosition; return *this; }
        T& operator*() const { return *pPosition; }
        T* pPosition;
    };
    iterator begin() const { iterator it; if (size) it.pPosition = static_cast<T*>(data); return it; }
    iterator end() const { iterator it; if (size) it.pPosition = static_cast<T*>(data) + size; return it; }
};

class TESDataHandler {
public:
    BSContainer::ForEachResult ForEachInteriorCell(const ForEachReferenceFunc<FindRoadMarkersFunctor>& arFunc, TESObjectCELL* apStartCell);   // TESDataHandler::ForEachInteriorCell
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t pObjectList;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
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
    uint64_t unk190;
    uint64_t unk198;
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
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t unk6e0;
    uint64_t unk6e8;
    uint64_t unk6f0;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    BSTArray<TESWorldSpace*> WorldSpaces;   // 758
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS

class TES {
public:
    template <class F>
    BSContainer::ForEachResult TES_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor(const F& arFunc, TESObjectCELL* apStartCell, TESWorldSpace* apStartWorld);
};

template <>
BSContainer::ForEachResult TES::TES_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor<ForEachReferenceFunc<FindRoadMarkersFunctor> >(const ForEachReferenceFunc<FindRoadMarkersFunctor>& arFunc, TESObjectCELL* apStartCell, TESWorldSpace* apStartWorld) {
    if (!apStartWorld) {
        BSContainer::ForEachResult eInteriorResult = BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachInteriorCell(arFunc, apStartCell);
        if (eInteriorResult != BSContainer::Continue)
            return eInteriorResult;
    }
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (TESWorldSpace* pWorld : BSTSingletonSDMBase_pinstanceS_TESDataHandler->WorldSpaces) {
        if (pWorld) {
            eResult = pWorld->TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor(arFunc, apStartCell);
            if (eResult == BSContainer::Stop)
                break;
        }
    }
    return eResult;
}
}   // namespace ns_TES_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor

// @f4 0x140755a20  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_TES {
// One pointer list of the owner.
struct ObjectList {
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    struct Iterator {
        void** current;
        Iterator(void** at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        void* operator*() const { return *current; }
    };

    Iterator begin() { return Iterator(itemCount.size == 0 ? 0 : static_cast<void**>(items.data)); }
    Iterator end() { return Iterator(itemCount.size == 0 ? 0 : static_cast<void**>(items.data) + itemCount.size); }
};

struct TESDataHandler {
    uint8_t unknown00[0x68];
    ObjectList lists[1];
};

// Arguments and running result of a visit.
struct ObjectVisitContext {
    void* rFunc;
    void* pStartCell;
    int fer;
};

int TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor(void* object, void* first, void* second);

// src: reasoned name (visits every object of one list until the visitor returns 0)
void TESDataHandler_ForEachFormOfType_TES(TESDataHandler* owner, int aeType, ObjectVisitContext* arFunc)
{
    ObjectList& list = owner->lists[aeType];
    for (ObjectList::Iterator it = list.begin(), end = list.end(); it != end; ++it) {
        if (*it) {
            arFunc->fer = TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor(*it, arFunc->rFunc, arFunc->pStartCell);
            if (!arFunc->fer)
                break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_TES

// @f4 0x140755ab0  shared/fileio/TESDataHandler.h:719
namespace ns_TESDataHandler_ForEachInteriorCell_FindRoadMarkersFunctor {
// TESDataHandler::ForEachInteriorCell<ForEachReferenceFunc<`anonymous namespace'::CheckRefAgainstConditionsFunc> >
// src: PC_PDB_2019 0x1405ea310
namespace BSContainer { enum ForEachResult { Stop = 0, Continue = 1 }; }

namespace { struct CheckRefAgainstConditionsFunc { void* p; }; }

BSContainer::ForEachResult TESObjectCELL_ForEachReference_FindRoadMarkersFunctor(TESObjectCELL* apCell, CheckRefAgainstConditionsFunc& arFunc); // TESObjectCELL::ForEachReference<...>

template <class F> struct ForEachReferenceFunc
{
    F& rFunc;
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const { return TESObjectCELL_ForEachReference_FindRoadMarkersFunctor(apCell, rFunc); }
};

template <class T> struct NiTPrimitiveArray
{
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

class TESDataHandler
{
public:
    char pad[0xf60];
    NiTPrimitiveArray<TESObjectCELL*> interiorCells; // +0xf60
    template <class F> BSContainer::ForEachResult ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt);
};

template <class F> BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt)
{
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    unsigned int uicount = interiorCells.m_usSize;
    unsigned int i = 0;
    if (apStartInt)
    {
        for (; i < uicount; i++)
        {
            if (apStartInt == interiorCells.m_pBase[i])
                break;
        }
    }
    for (; i < uicount && eresult == BSContainer::Continue; i++)
    {
        TESObjectCELL* pcell = interiorCells.m_pBase[i];
        if (pcell)
            eresult = arFunc(pcell);
    }
    return eresult;
}

template BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell<ForEachReferenceFunc<CheckRefAgainstConditionsFunc> >(const ForEachReferenceFunc<CheckRefAgainstConditionsFunc>&, TESObjectCELL*);
}   // namespace ns_TESDataHandler_ForEachInteriorCell_FindRoadMarkersFunctor

// @f4 0x140755b60  shared/fileio/TES.h:739
namespace ns_TES_ForEachReference_FindRoadMarkersFunctor {
// src: PC_PDB_2019 0x140755b60


namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

namespace {
struct FindRoadMarkersFunctor {};
}

template <class F>
struct ForEachReferenceFunc {
    const F* rFunc;
};

class TESObjectCELL {
public:
    template <class F>
    BSContainer::ForEachResult ForEachReference(const F& functor);
};

class TESWorldSpace {
public:
    template <class F>
    BSContainer::ForEachResult ForEachCell(F& func, TESObjectCELL* startCell);
};

namespace detail {
template <class T>
struct ArrayView : BSTArrayHeapAllocator, BSTArrayBase {
    T* begin() { return (T*)data; }
    T* end() { return (T*)data + size; }
    bool empty() const { return size == 0; }
};
}

struct TESDataHandler {
    uint8_t pad_0000[0x758];
    detail::ArrayView<TESWorldSpace*> worldSpaces;
    uint8_t pad_0770[0xf60 - 0x770];
    TESObjectCELL** interiorCells;
    uint16_t interiorCellAlloc;
    uint16_t interiorCellCount;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

BSContainer::ForEachResult TES_ForEachReference_FindRoadMarkersFunctor(void* self, const FindRoadMarkersFunctor& arFunc, TESObjectCELL* apStartCell, TESWorldSpace* apStartWorld) {
    TESDataHandler* dh = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    const ForEachReferenceFunc<FindRoadMarkersFunctor> func = { &arFunc };
    BSContainer::ForEachResult result = BSContainer::Continue;

    if (!apStartWorld) {
        uint32_t count = dh->interiorCellCount;
        BSContainer::ForEachResult cellResult = BSContainer::Continue;
        uint32_t idx = 0;
        if (apStartCell) {
            uint32_t i = 0;
            for (; i < count; ++i) {
                if (apStartCell == dh->interiorCells[i]) {
                    break;
                }
            }
            idx = i;
        }
        for (; idx < count; ++idx) {
            if (cellResult != BSContainer::Continue) {
                break;
            }
            TESObjectCELL* cell = dh->interiorCells[idx];
            if (cell) {
                cellResult = cell->ForEachReference(arFunc);
            }
        }
        dh = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        if (cellResult != BSContainer::Continue) {
            return cellResult;
        }
    }

    detail::ArrayView<TESWorldSpace*>& wsArr = dh->worldSpaces;
    TESWorldSpace** it = wsArr.empty() ? 0 : wsArr.begin();
    TESWorldSpace** end = wsArr.empty() ? 0 : wsArr.end();
    for (; it != end; ++it) {
        TESWorldSpace* ws = *it;
        if (ws) {
            result = ws->ForEachCell(func, apStartCell);
            if (result == BSContainer::Stop) {
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachReference_FindRoadMarkersFunctor

// @f4 0x140755d60  bscore/BSScrapArray.inl:35
template BSScrapArray<BSNavmeshInfo const*>::BSScrapArray(unsigned int);

// @f4 0x140755dd0  bscore/BSTArray.inl:56
template BSTArray<BSNavmeshInfo const*, BSScrapArrayAllocator>::BSTArray(unsigned int);

// @f4 0x140755e40  bscore/BSTObjectArena.h:145
template BSTObjectArena<TESObjectREFR const*, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();

// @f4 0x140755eb0  shared/pathfinding/navmeshinfo/PrecomputedNavmeshInfoPath.cpp:57
struct BGSDefaultObjectManager
{
    char pad0[0x8A0];
    void* pObjectArray_272; // +0x8A0
};

extern "C" void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

struct Cls {
    void* rOutArray;
    void* pRoadMarker;
};

extern "C" Cls* FindRoadMarkersFunctor_ctor(Cls* self, void* arOutA)
{
    self->rOutArray = arOutA;
    self->pRoadMarker = nullptr;
    BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    void* rax = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    uint8_t* p = static_cast<uint8_t*>(rax);
    void* rcx = reinterpret_cast<BGSDefaultObjectManager*>(p)->pObjectArray_272;
    if (rcx != nullptr && *(static_cast<uint8_t*>(rcx) + 0x1a) == 0x24) {
        self->pRoadMarker = rcx;
    } else {
        self->pRoadMarker = nullptr;
    }
    return self;
}

// @f4 0x140755f50
template BSScrapArray<BSNavmeshInfo const*>::~BSScrapArray();

// @f4 0x140755f80  bscore/BSTObjectArena.h:149
template BSTObjectArena<TESObjectREFR const*, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();

// @f4 0x140756130  shared/fileio/TES.h:583
namespace ns_TES_WorldspaceForEachCellFunctor_operator_call {
struct Object;

struct Object
{
	unsigned __int64 rFunc;
	unsigned __int64 pStartCell;
	unsigned int fer;
};

unsigned int TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor(unsigned __int64, unsigned __int64, unsigned __int64);

void TES_WorldspaceForEachCellFunctor_operator_call(Object* apThis, unsigned __int64 apForm)
{
	unsigned int r0 = TESWorldSpace_ForEachCell_ForEachReferenceFunc_FindRoadMarkersFunctor(apForm, apThis->rFunc, apThis->pStartCell);
	unsigned __int64 v0 = r0;
	apThis->fer = (unsigned int)v0;
}
}   // namespace ns_TES_WorldspaceForEachCellFunctor_operator_call

// @f4 0x140756160  shared/pathfinding/navmeshinfo/PrecomputedNavmeshInfoPath.cpp:66
#pragma push_macro("LocalBSTObjectArenaScrapAlloc")
#pragma push_macro("LocalBSTObjectArena")
namespace ns_FindRoadMarkersFunctor_operator_call {
// addr: 0x140756160
// src: Fallout FindRoadMarkersFunctor::operator() (PC_PDB_2019 0x140756160)
// FindRoadMarkersFunctor::operator() (anonymous namespace)
// Adds a reference to the marker arena when its road matches and it is not already present.
// Shared/Pathfinding/NavMeshInfo/PrecomputedNavmeshInfoPath.cpp

class TESObjectREFR;
#define LocalBSTObjectArenaScrapAlloc BSTObjectArenaScrapAlloc
struct LocalBSTObjectArenaScrapAlloc {
};

struct RefHdr {
    char pad[0xE0];
    void* pRoad;
};

struct ArenaIter {
    TESObjectREFR** pPos;
    char* pPage;

    ArenaIter() {}
    ArenaIter(const ArenaIter& o) : pPos(o.pPos), pPage(o.pPage) {}
    ArenaIter(TESObjectREFR** apPos, char* apPage) : pPos(apPos), pPage(apPage) {}
};

struct Functor;

#define LocalBSTObjectArena BSTObjectArena
template <class T, class Alloc, int PageSize>
class LocalBSTObjectArena {
    friend struct Functor;
public:
    char pad00[8];
    char* pPage;
    char pad10[8];
    char* pBase;
    char pad20[8];
    TESObjectREFR** pEnd;
    TESObjectREFR** pCur;

    TESObjectREFR** Fix(TESObjectREFR** p) const
    {
        if (pBase && (char*)p >= pBase + 0x100) {
            TESObjectREFR** n = *(TESObjectREFR***)(pBase + 0x100);
            if (n)
                p = n;
        }
        return p;
    }

    static bool Find(const LocalBSTObjectArena* self, const ArenaIter& first, TESObjectREFR* apRef, unsigned int& aIdx)
    {
        TESObjectREFR** end = self->Fix(self->pEnd);
        ArenaIter it(first);
        while (it.pPos != end) {
            if (*it.pPos == apRef)
                return true;
            char* lim = it.pPage + 0x100;
            ++it.pPos;
            ++aIdx;
            if ((char*)it.pPos >= lim) {
                it.pPage = *(char**)lim;
                if (it.pPage)
                    it.pPos = (TESObjectREFR**)it.pPage;
            }
        }
        return false;
    }

    ArenaIter Begin() const
    {
        return pCur == pEnd ? ArenaIter(Fix(pEnd), 0) : ArenaIter(pPage ? pCur : 0, pPage);
    }

private:
    void* Reserve();
};

typedef LocalBSTObjectArena<const TESObjectREFR*, LocalBSTObjectArenaScrapAlloc, 32> Arena;

struct Functor {
    Arena* rOutArray;
    void* pRoadMarker;

    int FindRoadMarkersFunctor_operator_call(TESObjectREFR* apRef);
};

int Functor::FindRoadMarkersFunctor_operator_call(TESObjectREFR* apReference)
{
    void* pbaseObject = ((RefHdr*)apReference)->pRoad;
    if (pbaseObject && pbaseObject == pRoadMarker) {
        Arena* a = rOutArray;
        unsigned int idx = 0;
        bool found = Arena::Find(a, a->Begin(), apReference, idx);
        if (!found || idx == 0xFFFFFFFF) {
            TESObjectREFR** slot = (TESObjectREFR**)a->Reserve();
            if (slot)
                *slot = apReference;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_FindRoadMarkersFunctor_operator_call
#pragma pop_macro("LocalBSTObjectArenaScrapAlloc")
#pragma pop_macro("LocalBSTObjectArena")

// @f4 0x140756260  bscore/BSTArray.inl:584
template unsigned int BSTArray<BSNavmeshInfo const*, BSScrapArrayAllocator>::Add(const BSNavmeshInfo* const&);

// @f4 0x1407562c0  bscore/BSTObjectArena.h:176
template unsigned int BSTObjectArena<TESObjectREFR const*, BSTObjectArenaScrapAlloc, 32>::Add(const TESObjectREFR* const&);

// @f4 0x1407562f0  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSNavmeshInfo const*, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x140756330  bscore/BSTObjectArena.h:554
template BSTObjectArena<TESObjectREFR const*, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESObjectREFR const*, BSTObjectArenaScrapAlloc, 32>::Begin() const;

// @f4 0x1407563a0  bscore/BSTObjectArena.h:367
template void BSTObjectArena<TESObjectREFR const*, BSTObjectArenaScrapAlloc, 32>::Clear(bool);

// @f4 0x1407564f0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ClearFront_PrecomputedNavmeshInfoPath {
// BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct BSTObjectArena_Page
{
    void* cBuffer[32];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena_TESObjectREFR_ptr_BSTObjectArenaScrapAlloc_32
{
    void BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    void** pCurrAddPos;
    void** pCurrHeadPos;
    uint32_t Size;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena_TESObjectREFR_ptr_BSTObjectArenaScrapAlloc_32* pool, BSTObjectArena_Page* block);

void BSTObjectArena_TESObjectREFR_ptr_BSTObjectArenaScrapAlloc_32::BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ClearFront(bool abFreeMemory)
{
    ++pCurrHeadPos;
    if (pCurrHeadPos >= pHead->cBuffer + 32)
    {
        BSTObjectArena_Page* next = pHead->pNext;
        if (pHead == pCurr)
        {
            ppTail = &pHead;
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = next->cBuffer;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, pHead);
        }
        else
        {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }
    --Size;
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ClearFront_PrecomputedNavmeshInfoPath

// @f4 0x1407565c0  bscore/BSTArray.inl:1486
template bool BSTArray<BSNavmeshInfo const*, BSScrapArrayAllocator>::InitialReserve(unsigned int);

// @f4 0x140756640  bscore/BSTObjectArena.h:105
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);
template void BSTObjectArena<TESObjectREFR const*, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);

// @f4 0x1407566c0  bscore/BSTObjectArena.h:72
template void* BSTObjectArena<TESObjectREFR const*, BSTObjectArenaScrapAlloc, 32>::Reserve();

// @f4 0x140756750  bscore/BSTObjectArena.h:555
template BSTObjectArena<TESObjectREFR const*, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESObjectREFR const*, BSTObjectArenaScrapAlloc, 32>::begin() const;

// @f4 0x142a64d30  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PrecomputedNavmeshInfoPath[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PrecomputedNavmeshInfoPath()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PrecomputedNavmeshInfoPath, 0);
}
