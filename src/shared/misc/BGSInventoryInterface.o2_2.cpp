// Functions of shared/misc/BGSInventoryInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1401a5350
namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_Remove {
void BSTArrayBase_MoveItems( void* base, void* data, uint32_t dstIndex, uint32_t srcIndex, uint32_t count, uint32_t elemSize );

struct Entry12 // src: reasoned
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct BSTArrayBase // src: RTTI
{
    uint32_t size;
};

struct BSTArrayHeapAllocator12 // src: reasoned
{
    Entry12* data;
    uint32_t capacity;
};

struct Array12 : BSTArrayHeapAllocator12 // src: reasoned
{
    BSTArrayBase base;

    void BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_Remove( uint32_t pos, uint32_t count );
};

void Array12::BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_Remove( uint32_t pos, uint32_t count )
{
    if ( count == base.size )
    {
        if ( data != nullptr )
        {
            base.size = 0;
        }
    }
    else
    {
        BSTArrayBase_MoveItems( &base, data, pos, pos + count, base.size - pos - count, sizeof( Entry12 ) );
        base.size -= count;
    }
}
}   // namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_Remove

// @f4 0x1401a53b0
namespace ns_BSTArray_RemoveFast_BGSInventoryInterface {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BGSInventoryInterface(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::BSTArray_RemoveFast_BGSInventoryInterface(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BGSInventoryInterface

// @f4 0x1401a5410
namespace ns_BGSInventoryItem_StackDataCompareFunctor_UseDefaultStackIfNoMatch {
// Always false (a trivial override).
bool BGSInventoryItem_StackDataCompareFunctor_UseDefaultStackIfNoMatch()
{
    return false;
}
}   // namespace ns_BGSInventoryItem_StackDataCompareFunctor_UseDefaultStackIfNoMatch

// @f4 0x1401a5420
namespace ns_RemoveExtraFunctor_WriteDataImpl {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Obj_1401a5420 {
    uint8_t unk00[0x10];
    uint8_t flag10;
};

struct LockTarget_1401a5420 {
    uint8_t unk00[8];
    uint8_t data08[0x18];
    BSReadWriteLock lock20;
};

struct Arg3_1401a5420 {
    uint8_t unk00[0x18];
    LockTarget_1401a5420* target18;
};

extern "C" void BaseExtraList_RemoveExtra_u_char(void* p, uint8_t flag);

void RemoveExtraFunctor_WriteDataImpl(Obj_1401a5420* self, void*, Arg3_1401a5420* arg3) {
    LockTarget_1401a5420* t = arg3->target18;
    uint8_t flag = self->flag10;
    AutoWriteLock guard(&t->lock20);
    BaseExtraList_RemoveExtra_u_char(t->data08, flag);
}
}   // namespace ns_RemoveExtraFunctor_WriteDataImpl

// @f4 0x1401a5470
namespace ns_SetPlayerHasTakenStackFunctor_WriteDataImpl {
class ExtraDataList;
class TESBoundObject;
struct InventoryStack
{
    virtual ~InventoryStack();
    uint32_t refCount;
    InventoryStack* nextStack;
    ExtraDataList* extra;
};

class StackDataWriteFunctor
{
public:
    virtual void WriteDataImpl(TESBoundObject& baseObject, InventoryStack& stack) = 0;
private:
    bool shouldSplitStacks;
    bool transferEquippedToSplitStack;
};

extern void ExtraDataList_SetExtraFlag(ExtraDataList* extra, uint32_t flag, bool enabled);

class SetPlayerHasTakenStackFunctor : public StackDataWriteFunctor
{
public:
    void SetPlayerHasTakenStackFunctor_WriteDataImpl(TESBoundObject&, InventoryStack& stack);
};

void SetPlayerHasTakenStackFunctor::SetPlayerHasTakenStackFunctor_WriteDataImpl(TESBoundObject&, InventoryStack& stack)
{
    ExtraDataList_SetExtraFlag(stack.extra, 0x20, true);
}
}   // namespace ns_SetPlayerHasTakenStackFunctor_WriteDataImpl

// @f4 0x1401a5490
namespace ns_BSTArray_begin_BGSInventoryInterface {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401a5490 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_BGSInventoryInterface(Owner_1401a5490* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_begin_BGSInventoryInterface

// @f4 0x1401a54b0
namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_begin {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401a54b0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_begin(Owner_1401a54b0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_begin

// @f4 0x1401a54d0
namespace ns_BSTArray_end_BGSInventoryInterface {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_BGSInventoryInterface(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_BGSInventoryInterface

// @f4 0x1401a5500
namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_end {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned int u10;
};

struct Arg1
{
	unsigned __int64 u0;
};

Arg1* BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_end(Object* apThis, Arg1* apArg1)
{
	if (!apThis->u10)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = apThis->u0 + (((unsigned __int64)apThis->u10 * 3) * 4);
	return apArg1;
}
}   // namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_end

// @f4 0x1429aee50
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryInterface {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryInterface();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryInterface() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryInterface);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryInterface

// @f4 0x1429aee80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSInventoryInterface {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSInventoryInterface(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSInventoryInterface

// @f4 0x1429aee90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface

// @f4 0x1429aeea0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_2

// @f4 0x1429aeeb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_3

// @f4 0x1429aeec0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSInventoryInterface {
extern unsigned char EmptyIdentifierSC_BGSInventoryInterface[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSInventoryInterface()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSInventoryInterface, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSInventoryInterface

// @f4 0x1429aeed0
namespace ns_init_AgentLock_cs {
extern unsigned char AgentLock_cs[];
extern unsigned char atexit_AgentLock_cs[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_AgentLock_cs()
{
    InitializeCriticalSection(&AgentLock_cs);
    atexit_atonexit((void (*)())&atexit_AgentLock_cs);
}
}   // namespace ns_init_AgentLock_cs

// @f4 0x142b59520
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryInterface {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryInterface

// @f4 0x142b59580
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface

// @f4 0x142b59590
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_2

// @f4 0x142b595a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSInventoryInterface_3

// @f4 0x142b595b0
namespace ns_atexit_AgentLock_cs {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION AgentLock_cs;

void atexit_AgentLock_cs()
{
    DeleteCriticalSection(&AgentLock_cs);
}
}   // namespace ns_atexit_AgentLock_cs
