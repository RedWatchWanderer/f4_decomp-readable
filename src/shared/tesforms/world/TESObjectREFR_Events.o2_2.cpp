// Functions of shared/tesforms/world/TESObjectREFR_Events in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <type_traits>
#include <new>
#include "shared/EventSourceSpinLock.h"
#include "shared/FixedString.h"
#include "shared/InstancePool.h"
#include "shared/PolymorphicObject.h"
#include "shared/PoolState.h"
#include "shared/RefObject.h"
#include "shared/HandleRefObject.h"
#include "fields/TESHitEvent.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "layout/NiPointer_TESObjectREFR.h"

// @f4 0x140446e00  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESExitFurnitureEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESExitFurnitureEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESExitFurnitureEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESExitFurnitureEvent::BSTEventSource_TESExitFurnitureEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESExitFurnitureEvent_ctor

// @f4 0x140446e70  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESFormDeleteEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock mLock;
    SinkArray pSinksA;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    cNotifying = false;
}
}   // namespace ns_BSTEventSource_TESFormDeleteEvent_ctor

// @f4 0x140446ee0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESFormIDRemapEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESFormIDRemapEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESFormIDRemapEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESFormIDRemapEvent::BSTEventSource_TESFormIDRemapEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESFormIDRemapEvent_ctor

// @f4 0x140446f50  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESFurnitureEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_TESFurnitureEvent {
public:
    BSTEventSource_TESFurnitureEvent();
    EventSourceSpinLock mLock;
    EventSinkArray pSinksA;
    EventSinkArray pPendingRegistersA;
    EventSinkArray pPendingUnregistersA;
    bool cNotifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_TESFurnitureEvent::BSTEventSource_TESFurnitureEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESFurnitureEvent_ctor

// @f4 0x140446fc0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESGrabReleaseEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock mLock;
    SinkArray pSinksA;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    cNotifying = false;
}
}   // namespace ns_BSTEventSource_TESGrabReleaseEvent_ctor

// @f4 0x140447030  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESInitScriptEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESInitScriptEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESInitScriptEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESInitScriptEvent::BSTEventSource_TESInitScriptEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESInitScriptEvent_ctor

// @f4 0x1404470a0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESLimbCrippleEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESLimbCrippleEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESLimbCrippleEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESLimbCrippleEvent::BSTEventSource_TESLimbCrippleEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESLimbCrippleEvent_ctor

// @f4 0x140447110  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESLoadGameEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock mLock;
    SinkArray pSinksA;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    cNotifying = false;
}
}   // namespace ns_BSTEventSource_TESLoadGameEvent_ctor

// @f4 0x140447180  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESLocationClearedEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_TESLocationClearedEvent {
public:
    BSTEventSource_TESLocationClearedEvent();
    EventSourceSpinLock mLock;
    EventSinkArray pSinksA;
    EventSinkArray pPendingRegistersA;
    EventSinkArray pPendingUnregistersA;
    bool cNotifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_TESLocationClearedEvent::BSTEventSource_TESLocationClearedEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESLocationClearedEvent_ctor

// @f4 0x1404471f0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESLockChangedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESLockChangedEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESLockChangedEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESLockChangedEvent::BSTEventSource_TESLockChangedEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESLockChangedEvent_ctor

// @f4 0x140447260  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESMagicEffectApplyEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock mLock;
    SinkArray pSinksA;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    cNotifying = false;
}
}   // namespace ns_BSTEventSource_TESMagicEffectApplyEvent_ctor

// @f4 0x1404472d0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESMagicWardHitEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESMagicWardHitEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESMagicWardHitEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESMagicWardHitEvent::BSTEventSource_TESMagicWardHitEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESMagicWardHitEvent_ctor

// @f4 0x140447340  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESObjectLoadedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESObjectLoadedEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESObjectLoadedEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESObjectLoadedEvent::BSTEventSource_TESObjectLoadedEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESObjectLoadedEvent_ctor

// @f4 0x1404473b0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESObjectREFRTranslationEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock mLock;
    SinkArray pSinksA;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    cNotifying = false;
}
}   // namespace ns_BSTEventSource_TESObjectREFRTranslationEvent_ctor

// @f4 0x140447420  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESOnPCDialogueTargetEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_TESOnPCDialogueTargetEvent {
public:
    BSTEventSource_TESOnPCDialogueTargetEvent();
    EventSourceSpinLock mLock;
    EventSinkArray pSinksA;
    EventSinkArray pPendingRegistersA;
    EventSinkArray pPendingUnregistersA;
    bool cNotifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_TESOnPCDialogueTargetEvent::BSTEventSource_TESOnPCDialogueTargetEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESOnPCDialogueTargetEvent_ctor

// @f4 0x140447490  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESOpenCloseEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESOpenCloseEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESOpenCloseEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESOpenCloseEvent::BSTEventSource_TESOpenCloseEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESOpenCloseEvent_ctor

// @f4 0x140447500  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESPackageEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock mLock;
    SinkArray pSinksA;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    cNotifying = false;
}
}   // namespace ns_BSTEventSource_TESPackageEvent_ctor

// @f4 0x140447570  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESPerkEntryRunEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESPerkEntryRunEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESPerkEntryRunEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESPerkEntryRunEvent::BSTEventSource_TESPerkEntryRunEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESPerkEntryRunEvent_ctor

// @f4 0x1404475e0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESPickNewIdleEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_TESPickNewIdleEvent {
public:
    BSTEventSource_TESPickNewIdleEvent();
    EventSourceSpinLock mLock;
    EventSinkArray pSinksA;
    EventSinkArray pPendingRegistersA;
    EventSinkArray pPendingUnregistersA;
    bool cNotifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_TESPickNewIdleEvent::BSTEventSource_TESPickNewIdleEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESPickNewIdleEvent_ctor

// @f4 0x140447650  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESPickpocketFailedEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock mLock;
    SinkArray pSinksA;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    cNotifying = false;
}
}   // namespace ns_BSTEventSource_TESPickpocketFailedEvent_ctor

// @f4 0x1404476c0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESQuestInitEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESQuestInitEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESQuestInitEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESQuestInitEvent::BSTEventSource_TESQuestInitEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESQuestInitEvent_ctor

// @f4 0x140447730  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESQuestStageEvent_ctor {
struct ArrayStorage
{
    void* pBuffer;
    uint32_t iAllocSize;
};
struct ArraySize
{
    uint32_t iSize;
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);

struct GuardedArrayStorage
{
    ArrayStorage storage;
    ArraySize size;

    __forceinline GuardedArrayStorage()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&size);
    }
};

union BSSpinLock
{
    struct
    {
        volatile uint32_t owner;
        volatile uint32_t depth;
    } parts;
    uint64_t combined;

    uint64_t Read() const volatile { return combined; }

    BSSpinLock()
    {
        parts.owner = 0;
        parts.depth = 0;
        (void)Read();
    }
};

struct GuardedArrays
{
    BSSpinLock mLock;
    GuardedArrayStorage pSinksA;
    GuardedArrayStorage pPendingRegistersA;
    GuardedArrayStorage pPendingUnregistersA;
    bool cNotifying;

    __forceinline GuardedArrays() : cNotifying(false) {}
    GuardedArrays* BSTEventSource_TESQuestStageEvent_ctor();
};

GuardedArrays* GuardedArrays::BSTEventSource_TESQuestStageEvent_ctor()
{
    this->GuardedArrays::GuardedArrays();
    return this;
}
}   // namespace ns_BSTEventSource_TESQuestStageEvent_ctor

// @f4 0x1404477a0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESQuestStageItemDoneEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock mLock;
    SinkArray pSinksA;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    cNotifying = false;
}
}   // namespace ns_BSTEventSource_TESQuestStageItemDoneEvent_ctor

// @f4 0x140447810  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESQuestStartStopEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_TESQuestStartStopEvent {
public:
    BSTEventSource_TESQuestStartStopEvent();
    EventSourceSpinLock mLock;
    EventSinkArray pSinksA;
    EventSinkArray pPendingRegistersA;
    EventSinkArray pPendingUnregistersA;
    bool cNotifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_TESQuestStartStopEvent::BSTEventSource_TESQuestStartStopEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESQuestStartStopEvent_ctor

// @f4 0x140447880  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESResetEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESResetEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESResetEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESResetEvent::BSTEventSource_TESResetEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESResetEvent_ctor

// @f4 0x1404478f0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESResolveNPCTemplatesEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock mLock;
    SinkArray pSinksA;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    cNotifying = false;
}
}   // namespace ns_BSTEventSource_TESResolveNPCTemplatesEvent_ctor

// @f4 0x140447960  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESSceneActionEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESSceneActionEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESSceneActionEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESSceneActionEvent::BSTEventSource_TESSceneActionEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESSceneActionEvent_ctor

// @f4 0x1404479d0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESSceneEvent_ctor {
struct BSSpinLock
{
    union
    {
        struct
        {
            volatile uint32_t owner;
            volatile uint32_t depth;
        };
        volatile uint64_t state;
    };

    void Reset()
    {
        owner = 0;
        depth = 0;
        (void)state;
    }
};

struct ListenerStorage
{
    void* pBuffer;
    uint32_t iAllocSize;
};

struct BSTArray_BSTEventSink_TESSceneEvent__ptr
{
    ListenerStorage storage;
    uint32_t count;
};

struct BSTEventSource_TESSceneEvent
{
    BSSpinLock mLock;
    BSTArray_BSTEventSink_TESSceneEvent__ptr pSinksA;
    BSTArray_BSTEventSink_TESSceneEvent__ptr pPendingRegistersA;
    BSTArray_BSTEventSink_TESSceneEvent__ptr pPendingUnregistersA;
    bool cNotifying;
};

void BSTArrayHeapAllocator_ctor(ListenerStorage* storage);
void BSTArrayBase_ctor(uint32_t* count);

inline void InitializeListeners(BSTArray_BSTEventSink_TESSceneEvent__ptr& listeners)
{
    BSTArrayHeapAllocator_ctor(&listeners.storage);
    BSTArrayBase_ctor(&listeners.count);
}

BSTEventSource_TESSceneEvent* BSTEventSource_TESSceneEvent_ctor(BSTEventSource_TESSceneEvent* source)
{
    source->mLock.Reset();
    InitializeListeners(source->pSinksA);
    InitializeListeners(source->pPendingRegistersA);
    InitializeListeners(source->pPendingUnregistersA);
    source->cNotifying = false;
    return source;
}
}   // namespace ns_BSTEventSource_TESSceneEvent_ctor

// @f4 0x140447a40  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESScenePhaseEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock mLock;
    SinkArray pSinksA;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    cNotifying = false;
}
}   // namespace ns_BSTEventSource_TESScenePhaseEvent_ctor

// @f4 0x140447ab0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESSellEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESSellEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESSellEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESSellEvent::BSTEventSource_TESSellEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESSellEvent_ctor

// @f4 0x140447b20  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESSleepStartEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESSleepStartEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESSleepStartEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESSleepStartEvent::BSTEventSource_TESSleepStartEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESSleepStartEvent_ctor

// @f4 0x140447b90  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESSleepStopEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESSleepStopEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESSleepStopEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESSleepStopEvent::BSTEventSource_TESSleepStopEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESSleepStopEvent_ctor

// @f4 0x140447c00  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESSpellCastEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESSpellCastEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESSpellCastEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESSpellCastEvent::BSTEventSource_TESSpellCastEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESSpellCastEvent_ctor

// @f4 0x140447c70  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESSwitchRaceCompleteEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESSwitchRaceCompleteEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESSwitchRaceCompleteEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESSwitchRaceCompleteEvent::BSTEventSource_TESSwitchRaceCompleteEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESSwitchRaceCompleteEvent_ctor

// @f4 0x140447ce0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESTopicInfoEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESTopicInfoEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESTopicInfoEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESTopicInfoEvent::BSTEventSource_TESTopicInfoEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESTopicInfoEvent_ctor

// @f4 0x140447d50  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESTrackedStatsEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESTrackedStatsEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESTrackedStatsEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESTrackedStatsEvent::BSTEventSource_TESTrackedStatsEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESTrackedStatsEvent_ctor

// @f4 0x140447dc0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESTrapHitEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESTrapHitEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESTrapHitEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESTrapHitEvent::BSTEventSource_TESTrapHitEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESTrapHitEvent_ctor

// @f4 0x140447e30  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESTriggerEnterEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESTriggerEnterEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESTriggerEnterEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESTriggerEnterEvent::BSTEventSource_TESTriggerEnterEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESTriggerEnterEvent_ctor

// @f4 0x140447ea0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESTriggerEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESTriggerEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESTriggerEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESTriggerEvent::BSTEventSource_TESTriggerEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESTriggerEvent_ctor

// @f4 0x140447f10  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESTriggerLeaveEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESTriggerLeaveEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESTriggerLeaveEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESTriggerLeaveEvent::BSTEventSource_TESTriggerLeaveEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESTriggerLeaveEvent_ctor

// @f4 0x140447f80  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESUniqueIDChangeEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESUniqueIDChangeEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESUniqueIDChangeEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESUniqueIDChangeEvent::BSTEventSource_TESUniqueIDChangeEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESUniqueIDChangeEvent_ctor

// @f4 0x140447ff0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESWaitStartEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESWaitStartEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESWaitStartEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESWaitStartEvent::BSTEventSource_TESWaitStartEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESWaitStartEvent_ctor

// @f4 0x140448060  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESWaitStopEvent_ctor {
// One sink list of an event source: the array heap allocator and the element count.
// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct WaitStopSinkArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The lock fields are aliased so the pair can be read back whole after the two
// count stores, as the real BSSpinLock's volatile count requires.  src: PDB 1.10.155
struct BSTEventSource_TESWaitStopEvent {
    union {
        BSSpinLock mLock;                    // 0x00
        struct {
            unsigned mOwningThread;
            volatile unsigned mLockCount;
        };
        volatile unsigned __int64 mLockPair;
    };
    WaitStopSinkArray pSinksA;               // 0x08
    WaitStopSinkArray pPendingRegistersA;    // 0x20
    WaitStopSinkArray pPendingUnregistersA;  // 0x38
    unsigned __int8 cNotifying;              // 0x50
};

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* a);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a);

// BSTEventSource<TESWaitStopEvent>::BSTEventSource<TESWaitStopEvent>.  src: PDB 1.10.155
BSTEventSource_TESWaitStopEvent* BSTEventSource_TESWaitStopEvent_ctor(BSTEventSource_TESWaitStopEvent* self)
{
    WaitStopSinkArray* pSinks = &self->pSinksA;
    self->mLock.owningThread = 0;
    self->mLockCount = 0;
    (void)self->mLockPair;
    BSTArrayHeapAllocator_ctor(&pSinks->allocator);
    BSTArrayBase_ctor(&pSinks->base);
    BSTArrayHeapAllocator_ctor(&self->pPendingRegistersA.allocator);
    BSTArrayBase_ctor(&self->pPendingRegistersA.base);
    BSTArrayHeapAllocator_ctor(&self->pPendingUnregistersA.allocator);
    BSTArrayBase_ctor(&self->pPendingUnregistersA.base);
    self->cNotifying = 0;
    return self;
}
}   // namespace ns_BSTEventSource_TESWaitStopEvent_ctor

// @f4 0x1404480d0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TerminalMenuItemRunEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TerminalMenuItemRunEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TerminalMenuItemRunEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TerminalMenuItemRunEvent::BSTEventSource_TerminalMenuItemRunEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TerminalMenuItemRunEvent_ctor

// @f4 0x140448140  bscore/bstevent.h:126
namespace ns_BSTEventSource_WorkshopNPCTransferEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_WorkshopNPCTransferEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_WorkshopNPCTransferEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_WorkshopNPCTransferEvent::BSTEventSource_WorkshopNPCTransferEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_WorkshopNPCTransferEvent_ctor

// @f4 0x1404481b0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESHitEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_TESHitEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_TESHitEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_TESHitEvent::BSTEventSource_TESHitEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_TESHitEvent_ctor

// @f4 0x140448390  shared/tesforms/world/TESObjectREFR_Events.h:149
namespace ns_HolotapeChatterEvent_ctor {
struct HolotapeChatterEvent   // the members used here
{
    layout::NiPointer_TESObjectREFR spRef;   // 0x00
    BSFixedString strChatter;   // 0x08
    float fNumericData;   // 0x10
    char pad14[0x4];
    layout::NiPointer_TESObjectREFR spTapeRef;   // 0x18
    unsigned int uiTapeBaseID;   // 0x20
    unsigned short usTapeUniqueID;   // 0x24
};

uint64_t BSFixedString_ctor_char(uint64_t, uint64_t);
struct InterlockedWord4At28 {
    uint8_t precedingFields[40];
    volatile long value;
};

HolotapeChatterEvent* HolotapeChatterEvent_ctor(HolotapeChatterEvent* self, layout::NiPointer_TESObjectREFR* aspRef, layout::NiPointer_TESObjectREFR* aspTapeRef, uint64_t apChatter, float afNumericData, uint64_t auiTapeBaseID, uint64_t ausTapeUniqueID)
{
    TESObjectREFR* value101 = aspRef->m_pObject;
    self->spRef.m_pObject = value101;
    TESObjectREFR* value221 = aspRef->m_pObject;
    if (!(value221 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(value221)->value);
    }
    self->spRef.m_pObject = value221;
    BSFixedString_ctor_char((reinterpret_cast<uint64_t>(&self->strChatter)), apChatter);
    self->fNumericData = afNumericData;
    TESObjectREFR* value601 = aspTapeRef->m_pObject;
    self->spTapeRef.m_pObject = value601;
    TESObjectREFR* value671 = aspTapeRef->m_pObject;
    if (!(value671 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(value671)->value);
    }
    self->spTapeRef.m_pObject = value671;
    self->uiTapeBaseID = static_cast<uint32_t>(auiTapeBaseID);
    self->usTapeUniqueID = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(ausTapeUniqueID)));
    return self;
}
}   // namespace ns_HolotapeChatterEvent_ctor

// @f4 0x1404488b0  shared/tesforms/world/TESObjectREFR_Events.h:585
void HitData_ctor();
void BSFixedString_ctor_2(uint64_t, uint64_t);

int64_t TESHitEvent_ctor(int64_t self,int64_t *aspTarget,int64_t *aspCause,uint32_t auiSourceFormID,
                      uint32_t auiProjectileFormID,uint64_t arMaterial)

{
  int64_t value1;

  HitData_ctor();
  *(int64_t *)&((fields::TESHitEvent *)self)->spTarget_m_pObject = *aspTarget;
  value1 = *aspTarget;
  if (value1 != 0) {
        _InterlockedIncrement((long *)((int *)(value1 + 0x28)));
  }
  *(int64_t *)&((fields::TESHitEvent *)self)->spTarget_m_pObject = value1;
  *(int64_t *)&((fields::TESHitEvent *)self)->spCause_m_pObject = *aspCause;
  value1 = *aspCause;
  if (value1 != 0) {
        _InterlockedIncrement((long *)((int *)(value1 + 0x28)));
  }
  *(int64_t *)&((fields::TESHitEvent *)self)->spCause_m_pObject = value1;
  BSFixedString_ctor_2((uint64_t)(self + 0xf0),(uint64_t)(arMaterial));
  ((fields::TESHitEvent *)self)->uiProjectileFormID = auiProjectileFormID;
  ((fields::TESHitEvent *)self)->uiSourceFormID = auiSourceFormID;
  *(uint8_t *)&((fields::TESHitEvent *)self)->bUsesHitData = 0;
  return self;
}

// @f4 0x140448950  shared/tesforms/world/TESObjectREFR_Events.h:592
namespace ns_TESHitEvent_ctor_HitData {
// addr: 0x140448950
// src: public symbol (TESHitEvent::TESHitEvent)

extern "C" void* HitData_ctor_2(void* self, const void* other);
extern "C" void* BSFixedString_ctor(void* self);

struct HitData
{
    HitData(const HitData& other) { HitData_ctor_2(this, &other); }
    uint8_t pad[0xe0];
};

template <class T>
struct NiPointer
{
    NiPointer(T* p = 0) : m_pObject(p) {}
    T* m_pObject;
};

struct BSFixedString
{
    BSFixedString() { BSFixedString_ctor(this); }
    const char* pData;
};

struct TESHitEvent : HitData
{
    NiPointer<void> spTarget;
    NiPointer<void> spCause;
    BSFixedString Material;
    uint32_t uiSourceFormID;
    uint32_t uiProjectileFormID;
    bool bUsesHitData;

    TESHitEvent(const HitData& hitData);
};

TESHitEvent::TESHitEvent(const HitData& arHitData)
    : HitData(arHitData)
    , spTarget(0)
    , spCause(0)
    , Material()
    , uiSourceFormID(0)
    , uiProjectileFormID(0)
    , bUsesHitData(true)
{
}
}   // namespace ns_TESHitEvent_ctor_HitData

// @f4 0x140448d50  shared/tesforms/world/TESObjectREFR_Events.h:1020
namespace ns_TESSleepStartEvent_ctor {
class NiRefObject {
public:
    virtual void FUN_slot0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR {
    char pad[0x20];
    NiRefObject sub;
};

struct TESSleepStartEvent {
    float fStartTime;
    float fDesiredEndTime;
    TESObjectREFR* hBed;
};

TESSleepStartEvent* TESSleepStartEvent_ctor(TESSleepStartEvent* self, float afStartTime, float afDesiredEndTime, TESObjectREFR** ahBed)
{
    TESObjectREFR* first = *ahBed;
    self->fStartTime = afStartTime;
    self->fDesiredEndTime = afDesiredEndTime;
    self->hBed = first;
    TESObjectREFR* q = *ahBed;
    if (q) _InterlockedIncrement(&q->sub.m_uiRefCount);
    self->hBed = q;
    TESObjectREFR* r = *ahBed;
    if (r) {
        NiRefObject* s = &r->sub;
        if (((_InterlockedExchangeAdd(&s->m_uiRefCount, -1) - 1) & 0x3ff) == 0) s->DeleteThis();
    }
    return self;
}
}   // namespace ns_TESSleepStartEvent_ctor

// @f4 0x140448db0  shared/tesforms/world/TESObjectREFR_Events.h:1006
namespace ns_TESSleepStopEvent_ctor {
class NiRefObject
{
public:
    virtual void unknown000();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct TESObjectREFR
{
    uint8_t unknown000[0x20];
    NiRefObject refCounted;
};

struct NiPointer_TESObjectREFR
{
    TESObjectREFR* m_pObject;
};

struct TESSleepStopEvent
{
    bool bInterrupted;
    uint8_t unknown001[0x7];
    TESObjectREFR* hBed;
};

TESSleepStopEvent& TESSleepStopEvent_ctor(TESSleepStopEvent* result, bool abInterrupted, NiPointer_TESObjectREFR* ahBed)
{
    result->bInterrupted = abInterrupted;
    result->hBed = ahBed->m_pObject;
    TESObjectREFR* object = ahBed->m_pObject;
    if (object != NULL)
        _InterlockedIncrement(&object->refCounted.m_uiRefCount);
    result->hBed = object;
    if (ahBed->m_pObject != NULL)
    {
        NiRefObject* counted = &ahBed->m_pObject->refCounted;
        long count = _InterlockedDecrement(&counted->m_uiRefCount);
        if ((count & 0x3ff) == 0)
            counted->DeleteThis();
    }
    return *result;
}
}   // namespace ns_TESSleepStopEvent_ctor

// @f4 0x140448e90  shared/tesforms/world/TESObjectREFR_Events.h:1077
namespace ns_TESTrackedStatsEvent_ctor {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    void* pData;
};

// Reasoned: constructor (name, value).
struct TESTrackedStatsEvent
{
    TESTrackedStatsEvent(const BSFixedString& name, uint32_t value);

    BSFixedString sStat;  // 0x00
    uint32_t      iValue; // 0x08
};

TESTrackedStatsEvent::TESTrackedStatsEvent(const BSFixedString& arStat, uint32_t aiValue) : sStat(arStat), iValue(aiValue)
{
}
}   // namespace ns_TESTrackedStatsEvent_ctor

// @f4 0x140449060  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BGSEventProcessedEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBGSEventProcessedEvent;  // BSTEventSink<BGSEventProcessedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSEventProcessedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BGSEventProcessedEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSEventProcessedEventPtrArray::BSTArray_BSTEventSink_BGSEventProcessedEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BGSEventProcessedEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1404490a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BGSLocationLoadedEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBGSLocationLoadedEvent;  // BSTEventSink<BGSLocationLoadedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSLocationLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BGSLocationLoadedEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSLocationLoadedEventPtrArray::BSTArray_BSTEventSink_BGSLocationLoadedEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BGSLocationLoadedEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1404490e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSOnPlayerCompanionDismiss {
struct BSTEventSinkBGSOnPlayerCompanionDismiss;  // BSTEventSink<BGSOnPlayerCompanionDismiss>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCompanionDismissPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSOnPlayerCompanionDismiss();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSOnPlayerCompanionDismissPtrArray::BSTArray_dtor_BGSOnPlayerCompanionDismiss()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSOnPlayerCompanionDismiss

// @f4 0x140449120  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSOnPlayerCreateRobotEvent {
struct BSTEventSinkBGSOnPlayerCreateRobotEvent;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSOnPlayerCreateRobotEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray::BSTArray_dtor_BGSOnPlayerCreateRobotEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSOnPlayerCreateRobotEvent

// @f4 0x140449160  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSOnPlayerEnterVertibirdEvent {
struct BSTEventSinkBGSOnPlayerEnterVertibirdEvent;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSOnPlayerEnterVertibirdEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray::BSTArray_dtor_BGSOnPlayerEnterVertibirdEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSOnPlayerEnterVertibirdEvent

// @f4 0x1404491a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSOnPlayerFallLongDistances {
struct BSTEventSinkBGSOnPlayerFallLongDistances;  // BSTEventSink<BGSOnPlayerFallLongDistances>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSOnPlayerFallLongDistances();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray::BSTArray_dtor_BGSOnPlayerFallLongDistances()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSOnPlayerFallLongDistances

// @f4 0x1404491e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSOnPlayerFireWeaponEvent {
struct BSTEventSinkBGSOnPlayerFireWeaponEvent;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSOnPlayerFireWeaponEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray::BSTArray_dtor_BGSOnPlayerFireWeaponEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSOnPlayerFireWeaponEvent

// @f4 0x140449220  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSOnPlayerHealTeammateEvent {
struct BSTEventSinkBGSOnPlayerHealTeammateEvent;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSOnPlayerHealTeammateEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray::BSTArray_dtor_BGSOnPlayerHealTeammateEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSOnPlayerHealTeammateEvent

// @f4 0x140449260  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSOnPlayerModArmorWeaponEvent {
struct BSTEventSinkBGSOnPlayerModArmorWeaponEvent;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSOnPlayerModArmorWeaponEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray::BSTArray_dtor_BGSOnPlayerModArmorWeaponEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSOnPlayerModArmorWeaponEvent

// @f4 0x1404492a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSOnPlayerModRobotEvent {
struct BSTEventSinkBGSOnPlayerModRobotEvent;  // BSTEventSink<BGSOnPlayerModRobotEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSOnPlayerModRobotEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSOnPlayerModRobotEventPtrArray::BSTArray_dtor_BGSOnPlayerModRobotEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSOnPlayerModRobotEvent

// @f4 0x1404492e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSOnPlayerSwimmingEvent {
struct BSTArray_BSTEventSink_BGSOnPlayerSwimmingEvent__ptr
{
    void* pBuffer;
    size_t capacity;
    uint32_t iSize;
};

void BSTArrayHeapAllocator_Deallocate(BSTArray_BSTEventSink_BGSOnPlayerSwimmingEvent__ptr* arena);
void BSTArrayBase_dtor(uint32_t* state);
void BSTArrayHeapAllocator_dtor(BSTArray_BSTEventSink_BGSOnPlayerSwimmingEvent__ptr* arena);

void BSTArray_dtor_BGSOnPlayerSwimmingEvent(BSTArray_BSTEventSink_BGSOnPlayerSwimmingEvent__ptr* arena)
{
    if (arena->pBuffer)
    {
        BSTArrayHeapAllocator_Deallocate(arena);
        arena->iSize = 0;
    }
    BSTArrayBase_dtor(&arena->iSize);
    return BSTArrayHeapAllocator_dtor(arena);
}
}   // namespace ns_BSTArray_dtor_BGSOnPlayerSwimmingEvent

// @f4 0x140449320  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSOnPlayerUseWorkBenchEvent {
struct BSTEventSinkBGSOnPlayerUseWorkBenchEvent;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSOnPlayerUseWorkBenchEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray::BSTArray_dtor_BGSOnPlayerUseWorkBenchEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSOnPlayerUseWorkBenchEvent

// @f4 0x140449360  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSOnSpeechChallengeAvailable {
struct BSTEventSinkBGSOnSpeechChallengeAvailable;  // BSTEventSink<BGSOnSpeechChallengeAvailable>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSOnSpeechChallengeAvailable();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray::BSTArray_dtor_BGSOnSpeechChallengeAvailable()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSOnSpeechChallengeAvailable

// @f4 0x1404493a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BGSRadiationDamageEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBGSRadiationDamageEvent;  // BSTEventSink<BGSRadiationDamageEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSRadiationDamageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BGSRadiationDamageEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSRadiationDamageEventPtrArray::BSTArray_BSTEventSink_BGSRadiationDamageEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BGSRadiationDamageEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1404493e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_HolotapeChatterEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkHolotapeChatterEvent;  // BSTEventSink<HolotapeChatterEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeChatterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_HolotapeChatterEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHolotapeChatterEventPtrArray::BSTArray_BSTEventSink_HolotapeChatterEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_HolotapeChatterEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449420  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_HolotapePlayEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkHolotapePlayEvent;  // BSTEventSink<HolotapePlayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapePlayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_HolotapePlayEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHolotapePlayEventPtrArray::BSTArray_BSTEventSink_HolotapePlayEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_HolotapePlayEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449460  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESActivateEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESActivateEvent;  // BSTEventSink<TESActivateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActivateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESActivateEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESActivateEventPtrArray::BSTArray_BSTEventSink_TESActivateEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESActivateEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1404494a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESActiveEffectApplyRemoveEvent {
struct BSTEventSinkTESActiveEffectApplyRemoveEvent;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESActiveEffectApplyRemoveEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray::BSTArray_dtor_TESActiveEffectApplyRemoveEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESActiveEffectApplyRemoveEvent

// @f4 0x1404494e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESActorLocationChangeEvent {
struct BSTEventSinkTESActorLocationChangeEvent;  // BSTEventSink<TESActorLocationChangeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActorLocationChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESActorLocationChangeEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESActorLocationChangeEventPtrArray::BSTArray_dtor_TESActorLocationChangeEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESActorLocationChangeEvent

// @f4 0x140449520  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESBookReadEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESBookReadEvent;  // BSTEventSink<TESBookReadEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESBookReadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESBookReadEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESBookReadEventPtrArray::BSTArray_BSTEventSink_TESBookReadEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESBookReadEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449560  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESCellAttachDetachEvent {
struct BSTEventSinkTESCellAttachDetachEvent;  // BSTEventSink<TESCellAttachDetachEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESCellAttachDetachEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESCellAttachDetachEventPtrArray::BSTArray_dtor_TESCellAttachDetachEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESCellAttachDetachEvent

// @f4 0x1404495a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESCellFullyLoadedEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESCellFullyLoadedEvent;  // BSTEventSink<TESCellFullyLoadedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellFullyLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESCellFullyLoadedEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESCellFullyLoadedEventPtrArray::BSTArray_BSTEventSink_TESCellFullyLoadedEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESCellFullyLoadedEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1404495e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESCellReadyToApplyDecalsEvent {
struct BSTEventSinkTESCellReadyToApplyDecalsEvent;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESCellReadyToApplyDecalsEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray::BSTArray_dtor_TESCellReadyToApplyDecalsEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESCellReadyToApplyDecalsEvent

// @f4 0x140449620  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESCombatEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESCombatEvent;  // BSTEventSink<TESCombatEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCombatEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESCombatEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESCombatEventPtrArray::BSTArray_BSTEventSink_TESCombatEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESCombatEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449660  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESCommandModeCompleteCommandEvent {
struct BSTEventSinkTESCommandModeCompleteCommandEvent;  // BSTEventSink<TESCommandModeCompleteCommandEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeCompleteCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESCommandModeCompleteCommandEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESCommandModeCompleteCommandEventPtrArray::BSTArray_dtor_TESCommandModeCompleteCommandEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESCommandModeCompleteCommandEvent

// @f4 0x1404496a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESCommandModeEnterEvent {
struct BSTEventSinkTESCommandModeEnterEvent;  // BSTEventSink<TESCommandModeEnterEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESCommandModeEnterEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESCommandModeEnterEventPtrArray::BSTArray_dtor_TESCommandModeEnterEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESCommandModeEnterEvent

// @f4 0x1404496e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESCommandModeExitEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESCommandModeExitEvent;  // BSTEventSink<TESCommandModeExitEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeExitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESCommandModeExitEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESCommandModeExitEventPtrArray::BSTArray_BSTEventSink_TESCommandModeExitEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESCommandModeExitEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449720  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESCommandModeGiveCommandEvent {
struct BSTEventSinkTESCommandModeGiveCommandEvent;  // BSTEventSink<TESCommandModeGiveCommandEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeGiveCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESCommandModeGiveCommandEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESCommandModeGiveCommandEventPtrArray::BSTArray_dtor_TESCommandModeGiveCommandEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESCommandModeGiveCommandEvent

// @f4 0x140449760  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESConsciousnessEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESConsciousnessEvent;  // BSTEventSink<TESConsciousnessEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESConsciousnessEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESConsciousnessEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESConsciousnessEventPtrArray::BSTArray_BSTEventSink_TESConsciousnessEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESConsciousnessEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1404497a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESContainerChangedEvent {
struct BSTEventSinkTESContainerChangedEvent;  // BSTEventSink<TESContainerChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESContainerChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESContainerChangedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESContainerChangedEventPtrArray::BSTArray_dtor_TESContainerChangedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESContainerChangedEvent

// @f4 0x1404497e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESDeathEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESDeathEvent;  // BSTEventSink<TESDeathEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESDeathEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESDeathEventPtrArray::BSTArray_BSTEventSink_TESDeathEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESDeathEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449820  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESDeferredKillEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESDeferredKillEvent;  // BSTEventSink<TESDeferredKillEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeferredKillEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESDeferredKillEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESDeferredKillEventPtrArray::BSTArray_BSTEventSink_TESDeferredKillEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESDeferredKillEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449860  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESDestructionStageChangedEvent {
struct BSTEventSinkTESDestructionStageChangedEvent;  // BSTEventSink<TESDestructionStageChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDestructionStageChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESDestructionStageChangedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESDestructionStageChangedEventPtrArray::BSTArray_dtor_TESDestructionStageChangedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESDestructionStageChangedEvent

// @f4 0x1404498a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESEnterBleedoutEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESEnterBleedoutEvent;  // BSTEventSink<TESEnterBleedoutEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterBleedoutEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESEnterBleedoutEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESEnterBleedoutEventPtrArray::BSTArray_BSTEventSink_TESEnterBleedoutEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESEnterBleedoutEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1404498e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESEnterSneakingEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESEnterSneakingEvent;  // BSTEventSink<TESEnterSneakingEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterSneakingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESEnterSneakingEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESEnterSneakingEventPtrArray::BSTArray_BSTEventSink_TESEnterSneakingEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESEnterSneakingEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449920  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESEquipEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESEquipEvent;  // BSTEventSink<TESEquipEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEquipEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESEquipEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESEquipEventPtrArray::BSTArray_BSTEventSink_TESEquipEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESEquipEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449960  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESEscortWaitStartEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESEscortWaitStartEvent;  // BSTEventSink<TESEscortWaitStartEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESEscortWaitStartEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESEscortWaitStartEventPtrArray::BSTArray_BSTEventSink_TESEscortWaitStartEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESEscortWaitStartEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1404499a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESEscortWaitStopEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESEscortWaitStopEvent;  // BSTEventSink<TESEscortWaitStopEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESEscortWaitStopEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESEscortWaitStopEventPtrArray::BSTArray_BSTEventSink_TESEscortWaitStopEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESEscortWaitStopEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1404499e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESExitFurnitureEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESExitFurnitureEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESExitFurnitureEventPtrArray::BSTArray_BSTEventSink_TESExitFurnitureEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESExitFurnitureEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449a20  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESFormDeleteEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESFormDeleteEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESFormDeleteEventPtrArray::BSTArray_BSTEventSink_TESFormDeleteEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESFormDeleteEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449a60  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESFormIDRemapEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESFormIDRemapEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESFormIDRemapEventPtrArray::BSTArray_BSTEventSink_TESFormIDRemapEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESFormIDRemapEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449aa0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESFurnitureEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESFurnitureEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESFurnitureEventPtrArray::BSTArray_BSTEventSink_TESFurnitureEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESFurnitureEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449ae0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESGrabReleaseEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESGrabReleaseEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESGrabReleaseEventPtrArray::BSTArray_BSTEventSink_TESGrabReleaseEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESGrabReleaseEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449b20  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESInitScriptEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESInitScriptEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESInitScriptEventPtrArray::BSTArray_BSTEventSink_TESInitScriptEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESInitScriptEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449b60  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESLimbCrippleEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESLimbCrippleEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESLimbCrippleEventPtrArray::BSTArray_BSTEventSink_TESLimbCrippleEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESLimbCrippleEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449ba0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESLoadGameEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESLoadGameEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESLoadGameEventPtrArray::BSTArray_BSTEventSink_TESLoadGameEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESLoadGameEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449be0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESLocationClearedEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESLocationClearedEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESLocationClearedEventPtrArray::BSTArray_BSTEventSink_TESLocationClearedEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESLocationClearedEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449c20  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESLockChangedEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESLockChangedEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESLockChangedEventPtrArray::BSTArray_BSTEventSink_TESLockChangedEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESLockChangedEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449c60  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESMagicEffectApplyEvent {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESMagicEffectApplyEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESMagicEffectApplyEventPtrArray::BSTArray_dtor_TESMagicEffectApplyEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESMagicEffectApplyEvent

// @f4 0x140449ca0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESMagicWardHitEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESMagicWardHitEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESMagicWardHitEventPtrArray::BSTArray_BSTEventSink_TESMagicWardHitEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESMagicWardHitEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449ce0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESObjectLoadedEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESObjectLoadedEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESObjectLoadedEventPtrArray::BSTArray_BSTEventSink_TESObjectLoadedEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESObjectLoadedEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449d20  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESObjectREFRTranslationEvent {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESObjectREFRTranslationEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESObjectREFRTranslationEventPtrArray::BSTArray_dtor_TESObjectREFRTranslationEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESObjectREFRTranslationEvent

// @f4 0x140449d60  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESOnPCDialogueTargetEvent {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESOnPCDialogueTargetEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESOnPCDialogueTargetEventPtrArray::BSTArray_dtor_TESOnPCDialogueTargetEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESOnPCDialogueTargetEvent

// @f4 0x140449da0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESOpenCloseEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESOpenCloseEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESOpenCloseEventPtrArray::BSTArray_BSTEventSink_TESOpenCloseEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESOpenCloseEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449de0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESPackageEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESPackageEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESPackageEventPtrArray::BSTArray_BSTEventSink_TESPackageEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESPackageEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449e20  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESPerkEntryRunEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESPerkEntryRunEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESPerkEntryRunEventPtrArray::BSTArray_BSTEventSink_TESPerkEntryRunEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESPerkEntryRunEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449e60  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESPickNewIdleEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESPickNewIdleEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESPickNewIdleEventPtrArray::BSTArray_BSTEventSink_TESPickNewIdleEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESPickNewIdleEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449ea0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESPickpocketFailedEvent {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESPickpocketFailedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESPickpocketFailedEventPtrArray::BSTArray_dtor_TESPickpocketFailedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESPickpocketFailedEvent

// @f4 0x140449ee0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESQuestInitEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESQuestInitEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESQuestInitEventPtrArray::BSTArray_BSTEventSink_TESQuestInitEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESQuestInitEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449f20  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESQuestStageEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESQuestStageEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESQuestStageEventPtrArray::BSTArray_BSTEventSink_TESQuestStageEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESQuestStageEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449f60  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESQuestStageItemDoneEvent {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESQuestStageItemDoneEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESQuestStageItemDoneEventPtrArray::BSTArray_dtor_TESQuestStageItemDoneEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESQuestStageItemDoneEvent

// @f4 0x140449fa0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESQuestStartStopEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESQuestStartStopEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESQuestStartStopEventPtrArray::BSTArray_BSTEventSink_TESQuestStartStopEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESQuestStartStopEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140449fe0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESResetEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESResetEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESResetEventPtrArray::BSTArray_BSTEventSink_TESResetEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESResetEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a020  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESResolveNPCTemplatesEvent {
struct BSTEventSinkTESResolveNPCTemplatesEvent;  // BSTEventSink<TESResolveNPCTemplatesEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResolveNPCTemplatesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESResolveNPCTemplatesEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESResolveNPCTemplatesEventPtrArray::BSTArray_dtor_TESResolveNPCTemplatesEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESResolveNPCTemplatesEvent

// @f4 0x14044a060  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESSceneActionEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESSceneActionEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESSceneActionEventPtrArray::BSTArray_BSTEventSink_TESSceneActionEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESSceneActionEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a0a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESSceneEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESSceneEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESSceneEventPtrArray::BSTArray_BSTEventSink_TESSceneEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESSceneEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a0e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESScenePhaseEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESScenePhaseEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESScenePhaseEventPtrArray::BSTArray_BSTEventSink_TESScenePhaseEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESScenePhaseEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a120  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESSellEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESSellEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESSellEventPtrArray::BSTArray_BSTEventSink_TESSellEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESSellEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a160  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESSleepStartEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESSleepStartEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESSleepStartEventPtrArray::BSTArray_BSTEventSink_TESSleepStartEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESSleepStartEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a1a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESSleepStopEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESSleepStopEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESSleepStopEventPtrArray::BSTArray_BSTEventSink_TESSleepStopEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESSleepStopEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a1e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESSpellCastEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESSpellCastEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESSpellCastEventPtrArray::BSTArray_BSTEventSink_TESSpellCastEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESSpellCastEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a220  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESSwitchRaceCompleteEvent {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESSwitchRaceCompleteEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESSwitchRaceCompleteEventPtrArray::BSTArray_dtor_TESSwitchRaceCompleteEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESSwitchRaceCompleteEvent

// @f4 0x14044a260  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESTopicInfoEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESTopicInfoEvent;  // BSTEventSink<TESTopicInfoEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTopicInfoEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESTopicInfoEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESTopicInfoEventPtrArray::BSTArray_BSTEventSink_TESTopicInfoEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESTopicInfoEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a2a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESTrackedStatsEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESTrackedStatsEvent;  // BSTEventSink<TESTrackedStatsEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrackedStatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESTrackedStatsEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESTrackedStatsEventPtrArray::BSTArray_BSTEventSink_TESTrackedStatsEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESTrackedStatsEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a2e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESTrapHitEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESTrapHitEvent;  // BSTEventSink<TESTrapHitEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrapHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESTrapHitEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESTrapHitEventPtrArray::BSTArray_BSTEventSink_TESTrapHitEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESTrapHitEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a320  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESTriggerEnterEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESTriggerEnterEvent;  // BSTEventSink<TESTriggerEnterEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESTriggerEnterEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESTriggerEnterEventPtrArray::BSTArray_BSTEventSink_TESTriggerEnterEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESTriggerEnterEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a360  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESTriggerEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESTriggerEvent;  // BSTEventSink<TESTriggerEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESTriggerEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESTriggerEventPtrArray::BSTArray_BSTEventSink_TESTriggerEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESTriggerEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a3a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESTriggerLeaveEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESTriggerLeaveEvent;  // BSTEventSink<TESTriggerLeaveEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerLeaveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESTriggerLeaveEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESTriggerLeaveEventPtrArray::BSTArray_BSTEventSink_TESTriggerLeaveEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESTriggerLeaveEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a3e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESUniqueIDChangeEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESUniqueIDChangeEvent;  // BSTEventSink<TESUniqueIDChangeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESUniqueIDChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESUniqueIDChangeEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESUniqueIDChangeEventPtrArray::BSTArray_BSTEventSink_TESUniqueIDChangeEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESUniqueIDChangeEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a420  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESWaitStartEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESWaitStartEvent;  // BSTEventSink<TESWaitStartEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESWaitStartEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESWaitStartEventPtrArray::BSTArray_BSTEventSink_TESWaitStartEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESWaitStartEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a460  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESWaitStopEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESWaitStopEvent;  // BSTEventSink<TESWaitStopEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESWaitStopEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESWaitStopEventPtrArray::BSTArray_BSTEventSink_TESWaitStopEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESWaitStopEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044a4a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TerminalMenuItemRunEvent {
struct BSTEventSinkTerminalMenuItemRunEvent;  // BSTEventSink<TerminalMenuItemRunEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalMenuItemRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TerminalMenuItemRunEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTerminalMenuItemRunEventPtrArray::BSTArray_dtor_TerminalMenuItemRunEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TerminalMenuItemRunEvent

// @f4 0x14044a4e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_WorkshopNPCTransferEvent {
struct BSTEventSinkWorkshopNPCTransferEvent;  // BSTEventSink<WorkshopNPCTransferEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshopNPCTransferEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_WorkshopNPCTransferEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshopNPCTransferEventPtrArray::BSTArray_dtor_WorkshopNPCTransferEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_WorkshopNPCTransferEvent

// @f4 0x14044a520  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESHitEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESHitEvent;  // BSTEventSink<TESHitEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESHitEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESHitEventPtrArray::BSTArray_BSTEventSink_TESHitEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESHitEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14044afe0
namespace ns_BSTEventSource_BGSEventProcessedEvent_dtor {
struct BGSEventProcessedEventSink;  // BSTEventSink<BGSEventProcessedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>
struct BGSEventProcessedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<BGSEventProcessedEvent>
struct BSTEventSource_BGSEventProcessedEvent {
    BSSpinLock mLock;
    BGSEventProcessedEventSinkPtrArray pSinksA;
    BGSEventProcessedEventSinkPtrArray pPendingRegistersA;
    BGSEventProcessedEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_BGSEventProcessedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_BGSEventProcessedEvent::BSTEventSource_BGSEventProcessedEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_BGSEventProcessedEvent_dtor

// @f4 0x14044b080
namespace ns_BSTEventSource_BGSLocationLoadedEvent_dtor {
struct BGSLocationLoadedEventSink;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BGSLocationLoadedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<BGSLocationLoadedEvent>
struct BSTEventSource_BGSLocationLoadedEvent {
    BSSpinLock mLock;
    BGSLocationLoadedEventSinkPtrArray pSinksA;
    BGSLocationLoadedEventSinkPtrArray pPendingRegistersA;
    BGSLocationLoadedEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_BGSLocationLoadedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_BGSLocationLoadedEvent::BSTEventSource_BGSLocationLoadedEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_BGSLocationLoadedEvent_dtor

// @f4 0x14044b120
namespace ns_BSTEventSource_BGSOnPlayerCompanionDismiss_dtor {
struct BGSOnPlayerCompanionDismissSink;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BGSOnPlayerCompanionDismissSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<BGSOnPlayerCompanionDismiss>
struct BSTEventSource_BGSOnPlayerCompanionDismiss {
    BSSpinLock mLock;
    BGSOnPlayerCompanionDismissSinkPtrArray pSinksA;
    BGSOnPlayerCompanionDismissSinkPtrArray pPendingRegistersA;
    BGSOnPlayerCompanionDismissSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_BGSOnPlayerCompanionDismiss_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_BGSOnPlayerCompanionDismiss::BSTEventSource_BGSOnPlayerCompanionDismiss_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_BGSOnPlayerCompanionDismiss_dtor

// @f4 0x14044b1c0
namespace ns_BSTEventSource_BGSOnPlayerCreateRobotEvent_dtor {
struct BGSOnPlayerCreateRobotEventSink;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerCreateRobotEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<BGSOnPlayerCreateRobotEvent>
struct BSTEventSource_BGSOnPlayerCreateRobotEvent {
    BSSpinLock mLock;
    BGSOnPlayerCreateRobotEventSinkPtrArray pSinksA;
    BGSOnPlayerCreateRobotEventSinkPtrArray pPendingRegistersA;
    BGSOnPlayerCreateRobotEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_BGSOnPlayerCreateRobotEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_BGSOnPlayerCreateRobotEvent::BSTEventSource_BGSOnPlayerCreateRobotEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_BGSOnPlayerCreateRobotEvent_dtor

// @f4 0x14044b260
namespace ns_BSTEventSource_BGSOnPlayerEnterVertibirdEvent_dtor {
struct BGSOnPlayerEnterVertibirdEventSink;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerEnterVertibirdEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<BGSOnPlayerEnterVertibirdEvent>
struct BSTEventSource_BGSOnPlayerEnterVertibirdEvent {
    BSSpinLock mLock;
    BGSOnPlayerEnterVertibirdEventSinkPtrArray pSinksA;
    BGSOnPlayerEnterVertibirdEventSinkPtrArray pPendingRegistersA;
    BGSOnPlayerEnterVertibirdEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_BGSOnPlayerEnterVertibirdEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_BGSOnPlayerEnterVertibirdEvent::BSTEventSource_BGSOnPlayerEnterVertibirdEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_BGSOnPlayerEnterVertibirdEvent_dtor

// @f4 0x14044b300
namespace ns_BSTEventSource_BGSOnPlayerFallLongDistances_dtor {
struct BGSOnPlayerFallLongDistancesSink;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BGSOnPlayerFallLongDistancesSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<BGSOnPlayerFallLongDistances>
struct BSTEventSource_BGSOnPlayerFallLongDistances {
    BSSpinLock mLock;
    BGSOnPlayerFallLongDistancesSinkPtrArray pSinksA;
    BGSOnPlayerFallLongDistancesSinkPtrArray pPendingRegistersA;
    BGSOnPlayerFallLongDistancesSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_BGSOnPlayerFallLongDistances_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_BGSOnPlayerFallLongDistances::BSTEventSource_BGSOnPlayerFallLongDistances_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_BGSOnPlayerFallLongDistances_dtor

// @f4 0x14044b3a0
namespace ns_BSTEventSource_BGSOnPlayerFireWeaponEvent_dtor {
struct BGSOnPlayerFireWeaponEventSink;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerFireWeaponEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<BGSOnPlayerFireWeaponEvent>
struct BSTEventSource_BGSOnPlayerFireWeaponEvent {
    BSSpinLock mLock;
    BGSOnPlayerFireWeaponEventSinkPtrArray pSinksA;
    BGSOnPlayerFireWeaponEventSinkPtrArray pPendingRegistersA;
    BGSOnPlayerFireWeaponEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_BGSOnPlayerFireWeaponEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_BGSOnPlayerFireWeaponEvent::BSTEventSource_BGSOnPlayerFireWeaponEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_BGSOnPlayerFireWeaponEvent_dtor

// @f4 0x14044b440
namespace ns_BSTEventSource_BGSOnPlayerHealTeammateEvent_dtor {
struct BGSOnPlayerHealTeammateEventSink;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerHealTeammateEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<BGSOnPlayerHealTeammateEvent>
struct BSTEventSource_BGSOnPlayerHealTeammateEvent {
    BSSpinLock mLock;
    BGSOnPlayerHealTeammateEventSinkPtrArray pSinksA;
    BGSOnPlayerHealTeammateEventSinkPtrArray pPendingRegistersA;
    BGSOnPlayerHealTeammateEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_BGSOnPlayerHealTeammateEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_BGSOnPlayerHealTeammateEvent::BSTEventSource_BGSOnPlayerHealTeammateEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_BGSOnPlayerHealTeammateEvent_dtor

// @f4 0x14044b4e0
namespace ns_BSTEventSource_BGSOnPlayerModArmorWeaponEvent_dtor {
struct BGSOnPlayerModArmorWeaponEventSink;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerModArmorWeaponEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<BGSOnPlayerModArmorWeaponEvent>
struct BSTEventSource_BGSOnPlayerModArmorWeaponEvent {
    BSSpinLock mLock;
    BGSOnPlayerModArmorWeaponEventSinkPtrArray pSinksA;
    BGSOnPlayerModArmorWeaponEventSinkPtrArray pPendingRegistersA;
    BGSOnPlayerModArmorWeaponEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_BGSOnPlayerModArmorWeaponEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_BGSOnPlayerModArmorWeaponEvent::BSTEventSource_BGSOnPlayerModArmorWeaponEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_BGSOnPlayerModArmorWeaponEvent_dtor

// @f4 0x14044b580
namespace ns_BSTEventSource_BGSOnPlayerModRobotEvent_dtor {
struct BGSOnPlayerModRobotEventSink;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerModRobotEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<BGSOnPlayerModRobotEvent>
struct BSTEventSource_BGSOnPlayerModRobotEvent {
    BSSpinLock mLock;
    BGSOnPlayerModRobotEventSinkPtrArray pSinksA;
    BGSOnPlayerModRobotEventSinkPtrArray pPendingRegistersA;
    BGSOnPlayerModRobotEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_BGSOnPlayerModRobotEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_BGSOnPlayerModRobotEvent::BSTEventSource_BGSOnPlayerModRobotEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_BGSOnPlayerModRobotEvent_dtor

// @f4 0x14044b620
namespace ns_BSTEventSource_BGSOnPlayerSwimmingEvent_dtor {
struct BGSOnPlayerSwimmingEventSink;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerSwimmingEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<BGSOnPlayerSwimmingEvent>
struct BSTEventSource_BGSOnPlayerSwimmingEvent {
    BSSpinLock mLock;
    BGSOnPlayerSwimmingEventSinkPtrArray pSinksA;
    BGSOnPlayerSwimmingEventSinkPtrArray pPendingRegistersA;
    BGSOnPlayerSwimmingEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_BGSOnPlayerSwimmingEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_BGSOnPlayerSwimmingEvent::BSTEventSource_BGSOnPlayerSwimmingEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_BGSOnPlayerSwimmingEvent_dtor

// @f4 0x14044b6c0
namespace ns_BSTEventSource_BGSOnPlayerUseWorkBenchEvent_dtor {
struct BGSOnPlayerUseWorkBenchEventSink;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerUseWorkBenchEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<BGSOnPlayerUseWorkBenchEvent>
struct BSTEventSource_BGSOnPlayerUseWorkBenchEvent {
    BSSpinLock mLock;
    BGSOnPlayerUseWorkBenchEventSinkPtrArray pSinksA;
    BGSOnPlayerUseWorkBenchEventSinkPtrArray pPendingRegistersA;
    BGSOnPlayerUseWorkBenchEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_BGSOnPlayerUseWorkBenchEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_BGSOnPlayerUseWorkBenchEvent::BSTEventSource_BGSOnPlayerUseWorkBenchEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_BGSOnPlayerUseWorkBenchEvent_dtor

// @f4 0x14044b760
namespace ns_BSTEventSource_BGSOnSpeechChallengeAvailable_dtor {
struct BGSOnSpeechChallengeAvailableSink;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BGSOnSpeechChallengeAvailableSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<BGSOnSpeechChallengeAvailable>
struct BSTEventSource_BGSOnSpeechChallengeAvailable {
    BSSpinLock mLock;
    BGSOnSpeechChallengeAvailableSinkPtrArray pSinksA;
    BGSOnSpeechChallengeAvailableSinkPtrArray pPendingRegistersA;
    BGSOnSpeechChallengeAvailableSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_BGSOnSpeechChallengeAvailable_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_BGSOnSpeechChallengeAvailable::BSTEventSource_BGSOnSpeechChallengeAvailable_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_BGSOnSpeechChallengeAvailable_dtor

// @f4 0x14044b800
namespace ns_BSTEventSource_BGSRadiationDamageEvent_dtor {
struct BGSRadiationDamageEventSink;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BGSRadiationDamageEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<BGSRadiationDamageEvent>
struct BSTEventSource_BGSRadiationDamageEvent {
    BSSpinLock mLock;
    BGSRadiationDamageEventSinkPtrArray pSinksA;
    BGSRadiationDamageEventSinkPtrArray pPendingRegistersA;
    BGSRadiationDamageEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_BGSRadiationDamageEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_BGSRadiationDamageEvent::BSTEventSource_BGSRadiationDamageEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_BGSRadiationDamageEvent_dtor

// @f4 0x14044b8a0
namespace ns_BSTEventSource_HolotapeChatterEvent_dtor {
struct HolotapeChatterEventSink;  // BSTEventSink<HolotapeChatterEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct HolotapeChatterEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<HolotapeChatterEvent>
struct BSTEventSource_HolotapeChatterEvent {
    BSSpinLock mLock;
    HolotapeChatterEventSinkPtrArray pSinksA;
    HolotapeChatterEventSinkPtrArray pPendingRegistersA;
    HolotapeChatterEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_HolotapeChatterEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_HolotapeChatterEvent::BSTEventSource_HolotapeChatterEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_HolotapeChatterEvent_dtor

// @f4 0x14044b940
namespace ns_BSTEventSource_HolotapePlayEvent_dtor {
struct HolotapePlayEventSink;  // BSTEventSink<HolotapePlayEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct HolotapePlayEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<HolotapePlayEvent>
struct BSTEventSource_HolotapePlayEvent {
    BSSpinLock mLock;
    HolotapePlayEventSinkPtrArray pSinksA;
    HolotapePlayEventSinkPtrArray pPendingRegistersA;
    HolotapePlayEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_HolotapePlayEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_HolotapePlayEvent::BSTEventSource_HolotapePlayEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_HolotapePlayEvent_dtor

// @f4 0x14044b9e0
namespace ns_BSTEventSource_TESActivateEvent_dtor {
struct TESActivateEventSink;  // BSTEventSink<TESActivateEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct TESActivateEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESActivateEvent>
struct BSTEventSource_TESActivateEvent {
    BSSpinLock mLock;
    TESActivateEventSinkPtrArray pSinksA;
    TESActivateEventSinkPtrArray pPendingRegistersA;
    TESActivateEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESActivateEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESActivateEvent::BSTEventSource_TESActivateEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESActivateEvent_dtor

// @f4 0x14044ba80
namespace ns_BSTEventSource_TESActiveEffectApplyRemoveEvent_dtor {
struct TESActiveEffectApplyRemoveEventSink;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct TESActiveEffectApplyRemoveEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESActiveEffectApplyRemoveEvent>
struct BSTEventSource_TESActiveEffectApplyRemoveEvent {
    BSSpinLock mLock;
    TESActiveEffectApplyRemoveEventSinkPtrArray pSinksA;
    TESActiveEffectApplyRemoveEventSinkPtrArray pPendingRegistersA;
    TESActiveEffectApplyRemoveEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESActiveEffectApplyRemoveEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESActiveEffectApplyRemoveEvent::BSTEventSource_TESActiveEffectApplyRemoveEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESActiveEffectApplyRemoveEvent_dtor

// @f4 0x14044bb20
namespace ns_BSTEventSource_TESActorLocationChangeEvent_dtor {
struct TESActorLocationChangeEventSink;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct TESActorLocationChangeEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESActorLocationChangeEvent>
struct BSTEventSource_TESActorLocationChangeEvent {
    BSSpinLock mLock;
    TESActorLocationChangeEventSinkPtrArray pSinksA;
    TESActorLocationChangeEventSinkPtrArray pPendingRegistersA;
    TESActorLocationChangeEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESActorLocationChangeEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESActorLocationChangeEvent::BSTEventSource_TESActorLocationChangeEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESActorLocationChangeEvent_dtor

// @f4 0x14044bbc0
namespace ns_BSTEventSource_TESBookReadEvent_dtor {
struct TESBookReadEventSink;  // BSTEventSink<TESBookReadEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct TESBookReadEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESBookReadEvent>
struct BSTEventSource_TESBookReadEvent {
    BSSpinLock mLock;
    TESBookReadEventSinkPtrArray pSinksA;
    TESBookReadEventSinkPtrArray pPendingRegistersA;
    TESBookReadEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESBookReadEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESBookReadEvent::BSTEventSource_TESBookReadEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESBookReadEvent_dtor

// @f4 0x14044bc60
namespace ns_BSTEventSource_TESCellAttachDetachEvent_dtor {
struct TESCellAttachDetachEventSink;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct TESCellAttachDetachEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESCellAttachDetachEvent>
struct BSTEventSource_TESCellAttachDetachEvent {
    BSSpinLock mLock;
    TESCellAttachDetachEventSinkPtrArray pSinksA;
    TESCellAttachDetachEventSinkPtrArray pPendingRegistersA;
    TESCellAttachDetachEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESCellAttachDetachEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESCellAttachDetachEvent::BSTEventSource_TESCellAttachDetachEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESCellAttachDetachEvent_dtor

// @f4 0x14044bd00
namespace ns_BSTEventSource_TESCellFullyLoadedEvent_dtor {
struct TESCellFullyLoadedEventSink;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct TESCellFullyLoadedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESCellFullyLoadedEvent>
struct BSTEventSource_TESCellFullyLoadedEvent {
    BSSpinLock mLock;
    TESCellFullyLoadedEventSinkPtrArray pSinksA;
    TESCellFullyLoadedEventSinkPtrArray pPendingRegistersA;
    TESCellFullyLoadedEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESCellFullyLoadedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESCellFullyLoadedEvent::BSTEventSource_TESCellFullyLoadedEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESCellFullyLoadedEvent_dtor

// @f4 0x14044bda0
namespace ns_BSTEventSource_TESCellReadyToApplyDecalsEvent_dtor {
struct TESCellReadyToApplyDecalsEventSink;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct TESCellReadyToApplyDecalsEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESCellReadyToApplyDecalsEvent>
struct BSTEventSource_TESCellReadyToApplyDecalsEvent {
    BSSpinLock mLock;
    TESCellReadyToApplyDecalsEventSinkPtrArray pSinksA;
    TESCellReadyToApplyDecalsEventSinkPtrArray pPendingRegistersA;
    TESCellReadyToApplyDecalsEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESCellReadyToApplyDecalsEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESCellReadyToApplyDecalsEvent::BSTEventSource_TESCellReadyToApplyDecalsEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESCellReadyToApplyDecalsEvent_dtor

// @f4 0x14044be40
namespace ns_BSTEventSource_TESCombatEvent_dtor {
struct TESCombatEventSink;  // BSTEventSink<TESCombatEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct TESCombatEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESCombatEvent>
struct BSTEventSource_TESCombatEvent {
    BSSpinLock mLock;
    TESCombatEventSinkPtrArray pSinksA;
    TESCombatEventSinkPtrArray pPendingRegistersA;
    TESCombatEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESCombatEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESCombatEvent::BSTEventSource_TESCombatEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESCombatEvent_dtor

// @f4 0x14044bee0
namespace ns_BSTEventSource_TESCommandModeCompleteCommandEvent_dtor {
struct TESCommandModeCompleteCommandEventSink;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct TESCommandModeCompleteCommandEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESCommandModeCompleteCommandEvent>
struct BSTEventSource_TESCommandModeCompleteCommandEvent {
    BSSpinLock mLock;
    TESCommandModeCompleteCommandEventSinkPtrArray pSinksA;
    TESCommandModeCompleteCommandEventSinkPtrArray pPendingRegistersA;
    TESCommandModeCompleteCommandEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESCommandModeCompleteCommandEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESCommandModeCompleteCommandEvent::BSTEventSource_TESCommandModeCompleteCommandEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESCommandModeCompleteCommandEvent_dtor

// @f4 0x14044bf80
namespace ns_BSTEventSource_TESCommandModeEnterEvent_dtor {
struct TESCommandModeEnterEventSink;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct TESCommandModeEnterEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESCommandModeEnterEvent>
struct BSTEventSource_TESCommandModeEnterEvent {
    BSSpinLock mLock;
    TESCommandModeEnterEventSinkPtrArray pSinksA;
    TESCommandModeEnterEventSinkPtrArray pPendingRegistersA;
    TESCommandModeEnterEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESCommandModeEnterEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESCommandModeEnterEvent::BSTEventSource_TESCommandModeEnterEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESCommandModeEnterEvent_dtor

// @f4 0x14044c020
namespace ns_BSTEventSource_TESCommandModeExitEvent_dtor {
struct TESCommandModeExitEventSink;  // BSTEventSink<TESCommandModeExitEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct TESCommandModeExitEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESCommandModeExitEvent>
struct BSTEventSource_TESCommandModeExitEvent {
    BSSpinLock mLock;
    TESCommandModeExitEventSinkPtrArray pSinksA;
    TESCommandModeExitEventSinkPtrArray pPendingRegistersA;
    TESCommandModeExitEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESCommandModeExitEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESCommandModeExitEvent::BSTEventSource_TESCommandModeExitEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESCommandModeExitEvent_dtor

// @f4 0x14044c0c0
namespace ns_BSTEventSource_TESCommandModeGiveCommandEvent_dtor {
struct TESCommandModeGiveCommandEventSink;  // BSTEventSink<TESCommandModeGiveCommandEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct TESCommandModeGiveCommandEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESCommandModeGiveCommandEvent>
struct BSTEventSource_TESCommandModeGiveCommandEvent {
    BSSpinLock mLock;
    TESCommandModeGiveCommandEventSinkPtrArray pSinksA;
    TESCommandModeGiveCommandEventSinkPtrArray pPendingRegistersA;
    TESCommandModeGiveCommandEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESCommandModeGiveCommandEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESCommandModeGiveCommandEvent::BSTEventSource_TESCommandModeGiveCommandEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESCommandModeGiveCommandEvent_dtor

// @f4 0x14044c160
namespace ns_BSTEventSource_TESConsciousnessEvent_dtor {
struct TESConsciousnessEventSink;  // BSTEventSink<TESConsciousnessEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct TESConsciousnessEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESConsciousnessEvent>
struct BSTEventSource_TESConsciousnessEvent {
    BSSpinLock mLock;
    TESConsciousnessEventSinkPtrArray pSinksA;
    TESConsciousnessEventSinkPtrArray pPendingRegistersA;
    TESConsciousnessEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESConsciousnessEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESConsciousnessEvent::BSTEventSource_TESConsciousnessEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESConsciousnessEvent_dtor

// @f4 0x14044c200
namespace ns_BSTEventSource_TESContainerChangedEvent_dtor {
struct TESContainerChangedEventSink;  // BSTEventSink<TESContainerChangedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>
struct TESContainerChangedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESContainerChangedEvent>
struct BSTEventSource_TESContainerChangedEvent {
    BSSpinLock mLock;
    TESContainerChangedEventSinkPtrArray pSinksA;
    TESContainerChangedEventSinkPtrArray pPendingRegistersA;
    TESContainerChangedEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESContainerChangedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESContainerChangedEvent::BSTEventSource_TESContainerChangedEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESContainerChangedEvent_dtor

// @f4 0x14044c2a0
namespace ns_BSTEventSource_TESDeathEvent_dtor {
struct TESDeathEventSink;  // BSTEventSink<TESDeathEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct TESDeathEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESDeathEvent>
struct BSTEventSource_TESDeathEvent {
    BSSpinLock mLock;
    TESDeathEventSinkPtrArray pSinksA;
    TESDeathEventSinkPtrArray pPendingRegistersA;
    TESDeathEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESDeathEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESDeathEvent::BSTEventSource_TESDeathEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESDeathEvent_dtor

// @f4 0x14044c340
namespace ns_BSTEventSource_TESDeferredKillEvent_dtor {
struct TESDeferredKillEventSink;  // BSTEventSink<TESDeferredKillEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct TESDeferredKillEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESDeferredKillEvent>
struct BSTEventSource_TESDeferredKillEvent {
    BSSpinLock mLock;
    TESDeferredKillEventSinkPtrArray pSinksA;
    TESDeferredKillEventSinkPtrArray pPendingRegistersA;
    TESDeferredKillEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESDeferredKillEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESDeferredKillEvent::BSTEventSource_TESDeferredKillEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESDeferredKillEvent_dtor

// @f4 0x14044c3e0
namespace ns_BSTEventSource_TESDestructionStageChangedEvent_dtor {
struct TESDestructionStageChangedEventSink;  // BSTEventSink<TESDestructionStageChangedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct TESDestructionStageChangedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESDestructionStageChangedEvent>
struct BSTEventSource_TESDestructionStageChangedEvent {
    BSSpinLock mLock;
    TESDestructionStageChangedEventSinkPtrArray pSinksA;
    TESDestructionStageChangedEventSinkPtrArray pPendingRegistersA;
    TESDestructionStageChangedEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESDestructionStageChangedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESDestructionStageChangedEvent::BSTEventSource_TESDestructionStageChangedEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESDestructionStageChangedEvent_dtor

// @f4 0x14044c480
namespace ns_BSTEventSource_TESEnterBleedoutEvent_dtor {
struct TESEnterBleedoutEventSink;  // BSTEventSink<TESEnterBleedoutEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct TESEnterBleedoutEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESEnterBleedoutEvent>
struct BSTEventSource_TESEnterBleedoutEvent {
    BSSpinLock mLock;
    TESEnterBleedoutEventSinkPtrArray pSinksA;
    TESEnterBleedoutEventSinkPtrArray pPendingRegistersA;
    TESEnterBleedoutEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESEnterBleedoutEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESEnterBleedoutEvent::BSTEventSource_TESEnterBleedoutEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESEnterBleedoutEvent_dtor

// @f4 0x14044c520
namespace ns_BSTEventSource_TESEnterSneakingEvent_dtor {
struct TESEnterSneakingEventSink;  // BSTEventSink<TESEnterSneakingEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct TESEnterSneakingEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESEnterSneakingEvent>
struct BSTEventSource_TESEnterSneakingEvent {
    BSSpinLock mLock;
    TESEnterSneakingEventSinkPtrArray pSinksA;
    TESEnterSneakingEventSinkPtrArray pPendingRegistersA;
    TESEnterSneakingEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESEnterSneakingEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESEnterSneakingEvent::BSTEventSource_TESEnterSneakingEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESEnterSneakingEvent_dtor

// @f4 0x14044c5c0
namespace ns_BSTEventSource_TESEquipEvent_dtor {
struct TESEquipEventSink;  // BSTEventSink<TESEquipEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct TESEquipEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESEquipEvent>
struct BSTEventSource_TESEquipEvent {
    BSSpinLock mLock;
    TESEquipEventSinkPtrArray pSinksA;
    TESEquipEventSinkPtrArray pPendingRegistersA;
    TESEquipEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESEquipEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESEquipEvent::BSTEventSource_TESEquipEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESEquipEvent_dtor

// @f4 0x14044c660
namespace ns_BSTEventSource_TESEscortWaitStartEvent_dtor {
struct TESEscortWaitStartEventSink;  // BSTEventSink<TESEscortWaitStartEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct TESEscortWaitStartEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESEscortWaitStartEvent>
struct BSTEventSource_TESEscortWaitStartEvent {
    BSSpinLock mLock;
    TESEscortWaitStartEventSinkPtrArray pSinksA;
    TESEscortWaitStartEventSinkPtrArray pPendingRegistersA;
    TESEscortWaitStartEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESEscortWaitStartEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESEscortWaitStartEvent::BSTEventSource_TESEscortWaitStartEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESEscortWaitStartEvent_dtor

// @f4 0x14044c700
namespace ns_BSTEventSource_TESEscortWaitStopEvent_dtor {
struct TESEscortWaitStopEventSink;  // BSTEventSink<TESEscortWaitStopEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct TESEscortWaitStopEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESEscortWaitStopEvent>
struct BSTEventSource_TESEscortWaitStopEvent {
    BSSpinLock mLock;
    TESEscortWaitStopEventSinkPtrArray pSinksA;
    TESEscortWaitStopEventSinkPtrArray pPendingRegistersA;
    TESEscortWaitStopEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESEscortWaitStopEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESEscortWaitStopEvent::BSTEventSource_TESEscortWaitStopEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESEscortWaitStopEvent_dtor

// @f4 0x14044c7a0
namespace ns_BSTEventSource_TESExitFurnitureEvent_dtor {
struct TESExitFurnitureEventSink;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct TESExitFurnitureEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESExitFurnitureEvent>
struct BSTEventSource_TESExitFurnitureEvent {
    BSSpinLock mLock;
    TESExitFurnitureEventSinkPtrArray pSinksA;
    TESExitFurnitureEventSinkPtrArray pPendingRegistersA;
    TESExitFurnitureEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESExitFurnitureEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESExitFurnitureEvent::BSTEventSource_TESExitFurnitureEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESExitFurnitureEvent_dtor

// @f4 0x14044c840
namespace ns_BSTEventSource_TESFormDeleteEvent_dtor {
struct TESFormDeleteEventSink;  // BSTEventSink<TESFormDeleteEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct TESFormDeleteEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESFormDeleteEvent>
struct BSTEventSource_TESFormDeleteEvent {
    BSSpinLock mLock;
    TESFormDeleteEventSinkPtrArray pSinksA;
    TESFormDeleteEventSinkPtrArray pPendingRegistersA;
    TESFormDeleteEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESFormDeleteEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESFormDeleteEvent::BSTEventSource_TESFormDeleteEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESFormDeleteEvent_dtor

// @f4 0x14044c8e0
namespace ns_BSTEventSource_TESFormIDRemapEvent_dtor {
struct TESFormIDRemapEventSink;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct TESFormIDRemapEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESFormIDRemapEvent>
struct BSTEventSource_TESFormIDRemapEvent {
    BSSpinLock mLock;
    TESFormIDRemapEventSinkPtrArray pSinksA;
    TESFormIDRemapEventSinkPtrArray pPendingRegistersA;
    TESFormIDRemapEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESFormIDRemapEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESFormIDRemapEvent::BSTEventSource_TESFormIDRemapEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESFormIDRemapEvent_dtor

// @f4 0x14044c980
namespace ns_BSTEventSource_TESFurnitureEvent_dtor {
struct TESFurnitureEventSink;  // BSTEventSink<TESFurnitureEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct TESFurnitureEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESFurnitureEvent>
struct BSTEventSource_TESFurnitureEvent {
    BSSpinLock mLock;
    TESFurnitureEventSinkPtrArray pSinksA;
    TESFurnitureEventSinkPtrArray pPendingRegistersA;
    TESFurnitureEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESFurnitureEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESFurnitureEvent::BSTEventSource_TESFurnitureEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESFurnitureEvent_dtor

// @f4 0x14044ca20
namespace ns_BSTEventSource_TESGrabReleaseEvent_dtor {
struct TESGrabReleaseEventSink;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct TESGrabReleaseEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESGrabReleaseEvent>
struct BSTEventSource_TESGrabReleaseEvent {
    BSSpinLock mLock;
    TESGrabReleaseEventSinkPtrArray pSinksA;
    TESGrabReleaseEventSinkPtrArray pPendingRegistersA;
    TESGrabReleaseEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESGrabReleaseEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESGrabReleaseEvent::BSTEventSource_TESGrabReleaseEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESGrabReleaseEvent_dtor

// @f4 0x14044cac0
namespace ns_BSTEventSource_TESInitScriptEvent_dtor {
struct TESInitScriptEventSink;  // BSTEventSink<TESInitScriptEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct TESInitScriptEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESInitScriptEvent>
struct BSTEventSource_TESInitScriptEvent {
    BSSpinLock mLock;
    TESInitScriptEventSinkPtrArray pSinksA;
    TESInitScriptEventSinkPtrArray pPendingRegistersA;
    TESInitScriptEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESInitScriptEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESInitScriptEvent::BSTEventSource_TESInitScriptEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESInitScriptEvent_dtor

// @f4 0x14044cb60
namespace ns_BSTEventSource_TESLimbCrippleEvent_dtor {
struct TESLimbCrippleEventSink;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct TESLimbCrippleEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESLimbCrippleEvent>
struct BSTEventSource_TESLimbCrippleEvent {
    BSSpinLock mLock;
    TESLimbCrippleEventSinkPtrArray pSinksA;
    TESLimbCrippleEventSinkPtrArray pPendingRegistersA;
    TESLimbCrippleEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESLimbCrippleEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESLimbCrippleEvent::BSTEventSource_TESLimbCrippleEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESLimbCrippleEvent_dtor

// @f4 0x14044cc00
namespace ns_BSTEventSource_TESLoadGameEvent_dtor {
struct TESLoadGameEventSink;  // BSTEventSink<TESLoadGameEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct TESLoadGameEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESLoadGameEvent>
struct BSTEventSource_TESLoadGameEvent {
    BSSpinLock mLock;
    TESLoadGameEventSinkPtrArray pSinksA;
    TESLoadGameEventSinkPtrArray pPendingRegistersA;
    TESLoadGameEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESLoadGameEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESLoadGameEvent::BSTEventSource_TESLoadGameEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESLoadGameEvent_dtor

// @f4 0x14044cca0
namespace ns_BSTEventSource_TESLocationClearedEvent_dtor {
struct TESLocationClearedEventSink;  // BSTEventSink<TESLocationClearedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct TESLocationClearedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESLocationClearedEvent>
struct BSTEventSource_TESLocationClearedEvent {
    BSSpinLock mLock;
    TESLocationClearedEventSinkPtrArray pSinksA;
    TESLocationClearedEventSinkPtrArray pPendingRegistersA;
    TESLocationClearedEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESLocationClearedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESLocationClearedEvent::BSTEventSource_TESLocationClearedEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESLocationClearedEvent_dtor

// @f4 0x14044cd40
namespace ns_BSTEventSource_TESLockChangedEvent_dtor {
struct TESLockChangedEventSink;  // BSTEventSink<TESLockChangedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct TESLockChangedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESLockChangedEvent>
struct BSTEventSource_TESLockChangedEvent {
    BSSpinLock mLock;
    TESLockChangedEventSinkPtrArray pSinksA;
    TESLockChangedEventSinkPtrArray pPendingRegistersA;
    TESLockChangedEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESLockChangedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESLockChangedEvent::BSTEventSource_TESLockChangedEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESLockChangedEvent_dtor

// @f4 0x14044cde0
namespace ns_BSTEventSource_TESMagicEffectApplyEvent_dtor {
struct TESMagicEffectApplyEventSink;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct TESMagicEffectApplyEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESMagicEffectApplyEvent>
struct BSTEventSource_TESMagicEffectApplyEvent {
    BSSpinLock mLock;
    TESMagicEffectApplyEventSinkPtrArray pSinksA;
    TESMagicEffectApplyEventSinkPtrArray pPendingRegistersA;
    TESMagicEffectApplyEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESMagicEffectApplyEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESMagicEffectApplyEvent::BSTEventSource_TESMagicEffectApplyEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESMagicEffectApplyEvent_dtor

// @f4 0x14044ce80
namespace ns_BSTEventSource_TESMagicWardHitEvent_dtor {
struct TESMagicWardHitEventSink;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct TESMagicWardHitEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESMagicWardHitEvent>
struct BSTEventSource_TESMagicWardHitEvent {
    BSSpinLock mLock;
    TESMagicWardHitEventSinkPtrArray pSinksA;
    TESMagicWardHitEventSinkPtrArray pPendingRegistersA;
    TESMagicWardHitEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESMagicWardHitEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESMagicWardHitEvent::BSTEventSource_TESMagicWardHitEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESMagicWardHitEvent_dtor

// @f4 0x14044cf20
namespace ns_BSTEventSource_TESObjectLoadedEvent_dtor {
struct TESObjectLoadedEventSink;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct TESObjectLoadedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESObjectLoadedEvent>
struct BSTEventSource_TESObjectLoadedEvent {
    BSSpinLock mLock;
    TESObjectLoadedEventSinkPtrArray pSinksA;
    TESObjectLoadedEventSinkPtrArray pPendingRegistersA;
    TESObjectLoadedEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESObjectLoadedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESObjectLoadedEvent::BSTEventSource_TESObjectLoadedEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESObjectLoadedEvent_dtor

// @f4 0x14044cfc0
namespace ns_BSTEventSource_TESObjectREFRTranslationEvent_dtor {
struct TESObjectREFRTranslationEventSink;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct TESObjectREFRTranslationEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESObjectREFRTranslationEvent>
struct BSTEventSource_TESObjectREFRTranslationEvent {
    BSSpinLock mLock;
    TESObjectREFRTranslationEventSinkPtrArray pSinksA;
    TESObjectREFRTranslationEventSinkPtrArray pPendingRegistersA;
    TESObjectREFRTranslationEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESObjectREFRTranslationEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESObjectREFRTranslationEvent::BSTEventSource_TESObjectREFRTranslationEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESObjectREFRTranslationEvent_dtor

// @f4 0x14044d060
namespace ns_BSTEventSource_TESOnPCDialogueTargetEvent_dtor {
struct TESOnPCDialogueTargetEventSink;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct TESOnPCDialogueTargetEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESOnPCDialogueTargetEvent>
struct BSTEventSource_TESOnPCDialogueTargetEvent {
    BSSpinLock mLock;
    TESOnPCDialogueTargetEventSinkPtrArray pSinksA;
    TESOnPCDialogueTargetEventSinkPtrArray pPendingRegistersA;
    TESOnPCDialogueTargetEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESOnPCDialogueTargetEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESOnPCDialogueTargetEvent::BSTEventSource_TESOnPCDialogueTargetEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESOnPCDialogueTargetEvent_dtor

// @f4 0x14044d100
namespace ns_BSTEventSource_TESOpenCloseEvent_dtor {
struct TESOpenCloseEventSink;  // BSTEventSink<TESOpenCloseEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct TESOpenCloseEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESOpenCloseEvent>
struct BSTEventSource_TESOpenCloseEvent {
    BSSpinLock mLock;
    TESOpenCloseEventSinkPtrArray pSinksA;
    TESOpenCloseEventSinkPtrArray pPendingRegistersA;
    TESOpenCloseEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESOpenCloseEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESOpenCloseEvent::BSTEventSource_TESOpenCloseEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESOpenCloseEvent_dtor

// @f4 0x14044d1a0
namespace ns_BSTEventSource_TESPackageEvent_dtor {
struct TESPackageEventSink;  // BSTEventSink<TESPackageEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct TESPackageEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESPackageEvent>
struct BSTEventSource_TESPackageEvent {
    BSSpinLock mLock;
    TESPackageEventSinkPtrArray pSinksA;
    TESPackageEventSinkPtrArray pPendingRegistersA;
    TESPackageEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESPackageEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESPackageEvent::BSTEventSource_TESPackageEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESPackageEvent_dtor

// @f4 0x14044d240
namespace ns_BSTEventSource_TESPerkEntryRunEvent_dtor {
struct TESPerkEntryRunEventSink;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct TESPerkEntryRunEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESPerkEntryRunEvent>
struct BSTEventSource_TESPerkEntryRunEvent {
    BSSpinLock mLock;
    TESPerkEntryRunEventSinkPtrArray pSinksA;
    TESPerkEntryRunEventSinkPtrArray pPendingRegistersA;
    TESPerkEntryRunEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESPerkEntryRunEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESPerkEntryRunEvent::BSTEventSource_TESPerkEntryRunEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESPerkEntryRunEvent_dtor

// @f4 0x14044d2e0
namespace ns_BSTEventSource_TESPickNewIdleEvent_dtor {
struct TESPickNewIdleEventSink;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct TESPickNewIdleEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESPickNewIdleEvent>
struct BSTEventSource_TESPickNewIdleEvent {
    BSSpinLock mLock;
    TESPickNewIdleEventSinkPtrArray pSinksA;
    TESPickNewIdleEventSinkPtrArray pPendingRegistersA;
    TESPickNewIdleEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESPickNewIdleEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESPickNewIdleEvent::BSTEventSource_TESPickNewIdleEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESPickNewIdleEvent_dtor

// @f4 0x14044d380
namespace ns_BSTEventSource_TESPickpocketFailedEvent_dtor {
struct TESPickpocketFailedEventSink;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct TESPickpocketFailedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESPickpocketFailedEvent>
struct BSTEventSource_TESPickpocketFailedEvent {
    BSSpinLock mLock;
    TESPickpocketFailedEventSinkPtrArray pSinksA;
    TESPickpocketFailedEventSinkPtrArray pPendingRegistersA;
    TESPickpocketFailedEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESPickpocketFailedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESPickpocketFailedEvent::BSTEventSource_TESPickpocketFailedEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESPickpocketFailedEvent_dtor

// @f4 0x14044d420
namespace ns_BSTEventSource_TESQuestInitEvent_dtor {
struct TESQuestInitEventSink;  // BSTEventSink<TESQuestInitEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct TESQuestInitEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESQuestInitEvent>
struct BSTEventSource_TESQuestInitEvent {
    BSSpinLock mLock;
    TESQuestInitEventSinkPtrArray pSinksA;
    TESQuestInitEventSinkPtrArray pPendingRegistersA;
    TESQuestInitEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESQuestInitEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESQuestInitEvent::BSTEventSource_TESQuestInitEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESQuestInitEvent_dtor

// @f4 0x14044d4c0
namespace ns_BSTEventSource_TESQuestStageEvent_dtor {
struct TESQuestStageEventSink;  // BSTEventSink<TESQuestStageEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct TESQuestStageEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESQuestStageEvent>
struct BSTEventSource_TESQuestStageEvent {
    BSSpinLock mLock;
    TESQuestStageEventSinkPtrArray pSinksA;
    TESQuestStageEventSinkPtrArray pPendingRegistersA;
    TESQuestStageEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESQuestStageEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESQuestStageEvent::BSTEventSource_TESQuestStageEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESQuestStageEvent_dtor

// @f4 0x14044d560
namespace ns_BSTEventSource_TESQuestStageItemDoneEvent_dtor {
struct TESQuestStageItemDoneEventSink;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct TESQuestStageItemDoneEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESQuestStageItemDoneEvent>
struct BSTEventSource_TESQuestStageItemDoneEvent {
    BSSpinLock mLock;
    TESQuestStageItemDoneEventSinkPtrArray pSinksA;
    TESQuestStageItemDoneEventSinkPtrArray pPendingRegistersA;
    TESQuestStageItemDoneEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESQuestStageItemDoneEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESQuestStageItemDoneEvent::BSTEventSource_TESQuestStageItemDoneEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESQuestStageItemDoneEvent_dtor

// @f4 0x14044d600
namespace ns_BSTEventSource_TESQuestStartStopEvent_dtor {
struct TESQuestStartStopEventSink;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct TESQuestStartStopEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESQuestStartStopEvent>
struct BSTEventSource_TESQuestStartStopEvent {
    BSSpinLock mLock;
    TESQuestStartStopEventSinkPtrArray pSinksA;
    TESQuestStartStopEventSinkPtrArray pPendingRegistersA;
    TESQuestStartStopEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESQuestStartStopEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESQuestStartStopEvent::BSTEventSource_TESQuestStartStopEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESQuestStartStopEvent_dtor

// @f4 0x14044d6a0
namespace ns_BSTEventSource_TESResetEvent_dtor {
struct TESResetEventSink;  // BSTEventSink<TESResetEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct TESResetEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESResetEvent>
struct BSTEventSource_TESResetEvent {
    BSSpinLock mLock;
    TESResetEventSinkPtrArray pSinksA;
    TESResetEventSinkPtrArray pPendingRegistersA;
    TESResetEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESResetEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESResetEvent::BSTEventSource_TESResetEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESResetEvent_dtor

// @f4 0x14044d740
namespace ns_BSTEventSource_TESResolveNPCTemplatesEvent_dtor {
struct TESResolveNPCTemplatesEventSink;  // BSTEventSink<TESResolveNPCTemplatesEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>
struct TESResolveNPCTemplatesEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESResolveNPCTemplatesEvent>
struct BSTEventSource_TESResolveNPCTemplatesEvent {
    BSSpinLock mLock;
    TESResolveNPCTemplatesEventSinkPtrArray pSinksA;
    TESResolveNPCTemplatesEventSinkPtrArray pPendingRegistersA;
    TESResolveNPCTemplatesEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESResolveNPCTemplatesEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESResolveNPCTemplatesEvent::BSTEventSource_TESResolveNPCTemplatesEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESResolveNPCTemplatesEvent_dtor

// @f4 0x14044d7e0
namespace ns_BSTEventSource_TESSceneActionEvent_dtor {
struct TESSceneActionEventSink;  // BSTEventSink<TESSceneActionEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct TESSceneActionEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESSceneActionEvent>
struct BSTEventSource_TESSceneActionEvent {
    BSSpinLock mLock;
    TESSceneActionEventSinkPtrArray pSinksA;
    TESSceneActionEventSinkPtrArray pPendingRegistersA;
    TESSceneActionEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESSceneActionEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESSceneActionEvent::BSTEventSource_TESSceneActionEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESSceneActionEvent_dtor

// @f4 0x14044d880
namespace ns_BSTEventSource_TESSceneEvent_dtor {
struct TESSceneEventSink;  // BSTEventSink<TESSceneEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct TESSceneEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESSceneEvent>
struct BSTEventSource_TESSceneEvent {
    BSSpinLock mLock;
    TESSceneEventSinkPtrArray pSinksA;
    TESSceneEventSinkPtrArray pPendingRegistersA;
    TESSceneEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESSceneEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESSceneEvent::BSTEventSource_TESSceneEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESSceneEvent_dtor

// @f4 0x14044d920
namespace ns_BSTEventSource_TESScenePhaseEvent_dtor {
struct TESScenePhaseEventSink;  // BSTEventSink<TESScenePhaseEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct TESScenePhaseEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESScenePhaseEvent>
struct BSTEventSource_TESScenePhaseEvent {
    BSSpinLock mLock;
    TESScenePhaseEventSinkPtrArray pSinksA;
    TESScenePhaseEventSinkPtrArray pPendingRegistersA;
    TESScenePhaseEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESScenePhaseEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESScenePhaseEvent::BSTEventSource_TESScenePhaseEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESScenePhaseEvent_dtor

// @f4 0x14044d9c0
namespace ns_BSTEventSource_TESSellEvent_dtor {
struct TESSellEventSink;  // BSTEventSink<TESSellEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct TESSellEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESSellEvent>
struct BSTEventSource_TESSellEvent {
    BSSpinLock mLock;
    TESSellEventSinkPtrArray pSinksA;
    TESSellEventSinkPtrArray pPendingRegistersA;
    TESSellEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESSellEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESSellEvent::BSTEventSource_TESSellEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESSellEvent_dtor

// @f4 0x14044da60
namespace ns_BSTEventSource_TESSleepStartEvent_dtor {
struct TESSleepStartEventSink;  // BSTEventSink<TESSleepStartEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct TESSleepStartEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESSleepStartEvent>
struct BSTEventSource_TESSleepStartEvent {
    BSSpinLock mLock;
    TESSleepStartEventSinkPtrArray pSinksA;
    TESSleepStartEventSinkPtrArray pPendingRegistersA;
    TESSleepStartEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESSleepStartEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESSleepStartEvent::BSTEventSource_TESSleepStartEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESSleepStartEvent_dtor

// @f4 0x14044db00
namespace ns_BSTEventSource_TESSleepStopEvent_dtor {
struct TESSleepStopEventSink;  // BSTEventSink<TESSleepStopEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct TESSleepStopEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESSleepStopEvent>
struct BSTEventSource_TESSleepStopEvent {
    BSSpinLock mLock;
    TESSleepStopEventSinkPtrArray pSinksA;
    TESSleepStopEventSinkPtrArray pPendingRegistersA;
    TESSleepStopEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESSleepStopEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESSleepStopEvent::BSTEventSource_TESSleepStopEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESSleepStopEvent_dtor

// @f4 0x14044dba0
namespace ns_BSTEventSource_TESSpellCastEvent_dtor {
struct TESSpellCastEventSink;  // BSTEventSink<TESSpellCastEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct TESSpellCastEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESSpellCastEvent>
struct BSTEventSource_TESSpellCastEvent {
    BSSpinLock mLock;
    TESSpellCastEventSinkPtrArray pSinksA;
    TESSpellCastEventSinkPtrArray pPendingRegistersA;
    TESSpellCastEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESSpellCastEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESSpellCastEvent::BSTEventSource_TESSpellCastEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESSpellCastEvent_dtor

// @f4 0x14044dc40
namespace ns_BSTEventSource_TESSwitchRaceCompleteEvent_dtor {
struct TESSwitchRaceCompleteEventSink;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct TESSwitchRaceCompleteEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESSwitchRaceCompleteEvent>
struct BSTEventSource_TESSwitchRaceCompleteEvent {
    BSSpinLock mLock;
    TESSwitchRaceCompleteEventSinkPtrArray pSinksA;
    TESSwitchRaceCompleteEventSinkPtrArray pPendingRegistersA;
    TESSwitchRaceCompleteEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESSwitchRaceCompleteEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESSwitchRaceCompleteEvent::BSTEventSource_TESSwitchRaceCompleteEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESSwitchRaceCompleteEvent_dtor

// @f4 0x14044dce0
namespace ns_BSTEventSource_TESTopicInfoEvent_dtor {
struct TESTopicInfoEventSink;  // BSTEventSink<TESTopicInfoEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct TESTopicInfoEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESTopicInfoEvent>
struct BSTEventSource_TESTopicInfoEvent {
    BSSpinLock mLock;
    TESTopicInfoEventSinkPtrArray pSinksA;
    TESTopicInfoEventSinkPtrArray pPendingRegistersA;
    TESTopicInfoEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESTopicInfoEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESTopicInfoEvent::BSTEventSource_TESTopicInfoEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESTopicInfoEvent_dtor

// @f4 0x14044dd80
namespace ns_BSTEventSource_TESTrackedStatsEvent_dtor {
struct TESTrackedStatsEventSink;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct TESTrackedStatsEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESTrackedStatsEvent>
struct BSTEventSource_TESTrackedStatsEvent {
    BSSpinLock mLock;
    TESTrackedStatsEventSinkPtrArray pSinksA;
    TESTrackedStatsEventSinkPtrArray pPendingRegistersA;
    TESTrackedStatsEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESTrackedStatsEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESTrackedStatsEvent::BSTEventSource_TESTrackedStatsEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESTrackedStatsEvent_dtor

// @f4 0x14044de20
namespace ns_BSTEventSource_TESTrapHitEvent_dtor {
struct TESTrapHitEventSink;  // BSTEventSink<TESTrapHitEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct TESTrapHitEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESTrapHitEvent>
struct BSTEventSource_TESTrapHitEvent {
    BSSpinLock mLock;
    TESTrapHitEventSinkPtrArray pSinksA;
    TESTrapHitEventSinkPtrArray pPendingRegistersA;
    TESTrapHitEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESTrapHitEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESTrapHitEvent::BSTEventSource_TESTrapHitEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESTrapHitEvent_dtor

// @f4 0x14044dec0
namespace ns_BSTEventSource_TESTriggerEnterEvent_dtor {
struct TESTriggerEnterEventSink;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct TESTriggerEnterEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESTriggerEnterEvent>
struct BSTEventSource_TESTriggerEnterEvent {
    BSSpinLock mLock;
    TESTriggerEnterEventSinkPtrArray pSinksA;
    TESTriggerEnterEventSinkPtrArray pPendingRegistersA;
    TESTriggerEnterEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESTriggerEnterEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESTriggerEnterEvent::BSTEventSource_TESTriggerEnterEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESTriggerEnterEvent_dtor

// @f4 0x14044df60
namespace ns_BSTEventSource_TESTriggerEvent_dtor {
struct TESTriggerEventSink;  // BSTEventSink<TESTriggerEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct TESTriggerEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESTriggerEvent>
struct BSTEventSource_TESTriggerEvent {
    BSSpinLock mLock;
    TESTriggerEventSinkPtrArray pSinksA;
    TESTriggerEventSinkPtrArray pPendingRegistersA;
    TESTriggerEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESTriggerEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESTriggerEvent::BSTEventSource_TESTriggerEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESTriggerEvent_dtor

// @f4 0x14044e000
namespace ns_BSTEventSource_TESTriggerLeaveEvent_dtor {
struct TESTriggerLeaveEventSink;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct TESTriggerLeaveEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESTriggerLeaveEvent>
struct BSTEventSource_TESTriggerLeaveEvent {
    BSSpinLock mLock;
    TESTriggerLeaveEventSinkPtrArray pSinksA;
    TESTriggerLeaveEventSinkPtrArray pPendingRegistersA;
    TESTriggerLeaveEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESTriggerLeaveEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESTriggerLeaveEvent::BSTEventSource_TESTriggerLeaveEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESTriggerLeaveEvent_dtor

// @f4 0x14044e0a0
namespace ns_BSTEventSource_TESUniqueIDChangeEvent_dtor {
struct TESUniqueIDChangeEventSink;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct TESUniqueIDChangeEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESUniqueIDChangeEvent>
struct BSTEventSource_TESUniqueIDChangeEvent {
    BSSpinLock mLock;
    TESUniqueIDChangeEventSinkPtrArray pSinksA;
    TESUniqueIDChangeEventSinkPtrArray pPendingRegistersA;
    TESUniqueIDChangeEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESUniqueIDChangeEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESUniqueIDChangeEvent::BSTEventSource_TESUniqueIDChangeEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESUniqueIDChangeEvent_dtor

// @f4 0x14044e140
namespace ns_BSTEventSource_TESWaitStartEvent_dtor {
struct TESWaitStartEventSink;  // BSTEventSink<TESWaitStartEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct TESWaitStartEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESWaitStartEvent>
struct BSTEventSource_TESWaitStartEvent {
    BSSpinLock mLock;
    TESWaitStartEventSinkPtrArray pSinksA;
    TESWaitStartEventSinkPtrArray pPendingRegistersA;
    TESWaitStartEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESWaitStartEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESWaitStartEvent::BSTEventSource_TESWaitStartEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESWaitStartEvent_dtor

// @f4 0x14044e1e0
namespace ns_BSTEventSource_TESWaitStopEvent_dtor {
struct TESWaitStopEventSink;  // BSTEventSink<TESWaitStopEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct TESWaitStopEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESWaitStopEvent>
struct BSTEventSource_TESWaitStopEvent {
    BSSpinLock mLock;
    TESWaitStopEventSinkPtrArray pSinksA;
    TESWaitStopEventSinkPtrArray pPendingRegistersA;
    TESWaitStopEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESWaitStopEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESWaitStopEvent::BSTEventSource_TESWaitStopEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESWaitStopEvent_dtor

// @f4 0x14044e280
namespace ns_BSTEventSource_TerminalMenuItemRunEvent_dtor {
struct TerminalMenuItemRunEventSink;  // BSTEventSink<TerminalMenuItemRunEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct TerminalMenuItemRunEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TerminalMenuItemRunEvent>
struct BSTEventSource_TerminalMenuItemRunEvent {
    BSSpinLock mLock;
    TerminalMenuItemRunEventSinkPtrArray pSinksA;
    TerminalMenuItemRunEventSinkPtrArray pPendingRegistersA;
    TerminalMenuItemRunEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TerminalMenuItemRunEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TerminalMenuItemRunEvent::BSTEventSource_TerminalMenuItemRunEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TerminalMenuItemRunEvent_dtor

// @f4 0x14044e320
namespace ns_BSTEventSource_WorkshopNPCTransferEvent_dtor {
struct WorkshopNPCTransferEventSink;  // BSTEventSink<WorkshopNPCTransferEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct WorkshopNPCTransferEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<WorkshopNPCTransferEvent>
struct BSTEventSource_WorkshopNPCTransferEvent {
    BSSpinLock mLock;
    WorkshopNPCTransferEventSinkPtrArray pSinksA;
    WorkshopNPCTransferEventSinkPtrArray pPendingRegistersA;
    WorkshopNPCTransferEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_WorkshopNPCTransferEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_WorkshopNPCTransferEvent::BSTEventSource_WorkshopNPCTransferEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_WorkshopNPCTransferEvent_dtor

// @f4 0x14044e3c0
namespace ns_BSTEventSource_TESHitEvent_dtor {
struct TESHitEventSink;  // BSTEventSink<TESHitEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct TESHitEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESHitEvent>
struct BSTEventSource_TESHitEvent {
    BSSpinLock mLock;
    TESHitEventSinkPtrArray pSinksA;
    TESHitEventSinkPtrArray pPendingRegistersA;
    TESHitEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_TESHitEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_TESHitEvent::BSTEventSource_TESHitEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_TESHitEvent_dtor

// @f4 0x14044e600
namespace ns_HolotapeChatterEvent_dtor {
void BSFixedString_dtor(FixedString* string);

// Reference count embedded in a script object; the low ten bits count references.
class NiRefObject
{
public:
    virtual void Slot00();
    virtual void DeleteThis();

    long m_uiRefCount;  // 0x08
};

// Script object; its reference count part is at 0x20.
struct TESObjectREFR
{
    uint8_t pad00[0x20];
    NiRefObject refCount;  // 0x20
};

// Drops one reference; destroys the object when no references remain.
inline void ReleaseObject(TESObjectREFR* object)
{
    if (object)
    {
        NiRefObject* refCount = &object->refCount;
        if (((_InterlockedExchangeAdd(&refCount->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            refCount->DeleteThis();
    }
}

// A script binding: object, name and a second object.
struct HolotapeChatterEvent
{
    TESObjectREFR* spRef;       // 0x00
    FixedString strChatter;           // 0x08
    uint64_t unk10;
    TESObjectREFR* spTapeRef;  // 0x18

    void HolotapeChatterEvent_dtor();
};

// Destructor body: releases the bound object, the name and the object.
void HolotapeChatterEvent::HolotapeChatterEvent_dtor()
{
    ReleaseObject(spTapeRef);
    BSFixedString_dtor(&strChatter);
    ReleaseObject(spRef);
}
}   // namespace ns_HolotapeChatterEvent_dtor

// @f4 0x14044e670
namespace ns_HolotapePlayEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct HolotapePlayEvent {
    TESObjectREFR* spHolotapeOriginalRef;
    TESObjectREFR* spTerminal;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void HolotapePlayEvent_dtor(HolotapePlayEvent* p) {
    DecRef(p->spTerminal);
    DecRef(p->spHolotapeOriginalRef);
}
}   // namespace ns_HolotapePlayEvent_dtor

// @f4 0x14044e6d0
namespace ns_TESActivateEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESActivateEvent {
    TESObjectREFR* hObjectActivated;
    TESObjectREFR* hActionRef;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESActivateEvent_dtor(TESActivateEvent* p) {
    DecRef(p->hActionRef);
    DecRef(p->hObjectActivated);
}
}   // namespace ns_TESActivateEvent_dtor

// @f4 0x14044e730
namespace ns_TESActiveEffectApplyRemoveEvent_dtor {
class NiRefObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct TESObjectREFR
{
    char pad00[0x20];
    NiRefObject counted;  // 0x20
};

struct TESActiveEffectApplyRemoveEvent
{
    TESObjectREFR* hCaster;    // 0x00
    TESObjectREFR* hTarget;   // 0x08

    void TESActiveEffectApplyRemoveEvent_dtor();
};

void TESActiveEffectApplyRemoveEvent::TESActiveEffectApplyRemoveEvent_dtor()
{
    TESObjectREFR* s = hTarget;
    if (s)
    {
        NiRefObject* c = &s->counted;
        if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
            c->DeleteThis();
    }
    TESObjectREFR* f = hCaster;
    if (f)
    {
        NiRefObject* c = &f->counted;
        if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
            c->DeleteThis();
    }
}
}   // namespace ns_TESActiveEffectApplyRemoveEvent_dtor

// @f4 0x14044e820
namespace ns_TESCombatEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESCombatEvent {
    TESObjectREFR* hActor;
    TESObjectREFR* hTargetActor;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESCombatEvent_dtor(TESCombatEvent* p) {
    DecRef(p->hTargetActor);
    DecRef(p->hActor);
}
}   // namespace ns_TESCombatEvent_dtor

// @f4 0x14044e880
namespace ns_TESCommandModeCompleteCommandEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESCommandModeCompleteCommandEvent {
    TESObjectREFR* hSubject;
    TESObjectREFR* hTarget;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESCommandModeCompleteCommandEvent_dtor(TESCommandModeCompleteCommandEvent* p) {
    DecRef(p->hTarget);
    DecRef(p->hSubject);
}
}   // namespace ns_TESCommandModeCompleteCommandEvent_dtor

// @f4 0x14044e940
namespace ns_TESCommandModeGiveCommandEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESCommandModeGiveCommandEvent {
    TESObjectREFR* hSubject;
    TESObjectREFR* hTarget;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESCommandModeGiveCommandEvent_dtor(TESCommandModeGiveCommandEvent* p) {
    DecRef(p->hTarget);
    DecRef(p->hSubject);
}
}   // namespace ns_TESCommandModeGiveCommandEvent_dtor

// @f4 0x14044e9d0
namespace ns_TESDeathEvent_dtor {

struct TESObjectREFR
{
    char pad000[0x20];
    HandleRefObject handleRef;   // 0x20
};

struct TESDeathEvent
{
    TESObjectREFR* hActorDying;    // 0x00
    TESObjectREFR* hActorKiller;   // 0x08
};

void TESDeathEvent_dtor(TESDeathEvent* self)
{
    TESObjectREFR* b = self->hActorKiller;
    if (b)
    {
        HandleRefObject* ref = &b->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    TESObjectREFR* a = self->hActorDying;
    if (a)
    {
        HandleRefObject* ref = &a->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_TESDeathEvent_dtor

// @f4 0x14044ea30
namespace ns_TESDeferredKillEvent_dtor {
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        const uint32_t remaining = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
        if (!(remaining & 0x3ff))
        {
            DeleteThis();
        }
    }
};

struct TESObjectREFR
{
    std::aligned_storage<0x20, 8>::type objectState;
    NiRefObject handle;
};

struct NiPointer_TESObjectREFR
{
    TESObjectREFR* m_pObject;

    void Release()
    {
        if (m_pObject)
        {
            m_pObject->handle.Release();
        }
    }
};

struct TESDeferredKillEvent
{
    NiPointer_TESObjectREFR hActorDying;
    NiPointer_TESObjectREFR hActorKiller;
};

void TESDeferredKillEvent_dtor(TESDeferredKillEvent* references)
{
    references->hActorKiller.Release();
    references->hActorDying.Release();
}
}   // namespace ns_TESDeferredKillEvent_dtor

// @f4 0x14044ebb0
namespace ns_TESExitFurnitureEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESExitFurnitureEvent {
    TESObjectREFR* spFurnitureExited;
    TESObjectREFR* spActionRef;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESExitFurnitureEvent_dtor(TESExitFurnitureEvent* p) {
    DecRef(p->spActionRef);
    DecRef(p->spFurnitureExited);
}
}   // namespace ns_TESExitFurnitureEvent_dtor

// @f4 0x14044ec10
namespace ns_TESFurnitureEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESFurnitureEvent {
    TESObjectREFR* hActor;
    TESObjectREFR* hTargetFurniture;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESFurnitureEvent_dtor(TESFurnitureEvent* p) {
    DecRef(p->hTargetFurniture);
    DecRef(p->hActor);
}
}   // namespace ns_TESFurnitureEvent_dtor

// @f4 0x14044eca0
namespace ns_TESHitEvent_dtor {

void HitData_dtor(void* self);
void BSFixedString_dtor(BSFixedString* name);

struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct TESObjectREFR
{
    uint8_t unk00[0x20];
    NiRefObject block;
};

struct TESHitEvent
{
    uint8_t unk00[0xe0];
    TESObjectREFR* spTarget;
    TESObjectREFR* spCause;
    BSFixedString Material;
};

static inline void ReleaseHolder(TESObjectREFR* holder)
{
    if (!holder)
        return;
    NiRefObject* block = &holder->block;
    long remaining = _InterlockedDecrement((long*)&block->m_uiRefCount);
    if ((remaining & 0x3ff) == 0)
        block->DeleteThis();
}

void TESHitEvent_dtor(TESHitEvent* self)
{
    BSFixedString_dtor(&self->Material);
    ReleaseHolder(self->spCause);
    ReleaseHolder(self->spTarget);
    HitData_dtor(self);
}
}   // namespace ns_TESHitEvent_dtor

// @f4 0x14044edb0
namespace ns_TESMagicEffectApplyEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESMagicEffectApplyEvent {
    TESObjectREFR* hTarget;
    TESObjectREFR* hCaster;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESMagicEffectApplyEvent_dtor(TESMagicEffectApplyEvent* p) {
    DecRef(p->hCaster);
    DecRef(p->hTarget);
}
}   // namespace ns_TESMagicEffectApplyEvent_dtor

// @f4 0x14044ee10
namespace ns_TESMagicWardHitEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESMagicWardHitEvent {
    TESObjectREFR* spTarget;
    TESObjectREFR* spCaster;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESMagicWardHitEvent_dtor(TESMagicWardHitEvent* p) {
    DecRef(p->spCaster);
    DecRef(p->spTarget);
}
}   // namespace ns_TESMagicWardHitEvent_dtor

// @f4 0x14044eed0
namespace ns_TESOpenCloseEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESOpenCloseEvent {
    TESObjectREFR* pRef;
    TESObjectREFR* pActiveRef;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESOpenCloseEvent_dtor(TESOpenCloseEvent* p) {
    DecRef(p->pActiveRef);
    DecRef(p->pRef);
}
}   // namespace ns_TESOpenCloseEvent_dtor

// @f4 0x14044ef60
namespace ns_TESPerkEntryRunEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESPerkEntryRunEvent {
    TESObjectREFR* pTargetRef;
    TESObjectREFR* pPerkOwner;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESPerkEntryRunEvent_dtor(TESPerkEntryRunEvent* p) {
    DecRef(p->pPerkOwner);
    DecRef(p->pTargetRef);
}
}   // namespace ns_TESPerkEntryRunEvent_dtor

// @f4 0x14044f1c0
namespace ns_TESTopicInfoEvent_dtor {
struct IEventCallback
{
    virtual ~IEventCallback();
    long uiRefCount;
};

struct NiRefObject
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR
{
    uint8_t unknown000[0x20];
    NiRefObject unknown020;
};

struct TESTopicInfoEvent
{
    TESObjectREFR* hSpeakerRef_m_pObject;
    IEventCallback* pCallback_pPtr;
};

void TESTopicInfoEvent_dtor(TESTopicInfoEvent* object)
{
    IEventCallback* counted = object->pCallback_pPtr;
    if (counted)
    {
        if (_InterlockedDecrement(&counted->uiRefCount) == 0)
            delete counted;
    }
    TESObjectREFR* handleOwner = object->hSpeakerRef_m_pObject;
    if (handleOwner)
    {
        NiRefObject* handle = &handleOwner->unknown020;
        if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3FF) == 0)
            handle->DeleteThis();
    }
}
}   // namespace ns_TESTopicInfoEvent_dtor

// @f4 0x14044f230
namespace ns_TESTrapHitEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESTrapHitEvent {
    TESObjectREFR* hTrigger;
    TESObjectREFR* hActionRef;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESTrapHitEvent_dtor(TESTrapHitEvent* p) {
    DecRef(p->hActionRef);
    DecRef(p->hTrigger);
}
}   // namespace ns_TESTrapHitEvent_dtor

// @f4 0x14044f290
namespace ns_TESTriggerEnterEvent_dtor {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class TESFileArray;
struct TESObjectREFR
{
    void* formVtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t formState;
    NiRefObject handle;
};

struct NiPointer_TESObjectREFR
{
    TESObjectREFR* m_pObject;

    void Release()
    {
        if (m_pObject)
        {
            NiRefObject& handle = m_pObject->handle;
            const long count = _InterlockedExchangeAdd(&handle.m_uiRefCount, -1) - 1;
            if ((count & 0x3ff) == 0)
                handle.DeleteThis();
        }
    }
};

struct TESTriggerEnterEvent
{
    NiPointer_TESObjectREFR hTrigger;
    NiPointer_TESObjectREFR hActionRef;
};

void TESTriggerEnterEvent_dtor(TESTriggerEnterEvent* pair)
{
    pair->hActionRef.Release();
    pair->hTrigger.Release();
}
}   // namespace ns_TESTriggerEnterEvent_dtor

// @f4 0x14044f2f0
namespace ns_TESTriggerEvent_dtor {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class TESFileArray;
struct TESObjectREFR
{
    const void* formVtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    NiRefObject handle;
};

struct NiPointer_TESObjectREFR
{
    TESObjectREFR* m_pObject;

    void Release() const
    {
        if (m_pObject)
        {
            NiRefObject* reference = &m_pObject->handle;
            if ((_InterlockedDecrement(&reference->m_uiRefCount) & 0x3ff) == 0)
                reference->DeleteThis();
        }
    }
};

struct TESTriggerEvent
{
    NiPointer_TESObjectREFR hTrigger;
    NiPointer_TESObjectREFR hActionRef;
};

void TESTriggerEvent_dtor(TESTriggerEvent* pair)
{
    pair->hActionRef.Release();
    pair->hTrigger.Release();
}
}   // namespace ns_TESTriggerEvent_dtor

// @f4 0x14044f350
namespace ns_TESTriggerLeaveEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESTriggerLeaveEvent {
    TESObjectREFR* hTrigger;
    TESObjectREFR* hActionRef;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESTriggerLeaveEvent_dtor(TESTriggerLeaveEvent* p) {
    DecRef(p->hActionRef);
    DecRef(p->hTrigger);
}
}   // namespace ns_TESTriggerLeaveEvent_dtor

// @f4 0x14044f400  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* pPtr;

    RefPtr* BSTSmartPointer_operator_assign_REFREventCallbacks(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_REFREventCallbacks(RefObject* other)
{
    RefObject* ptmp = pPtr;
    if (other != ptmp) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        pPtr = other;
        if (ptmp && _InterlockedDecrement(&ptmp->refCount) == 0)
            delete ptmp;
    }
    return this;
}

// @f4 0x140450ee0
namespace ns_REFREventCallbacks_IEventCallback_scalar_deleting_dtor {
// REFREventCallbacks_IEventCallback_scalar_deleting_dtor: REFREventCallbacks::IEventCallback, virtual function slot 0 (the deleting
// destructor). Returns the object to its pool when bit 0 of a_flags asks for it.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

namespace REFREventCallbacks
{
    class IEventCallback
    {
    public:
        virtual ~IEventCallback() {}

        IEventCallback* REFREventCallbacks_IEventCallback_scalar_deleting_dtor(unsigned int a_flags);
    };
}

REFREventCallbacks::IEventCallback* REFREventCallbacks::IEventCallback::REFREventCallbacks_IEventCallback_scalar_deleting_dtor(unsigned int a_flags)
{
    this->IEventCallback::~IEventCallback();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_REFREventCallbacks_IEventCallback_scalar_deleting_dtor

// @f4 0x140450f30
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char REFREventCallbacks_IEventCallbackFactory_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* REFREventCallbacks_IEventCallbackFactory_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &REFREventCallbacks_IEventCallbackFactory_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}


// @f4 0x140450f90  bscore/BSTArray.inl:584
struct ArrayItem;
struct HeapAllocatorVTable;

struct HeapArray
{
    ArrayItem** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

extern const HeapAllocatorVTable BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct ArrayGrowth
{
    const HeapAllocatorVTable* vtable;
    HeapArray* array;

    explicit ArrayGrowth(HeapArray* owner) : vtable(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), array(owner) {}
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayGrowth* allocator, uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_BSTEventSink_BGSEventProcessedEvent_BSTArrayHeapAllocator_Add(HeapArray* array, ArrayItem* const& item)
{
    ArrayGrowth allocator(array);
    const uint32_t iindex = BSTArrayBase_AddUninitialized(&array->count, &allocator, array->capacity, sizeof(ArrayItem*));
    if (iindex != uint32_t(-1))
    {
        new (array->entries + iindex) ArrayItem*(item);
    }
    return iindex;
}

// @f4 0x140450ff0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BGSLocationLoadedEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkBGSLocationLoadedEvent;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSLocationLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_BGSLocationLoadedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkBGSLocationLoadedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSLocationLoadedEventPtrArray::BSTArray_BSTEventSink_BGSLocationLoadedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkBGSLocationLoadedEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSLocationLoadedEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSLocationLoadedEvent**>(data)[iindex]) BSTEventSinkBGSLocationLoadedEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSLocationLoadedEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451050  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BGSOnPlayerCompanionDismiss {
struct BSTEventSinkBGSOnPlayerCompanionDismiss;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCompanionDismissPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BGSOnPlayerCompanionDismiss(BSTEventSinkBGSOnPlayerCompanionDismiss* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerCompanionDismissPtrArray::BSTArray_Add_BGSOnPlayerCompanionDismiss(BSTEventSinkBGSOnPlayerCompanionDismiss* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerCompanionDismiss*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerCompanionDismiss**>(data)[iindex]) BSTEventSinkBGSOnPlayerCompanionDismiss*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BGSOnPlayerCompanionDismiss

// @f4 0x1404510b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BGSOnPlayerCreateRobotEvent {
struct BSTEventSinkBGSOnPlayerCreateRobotEvent;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BGSOnPlayerCreateRobotEvent(BSTEventSinkBGSOnPlayerCreateRobotEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray::BSTArray_Add_BGSOnPlayerCreateRobotEvent(BSTEventSinkBGSOnPlayerCreateRobotEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerCreateRobotEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerCreateRobotEvent**>(data)[iindex]) BSTEventSinkBGSOnPlayerCreateRobotEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BGSOnPlayerCreateRobotEvent

// @f4 0x140451110  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BGSOnPlayerEnterVertibirdEvent {
struct BSTEventSinkBGSOnPlayerEnterVertibirdEvent;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BGSOnPlayerEnterVertibirdEvent(BSTEventSinkBGSOnPlayerEnterVertibirdEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray::BSTArray_Add_BGSOnPlayerEnterVertibirdEvent(BSTEventSinkBGSOnPlayerEnterVertibirdEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerEnterVertibirdEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerEnterVertibirdEvent**>(data)[iindex]) BSTEventSinkBGSOnPlayerEnterVertibirdEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BGSOnPlayerEnterVertibirdEvent

// @f4 0x140451170  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BGSOnPlayerFallLongDistances {
struct BSTEventSinkBGSOnPlayerFallLongDistances;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BGSOnPlayerFallLongDistances(BSTEventSinkBGSOnPlayerFallLongDistances* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray::BSTArray_Add_BGSOnPlayerFallLongDistances(BSTEventSinkBGSOnPlayerFallLongDistances* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerFallLongDistances*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerFallLongDistances**>(data)[iindex]) BSTEventSinkBGSOnPlayerFallLongDistances*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BGSOnPlayerFallLongDistances

// @f4 0x1404511d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BGSOnPlayerFireWeaponEvent {
struct BSTEventSinkBGSOnPlayerFireWeaponEvent;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BGSOnPlayerFireWeaponEvent(BSTEventSinkBGSOnPlayerFireWeaponEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray::BSTArray_Add_BGSOnPlayerFireWeaponEvent(BSTEventSinkBGSOnPlayerFireWeaponEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerFireWeaponEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerFireWeaponEvent**>(data)[iindex]) BSTEventSinkBGSOnPlayerFireWeaponEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BGSOnPlayerFireWeaponEvent

// @f4 0x140451230  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BGSOnPlayerHealTeammateEvent {
struct BSTEventSinkBGSOnPlayerHealTeammateEvent;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BGSOnPlayerHealTeammateEvent(BSTEventSinkBGSOnPlayerHealTeammateEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray::BSTArray_Add_BGSOnPlayerHealTeammateEvent(BSTEventSinkBGSOnPlayerHealTeammateEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerHealTeammateEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerHealTeammateEvent**>(data)[iindex]) BSTEventSinkBGSOnPlayerHealTeammateEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BGSOnPlayerHealTeammateEvent

// @f4 0x140451290  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BGSOnPlayerModArmorWeaponEvent {
struct BSTEventSinkBGSOnPlayerModArmorWeaponEvent;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BGSOnPlayerModArmorWeaponEvent(BSTEventSinkBGSOnPlayerModArmorWeaponEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray::BSTArray_Add_BGSOnPlayerModArmorWeaponEvent(BSTEventSinkBGSOnPlayerModArmorWeaponEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerModArmorWeaponEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerModArmorWeaponEvent**>(data)[iindex]) BSTEventSinkBGSOnPlayerModArmorWeaponEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BGSOnPlayerModArmorWeaponEvent

// @f4 0x1404512f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BGSOnPlayerModRobotEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkBGSOnPlayerModRobotEvent;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_BGSOnPlayerModRobotEvent_BSTArrayHeapAllocator_Add(BSTEventSinkBGSOnPlayerModRobotEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerModRobotEventPtrArray::BSTArray_BSTEventSink_BGSOnPlayerModRobotEvent_BSTArrayHeapAllocator_Add(BSTEventSinkBGSOnPlayerModRobotEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerModRobotEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerModRobotEvent**>(data)[iindex]) BSTEventSinkBGSOnPlayerModRobotEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSOnPlayerModRobotEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451350  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BGSOnPlayerSwimmingEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkBGSOnPlayerSwimmingEvent;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerSwimmingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_BGSOnPlayerSwimmingEvent_BSTArrayHeapAllocator_Add(BSTEventSinkBGSOnPlayerSwimmingEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerSwimmingEventPtrArray::BSTArray_BSTEventSink_BGSOnPlayerSwimmingEvent_BSTArrayHeapAllocator_Add(BSTEventSinkBGSOnPlayerSwimmingEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerSwimmingEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerSwimmingEvent**>(data)[iindex]) BSTEventSinkBGSOnPlayerSwimmingEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSOnPlayerSwimmingEvent_BSTArrayHeapAllocator_Add

// @f4 0x1404513b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BGSOnPlayerUseWorkBenchEvent {
struct BSTEventSinkBGSOnPlayerUseWorkBenchEvent;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BGSOnPlayerUseWorkBenchEvent(BSTEventSinkBGSOnPlayerUseWorkBenchEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray::BSTArray_Add_BGSOnPlayerUseWorkBenchEvent(BSTEventSinkBGSOnPlayerUseWorkBenchEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerUseWorkBenchEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerUseWorkBenchEvent**>(data)[iindex]) BSTEventSinkBGSOnPlayerUseWorkBenchEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BGSOnPlayerUseWorkBenchEvent

// @f4 0x140451410  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BGSOnSpeechChallengeAvailable {
struct BSTEventSinkBGSOnSpeechChallengeAvailable;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BGSOnSpeechChallengeAvailable(BSTEventSinkBGSOnSpeechChallengeAvailable* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray::BSTArray_Add_BGSOnSpeechChallengeAvailable(BSTEventSinkBGSOnSpeechChallengeAvailable* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnSpeechChallengeAvailable*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnSpeechChallengeAvailable**>(data)[iindex]) BSTEventSinkBGSOnSpeechChallengeAvailable*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BGSOnSpeechChallengeAvailable

// @f4 0x140451470  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BGSRadiationDamageEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkBGSRadiationDamageEvent;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSRadiationDamageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_BGSRadiationDamageEvent_BSTArrayHeapAllocator_Add(BSTEventSinkBGSRadiationDamageEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSRadiationDamageEventPtrArray::BSTArray_BSTEventSink_BGSRadiationDamageEvent_BSTArrayHeapAllocator_Add(BSTEventSinkBGSRadiationDamageEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSRadiationDamageEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSRadiationDamageEvent**>(data)[iindex]) BSTEventSinkBGSRadiationDamageEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSRadiationDamageEvent_BSTArrayHeapAllocator_Add

// @f4 0x1404514d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HolotapeChatterEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkHolotapeChatterEvent;  // BSTEventSink<HolotapeChatterEvent>

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeChatterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_HolotapeChatterEvent_BSTArrayHeapAllocator_Add(BSTEventSinkHolotapeChatterEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkHolotapeChatterEventPtrArray::BSTArray_BSTEventSink_HolotapeChatterEvent_BSTArrayHeapAllocator_Add(BSTEventSinkHolotapeChatterEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkHolotapeChatterEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkHolotapeChatterEvent**>(data)[iindex]) BSTEventSinkHolotapeChatterEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_HolotapeChatterEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451530  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HolotapePlayEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkHolotapePlayEvent;  // BSTEventSink<HolotapePlayEvent>

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapePlayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_HolotapePlayEvent_BSTArrayHeapAllocator_Add(BSTEventSinkHolotapePlayEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkHolotapePlayEventPtrArray::BSTArray_BSTEventSink_HolotapePlayEvent_BSTArrayHeapAllocator_Add(BSTEventSinkHolotapePlayEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkHolotapePlayEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkHolotapePlayEvent**>(data)[iindex]) BSTEventSinkHolotapePlayEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_HolotapePlayEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451590  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESActivateEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESActivateEvent;  // BSTEventSink<TESActivateEvent>

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActivateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESActivateEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESActivateEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESActivateEventPtrArray::BSTArray_BSTEventSink_TESActivateEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESActivateEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESActivateEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESActivateEvent**>(data)[iindex]) BSTEventSinkTESActivateEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESActivateEvent_BSTArrayHeapAllocator_Add

// @f4 0x1404515f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TESActiveEffectApplyRemoveEvent {
struct BSTEventSinkTESActiveEffectApplyRemoveEvent;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_TESActiveEffectApplyRemoveEvent(BSTEventSinkTESActiveEffectApplyRemoveEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray::BSTArray_Add_TESActiveEffectApplyRemoveEvent(BSTEventSinkTESActiveEffectApplyRemoveEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESActiveEffectApplyRemoveEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESActiveEffectApplyRemoveEvent**>(data)[iindex]) BSTEventSinkTESActiveEffectApplyRemoveEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_TESActiveEffectApplyRemoveEvent

// @f4 0x140451650  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TESActorLocationChangeEvent {
struct BSTEventSinkTESActorLocationChangeEvent;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActorLocationChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_TESActorLocationChangeEvent(BSTEventSinkTESActorLocationChangeEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESActorLocationChangeEventPtrArray::BSTArray_Add_TESActorLocationChangeEvent(BSTEventSinkTESActorLocationChangeEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESActorLocationChangeEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESActorLocationChangeEvent**>(data)[iindex]) BSTEventSinkTESActorLocationChangeEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_TESActorLocationChangeEvent

// @f4 0x1404516b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESBookReadEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESBookReadEvent;  // BSTEventSink<TESBookReadEvent>

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESBookReadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESBookReadEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESBookReadEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESBookReadEventPtrArray::BSTArray_BSTEventSink_TESBookReadEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESBookReadEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESBookReadEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESBookReadEvent**>(data)[iindex]) BSTEventSinkTESBookReadEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESBookReadEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451710  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESCellAttachDetachEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESCellAttachDetachEvent;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESCellAttachDetachEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESCellAttachDetachEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCellAttachDetachEventPtrArray::BSTArray_BSTEventSink_TESCellAttachDetachEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESCellAttachDetachEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCellAttachDetachEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCellAttachDetachEvent**>(data)[iindex]) BSTEventSinkTESCellAttachDetachEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESCellAttachDetachEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451770  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESCellFullyLoadedEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESCellFullyLoadedEvent;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellFullyLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESCellFullyLoadedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESCellFullyLoadedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCellFullyLoadedEventPtrArray::BSTArray_BSTEventSink_TESCellFullyLoadedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESCellFullyLoadedEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCellFullyLoadedEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCellFullyLoadedEvent**>(data)[iindex]) BSTEventSinkTESCellFullyLoadedEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESCellFullyLoadedEvent_BSTArrayHeapAllocator_Add

// @f4 0x1404517d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TESCellReadyToApplyDecalsEvent {
struct BSTEventSinkTESCellReadyToApplyDecalsEvent;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_TESCellReadyToApplyDecalsEvent(BSTEventSinkTESCellReadyToApplyDecalsEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray::BSTArray_Add_TESCellReadyToApplyDecalsEvent(BSTEventSinkTESCellReadyToApplyDecalsEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCellReadyToApplyDecalsEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCellReadyToApplyDecalsEvent**>(data)[iindex]) BSTEventSinkTESCellReadyToApplyDecalsEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_TESCellReadyToApplyDecalsEvent

// @f4 0x140451830  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESCombatEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESCombatEvent;  // BSTEventSink<TESCombatEvent>

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCombatEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESCombatEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESCombatEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCombatEventPtrArray::BSTArray_BSTEventSink_TESCombatEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESCombatEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCombatEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCombatEvent**>(data)[iindex]) BSTEventSinkTESCombatEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESCombatEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451890  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TESCommandModeCompleteCommandEvent {
struct BSTEventSinkTESCommandModeCompleteCommandEvent;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeCompleteCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_TESCommandModeCompleteCommandEvent(BSTEventSinkTESCommandModeCompleteCommandEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCommandModeCompleteCommandEventPtrArray::BSTArray_Add_TESCommandModeCompleteCommandEvent(BSTEventSinkTESCommandModeCompleteCommandEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCommandModeCompleteCommandEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCommandModeCompleteCommandEvent**>(data)[iindex]) BSTEventSinkTESCommandModeCompleteCommandEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_TESCommandModeCompleteCommandEvent

// @f4 0x1404518f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESCommandModeEnterEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESCommandModeEnterEvent;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESCommandModeEnterEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESCommandModeEnterEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCommandModeEnterEventPtrArray::BSTArray_BSTEventSink_TESCommandModeEnterEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESCommandModeEnterEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCommandModeEnterEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCommandModeEnterEvent**>(data)[iindex]) BSTEventSinkTESCommandModeEnterEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESCommandModeEnterEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451950  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESCommandModeExitEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESCommandModeExitEvent;  // BSTEventSink<TESCommandModeExitEvent>

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeExitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESCommandModeExitEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESCommandModeExitEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCommandModeExitEventPtrArray::BSTArray_BSTEventSink_TESCommandModeExitEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESCommandModeExitEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCommandModeExitEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCommandModeExitEvent**>(data)[iindex]) BSTEventSinkTESCommandModeExitEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESCommandModeExitEvent_BSTArrayHeapAllocator_Add

// @f4 0x1404519b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TESCommandModeGiveCommandEvent {
struct BSTEventSinkTESCommandModeGiveCommandEvent;  // BSTEventSink<TESCommandModeGiveCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeGiveCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_TESCommandModeGiveCommandEvent(BSTEventSinkTESCommandModeGiveCommandEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCommandModeGiveCommandEventPtrArray::BSTArray_Add_TESCommandModeGiveCommandEvent(BSTEventSinkTESCommandModeGiveCommandEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCommandModeGiveCommandEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCommandModeGiveCommandEvent**>(data)[iindex]) BSTEventSinkTESCommandModeGiveCommandEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_TESCommandModeGiveCommandEvent

// @f4 0x140451a10  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESConsciousnessEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESConsciousnessEvent;  // BSTEventSink<TESConsciousnessEvent>

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESConsciousnessEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESConsciousnessEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESConsciousnessEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESConsciousnessEventPtrArray::BSTArray_BSTEventSink_TESConsciousnessEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESConsciousnessEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESConsciousnessEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESConsciousnessEvent**>(data)[iindex]) BSTEventSinkTESConsciousnessEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESConsciousnessEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451a70  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESContainerChangedEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESContainerChangedEvent;  // BSTEventSink<TESContainerChangedEvent>

// BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESContainerChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESContainerChangedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESContainerChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESContainerChangedEventPtrArray::BSTArray_BSTEventSink_TESContainerChangedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESContainerChangedEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESContainerChangedEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESContainerChangedEvent**>(data)[iindex]) BSTEventSinkTESContainerChangedEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESContainerChangedEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451ad0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESDeathEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESDeathEvent;  // BSTEventSink<TESDeathEvent>

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESDeathEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESDeathEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESDeathEventPtrArray::BSTArray_BSTEventSink_TESDeathEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESDeathEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESDeathEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESDeathEvent**>(data)[iindex]) BSTEventSinkTESDeathEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESDeathEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451b30  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESDeferredKillEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESDeferredKillEvent;  // BSTEventSink<TESDeferredKillEvent>

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeferredKillEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESDeferredKillEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESDeferredKillEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESDeferredKillEventPtrArray::BSTArray_BSTEventSink_TESDeferredKillEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESDeferredKillEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESDeferredKillEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESDeferredKillEvent**>(data)[iindex]) BSTEventSinkTESDeferredKillEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESDeferredKillEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451b90  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TESDestructionStageChangedEvent {
struct BSTEventSinkTESDestructionStageChangedEvent;  // BSTEventSink<TESDestructionStageChangedEvent>

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDestructionStageChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_TESDestructionStageChangedEvent(BSTEventSinkTESDestructionStageChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESDestructionStageChangedEventPtrArray::BSTArray_Add_TESDestructionStageChangedEvent(BSTEventSinkTESDestructionStageChangedEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESDestructionStageChangedEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESDestructionStageChangedEvent**>(data)[iindex]) BSTEventSinkTESDestructionStageChangedEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_TESDestructionStageChangedEvent

// @f4 0x140451bf0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESEnterBleedoutEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESEnterBleedoutEvent;  // BSTEventSink<TESEnterBleedoutEvent>

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterBleedoutEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESEnterBleedoutEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESEnterBleedoutEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESEnterBleedoutEventPtrArray::BSTArray_BSTEventSink_TESEnterBleedoutEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESEnterBleedoutEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESEnterBleedoutEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESEnterBleedoutEvent**>(data)[iindex]) BSTEventSinkTESEnterBleedoutEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESEnterBleedoutEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451c50  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESEnterSneakingEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESEnterSneakingEvent;  // BSTEventSink<TESEnterSneakingEvent>

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterSneakingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESEnterSneakingEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESEnterSneakingEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESEnterSneakingEventPtrArray::BSTArray_BSTEventSink_TESEnterSneakingEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESEnterSneakingEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESEnterSneakingEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESEnterSneakingEvent**>(data)[iindex]) BSTEventSinkTESEnterSneakingEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESEnterSneakingEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451cb0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESEquipEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESEquipEvent;  // BSTEventSink<TESEquipEvent>

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEquipEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESEquipEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESEquipEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESEquipEventPtrArray::BSTArray_BSTEventSink_TESEquipEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESEquipEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESEquipEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESEquipEvent**>(data)[iindex]) BSTEventSinkTESEquipEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESEquipEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451d10  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESEscortWaitStartEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESEscortWaitStartEvent;  // BSTEventSink<TESEscortWaitStartEvent>

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESEscortWaitStartEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESEscortWaitStartEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESEscortWaitStartEventPtrArray::BSTArray_BSTEventSink_TESEscortWaitStartEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESEscortWaitStartEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESEscortWaitStartEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESEscortWaitStartEvent**>(data)[iindex]) BSTEventSinkTESEscortWaitStartEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESEscortWaitStartEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451d70  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESEscortWaitStopEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESEscortWaitStopEvent;  // BSTEventSink<TESEscortWaitStopEvent>

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESEscortWaitStopEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESEscortWaitStopEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESEscortWaitStopEventPtrArray::BSTArray_BSTEventSink_TESEscortWaitStopEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESEscortWaitStopEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESEscortWaitStopEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESEscortWaitStopEvent**>(data)[iindex]) BSTEventSinkTESEscortWaitStopEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESEscortWaitStopEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451dd0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESExitFurnitureEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESExitFurnitureEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESExitFurnitureEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESExitFurnitureEventPtrArray::BSTArray_BSTEventSink_TESExitFurnitureEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESExitFurnitureEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESExitFurnitureEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESExitFurnitureEvent**>(data)[iindex]) BSTEventSinkTESExitFurnitureEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESExitFurnitureEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451e30  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESFormDeleteEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESFormDeleteEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESFormDeleteEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESFormDeleteEventPtrArray::BSTArray_BSTEventSink_TESFormDeleteEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESFormDeleteEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESFormDeleteEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESFormDeleteEvent**>(data)[iindex]) BSTEventSinkTESFormDeleteEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESFormDeleteEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451e90  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESFormIDRemapEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESFormIDRemapEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESFormIDRemapEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESFormIDRemapEventPtrArray::BSTArray_BSTEventSink_TESFormIDRemapEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESFormIDRemapEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESFormIDRemapEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESFormIDRemapEvent**>(data)[iindex]) BSTEventSinkTESFormIDRemapEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESFormIDRemapEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451ef0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESFurnitureEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESFurnitureEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESFurnitureEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESFurnitureEventPtrArray::BSTArray_BSTEventSink_TESFurnitureEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESFurnitureEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESFurnitureEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESFurnitureEvent**>(data)[iindex]) BSTEventSinkTESFurnitureEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESFurnitureEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451f50  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESGrabReleaseEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESGrabReleaseEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESGrabReleaseEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESGrabReleaseEventPtrArray::BSTArray_BSTEventSink_TESGrabReleaseEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESGrabReleaseEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESGrabReleaseEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESGrabReleaseEvent**>(data)[iindex]) BSTEventSinkTESGrabReleaseEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESGrabReleaseEvent_BSTArrayHeapAllocator_Add

// @f4 0x140451fb0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESInitScriptEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESInitScriptEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESInitScriptEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESInitScriptEventPtrArray::BSTArray_BSTEventSink_TESInitScriptEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESInitScriptEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESInitScriptEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESInitScriptEvent**>(data)[iindex]) BSTEventSinkTESInitScriptEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESInitScriptEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452010  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESLimbCrippleEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESLimbCrippleEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESLimbCrippleEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESLimbCrippleEventPtrArray::BSTArray_BSTEventSink_TESLimbCrippleEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESLimbCrippleEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESLimbCrippleEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESLimbCrippleEvent**>(data)[iindex]) BSTEventSinkTESLimbCrippleEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESLimbCrippleEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452070  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESLoadGameEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESLoadGameEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESLoadGameEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESLoadGameEventPtrArray::BSTArray_BSTEventSink_TESLoadGameEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESLoadGameEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESLoadGameEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESLoadGameEvent**>(data)[iindex]) BSTEventSinkTESLoadGameEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESLoadGameEvent_BSTArrayHeapAllocator_Add

// @f4 0x1404520d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESLocationClearedEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESLocationClearedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESLocationClearedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESLocationClearedEventPtrArray::BSTArray_BSTEventSink_TESLocationClearedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESLocationClearedEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESLocationClearedEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESLocationClearedEvent**>(data)[iindex]) BSTEventSinkTESLocationClearedEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESLocationClearedEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452130  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESLockChangedEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESLockChangedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESLockChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESLockChangedEventPtrArray::BSTArray_BSTEventSink_TESLockChangedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESLockChangedEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESLockChangedEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESLockChangedEvent**>(data)[iindex]) BSTEventSinkTESLockChangedEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESLockChangedEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452190  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESMagicEffectApplyEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESMagicEffectApplyEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESMagicEffectApplyEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESMagicEffectApplyEventPtrArray::BSTArray_BSTEventSink_TESMagicEffectApplyEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESMagicEffectApplyEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESMagicEffectApplyEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESMagicEffectApplyEvent**>(data)[iindex]) BSTEventSinkTESMagicEffectApplyEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESMagicEffectApplyEvent_BSTArrayHeapAllocator_Add

// @f4 0x1404521f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESMagicWardHitEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESMagicWardHitEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESMagicWardHitEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESMagicWardHitEventPtrArray::BSTArray_BSTEventSink_TESMagicWardHitEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESMagicWardHitEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESMagicWardHitEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESMagicWardHitEvent**>(data)[iindex]) BSTEventSinkTESMagicWardHitEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESMagicWardHitEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452250  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESObjectLoadedEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESObjectLoadedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESObjectLoadedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESObjectLoadedEventPtrArray::BSTArray_BSTEventSink_TESObjectLoadedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESObjectLoadedEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESObjectLoadedEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESObjectLoadedEvent**>(data)[iindex]) BSTEventSinkTESObjectLoadedEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESObjectLoadedEvent_BSTArrayHeapAllocator_Add

// @f4 0x1404522b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TESObjectREFRTranslationEvent {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_TESObjectREFRTranslationEvent(BSTEventSinkTESObjectREFRTranslationEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESObjectREFRTranslationEventPtrArray::BSTArray_Add_TESObjectREFRTranslationEvent(BSTEventSinkTESObjectREFRTranslationEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESObjectREFRTranslationEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESObjectREFRTranslationEvent**>(data)[iindex]) BSTEventSinkTESObjectREFRTranslationEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_TESObjectREFRTranslationEvent

// @f4 0x140452310  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TESOnPCDialogueTargetEvent {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_TESOnPCDialogueTargetEvent(BSTEventSinkTESOnPCDialogueTargetEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESOnPCDialogueTargetEventPtrArray::BSTArray_Add_TESOnPCDialogueTargetEvent(BSTEventSinkTESOnPCDialogueTargetEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESOnPCDialogueTargetEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESOnPCDialogueTargetEvent**>(data)[iindex]) BSTEventSinkTESOnPCDialogueTargetEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_TESOnPCDialogueTargetEvent

// @f4 0x140452370  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESOpenCloseEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESOpenCloseEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESOpenCloseEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESOpenCloseEventPtrArray::BSTArray_BSTEventSink_TESOpenCloseEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESOpenCloseEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESOpenCloseEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESOpenCloseEvent**>(data)[iindex]) BSTEventSinkTESOpenCloseEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESOpenCloseEvent_BSTArrayHeapAllocator_Add

// @f4 0x1404523d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESPackageEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESPackageEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESPackageEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESPackageEventPtrArray::BSTArray_BSTEventSink_TESPackageEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESPackageEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESPackageEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESPackageEvent**>(data)[iindex]) BSTEventSinkTESPackageEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESPackageEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452430  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESPerkEntryRunEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESPerkEntryRunEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESPerkEntryRunEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESPerkEntryRunEventPtrArray::BSTArray_BSTEventSink_TESPerkEntryRunEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESPerkEntryRunEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESPerkEntryRunEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESPerkEntryRunEvent**>(data)[iindex]) BSTEventSinkTESPerkEntryRunEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESPerkEntryRunEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452490  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESPickNewIdleEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESPickNewIdleEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESPickNewIdleEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESPickNewIdleEventPtrArray::BSTArray_BSTEventSink_TESPickNewIdleEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESPickNewIdleEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESPickNewIdleEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESPickNewIdleEvent**>(data)[iindex]) BSTEventSinkTESPickNewIdleEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESPickNewIdleEvent_BSTArrayHeapAllocator_Add

// @f4 0x1404524f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESPickpocketFailedEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESPickpocketFailedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESPickpocketFailedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESPickpocketFailedEventPtrArray::BSTArray_BSTEventSink_TESPickpocketFailedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESPickpocketFailedEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESPickpocketFailedEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESPickpocketFailedEvent**>(data)[iindex]) BSTEventSinkTESPickpocketFailedEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESPickpocketFailedEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452550  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESQuestInitEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESQuestInitEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESQuestInitEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESQuestInitEventPtrArray::BSTArray_BSTEventSink_TESQuestInitEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESQuestInitEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESQuestInitEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESQuestInitEvent**>(data)[iindex]) BSTEventSinkTESQuestInitEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESQuestInitEvent_BSTArrayHeapAllocator_Add

// @f4 0x1404525b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESQuestStageEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESQuestStageEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESQuestStageEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESQuestStageEventPtrArray::BSTArray_BSTEventSink_TESQuestStageEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESQuestStageEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESQuestStageEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESQuestStageEvent**>(data)[iindex]) BSTEventSinkTESQuestStageEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESQuestStageEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452610  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TESQuestStageItemDoneEvent {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_TESQuestStageItemDoneEvent(BSTEventSinkTESQuestStageItemDoneEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESQuestStageItemDoneEventPtrArray::BSTArray_Add_TESQuestStageItemDoneEvent(BSTEventSinkTESQuestStageItemDoneEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESQuestStageItemDoneEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESQuestStageItemDoneEvent**>(data)[iindex]) BSTEventSinkTESQuestStageItemDoneEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_TESQuestStageItemDoneEvent

// @f4 0x140452670  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESQuestStartStopEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESQuestStartStopEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESQuestStartStopEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESQuestStartStopEventPtrArray::BSTArray_BSTEventSink_TESQuestStartStopEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESQuestStartStopEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESQuestStartStopEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESQuestStartStopEvent**>(data)[iindex]) BSTEventSinkTESQuestStartStopEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESQuestStartStopEvent_BSTArrayHeapAllocator_Add

// @f4 0x1404526d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESResetEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESResetEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESResetEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESResetEventPtrArray::BSTArray_BSTEventSink_TESResetEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESResetEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESResetEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESResetEvent**>(data)[iindex]) BSTEventSinkTESResetEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESResetEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452730  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TESResolveNPCTemplatesEvent {
struct BSTEventSinkTESResolveNPCTemplatesEvent;  // BSTEventSink<TESResolveNPCTemplatesEvent>

// BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResolveNPCTemplatesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_TESResolveNPCTemplatesEvent(BSTEventSinkTESResolveNPCTemplatesEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESResolveNPCTemplatesEventPtrArray::BSTArray_Add_TESResolveNPCTemplatesEvent(BSTEventSinkTESResolveNPCTemplatesEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESResolveNPCTemplatesEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESResolveNPCTemplatesEvent**>(data)[iindex]) BSTEventSinkTESResolveNPCTemplatesEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_TESResolveNPCTemplatesEvent

// @f4 0x140452790  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESSceneActionEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESSceneActionEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESSceneActionEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESSceneActionEventPtrArray::BSTArray_BSTEventSink_TESSceneActionEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESSceneActionEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESSceneActionEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESSceneActionEvent**>(data)[iindex]) BSTEventSinkTESSceneActionEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSceneActionEvent_BSTArrayHeapAllocator_Add

// @f4 0x1404527f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESSceneEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESSceneEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESSceneEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESSceneEventPtrArray::BSTArray_BSTEventSink_TESSceneEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESSceneEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESSceneEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESSceneEvent**>(data)[iindex]) BSTEventSinkTESSceneEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSceneEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452850  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESScenePhaseEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESScenePhaseEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESScenePhaseEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESScenePhaseEventPtrArray::BSTArray_BSTEventSink_TESScenePhaseEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESScenePhaseEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESScenePhaseEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESScenePhaseEvent**>(data)[iindex]) BSTEventSinkTESScenePhaseEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESScenePhaseEvent_BSTArrayHeapAllocator_Add

// @f4 0x1404528b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESSellEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESSellEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESSellEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESSellEventPtrArray::BSTArray_BSTEventSink_TESSellEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESSellEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESSellEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESSellEvent**>(data)[iindex]) BSTEventSinkTESSellEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSellEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452910  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESSleepStartEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESSleepStartEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESSleepStartEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESSleepStartEventPtrArray::BSTArray_BSTEventSink_TESSleepStartEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESSleepStartEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESSleepStartEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESSleepStartEvent**>(data)[iindex]) BSTEventSinkTESSleepStartEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSleepStartEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452970  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESSleepStopEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESSleepStopEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESSleepStopEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESSleepStopEventPtrArray::BSTArray_BSTEventSink_TESSleepStopEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESSleepStopEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESSleepStopEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESSleepStopEvent**>(data)[iindex]) BSTEventSinkTESSleepStopEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSleepStopEvent_BSTArrayHeapAllocator_Add

// @f4 0x1404529d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESSpellCastEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESSpellCastEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESSpellCastEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESSpellCastEventPtrArray::BSTArray_BSTEventSink_TESSpellCastEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESSpellCastEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESSpellCastEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESSpellCastEvent**>(data)[iindex]) BSTEventSinkTESSpellCastEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSpellCastEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452a30  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TESSwitchRaceCompleteEvent {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_TESSwitchRaceCompleteEvent(BSTEventSinkTESSwitchRaceCompleteEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESSwitchRaceCompleteEventPtrArray::BSTArray_Add_TESSwitchRaceCompleteEvent(BSTEventSinkTESSwitchRaceCompleteEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESSwitchRaceCompleteEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESSwitchRaceCompleteEvent**>(data)[iindex]) BSTEventSinkTESSwitchRaceCompleteEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_TESSwitchRaceCompleteEvent

// @f4 0x140452a90  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESTopicInfoEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESTopicInfoEvent;  // BSTEventSink<TESTopicInfoEvent>

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTopicInfoEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESTopicInfoEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESTopicInfoEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESTopicInfoEventPtrArray::BSTArray_BSTEventSink_TESTopicInfoEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESTopicInfoEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESTopicInfoEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESTopicInfoEvent**>(data)[iindex]) BSTEventSinkTESTopicInfoEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTopicInfoEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452af0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESTrackedStatsEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESTrackedStatsEvent;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrackedStatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESTrackedStatsEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESTrackedStatsEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESTrackedStatsEventPtrArray::BSTArray_BSTEventSink_TESTrackedStatsEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESTrackedStatsEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESTrackedStatsEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESTrackedStatsEvent**>(data)[iindex]) BSTEventSinkTESTrackedStatsEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTrackedStatsEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452b50  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESTrapHitEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESTrapHitEvent;  // BSTEventSink<TESTrapHitEvent>

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrapHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESTrapHitEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESTrapHitEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESTrapHitEventPtrArray::BSTArray_BSTEventSink_TESTrapHitEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESTrapHitEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESTrapHitEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESTrapHitEvent**>(data)[iindex]) BSTEventSinkTESTrapHitEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTrapHitEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452bb0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESTriggerEnterEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESTriggerEnterEvent;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESTriggerEnterEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESTriggerEnterEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESTriggerEnterEventPtrArray::BSTArray_BSTEventSink_TESTriggerEnterEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESTriggerEnterEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESTriggerEnterEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESTriggerEnterEvent**>(data)[iindex]) BSTEventSinkTESTriggerEnterEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTriggerEnterEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452c10  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESTriggerEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESTriggerEvent;  // BSTEventSink<TESTriggerEvent>

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESTriggerEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESTriggerEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESTriggerEventPtrArray::BSTArray_BSTEventSink_TESTriggerEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESTriggerEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESTriggerEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESTriggerEvent**>(data)[iindex]) BSTEventSinkTESTriggerEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTriggerEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452c70  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESTriggerLeaveEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESTriggerLeaveEvent;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerLeaveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESTriggerLeaveEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESTriggerLeaveEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESTriggerLeaveEventPtrArray::BSTArray_BSTEventSink_TESTriggerLeaveEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESTriggerLeaveEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESTriggerLeaveEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESTriggerLeaveEvent**>(data)[iindex]) BSTEventSinkTESTriggerLeaveEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTriggerLeaveEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452cd0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESUniqueIDChangeEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESUniqueIDChangeEvent;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESUniqueIDChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESUniqueIDChangeEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESUniqueIDChangeEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESUniqueIDChangeEventPtrArray::BSTArray_BSTEventSink_TESUniqueIDChangeEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESUniqueIDChangeEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESUniqueIDChangeEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESUniqueIDChangeEvent**>(data)[iindex]) BSTEventSinkTESUniqueIDChangeEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESUniqueIDChangeEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452d30  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESWaitStartEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESWaitStartEvent;  // BSTEventSink<TESWaitStartEvent>

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESWaitStartEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESWaitStartEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESWaitStartEventPtrArray::BSTArray_BSTEventSink_TESWaitStartEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESWaitStartEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESWaitStartEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESWaitStartEvent**>(data)[iindex]) BSTEventSinkTESWaitStartEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESWaitStartEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452d90  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESWaitStopEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESWaitStopEvent;  // BSTEventSink<TESWaitStopEvent>

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESWaitStopEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESWaitStopEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESWaitStopEventPtrArray::BSTArray_BSTEventSink_TESWaitStopEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESWaitStopEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESWaitStopEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESWaitStopEvent**>(data)[iindex]) BSTEventSinkTESWaitStopEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESWaitStopEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452df0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TerminalMenuItemRunEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTerminalMenuItemRunEvent;  // BSTEventSink<TerminalMenuItemRunEvent>

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalMenuItemRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TerminalMenuItemRunEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTerminalMenuItemRunEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTerminalMenuItemRunEventPtrArray::BSTArray_BSTEventSink_TerminalMenuItemRunEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTerminalMenuItemRunEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTerminalMenuItemRunEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTerminalMenuItemRunEvent**>(data)[iindex]) BSTEventSinkTerminalMenuItemRunEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TerminalMenuItemRunEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452e50  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_WorkshopNPCTransferEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkWorkshopNPCTransferEvent;  // BSTEventSink<WorkshopNPCTransferEvent>

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshopNPCTransferEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_WorkshopNPCTransferEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshopNPCTransferEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshopNPCTransferEventPtrArray::BSTArray_BSTEventSink_WorkshopNPCTransferEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshopNPCTransferEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshopNPCTransferEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshopNPCTransferEvent**>(data)[iindex]) BSTEventSinkWorkshopNPCTransferEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_WorkshopNPCTransferEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452eb0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESHitEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTESHitEvent;  // BSTEventSink<TESHitEvent>

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_TESHitEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESHitEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESHitEventPtrArray::BSTArray_BSTEventSink_TESHitEvent_BSTArrayHeapAllocator_Add(BSTEventSinkTESHitEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESHitEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESHitEvent**>(data)[iindex]) BSTEventSinkTESHitEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_TESHitEvent_BSTArrayHeapAllocator_Add

// @f4 0x140452f10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSEventProcessedEvent {
struct BSTEventSinkBGSEventProcessedEvent;  // BSTEventSink<BGSEventProcessedEvent>

// BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSEventProcessedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSEventProcessedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSEventProcessedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSEventProcessedEvent

// @f4 0x140452f50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSLocationLoadedEvent {
struct BSTEventSinkBGSLocationLoadedEvent;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSLocationLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSLocationLoadedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSLocationLoadedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSLocationLoadedEvent

// @f4 0x140452f90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSOnPlayerCompanionDismiss {
struct BSTEventSinkBGSOnPlayerCompanionDismiss;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCompanionDismissPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSOnPlayerCompanionDismissPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSOnPlayerCompanionDismiss*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSOnPlayerCompanionDismiss

// @f4 0x140452fd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSOnPlayerCreateRobotEvent {
struct BSTEventSinkBGSOnPlayerCreateRobotEvent;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSOnPlayerCreateRobotEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSOnPlayerCreateRobotEvent

// @f4 0x140453010  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSOnPlayerEnterVertibirdEvent {
struct BSTEventSinkBGSOnPlayerEnterVertibirdEvent;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSOnPlayerEnterVertibirdEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSOnPlayerEnterVertibirdEvent

// @f4 0x140453050  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSOnPlayerFallLongDistances {
struct BSTEventSinkBGSOnPlayerFallLongDistances;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSOnPlayerFallLongDistances*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSOnPlayerFallLongDistances

// @f4 0x140453090  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSOnPlayerFireWeaponEvent {
struct BSTEventSinkBGSOnPlayerFireWeaponEvent;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSOnPlayerFireWeaponEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSOnPlayerFireWeaponEvent

// @f4 0x1404530d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSOnPlayerHealTeammateEvent {
struct BSTEventSinkBGSOnPlayerHealTeammateEvent;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSOnPlayerHealTeammateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSOnPlayerHealTeammateEvent

// @f4 0x140453110  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSOnPlayerModArmorWeaponEvent {
struct BSTEventSinkBGSOnPlayerModArmorWeaponEvent;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSOnPlayerModArmorWeaponEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSOnPlayerModArmorWeaponEvent

// @f4 0x140453150  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSOnPlayerModRobotEvent {
struct BSTEventSinkBGSOnPlayerModRobotEvent;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSOnPlayerModRobotEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSOnPlayerModRobotEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSOnPlayerModRobotEvent

// @f4 0x140453190  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSOnPlayerSwimmingEvent {
struct BSTEventSinkBGSOnPlayerSwimmingEvent;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerSwimmingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSOnPlayerSwimmingEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSOnPlayerSwimmingEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSOnPlayerSwimmingEvent

// @f4 0x1404531d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSOnPlayerUseWorkBenchEvent {
struct BSTEventSinkBGSOnPlayerUseWorkBenchEvent;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSOnPlayerUseWorkBenchEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSOnPlayerUseWorkBenchEvent

// @f4 0x140453210  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSOnSpeechChallengeAvailable {
struct BSTEventSinkBGSOnSpeechChallengeAvailable;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSOnSpeechChallengeAvailable*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSOnSpeechChallengeAvailable

// @f4 0x140453250  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSRadiationDamageEvent {
struct BSTEventSinkBGSRadiationDamageEvent;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSRadiationDamageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSRadiationDamageEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSRadiationDamageEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSRadiationDamageEvent

// @f4 0x140453290  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HolotapeChatterEvent {
struct BSTEventSinkHolotapeChatterEvent;  // BSTEventSink<HolotapeChatterEvent>

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeChatterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHolotapeChatterEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHolotapeChatterEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_HolotapeChatterEvent

// @f4 0x1404532d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HolotapePlayEvent {
struct BSTEventSinkHolotapePlayEvent;  // BSTEventSink<HolotapePlayEvent>

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapePlayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHolotapePlayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHolotapePlayEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_HolotapePlayEvent

// @f4 0x140453310  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESActivateEvent {
struct BSTEventSinkTESActivateEvent;  // BSTEventSink<TESActivateEvent>

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActivateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESActivateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESActivateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESActivateEvent

// @f4 0x140453350  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESActiveEffectApplyRemoveEvent {
struct BSTEventSinkTESActiveEffectApplyRemoveEvent;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESActiveEffectApplyRemoveEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESActiveEffectApplyRemoveEvent

// @f4 0x140453390  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESActorLocationChangeEvent {
struct BSTEventSinkTESActorLocationChangeEvent;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActorLocationChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESActorLocationChangeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESActorLocationChangeEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESActorLocationChangeEvent

// @f4 0x1404533d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESBookReadEvent {
struct BSTEventSinkTESBookReadEvent;  // BSTEventSink<TESBookReadEvent>

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESBookReadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESBookReadEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESBookReadEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESBookReadEvent

// @f4 0x140453410  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESCellAttachDetachEvent {
struct BSTEventSinkTESCellAttachDetachEvent;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESCellAttachDetachEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESCellAttachDetachEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESCellAttachDetachEvent

// @f4 0x140453450  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESCellFullyLoadedEvent {
struct BSTEventSinkTESCellFullyLoadedEvent;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellFullyLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESCellFullyLoadedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESCellFullyLoadedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESCellFullyLoadedEvent

// @f4 0x140453490  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESCellReadyToApplyDecalsEvent {
struct BSTEventSinkTESCellReadyToApplyDecalsEvent;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESCellReadyToApplyDecalsEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESCellReadyToApplyDecalsEvent

// @f4 0x1404534d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESCombatEvent {
struct BSTEventSinkTESCombatEvent;  // BSTEventSink<TESCombatEvent>

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCombatEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESCombatEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESCombatEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESCombatEvent

// @f4 0x140453510  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESCommandModeCompleteCommandEvent {
struct BSTEventSinkTESCommandModeCompleteCommandEvent;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeCompleteCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESCommandModeCompleteCommandEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESCommandModeCompleteCommandEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESCommandModeCompleteCommandEvent

// @f4 0x140453550  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESCommandModeEnterEvent {
struct BSTEventSinkTESCommandModeEnterEvent;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESCommandModeEnterEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESCommandModeEnterEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESCommandModeEnterEvent

// @f4 0x140453590  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESCommandModeExitEvent {
struct BSTEventSinkTESCommandModeExitEvent;  // BSTEventSink<TESCommandModeExitEvent>

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeExitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESCommandModeExitEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESCommandModeExitEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESCommandModeExitEvent

// @f4 0x1404535d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESCommandModeGiveCommandEvent {
struct BSTEventSinkTESCommandModeGiveCommandEvent;  // BSTEventSink<TESCommandModeGiveCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeGiveCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESCommandModeGiveCommandEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESCommandModeGiveCommandEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESCommandModeGiveCommandEvent

// @f4 0x140453610  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESConsciousnessEvent {
struct BSTEventSinkTESConsciousnessEvent;  // BSTEventSink<TESConsciousnessEvent>

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESConsciousnessEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESConsciousnessEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESConsciousnessEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESConsciousnessEvent

// @f4 0x140453650  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESContainerChangedEvent {
struct BSTEventSinkTESContainerChangedEvent;  // BSTEventSink<TESContainerChangedEvent>

// BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESContainerChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESContainerChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESContainerChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESContainerChangedEvent

// @f4 0x140453690  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESDeathEvent {
struct BSTEventSinkTESDeathEvent;  // BSTEventSink<TESDeathEvent>

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESDeathEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESDeathEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESDeathEvent

// @f4 0x1404536d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESDeferredKillEvent {
struct BSTEventSinkTESDeferredKillEvent;  // BSTEventSink<TESDeferredKillEvent>

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeferredKillEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESDeferredKillEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESDeferredKillEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESDeferredKillEvent

// @f4 0x140453710  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESDestructionStageChangedEvent {
struct BSTEventSinkTESDestructionStageChangedEvent;  // BSTEventSink<TESDestructionStageChangedEvent>

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDestructionStageChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESDestructionStageChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESDestructionStageChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESDestructionStageChangedEvent

// @f4 0x140453750  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESEnterBleedoutEvent {
struct BSTEventSinkTESEnterBleedoutEvent;  // BSTEventSink<TESEnterBleedoutEvent>

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterBleedoutEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESEnterBleedoutEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESEnterBleedoutEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESEnterBleedoutEvent

// @f4 0x140453790  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESEnterSneakingEvent {
struct BSTEventSinkTESEnterSneakingEvent;  // BSTEventSink<TESEnterSneakingEvent>

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterSneakingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESEnterSneakingEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESEnterSneakingEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESEnterSneakingEvent

// @f4 0x1404537d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESEquipEvent {
struct BSTEventSinkTESEquipEvent;  // BSTEventSink<TESEquipEvent>

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEquipEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESEquipEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESEquipEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESEquipEvent

// @f4 0x140453810  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESEscortWaitStartEvent {
struct BSTEventSinkTESEscortWaitStartEvent;  // BSTEventSink<TESEscortWaitStartEvent>

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESEscortWaitStartEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESEscortWaitStartEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESEscortWaitStartEvent

// @f4 0x140453850  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESEscortWaitStopEvent {
struct BSTEventSinkTESEscortWaitStopEvent;  // BSTEventSink<TESEscortWaitStopEvent>

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESEscortWaitStopEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESEscortWaitStopEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESEscortWaitStopEvent

// @f4 0x140453890  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESExitFurnitureEvent {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESExitFurnitureEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESExitFurnitureEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESExitFurnitureEvent

// @f4 0x1404538d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESFormDeleteEvent {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESFormDeleteEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESFormDeleteEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESFormDeleteEvent

// @f4 0x140453910  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESFormIDRemapEvent {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESFormIDRemapEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESFormIDRemapEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESFormIDRemapEvent

// @f4 0x140453950  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESFurnitureEvent {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESFurnitureEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESFurnitureEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESFurnitureEvent

// @f4 0x140453990  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESGrabReleaseEvent {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESGrabReleaseEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESGrabReleaseEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESGrabReleaseEvent

// @f4 0x1404539d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESInitScriptEvent {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESInitScriptEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESInitScriptEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESInitScriptEvent

// @f4 0x140453a10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESLimbCrippleEvent {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESLimbCrippleEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESLimbCrippleEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESLimbCrippleEvent

// @f4 0x140453a50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESLoadGameEvent {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESLoadGameEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESLoadGameEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESLoadGameEvent

// @f4 0x140453a90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESLocationClearedEvent {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESLocationClearedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESLocationClearedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESLocationClearedEvent

// @f4 0x140453ad0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESLockChangedEvent {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESLockChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESLockChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESLockChangedEvent

// @f4 0x140453b10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESMagicEffectApplyEvent {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESMagicEffectApplyEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESMagicEffectApplyEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESMagicEffectApplyEvent

// @f4 0x140453b50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESMagicWardHitEvent {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESMagicWardHitEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESMagicWardHitEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESMagicWardHitEvent

// @f4 0x140453b90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESObjectLoadedEvent {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESObjectLoadedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESObjectLoadedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESObjectLoadedEvent

// @f4 0x140453bd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESObjectREFRTranslationEvent {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESObjectREFRTranslationEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESObjectREFRTranslationEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESObjectREFRTranslationEvent

// @f4 0x140453c10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESOnPCDialogueTargetEvent {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESOnPCDialogueTargetEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESOnPCDialogueTargetEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESOnPCDialogueTargetEvent

// @f4 0x140453c50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESOpenCloseEvent {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESOpenCloseEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESOpenCloseEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESOpenCloseEvent

// @f4 0x140453c90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESPackageEvent {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESPackageEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESPackageEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESPackageEvent

// @f4 0x140453cd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESPerkEntryRunEvent {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESPerkEntryRunEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESPerkEntryRunEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESPerkEntryRunEvent

// @f4 0x140453d10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESPickNewIdleEvent {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESPickNewIdleEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESPickNewIdleEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESPickNewIdleEvent

// @f4 0x140453d50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESPickpocketFailedEvent {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESPickpocketFailedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESPickpocketFailedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESPickpocketFailedEvent

// @f4 0x140453d90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESQuestInitEvent {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESQuestInitEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESQuestInitEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESQuestInitEvent

// @f4 0x140453dd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESQuestStageEvent {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESQuestStageEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESQuestStageEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESQuestStageEvent

// @f4 0x140453e10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESQuestStageItemDoneEvent {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESQuestStageItemDoneEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESQuestStageItemDoneEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESQuestStageItemDoneEvent

// @f4 0x140453e50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESQuestStartStopEvent {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESQuestStartStopEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESQuestStartStopEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESQuestStartStopEvent

// @f4 0x140453e90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESResetEvent {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESResetEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESResetEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESResetEvent

// @f4 0x140453ed0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESResolveNPCTemplatesEvent {
struct BSTEventSinkTESResolveNPCTemplatesEvent;  // BSTEventSink<TESResolveNPCTemplatesEvent>

// BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResolveNPCTemplatesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESResolveNPCTemplatesEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESResolveNPCTemplatesEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESResolveNPCTemplatesEvent

// @f4 0x140453f10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESSceneActionEvent {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESSceneActionEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESSceneActionEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESSceneActionEvent

// @f4 0x140453f50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESSceneEvent {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESSceneEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESSceneEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESSceneEvent

// @f4 0x140453f90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESScenePhaseEvent {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESScenePhaseEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESScenePhaseEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESScenePhaseEvent

// @f4 0x140453fd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESSellEvent {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESSellEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESSellEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESSellEvent

// @f4 0x140454010  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESSleepStartEvent {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESSleepStartEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESSleepStartEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESSleepStartEvent

// @f4 0x140454050  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESSleepStopEvent {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESSleepStopEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESSleepStopEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESSleepStopEvent

// @f4 0x140454090  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESSpellCastEvent {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESSpellCastEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESSpellCastEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESSpellCastEvent

// @f4 0x1404540d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESSwitchRaceCompleteEvent {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESSwitchRaceCompleteEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESSwitchRaceCompleteEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESSwitchRaceCompleteEvent
