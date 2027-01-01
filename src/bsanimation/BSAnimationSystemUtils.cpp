// Functions of bsanimation/BSAnimationSystemUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <limits.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include <stddef.h>
#include <stdlib.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "shared/Page.h"
#include "shared/Position.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BSTEventSource.h"
#include "shared/SubgraphIdentifier.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"

// @f4 0x1414aeae0  bsanimation/BSAnimationSystemUtils.cpp:105
namespace ns_AnimationSystemUtils_BSAnimationInitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AnimationFileListener;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AnimationFileListener_QBuffer_cBuffer;
Singleton* AnimationFileListener_ctor(SingletonSource* source);

// Creates the global object on first use.
void AnimationSystemUtils_BSAnimationInitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationFileListener)
        BSTSingletonSDMBase_pinstanceS_AnimationFileListener = AnimationFileListener_ctor(&BSTSingletonSDMOpStaticBuffer_AnimationFileListener_QBuffer_cBuffer);
}
}   // namespace ns_AnimationSystemUtils_BSAnimationInitSDM

// @f4 0x1414aeb10  bsanimation/BSAnimationSystemUtils.cpp:110
namespace ns_AnimationSystemUtils_BSAnimationKillSDM {
class AnimationFileListener {
public:
    virtual void Destroy(bool releaseStorage);
};
extern AnimationFileListener* BSTSingletonSDMBase_pinstanceS_AnimationFileListener;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void AnimationSystemUtils_BSAnimationKillSDM() {
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileListener) {
        BSTSingletonSDMBase_pinstanceS_AnimationFileListener->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_AnimationFileListener = nullptr;
    }
}
}   // namespace ns_AnimationSystemUtils_BSAnimationKillSDM

// @f4 0x1414aeb40  bsanimation/BSAnimationSystemUtils.cpp:116
namespace ns_AnimationSystemUtils_RetrieveAnimationOffsetSubgraphsWithFiles {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Object* BSTSingletonSDMBase_pinstanceS_AnimationFileListener;

void BSTObjectArena_CopyTo_SubgraphIdentifier_BSTObjectArenaHeapAlloc(uint8_t* field, void* object);

void AnimationSystemUtils_RetrieveAnimationOffsetSubgraphsWithFiles(void* arAnimationOffsetSubgraphsWithFileA)
{
    BSTObjectArena_CopyTo_SubgraphIdentifier_BSTObjectArenaHeapAlloc(&BSTSingletonSDMBase_pinstanceS_AnimationFileListener->unknown010, arAnimationOffsetSubgraphsWithFileA);
}
}   // namespace ns_AnimationSystemUtils_RetrieveAnimationOffsetSubgraphsWithFiles

// @f4 0x1414aeb60  bsanimation/BSAnimationSystemUtils.cpp:122
namespace ns_AnimationSystemUtils_RetrieveSpeedInfoSubgraphsWithFiles {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_AnimationFileListener;
void BSTObjectArena_CopyTo_SubgraphIdentifier_BSTObjectArenaHeapAlloc(unsigned __int64, unsigned __int64);

void AnimationSystemUtils_RetrieveSpeedInfoSubgraphsWithFiles(unsigned __int64 arSpeedInfoSubgraphsWithFileA)
{
	BSTObjectArena_CopyTo_SubgraphIdentifier_BSTObjectArenaHeapAlloc(BSTSingletonSDMBase_pinstanceS_AnimationFileListener + 0x48, arSpeedInfoSubgraphsWithFileA);
}
}   // namespace ns_AnimationSystemUtils_RetrieveSpeedInfoSubgraphsWithFiles

// @f4 0x1414aeb80  bsanimation/BSAnimationSystemUtils.cpp:128
namespace ns_AnimationSystemUtils_RetrieveStanceInfoSubgraphsWithFiles {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_AnimationFileListener;
void BSTObjectArena_CopyTo_SubgraphIdentifier_BSTObjectArenaHeapAlloc(unsigned __int64, unsigned __int64);

void AnimationSystemUtils_RetrieveStanceInfoSubgraphsWithFiles(unsigned __int64 arStanceSubgraphsWithFileA)
{
	BSTObjectArena_CopyTo_SubgraphIdentifier_BSTObjectArenaHeapAlloc(BSTSingletonSDMBase_pinstanceS_AnimationFileListener - 0xffffffffffffff80, arStanceSubgraphsWithFileA);
}
}   // namespace ns_AnimationSystemUtils_RetrieveStanceInfoSubgraphsWithFiles

// @f4 0x1414aeba0  bsanimation/BSAnimationSystemUtils.cpp:138
namespace ns_AnimationSystemUtils_GetDirectoryFileID {
extern char DirectoryFileSC;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationSystemUtils_GetDirectoryFileID() const;
};

const void* BGSProcedureRangeExecState::AnimationSystemUtils_GetDirectoryFileID() const
{
    return &DirectoryFileSC;
}
}   // namespace ns_AnimationSystemUtils_GetDirectoryFileID

// @f4 0x1414aebb0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSAnimationSystemUtils_lambda_ec530963_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1414aebc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSAnimationSystemUtils_lambda_ec530963_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BSAnimationSystemUtils_lambda_ec530963_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BSAnimationSystemUtils_lambda_ec530963_operator_call

// @f4 0x1414aec50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSAnimationSystemUtils_lambda_fb5911df_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSAnimationSystemUtils_lambda_fb5911df_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSAnimationSystemUtils_lambda_fb5911df_operator_call

// @f4 0x1414aeca0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSAnimationSystemUtils_lambda_fb5911df_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSAnimationSystemUtils_lambda_fb5911df_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BSAnimationSystemUtils_lambda_fb5911df_helper_func_cdecl

// @f4 0x1414aed00  bscore/BSTObjectArena.h:299
namespace ns_BSTObjectArena_CopyTo_SubgraphIdentifier_BSTObjectArenaHeapAlloc {
struct QueuedObject;
typedef QueuedObject *Entry;

struct BSTObjectArena_Page {
  Entry cBuffer[32];
  BSTObjectArena_Page *pNext;
};

struct QueueIterator {
  Entry *entry;
  BSTObjectArena_Page *block;
  QueueIterator(Entry *p, BSTObjectArena_Page *b) : entry(p), block(b) {}
  void advance() {
    if (++entry >= block->cBuffer + 32) {
      block = block->pNext;
      if (block)
        entry = block->cBuffer;
    }
  }
};

struct BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32 {
  BSTObjectArena_Page *pHead, **ppTail, *pCurr, *pAvail;
  Entry *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;

  void recycle() {
    BSTObjectArena_Page *next = pHead->pNext;
    if (pHead == pCurr) {
      pCurrAddPos = 0;
      pCurrHeadPos = 0;
      ppTail = &pHead;
      pCurr = 0;
    } else {
      pCurrHeadPos = next->cBuffer;
    }
    pHead->pNext = pAvail;
    BSTObjectArena_Page *old = pHead;
    pHead = next;
    pAvail = old;
  }

  QueueIterator end() const {
    Entry *limit = pCurrAddPos;
    if (pCurr && limit >= pCurr->cBuffer + 32 && pCurr->pNext)
      limit = pCurr->pNext->cBuffer;
    return QueueIterator(limit, 0);
  }

  QueueIterator begin() const {
    return pCurrHeadPos == pCurrAddPos ? end() : QueueIterator(pHead ? pCurrHeadPos : 0, pHead);
  }
};

extern BSTObjectArena_Page *BSTObjectArenaHeapAlloc_Allocate(BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32 *, unsigned);

void BSTObjectArena_CopyTo_SubgraphIdentifier_BSTObjectArenaHeapAlloc(const BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32 &source, BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32 &arDestObjectArena) {
  while (arDestObjectArena.Size) {
    if (++arDestObjectArena.pCurrHeadPos >= arDestObjectArena.pHead->cBuffer + 32)
      arDestObjectArena.recycle();
    --arDestObjectArena.Size;
  }
  while (arDestObjectArena.pHead)
    arDestObjectArena.recycle();
  arDestObjectArena.ppTail = &arDestObjectArena.pHead;
  arDestObjectArena.pCurr = 0;
  arDestObjectArena.pCurrAddPos = 0;
  arDestObjectArena.pCurrHeadPos = 0;
  QueueIterator it = source.begin();
  QueueIterator end = source.end();
  for (; it.entry != end.entry; it.advance()) {
    if (!arDestObjectArena.pCurr ||
        arDestObjectArena.pCurrAddPos == arDestObjectArena.pCurr->cBuffer + 32) {
      BSTObjectArena_Page *block = arDestObjectArena.pAvail;
      if (block)
        arDestObjectArena.pAvail = block->pNext;
      else
        block = BSTObjectArenaHeapAlloc_Allocate(&arDestObjectArena, sizeof(BSTObjectArena_Page));
      if (block) {
        block->pNext = 0;
        *arDestObjectArena.ppTail = block;
        arDestObjectArena.ppTail = &block->pNext;
      } else {
        block = 0;
      }
      arDestObjectArena.pCurr = block;
      arDestObjectArena.pCurrAddPos = reinterpret_cast<Entry *>(block);
      if (!arDestObjectArena.pCurrHeadPos)
        arDestObjectArena.pCurrHeadPos = arDestObjectArena.pCurrAddPos;
    }
    ++arDestObjectArena.Size;
    new (arDestObjectArena.pCurrAddPos++) Entry(*it.entry);
  }
}
}   // namespace ns_BSTObjectArena_CopyTo_SubgraphIdentifier_BSTObjectArenaHeapAlloc

// @f4 0x1414aefb0  bsanimation/BSAnimationSystemUtils.cpp:35
namespace ns_AnimationFileListener_ctor {
extern void* BSTSingletonSDMBase_pinstanceS_AnimationFileListener;
extern const void* const AnimationFileListener_vftable[];

struct Secondary {
};

struct Object {
    void* pHead;
    Object* link;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;
    uint32_t Size;
};

struct AnimationFileListener {
    const void* const* dispatch;
    Secondary base;
    Object entries[3];
};

static inline AnimationFileListener* owner(Secondary* base)
{
    return base ? reinterpret_cast<AnimationFileListener*>(reinterpret_cast<char*>(base) - 8) : 0;
}

void BSResource_RegisterArchive2RegisteredEvent(void* listener);

AnimationFileListener* AnimationFileListener_ctor(AnimationFileListener* listener)
{
    uint32_t zero = 0;
    BSTSingletonSDMBase_pinstanceS_AnimationFileListener = owner(&listener->base);
    listener->dispatch = AnimationFileListener_vftable;

    Object* first = &listener->entries[0];
    first->pHead = nullptr;
    first->pCurr = nullptr;
    first->pAvail = nullptr;
    first->pCurrAddPos = nullptr;
    first->pCurrHeadPos = nullptr;
    first->Size = zero;
    first->link = first;

    Object* second = &listener->entries[1];
    second->pHead = nullptr;
    second->pCurr = nullptr;
    second->pAvail = nullptr;
    second->pCurrAddPos = nullptr;
    second->pCurrHeadPos = nullptr;
    second->Size = zero;
    second->link = second;

    Object* third = &listener->entries[2];
    third->pHead = nullptr;
    third->pCurr = nullptr;
    third->pAvail = nullptr;
    third->pCurrAddPos = nullptr;
    third->pCurrHeadPos = nullptr;
    third->Size = zero;
    third->link = third;

    BSResource_RegisterArchive2RegisteredEvent(listener);
    return listener;
}
}   // namespace ns_AnimationFileListener_ctor

// @f4 0x1414af0b0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_dtor {
struct Slot {
    uint64_t f0;
};

struct BSTObjectArena_Page {
    Slot cBuffer[32];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32 {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    Slot* pCurrAddPos;
    Slot* pCurrHeadPos;
    uint32_t Size;

    void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_Page* blk);
    void BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32::BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_dtor() {
    while (Size != 0) {
        ++pCurrHeadPos;
        Slot* end = reinterpret_cast<Slot*>(&pHead->pNext);
        if (pCurrHeadPos >= end) {
            BSTObjectArena_Page* next = *reinterpret_cast<BSTObjectArena_Page**>(end);
            if (pHead == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else {
                pCurrHeadPos = next->cBuffer;
            }
            BSTObjectArenaHeapAlloc_Deallocate(pHead);
            pHead = next;
        }
        --Size;
    }
    while (pHead) {
        BSTObjectArena_Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        BSTObjectArenaHeapAlloc_Deallocate(pHead);
        pHead = next;
    }
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    ppTail = &pHead;
    while (pAvail) {
        BSTObjectArena_Page* next = pAvail->pNext;
        BSTObjectArenaHeapAlloc_Deallocate(pAvail);
        pAvail = next;
    }
}
}   // namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_dtor

// @f4 0x1414af1e0  bsanimation/BSAnimationSystemUtils.cpp:40
namespace ns_AnimationFileListener_dtor {
struct AnimationFileListener;

struct Member10_Object
{
	char data[0x38];
};

struct Member48_Object
{
	char data[0x38];
};

struct Member80_Object
{
	char data[0x8];
};

struct AnimationFileListener
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object AnimationOffsetSubgraphsWithFileA;
	Member48_Object SpeedInfoSubgraphsWithFileA;
	Member80_Object StanceSubgraphsWithFileA;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_AnimationFileListener;
extern void* AnimationFileListener_vftable[];
extern void* BSTEventSink_BSResource_Archive2_RegisteredEvent_vftable[];
void BSResource_RegisterArchive2RegisteredEvent();
void BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_dtor(void*);

void AnimationFileListener_dtor(AnimationFileListener* apThis)
{
	apThis->pVtable = AnimationFileListener_vftable;
	BSResource_RegisterArchive2RegisteredEvent();
	BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_dtor(&apThis->StanceSubgraphsWithFileA);
	BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_dtor(&apThis->SpeedInfoSubgraphsWithFileA);
	BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_dtor(&apThis->AnimationOffsetSubgraphsWithFileA);
	apThis->pVtable = BSTEventSink_BSResource_Archive2_RegisteredEvent_vftable;
	BSTSingletonSDMBase_pinstanceS_AnimationFileListener = 0;
}
}   // namespace ns_AnimationFileListener_dtor

// @f4 0x1414af2a0
namespace ns_AnimationFileListener_scalar_deleting_dtor {
struct AnimationFileListener;

struct AnimationFileListener
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x37];
    unsigned char m48; // +0x48
    uint8_t pad49[0x37];
    unsigned char StanceSubgraphsWithFileA[0x38]; // +0x80
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTEventSink_BSResource_Archive2_RegisteredEvent_vftable[];
extern unsigned char AnimationFileListener_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_AnimationFileListener;
void* BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSResource_RegisterArchive2RegisteredEvent(AnimationFileListener*, int);

void* AnimationFileListener_scalar_deleting_dtor(AnimationFileListener* apArg1, int apArg2)
{
    apArg1->m0 = AnimationFileListener_vftable;
    BSResource_RegisterArchive2RegisteredEvent(apArg1, apArg2);
    BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_dtor(apArg1->StanceSubgraphsWithFileA);
    BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_dtor(&apArg1->m48);
    BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_dtor(&apArg1->m10);
    apArg1->m0 = BSTEventSink_BSResource_Archive2_RegisteredEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_AnimationFileListener = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_AnimationFileListener_scalar_deleting_dtor

// @f4 0x1414af340  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Add {
struct BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32 { char pad00[0x30]; unsigned int Size; };   // the members used here

void* BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Reserve(void*, void*);

int BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Add(BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32* apArg1, void* arElem)
{
    void* result = BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Reserve(apArg1, arElem);
    if (result != 0)
    {
        *(void**)result = *(void**)arElem;
    }
    int value = apArg1->Size;
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Add

// @f4 0x1414af370  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Begin {
class BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = pCurrAddPos;
        if (pCurr && where >= pCurr->data + 0x100 && pCurr->next)
            where = pCurr->next->data;
        return where;
    }

    Position BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Begin() const;

    void* pHead;
    uint8_t unknown008[0x8];
    Page* pCurr;
    uint8_t unknown018[0x8];
    unsigned char* pCurrAddPos;
    unsigned char* pCurrHeadPos;
};

Position BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32::BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Begin() const
{
    return pCurrHeadPos == pCurrAddPos ? Position(StartPosition(), 0) : Position(pHead ? pCurrHeadPos : 0, pHead);
}
}   // namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Begin

// @f4 0x1414af3e0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Clear {
struct Item {
    uint8_t data[0x8];
};

struct Page {
    Item cBuffer[32];
    Page* pNext;
};


struct BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32 {
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Item* pCurrAddPos;
    Item* pCurrHeadPos;
    uint32_t Size;

    // src: reasoned name
    void Clear(bool freeChunks);
};


extern "C" void __fastcall BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32* q, Page* page);

// Drains remaining items and releases or recycles queued pages.
void BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32::Clear(bool abFreeMemory) {
    while (Size != 0) {
        ++pCurrHeadPos;
        if (pCurrHeadPos >= pHead->cBuffer + 32) {
            Page* nxt = pHead->pNext;
            if (pHead == pCurr) {
                pCurrAddPos = NULL;
                pCurrHeadPos = NULL;
                ppTail = &pHead;
                pCurr = NULL;
            } else {
                pCurrHeadPos = (Item*)nxt;
            }
            if (abFreeMemory) {
                BSTObjectArenaHeapAlloc_Deallocate(this, pHead);
            } else {
                pHead->pNext = pAvail;
                pAvail = pHead;
            }
            pHead = nxt;
        }
        --Size;
    }
    while (pHead) {
        Page* nxt = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = NULL;
            pCurrHeadPos = NULL;
            ppTail = &pHead;
            pCurr = NULL;
        } else {
            pCurrHeadPos = (Item*)nxt;
        }
        if (abFreeMemory) {
            BSTObjectArenaHeapAlloc_Deallocate(this, pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = nxt;
    }
    pCurr = NULL;
    pCurrAddPos = NULL;
    pCurrHeadPos = NULL;
    ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail) {
            Page* pnext = pAvail->pNext;
            BSTObjectArenaHeapAlloc_Deallocate(this, pAvail);
            pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Clear

// @f4 0x1414af510  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_ClearFront {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page {
    uint64_t cBuffer[32];
    Page* pNext;
};

struct BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32 {
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    uint64_t* pCurrAddPos;
    uint64_t* pCurrHeadPos;
    uint32_t Size;
};

// src: reasoned name
void PopFrontPage(BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32* q, bool abFreeMemory)
{
    unsigned char take = abFreeMemory;
    q->pCurrHeadPos += 1;
    Page* cur = q->pHead;
    uint64_t* pageEnd = cur->cBuffer + 32;
    if (q->pCurrHeadPos < pageEnd) {
        q->Size -= 1;
        return;
    }
    Page* next = cur->pNext;
    if (cur == q->pCurr) {
        q->ppTail = &q->pHead;
        q->pCurrAddPos = 0;
        q->pCurrHeadPos = 0;
        q->pCurr = 0;
    } else {
        q->pCurrHeadPos = next->cBuffer;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->pHead = next;
    } else {
        cur->pNext = q->pAvail;
        Page* oldHead = q->pHead;
        q->pHead = next;
        q->pAvail = oldHead;
    }
    q->Size -= 1;
}
}   // namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_ClearFront

// @f4 0x1414af600  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_AnimationFileListener {
// BSTSingletonSDM<AnimationFileListener,BSTSingletonSDMOpStaticBuffer>::InitSDM  // src: PDB 1.10.155
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_AnimationFileListener;
extern unsigned char BSTSingletonSDMOpStaticBuffer_AnimationFileListener_QBuffer_cBuffer[];

extern "C" unsigned __int64 AnimationFileListener_ctor(unsigned char* pBuffer);

void BSTSingletonSDM_InitSDM_AnimationFileListener(void)
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileListener == 0)
        BSTSingletonSDMBase_pinstanceS_AnimationFileListener = AnimationFileListener_ctor(BSTSingletonSDMOpStaticBuffer_AnimationFileListener_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_AnimationFileListener

// @f4 0x1414af630  bscore/bstsingleton.h:101
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AnimationFileListener;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AnimationFileListener_QBuffer_cBuffer;
Singleton* AnimationFileListener_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_AnimationFileListener()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationFileListener)
        BSTSingletonSDMBase_pinstanceS_AnimationFileListener = AnimationFileListener_ctor(&BSTSingletonSDMOpStaticBuffer_AnimationFileListener_QBuffer_cBuffer);
}

// @f4 0x1414af660  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_AnimationFileListener {
// `anonymous_namespace'::AnimationFileListener: the singleton object (destroyed through its virtual destructor).
class AnimationFileListener {
public:
    virtual ~AnimationFileListener();
};

extern AnimationFileListener* BSTSingletonSDMBase_pinstanceS_AnimationFileListener_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::AnimationFileListener,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_AnimationFileListenerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_AnimationFileListenerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileListener_global) {
        BSTSingletonSDMBase_pinstanceS_AnimationFileListener_global->~AnimationFileListener();
        BSTSingletonSDMBase_pinstanceS_AnimationFileListener_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_AnimationFileListener

// @f4 0x1414af690  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_AnimationFileListener {
// `anonymous_namespace'::AnimationFileListener: the singleton object (destroyed through its virtual destructor).
class AnimationFileListener {
public:
    virtual ~AnimationFileListener();
};

extern AnimationFileListener* BSTSingletonSDMBase_pinstanceS_AnimationFileListener_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::AnimationFileListener,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::AnimationFileListener>>>
struct Anonymous_namespace_AnimationFileListenerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_AnimationFileListenerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileListener_global) {
        BSTSingletonSDMBase_pinstanceS_AnimationFileListener_global->~AnimationFileListener();
        BSTSingletonSDMBase_pinstanceS_AnimationFileListener_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_AnimationFileListener

// @f4 0x1414af6e0  bsanimation/BSAnimationSystemUtils.cpp:67
namespace ns_AnimationFileListener_ProcessEvent {

// src: PDB 1.10.155 - the sink's answer to an event: carry on, or stop the notification.
enum BSEventNotifyControl
{
    Continue = 0,
    Stop = 1
};


namespace BSResource
{
    // src: PDB 1.10.155
    enum ErrorCode
    {
        EC_FILE_ERROR = 3,
        EC_INVALID_PARAM = 7
    };

    // src: PDB 1.10.155
    struct ID
    {
        unsigned __int64 data[2];
    };

    namespace Archive2
    {
        // src: PDB 1.10.155 - walks the file names of an opened archive.
        class DataReader
        {
        public:
            const char* QCurrentString() const;
            unsigned int QCurrentStringLength() const;
            ErrorCode NextString() const;

        private:
            unsigned __int64 spStream;
            unsigned __int64 pDataLoader;
            unsigned __int64 pStringLoader;
            unsigned int TotalFiles;
        };

        // src: PDB 1.10.155
        struct RegisteredEvent
        {
            DataReader Reader;            // 0x00
            BSResource::ID NameID;        // 0x20
            const char* pNameText;        // 0x30
            unsigned int ContentsFormat;  // 0x38
            unsigned int FileCount;       // 0x3c
        };
    }
}

// src: PDB 1.10.155 - a subgraph is identified by the number at the end of its file name.
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;

    SubgraphIdentifier(unsigned __int64 identifier);
};

// src: PDB 1.10.155 - the fixed-length string the path helpers fill in: a 260 character buffer, the
// pointer to the part in use (the buffer itself, or a name that did not fit) and its length. The
// buffer is 16 byte aligned, the way the helpers expect it.
struct __declspec(align(16)) BSStaticStringT
{
    char pMemberString[260];       // 0x000
    char* pString;           // 0x108
    unsigned short sLen;     // 0x110
    unsigned short sMaxLen;  // 0x112

    void Clear()
    {
        pString = nullptr;
        sLen = 0;
        sMaxLen = 0;
    }
};

// The three parts one archive entry name is split into, emptied together before the helpers
// fill them in.
struct FilePathStrings
{
    BSStaticStringT file;   // 0x000
    BSStaticStringT path;   // 0x120
    BSStaticStringT ext;    // 0x240

    FilePathStrings()
    {
        path.Clear();
        file.Clear();
        ext.Clear();
    }
};

// src: PDB 1.10.155 - the arena that collects the subgraphs of one kind of animation file.
struct BSTObjectArena
{
    unsigned char m_storage[0x38];
};

// src: PC_PDB_2019 0x141b457e0 - splits a path into its directory and its file name.
bool FilePathUtilities_SplitPath(const char* pPath, BSStaticStringT& pathOut, BSStaticStringT& fileOut);
// src: PC_PDB_2019 0x141b458a0 - splits a file name into its stem and its extension.
bool FilePathUtilities_SplitExt(const char* pPath, BSStaticStringT& fileOut, BSStaticStringT& extOut);
// src: PC_PDB_2019 0x1414afaa0 - Reserve: hands out the next free slot of the arena.
void* BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Reserve(BSTObjectArena* pArena);
// src: PC_PDB_2019 0x1414a5c60 - the animation database name, kept as an interned string.
const BSFixedString& BShkbHkxDBUtils_QTXTExtension();
// src: PC_PDB_2019 0x14164aef0 - the relative path of the animation speed information data.
const char* AnimationSpeedInformationSingleton_GetAnimationSpeedInformationDataRelativePath();
// src: PC_PDB_2019 0x14160e020 - the relative path of the animation offset data.
const char* AnimationClipDataSingletonUtils_GetAnimationOffsetDataRelativePath();
// src: PC_PDB_2019 0x1416ab5c0 - the relative path of the animation stance data.
const char* AnimationStanceDataSingleton_GetAnimationStanceDataRelativePath();
// src: PC_PDB_2019 0x141b42020 - compares an interned string with a plain one.
bool operator==(const BSFixedString& lhs, const char* rhs);

// The archive the animation system reads whole, and the suffix that marks a DLC archive carrying
// animation data.
extern const char* AnimationArchiveNameS_uValue_str;  // "Fallout4 - Animations.ba2"
extern const char* DLCArchiveNameSuffixS_uValue_str;  // "Main.ba2"

// src: PC_PDB_2019 0x1414af6e0 - the sink slot the archives notify when a file was registered.
class AnimationFileListener
{
public:
    BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent& arEvt,
                                      BSTEventSource<BSResource::Archive2::RegisteredEvent>* arSource);

private:
    unsigned __int64 m_vftable;            // 0x00
    unsigned __int64 m_singletonStorage;   // 0x08
    BSTObjectArena AnimationOffsetSubgraphsWithFileA;  // 0x10
    BSTObjectArena SpeedInfoSubgraphsWithFileA;        // 0x48
    BSTObjectArena StanceSubgraphsWithFileA;           // 0x80
};

// src: PC_PDB_2019 0x1414af6e0
BSEventNotifyControl AnimationFileListener::ProcessEvent(const BSResource::Archive2::RegisteredEvent& arEvt,
                                                         BSTEventSource<BSResource::Archive2::RegisteredEvent>*)
{
    // Only the animation archive and the DLC archives that end in "Main.ba2" carry animation files.
    bool bcheckArchive = _stricmp(AnimationArchiveNameS_uValue_str, arEvt.pNameText) == 0;
    if (!bcheckArchive)
    {
        const size_t archiveNameLength = strlen(arEvt.pNameText);
        const size_t suffixLength = strlen(DLCArchiveNameSuffixS_uValue_str);
        if (archiveNameLength > suffixLength)
            bcheckArchive = _stricmp(&arEvt.pNameText[archiveNameLength - suffixLength], DLCArchiveNameSuffixS_uValue_str) == 0;
    }
    if (!bcheckArchive)
        return Continue;

    for (const char* pstring = arEvt.Reader.QCurrentString();
         arEvt.Reader.QCurrentStringLength() != 0;
         pstring = arEvt.Reader.QCurrentString())
    {
        FilePathStrings paths;

        if (FilePathUtilities_SplitExt(pstring, paths.file, paths.ext))
        {
            const char* pExt = paths.ext.pString ? paths.ext.pString : "";
            if (operator==(BShkbHkxDBUtils_QTXTExtension(), pExt))
            {
                const char* pFileName = paths.file.pString ? paths.file.pString : "";
                if (FilePathUtilities_SplitPath(pFileName, paths.path, paths.file))
                {
                    if (_stricmp(AnimationClipDataSingletonUtils_GetAnimationOffsetDataRelativePath(), paths.path.pString ? paths.path.pString : "") == 0)
                    {
                        SubgraphIdentifier subgraphID(_strtoui64(paths.file.pString ? paths.file.pString : "", nullptr, 10));
                        void* pSlot = BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Reserve(&AnimationOffsetSubgraphsWithFileA);
                        if (pSlot)
                            *(unsigned __int64*)pSlot = subgraphID.ulIdentifier;
                    }
                    else if (_stricmp(AnimationSpeedInformationSingleton_GetAnimationSpeedInformationDataRelativePath(), paths.path.pString ? paths.path.pString : "") == 0)
                    {
                        SubgraphIdentifier speedInfoID(_strtoui64(paths.file.pString ? paths.file.pString : "", nullptr, 10));
                        void* pSlot = BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Reserve(&SpeedInfoSubgraphsWithFileA);
                        if (pSlot)
                            *(unsigned __int64*)pSlot = speedInfoID.ulIdentifier;
                    }
                    else if (_stricmp(AnimationStanceDataSingleton_GetAnimationStanceDataRelativePath(), paths.path.pString ? paths.path.pString : "") == 0)
                    {
                        SubgraphIdentifier stanceID(_strtoui64(paths.file.pString ? paths.file.pString : "", nullptr, 10));
                        void* pSlot = BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Reserve(&StanceSubgraphsWithFileA);
                        if (pSlot)
                            *(unsigned __int64*)pSlot = stanceID.ulIdentifier;
                    }
                }
            }
        }

        arEvt.Reader.NextString();
    }

    return Continue;
}
}   // namespace ns_AnimationFileListener_ProcessEvent

// @f4 0x1414afa20  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_SubgraphIdentifier_BSTObjectArenaHeapAlloc {
// The page allocator of an object arena: pages from the game heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaHeapAlloc {
public:
    // BSTObjectArenaHeapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaHeapAlloc_Deallocate(void* block);
};


// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T cBuffer[N];
        Page* pNext;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::RemoveHeadPage(bool abFreeMemory)
{
    Page* page = pHead;
    Page* pnext = page->pNext;
    if (page == pCurr) {
        ppTail = &pHead;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        pCurr = 0;
    } else {
        pCurrHeadPos = pnext->cBuffer;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(page);
        pHead = pnext;
    } else {
        page->pNext = pAvail;
        pAvail = pHead;
        pHead = pnext;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_SubgraphIdentifier_BSTObjectArenaHeapAlloc

// @f4 0x1414afaa0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Reserve {
// One block of the pool: 32 slots and the link to the next block.
struct Block {
    void* slots[32];
    Block* next;
};

struct BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32 {
    void* pHead;
    Block** ppTail;
    Block* pCurr;
    Block* pAvail;
    void** pCurrAddPos;
    Block* pCurrHeadPos;
    uint32_t Size;
};

Block* BSTObjectArenaHeapAlloc_Allocate(BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32* pool, uint32_t size);

// Hands out the next free slot, starting a new block when the current one is full.
void** BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Reserve(BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32* pool)
{
    if (!pool->pCurr || pool->pCurrAddPos == pool->pCurr->slots + 32) {
        Block* pallocAddr = pool->pAvail;
        if (pallocAddr)
            pool->pAvail = pallocAddr->next;
        else
            pallocAddr = BSTObjectArenaHeapAlloc_Allocate(pool, sizeof(Block));
        if (pallocAddr) {
            pallocAddr->next = nullptr;
            *pool->ppTail = pallocAddr;
            pool->ppTail = &pallocAddr->next;
        }
        pool->pCurr = pallocAddr;
        pool->pCurrAddPos = pallocAddr->slots;
        if (!pool->pCurrHeadPos)
            pool->pCurrHeadPos = pallocAddr;
    }
    void** slot = pool->pCurrAddPos;
    ++pool->Size;
    pool->pCurrAddPos = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_Reserve

// @f4 0x1414afb60  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_begin {
class BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = pCurrAddPos;
        if (pCurr && where >= pCurr->data + 0x100 && pCurr->next)
            where = pCurr->next->data;
        return where;
    }

    Position BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_begin() const;

    void* pHead;
    uint8_t unknown008[0x8];
    Page* pCurr;
    uint8_t unknown018[0x8];
    unsigned char* pCurrAddPos;
    unsigned char* pCurrHeadPos;
};

Position BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32::BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_begin() const
{
    return pCurrHeadPos == pCurrAddPos ? Position(StartPosition(), 0) : Position(pHead ? pCurrHeadPos : 0, pHead);
}
}   // namespace ns_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_begin

// @f4 0x142adfb20  bsanimation/BSAnimationSystemUtils.cpp:26
namespace ns_init_AnimationArchiveNameS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting AnimationArchiveNameS;   // INISetting "sAnimationArchiveName:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_AnimationArchiveNameS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sAnimationArchiveName:Archive": registers it with the INISettingCollection.
// src: STRING "sAnimationArchiveName:Archive" (the key of the setting at AnimationArchiveNameS)
void InitINISetting_sAnimationArchiveName_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&AnimationArchiveNameS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_AnimationArchiveNameS);
}
}   // namespace ns_init_AnimationArchiveNameS

// @f4 0x142adfb80  bsanimation/BSAnimationSystemUtils.cpp:27
namespace ns_init_DLCArchiveNameSuffixS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting DLCArchiveNameSuffixS;   // INISetting "sDLCArchiveNameSuffix:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_DLCArchiveNameSuffixS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sDLCArchiveNameSuffix:Archive": registers it with the INISettingCollection.
// src: STRING "sDLCArchiveNameSuffix:Archive" (the key of the setting at DLCArchiveNameSuffixS)
void InitINISetting_sDLCArchiveNameSuffix_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&DLCArchiveNameSuffixS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_DLCArchiveNameSuffixS);
}
}   // namespace ns_init_DLCArchiveNameSuffixS

// @f4 0x142adfbe0  bsanimation/BSAnimationSystemUtils.cpp:133
namespace ns_init_DirectoryFileSC {
extern unsigned char DirectoryFileSC[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_DirectoryFileSC()
{
    BSResource_ID_ctor_char_BSResourceID(DirectoryFileSC, "DirList.txt");
}
}   // namespace ns_init_DirectoryFileSC

// @f4 0x142adfc00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSAnimationSystemUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSAnimationSystemUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSAnimationSystemUtils, 0);
}

// @f4 0x142bfbfd0
namespace ns_atexit_AnimationArchiveNameS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* AnimationArchiveNameS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sAnimationArchiveName:Archive" (the key of the setting at AnimationArchiveNameS)
void DestroyINISetting_sAnimationArchiveName_Archive()
{
	AnimationArchiveNameS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&AnimationArchiveNameS));
	Setting_dtor(&AnimationArchiveNameS);
}
}   // namespace ns_atexit_AnimationArchiveNameS

// @f4 0x142bfc010
namespace ns_atexit_DLCArchiveNameSuffixS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* DLCArchiveNameSuffixS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sDLCArchiveNameSuffix:Archive" (the key of the setting at DLCArchiveNameSuffixS)
void DestroyINISetting_sDLCArchiveNameSuffix_Archive()
{
	DLCArchiveNameSuffixS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&DLCArchiveNameSuffixS));
	Setting_dtor(&DLCArchiveNameSuffixS);
}
}   // namespace ns_atexit_DLCArchiveNameSuffixS
