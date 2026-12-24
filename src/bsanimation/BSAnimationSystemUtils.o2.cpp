// Functions of bsanimation/BSAnimationSystemUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <limits.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>

// @f4 0x1414aeae0
namespace ns_AnimationSystemUtils_BSAnimationInitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_324;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AnimationFileListener_QBuffer_cBuffer;
Singleton* AnimationFileListener_ctor(SingletonSource* source);

// Creates the global object on first use.
void AnimationSystemUtils_BSAnimationInitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_324)
        BSTSingletonSDMBase_pinstanceS_324 = AnimationFileListener_ctor(&BSTSingletonSDMOpStaticBuffer_AnimationFileListener_QBuffer_cBuffer);
}
}   // namespace ns_AnimationSystemUtils_BSAnimationInitSDM

// @f4 0x1414aeb10
namespace ns_AnimationSystemUtils_BSAnimationKillSDM {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_324;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void AnimationSystemUtils_BSAnimationKillSDM() {
    if (BSTSingletonSDMBase_pinstanceS_324) {
        BSTSingletonSDMBase_pinstanceS_324->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_324 = nullptr;
    }
}
}   // namespace ns_AnimationSystemUtils_BSAnimationKillSDM

// @f4 0x1414aeb40
namespace ns_AnimationSystemUtils_RetrieveAnimationOffsetSubgraphsWithFiles {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Object* BSTSingletonSDMBase_pinstanceS_324;

void BSTObjectArena_CopyTo_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32(uint8_t* field, void* object);

void AnimationSystemUtils_RetrieveAnimationOffsetSubgraphsWithFiles(void* object)
{
    BSTObjectArena_CopyTo_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32(&BSTSingletonSDMBase_pinstanceS_324->unknown010, object);
}
}   // namespace ns_AnimationSystemUtils_RetrieveAnimationOffsetSubgraphsWithFiles

// @f4 0x1414aeb60
namespace ns_AnimationSystemUtils_RetrieveSpeedInfoSubgraphsWithFiles {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_324;
void BSTObjectArena_CopyTo_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32(unsigned __int64, unsigned __int64);

void AnimationSystemUtils_RetrieveSpeedInfoSubgraphsWithFiles(unsigned __int64 auiArg0)
{
	BSTObjectArena_CopyTo_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32(BSTSingletonSDMBase_pinstanceS_324 + 0x48, auiArg0);
}
}   // namespace ns_AnimationSystemUtils_RetrieveSpeedInfoSubgraphsWithFiles

// @f4 0x1414aeb80
namespace ns_AnimationSystemUtils_RetrieveStanceInfoSubgraphsWithFiles {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_324;
void BSTObjectArena_CopyTo_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32(unsigned __int64, unsigned __int64);

void AnimationSystemUtils_RetrieveStanceInfoSubgraphsWithFiles(unsigned __int64 auiArg0)
{
	BSTObjectArena_CopyTo_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32(BSTSingletonSDMBase_pinstanceS_324 - 0xffffffffffffff80, auiArg0);
}
}   // namespace ns_AnimationSystemUtils_RetrieveStanceInfoSubgraphsWithFiles

// @f4 0x1414aeba0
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

// @f4 0x1414aebb0
namespace ns_lambda_ec530963_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_ec530963_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_ec530963_ctor

// @f4 0x1414aebc0
namespace ns_lambda_ec530963_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ec530963_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_ec530963_operator_call

// @f4 0x1414aec50
namespace ns_lambda_fb5911df_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fb5911df_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_fb5911df_operator_call

// @f4 0x1414aeca0
namespace ns_lambda_fb5911df_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fb5911df_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_fb5911df_helper_func_cdecl

// @f4 0x1414aed00
namespace ns_BSTObjectArena_CopyTo_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32 {
struct QueuedObject;
typedef QueuedObject *Entry;

struct QueueBlock {
  Entry entries[32];
  QueueBlock *next;
};

struct QueueIterator {
  Entry *entry;
  QueueBlock *block;
  QueueIterator(Entry *p, QueueBlock *b) : entry(p), block(b) {}
  void advance() {
    if (++entry >= block->entries + 32) {
      block = block->next;
      if (block)
        entry = block->entries;
    }
  }
};

struct BlockQueue {
  QueueBlock *head, **tailLink, *tail, *freeBlocks;
  Entry *write, *read;
  unsigned count;

  void recycle() {
    QueueBlock *next = head->next;
    if (head == tail) {
      write = 0;
      read = 0;
      tailLink = &head;
      tail = 0;
    } else {
      read = next->entries;
    }
    head->next = freeBlocks;
    QueueBlock *old = head;
    head = next;
    freeBlocks = old;
  }

  QueueIterator end() const {
    Entry *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return QueueIterator(limit, 0);
  }

  QueueIterator begin() const {
    return read == write ? end() : QueueIterator(head ? read : 0, head);
  }
};

extern QueueBlock *BSTObjectArenaHeapAlloc_Allocate(BlockQueue *, unsigned);

void BSTObjectArena_CopyTo_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32(const BlockQueue &source, BlockQueue &destination) {
  while (destination.count) {
    if (++destination.read >= destination.head->entries + 32)
      destination.recycle();
    --destination.count;
  }
  while (destination.head)
    destination.recycle();
  destination.tailLink = &destination.head;
  destination.tail = 0;
  destination.write = 0;
  destination.read = 0;
  QueueIterator it = source.begin();
  QueueIterator end = source.end();
  for (; it.entry != end.entry; it.advance()) {
    if (!destination.tail ||
        destination.write == destination.tail->entries + 32) {
      QueueBlock *block = destination.freeBlocks;
      if (block)
        destination.freeBlocks = block->next;
      else
        block = BSTObjectArenaHeapAlloc_Allocate(&destination, sizeof(QueueBlock));
      if (block) {
        block->next = 0;
        *destination.tailLink = block;
        destination.tailLink = &block->next;
      } else {
        block = 0;
      }
      destination.tail = block;
      destination.write = reinterpret_cast<Entry *>(block);
      if (!destination.read)
        destination.read = destination.write;
    }
    ++destination.count;
    new (destination.write++) Entry(*it.entry);
  }
}
}   // namespace ns_BSTObjectArena_CopyTo_BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32

// @f4 0x1414aefb0
namespace ns_AnimationFileListener_ctor {
extern void* BSTSingletonSDMBase_pinstanceS_324;
extern const void* const AnimationFileListener_vftable[];

struct Secondary {
};

struct Object {
    void* unk00;
    Object* link;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
};

struct Listener {
    const void* const* dispatch;
    Secondary base;
    Object entries[3];
};

static inline Listener* owner(Secondary* base)
{
    return base ? reinterpret_cast<Listener*>(reinterpret_cast<char*>(base) - 8) : 0;
}

void BSResource_RegisterArchive2RegisteredEvent(void* listener);

Listener* AnimationFileListener_ctor(Listener* listener)
{
    uint32_t zero = 0;
    BSTSingletonSDMBase_pinstanceS_324 = owner(&listener->base);
    listener->dispatch = AnimationFileListener_vftable;

    Object* first = &listener->entries[0];
    first->unk00 = nullptr;
    first->unk10 = nullptr;
    first->unk18 = nullptr;
    first->unk20 = nullptr;
    first->unk28 = nullptr;
    first->unk30 = zero;
    first->link = first;

    Object* second = &listener->entries[1];
    second->unk00 = nullptr;
    second->unk10 = nullptr;
    second->unk18 = nullptr;
    second->unk20 = nullptr;
    second->unk28 = nullptr;
    second->unk30 = zero;
    second->link = second;

    Object* third = &listener->entries[2];
    third->unk00 = nullptr;
    third->unk10 = nullptr;
    third->unk18 = nullptr;
    third->unk20 = nullptr;
    third->unk28 = nullptr;
    third->unk30 = zero;
    third->link = third;

    BSResource_RegisterArchive2RegisteredEvent(listener);
    return listener;
}
}   // namespace ns_AnimationFileListener_ctor
