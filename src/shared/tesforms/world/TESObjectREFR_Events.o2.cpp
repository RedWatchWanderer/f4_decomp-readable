// Functions of shared/tesforms/world/TESObjectREFR_Events in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <memory>

// @f4 0x14043ccb0
namespace ns_Find_TESObjectREFR_Events_147 {
struct BSTEventSinkTESTrackedStatsEvent;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrackedStatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTrackedStatsEvent>*, BSTEventSink<TESTrackedStatsEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTrackedStatsEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTrackedStatsEvent* a, const BSTEventSinkTESTrackedStatsEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_Events_147(BSTEventSinkTESTrackedStatsEventPtrArray& array, BSTEventSinkTESTrackedStatsEvent*& key, uint32_t start, BSTEventSinkTESTrackedStatsEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTrackedStatsEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_147

// @f4 0x14043cd00
namespace ns_Find_TESObjectREFR_Events_148 {
struct BSTEventSinkTESTrackedStatsEvent;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrackedStatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_Events_148(BSTEventSinkTESTrackedStatsEventPtrArray& array, BSTEventSinkTESTrackedStatsEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTrackedStatsEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_148

// @f4 0x14043cd50
namespace ns_Find_TESObjectREFR_Events_149 {
struct BSTEventSinkTESTrapHitEvent;  // BSTEventSink<TESTrapHitEvent>

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrapHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTrapHitEvent>*, BSTEventSink<TESTrapHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTrapHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTrapHitEvent* a, const BSTEventSinkTESTrapHitEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_Events_149(BSTEventSinkTESTrapHitEventPtrArray& array, BSTEventSinkTESTrapHitEvent*& key, uint32_t start, BSTEventSinkTESTrapHitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTrapHitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_149

// @f4 0x14043cda0
namespace ns_Find_TESObjectREFR_Events_150 {
struct BSTEventSinkTESTrapHitEvent;  // BSTEventSink<TESTrapHitEvent>

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrapHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_Events_150(BSTEventSinkTESTrapHitEventPtrArray& array, BSTEventSinkTESTrapHitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTrapHitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_150

// @f4 0x14043cdf0
namespace ns_Find_TESObjectREFR_Events_151 {
struct BSTEventSinkTESTriggerEnterEvent;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerEnterEvent>*, BSTEventSink<TESTriggerEnterEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerEnterEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerEnterEvent* a, const BSTEventSinkTESTriggerEnterEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_Events_151(BSTEventSinkTESTriggerEnterEventPtrArray& array, BSTEventSinkTESTriggerEnterEvent*& key, uint32_t start, BSTEventSinkTESTriggerEnterEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTriggerEnterEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_151

// @f4 0x14043ce40
namespace ns_Find_TESObjectREFR_Events_152 {
struct BSTEventSinkTESTriggerEnterEvent;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_Events_152(BSTEventSinkTESTriggerEnterEventPtrArray& array, BSTEventSinkTESTriggerEnterEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerEnterEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_152

// @f4 0x14043ce90
namespace ns_Find_TESObjectREFR_Events_153 {
struct BSTEventSinkTESTriggerEvent;  // BSTEventSink<TESTriggerEvent>

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerEvent>*, BSTEventSink<TESTriggerEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerEvent* a, const BSTEventSinkTESTriggerEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_Events_153(BSTEventSinkTESTriggerEventPtrArray& array, BSTEventSinkTESTriggerEvent*& key, uint32_t start, BSTEventSinkTESTriggerEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTriggerEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_153

// @f4 0x14043cee0
namespace ns_Find_TESObjectREFR_Events_154 {
struct BSTEventSinkTESTriggerEvent;  // BSTEventSink<TESTriggerEvent>

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_Events_154(BSTEventSinkTESTriggerEventPtrArray& array, BSTEventSinkTESTriggerEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_154

// @f4 0x14043cf30
namespace ns_Find_TESObjectREFR_Events_155 {
struct BSTEventSinkTESTriggerLeaveEvent;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerLeaveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerLeaveEvent>*, BSTEventSink<TESTriggerLeaveEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerLeaveEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerLeaveEvent* a, const BSTEventSinkTESTriggerLeaveEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_Events_155(BSTEventSinkTESTriggerLeaveEventPtrArray& array, BSTEventSinkTESTriggerLeaveEvent*& key, uint32_t start, BSTEventSinkTESTriggerLeaveEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTriggerLeaveEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_155

// @f4 0x14043cf80
namespace ns_Find_TESObjectREFR_Events_156 {
struct BSTEventSinkTESTriggerLeaveEvent;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerLeaveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_Events_156(BSTEventSinkTESTriggerLeaveEventPtrArray& array, BSTEventSinkTESTriggerLeaveEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerLeaveEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_156

// @f4 0x14043cfd0
namespace ns_Find_TESObjectREFR_Events_157 {
struct BSTEventSinkTESUniqueIDChangeEvent;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESUniqueIDChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESUniqueIDChangeEvent>*, BSTEventSink<TESUniqueIDChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESUniqueIDChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkTESUniqueIDChangeEvent* a, const BSTEventSinkTESUniqueIDChangeEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_Events_157(BSTEventSinkTESUniqueIDChangeEventPtrArray& array, BSTEventSinkTESUniqueIDChangeEvent*& key, uint32_t start, BSTEventSinkTESUniqueIDChangeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESUniqueIDChangeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_157

// @f4 0x14043d020
namespace ns_Find_TESObjectREFR_Events_158 {
struct BSTEventSinkTESUniqueIDChangeEvent;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESUniqueIDChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_Events_158(BSTEventSinkTESUniqueIDChangeEventPtrArray& array, BSTEventSinkTESUniqueIDChangeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESUniqueIDChangeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_158

// @f4 0x14043d070
namespace ns_Find_TESObjectREFR_Events_159 {
struct BSTEventSinkTESWaitStartEvent;  // BSTEventSink<TESWaitStartEvent>

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESWaitStartEvent>*, BSTEventSink<TESWaitStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESWaitStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESWaitStartEvent* a, const BSTEventSinkTESWaitStartEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_Events_159(BSTEventSinkTESWaitStartEventPtrArray& array, BSTEventSinkTESWaitStartEvent*& key, uint32_t start, BSTEventSinkTESWaitStartEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESWaitStartEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_159

// @f4 0x14043d0c0
namespace ns_Find_TESObjectREFR_Events_160 {
struct BSTEventSinkTESWaitStartEvent;  // BSTEventSink<TESWaitStartEvent>

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_Events_160(BSTEventSinkTESWaitStartEventPtrArray& array, BSTEventSinkTESWaitStartEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESWaitStartEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_160

// @f4 0x14043d110
namespace ns_Find_TESObjectREFR_Events_161 {
struct BSTEventSinkTESWaitStopEvent;  // BSTEventSink<TESWaitStopEvent>

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESWaitStopEvent>*, BSTEventSink<TESWaitStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESWaitStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESWaitStopEvent* a, const BSTEventSinkTESWaitStopEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_Events_161(BSTEventSinkTESWaitStopEventPtrArray& array, BSTEventSinkTESWaitStopEvent*& key, uint32_t start, BSTEventSinkTESWaitStopEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESWaitStopEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_161

// @f4 0x14043d160
namespace ns_Find_TESObjectREFR_Events_162 {
struct BSTEventSinkTESWaitStopEvent;  // BSTEventSink<TESWaitStopEvent>

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_Events_162(BSTEventSinkTESWaitStopEventPtrArray& array, BSTEventSinkTESWaitStopEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESWaitStopEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_162

// @f4 0x14043d1b0
namespace ns_Find_TESObjectREFR_Events_163 {
struct BSTEventSinkTerminalMenuItemRunEvent;  // BSTEventSink<TerminalMenuItemRunEvent>

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalMenuItemRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TerminalMenuItemRunEvent>*, BSTEventSink<TerminalMenuItemRunEvent>*>: tells whether two items are the same.
struct BSTEventSinkTerminalMenuItemRunEventEqualFunctor {
    bool operator()(const BSTEventSinkTerminalMenuItemRunEvent* a, const BSTEventSinkTerminalMenuItemRunEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_Events_163(BSTEventSinkTerminalMenuItemRunEventPtrArray& array, BSTEventSinkTerminalMenuItemRunEvent*& key, uint32_t start, BSTEventSinkTerminalMenuItemRunEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTerminalMenuItemRunEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_163

// @f4 0x14043d200
namespace ns_Find_TESObjectREFR_Events_164 {
struct BSTEventSinkTerminalMenuItemRunEvent;  // BSTEventSink<TerminalMenuItemRunEvent>

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalMenuItemRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_Events_164(BSTEventSinkTerminalMenuItemRunEventPtrArray& array, BSTEventSinkTerminalMenuItemRunEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTerminalMenuItemRunEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_164

// @f4 0x14043d250
namespace ns_Find_TESObjectREFR_Events_165 {
struct BSTEventSinkWorkshopNPCTransferEvent;  // BSTEventSink<WorkshopNPCTransferEvent>

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshopNPCTransferEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WorkshopNPCTransferEvent>*, BSTEventSink<WorkshopNPCTransferEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshopNPCTransferEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshopNPCTransferEvent* a, const BSTEventSinkWorkshopNPCTransferEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_Events_165(BSTEventSinkWorkshopNPCTransferEventPtrArray& array, BSTEventSinkWorkshopNPCTransferEvent*& key, uint32_t start, BSTEventSinkWorkshopNPCTransferEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshopNPCTransferEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_165

// @f4 0x14043d2a0
namespace ns_Find_TESObjectREFR_Events_166 {
struct BSTEventSinkWorkshopNPCTransferEvent;  // BSTEventSink<WorkshopNPCTransferEvent>

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshopNPCTransferEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_Events_166(BSTEventSinkWorkshopNPCTransferEventPtrArray& array, BSTEventSinkWorkshopNPCTransferEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshopNPCTransferEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_166

// @f4 0x14043d2f0
namespace ns_Find_TESObjectREFR_Events_167 {
struct BSTEventSinkTESHitEvent;  // BSTEventSink<TESHitEvent>

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESHitEvent>*, BSTEventSink<TESHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESHitEvent* a, const BSTEventSinkTESHitEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_Events_167(BSTEventSinkTESHitEventPtrArray& array, BSTEventSinkTESHitEvent*& key, uint32_t start, BSTEventSinkTESHitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESHitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_167

// @f4 0x14043d340
namespace ns_Find_TESObjectREFR_Events_168 {
struct BSTEventSinkTESHitEvent;  // BSTEventSink<TESHitEvent>

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_Events_168(BSTEventSinkTESHitEventPtrArray& array, BSTEventSinkTESHitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESHitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Events_168

// @f4 0x14043d390
namespace ns_IsInArray_TESObjectREFR_Events {
struct BSTEventSinkBGSEventProcessedEvent;  // BSTEventSink<BGSEventProcessedEvent>

// BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSEventProcessedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSEventProcessedEvent>*, BSTEventSink<BGSEventProcessedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSEventProcessedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSEventProcessedEvent* a, const BSTEventSinkBGSEventProcessedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events(BSTEventSinkBGSEventProcessedEventPtrArray& array, BSTEventSinkBGSEventProcessedEvent*& key, BSTEventSinkBGSEventProcessedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSEventProcessedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events

// @f4 0x14043d3f0
namespace ns_IsInArray_TESObjectREFR_Events_2 {
struct BSTEventSinkBGSEventProcessedEvent;  // BSTEventSink<BGSEventProcessedEvent>

// BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSEventProcessedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_2(BSTEventSinkBGSEventProcessedEventPtrArray& array, BSTEventSinkBGSEventProcessedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSEventProcessedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_2

// @f4 0x14043d450
namespace ns_IsInArray_TESObjectREFR_Events_3 {
struct BSTEventSinkBGSLocationLoadedEvent;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSLocationLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSLocationLoadedEvent>*, BSTEventSink<BGSLocationLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSLocationLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSLocationLoadedEvent* a, const BSTEventSinkBGSLocationLoadedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_3(BSTEventSinkBGSLocationLoadedEventPtrArray& array, BSTEventSinkBGSLocationLoadedEvent*& key, BSTEventSinkBGSLocationLoadedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSLocationLoadedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_3

// @f4 0x14043d4b0
namespace ns_IsInArray_TESObjectREFR_Events_4 {
struct BSTEventSinkBGSLocationLoadedEvent;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSLocationLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_4(BSTEventSinkBGSLocationLoadedEventPtrArray& array, BSTEventSinkBGSLocationLoadedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSLocationLoadedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_4

// @f4 0x14043d510
namespace ns_IsInArray_TESObjectREFR_Events_5 {
struct BSTEventSinkBGSOnPlayerCompanionDismiss;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCompanionDismissPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTEventSink<BGSOnPlayerCompanionDismiss>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerCompanionDismissEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerCompanionDismiss* a, const BSTEventSinkBGSOnPlayerCompanionDismiss* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_5(BSTEventSinkBGSOnPlayerCompanionDismissPtrArray& array, BSTEventSinkBGSOnPlayerCompanionDismiss*& key, BSTEventSinkBGSOnPlayerCompanionDismissEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerCompanionDismiss**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_5

// @f4 0x14043d570
namespace ns_IsInArray_TESObjectREFR_Events_6 {
struct BSTEventSinkBGSOnPlayerCompanionDismiss;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCompanionDismissPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_6(BSTEventSinkBGSOnPlayerCompanionDismissPtrArray& array, BSTEventSinkBGSOnPlayerCompanionDismiss*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerCompanionDismiss**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_6

// @f4 0x14043d5d0
namespace ns_IsInArray_TESObjectREFR_Events_7 {
struct BSTEventSinkBGSOnPlayerCreateRobotEvent;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTEventSink<BGSOnPlayerCreateRobotEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerCreateRobotEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerCreateRobotEvent* a, const BSTEventSinkBGSOnPlayerCreateRobotEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_7(BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray& array, BSTEventSinkBGSOnPlayerCreateRobotEvent*& key, BSTEventSinkBGSOnPlayerCreateRobotEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerCreateRobotEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_7

// @f4 0x14043d630
namespace ns_IsInArray_TESObjectREFR_Events_8 {
struct BSTEventSinkBGSOnPlayerCreateRobotEvent;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_8(BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray& array, BSTEventSinkBGSOnPlayerCreateRobotEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerCreateRobotEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_8

// @f4 0x14043d690
namespace ns_IsInArray_TESObjectREFR_Events_9 {
struct BSTEventSinkBGSOnPlayerEnterVertibirdEvent;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerEnterVertibirdEvent* a, const BSTEventSinkBGSOnPlayerEnterVertibirdEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_9(BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray& array, BSTEventSinkBGSOnPlayerEnterVertibirdEvent*& key, BSTEventSinkBGSOnPlayerEnterVertibirdEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerEnterVertibirdEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_9

// @f4 0x14043d6f0
namespace ns_IsInArray_TESObjectREFR_Events_10 {
struct BSTEventSinkBGSOnPlayerEnterVertibirdEvent;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_10(BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray& array, BSTEventSinkBGSOnPlayerEnterVertibirdEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerEnterVertibirdEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_10

// @f4 0x14043d750
namespace ns_IsInArray_TESObjectREFR_Events_11 {
struct BSTEventSinkBGSOnPlayerFallLongDistances;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTEventSink<BGSOnPlayerFallLongDistances>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerFallLongDistancesEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerFallLongDistances* a, const BSTEventSinkBGSOnPlayerFallLongDistances* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_11(BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray& array, BSTEventSinkBGSOnPlayerFallLongDistances*& key, BSTEventSinkBGSOnPlayerFallLongDistancesEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerFallLongDistances**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_11

// @f4 0x14043d7b0
namespace ns_IsInArray_TESObjectREFR_Events_12 {
struct BSTEventSinkBGSOnPlayerFallLongDistances;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_12(BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray& array, BSTEventSinkBGSOnPlayerFallLongDistances*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerFallLongDistances**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_12

// @f4 0x14043d810
namespace ns_IsInArray_TESObjectREFR_Events_13 {
struct BSTEventSinkBGSOnPlayerFireWeaponEvent;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTEventSink<BGSOnPlayerFireWeaponEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerFireWeaponEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerFireWeaponEvent* a, const BSTEventSinkBGSOnPlayerFireWeaponEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_13(BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray& array, BSTEventSinkBGSOnPlayerFireWeaponEvent*& key, BSTEventSinkBGSOnPlayerFireWeaponEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerFireWeaponEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_13

// @f4 0x14043d870
namespace ns_IsInArray_TESObjectREFR_Events_14 {
struct BSTEventSinkBGSOnPlayerFireWeaponEvent;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_14(BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray& array, BSTEventSinkBGSOnPlayerFireWeaponEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerFireWeaponEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_14

// @f4 0x14043d8d0
namespace ns_IsInArray_TESObjectREFR_Events_15 {
struct BSTEventSinkBGSOnPlayerHealTeammateEvent;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTEventSink<BGSOnPlayerHealTeammateEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerHealTeammateEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerHealTeammateEvent* a, const BSTEventSinkBGSOnPlayerHealTeammateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_15(BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray& array, BSTEventSinkBGSOnPlayerHealTeammateEvent*& key, BSTEventSinkBGSOnPlayerHealTeammateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerHealTeammateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_15

// @f4 0x14043d930
namespace ns_IsInArray_TESObjectREFR_Events_16 {
struct BSTEventSinkBGSOnPlayerHealTeammateEvent;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_16(BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray& array, BSTEventSinkBGSOnPlayerHealTeammateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerHealTeammateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_16

// @f4 0x14043d990
namespace ns_IsInArray_TESObjectREFR_Events_17 {
struct BSTEventSinkBGSOnPlayerModArmorWeaponEvent;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerModArmorWeaponEvent* a, const BSTEventSinkBGSOnPlayerModArmorWeaponEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_17(BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray& array, BSTEventSinkBGSOnPlayerModArmorWeaponEvent*& key, BSTEventSinkBGSOnPlayerModArmorWeaponEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerModArmorWeaponEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_17

// @f4 0x14043d9f0
namespace ns_IsInArray_TESObjectREFR_Events_18 {
struct BSTEventSinkBGSOnPlayerModArmorWeaponEvent;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_18(BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray& array, BSTEventSinkBGSOnPlayerModArmorWeaponEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerModArmorWeaponEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_18

// @f4 0x14043da50
namespace ns_IsInArray_TESObjectREFR_Events_19 {
struct BSTEventSinkBGSOnPlayerModRobotEvent;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTEventSink<BGSOnPlayerModRobotEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerModRobotEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerModRobotEvent* a, const BSTEventSinkBGSOnPlayerModRobotEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_19(BSTEventSinkBGSOnPlayerModRobotEventPtrArray& array, BSTEventSinkBGSOnPlayerModRobotEvent*& key, BSTEventSinkBGSOnPlayerModRobotEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerModRobotEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_19

// @f4 0x14043dab0
namespace ns_IsInArray_TESObjectREFR_Events_20 {
struct BSTEventSinkBGSOnPlayerModRobotEvent;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_20(BSTEventSinkBGSOnPlayerModRobotEventPtrArray& array, BSTEventSinkBGSOnPlayerModRobotEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerModRobotEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_20

// @f4 0x14043db10
namespace ns_IsInArray_TESObjectREFR_Events_21 {
struct BSTEventSinkBGSOnPlayerSwimmingEvent;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerSwimmingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTEventSink<BGSOnPlayerSwimmingEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerSwimmingEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerSwimmingEvent* a, const BSTEventSinkBGSOnPlayerSwimmingEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_21(BSTEventSinkBGSOnPlayerSwimmingEventPtrArray& array, BSTEventSinkBGSOnPlayerSwimmingEvent*& key, BSTEventSinkBGSOnPlayerSwimmingEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerSwimmingEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_21

// @f4 0x14043db70
namespace ns_IsInArray_TESObjectREFR_Events_22 {
struct BSTEventSinkBGSOnPlayerSwimmingEvent;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerSwimmingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_22(BSTEventSinkBGSOnPlayerSwimmingEventPtrArray& array, BSTEventSinkBGSOnPlayerSwimmingEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerSwimmingEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_22

// @f4 0x14043dbd0
namespace ns_IsInArray_TESObjectREFR_Events_23 {
struct BSTEventSinkBGSOnPlayerUseWorkBenchEvent;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerUseWorkBenchEvent* a, const BSTEventSinkBGSOnPlayerUseWorkBenchEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_23(BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray& array, BSTEventSinkBGSOnPlayerUseWorkBenchEvent*& key, BSTEventSinkBGSOnPlayerUseWorkBenchEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerUseWorkBenchEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_23

// @f4 0x14043dc30
namespace ns_IsInArray_TESObjectREFR_Events_24 {
struct BSTEventSinkBGSOnPlayerUseWorkBenchEvent;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_24(BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray& array, BSTEventSinkBGSOnPlayerUseWorkBenchEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerUseWorkBenchEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_24

// @f4 0x14043dc90
namespace ns_IsInArray_TESObjectREFR_Events_25 {
struct BSTEventSinkBGSOnSpeechChallengeAvailable;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTEventSink<BGSOnSpeechChallengeAvailable>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnSpeechChallengeAvailableEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnSpeechChallengeAvailable* a, const BSTEventSinkBGSOnSpeechChallengeAvailable* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_25(BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray& array, BSTEventSinkBGSOnSpeechChallengeAvailable*& key, BSTEventSinkBGSOnSpeechChallengeAvailableEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnSpeechChallengeAvailable**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_25

// @f4 0x14043dcf0
namespace ns_IsInArray_TESObjectREFR_Events_26 {
struct BSTEventSinkBGSOnSpeechChallengeAvailable;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_26(BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray& array, BSTEventSinkBGSOnSpeechChallengeAvailable*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnSpeechChallengeAvailable**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_26

// @f4 0x14043dd50
namespace ns_IsInArray_TESObjectREFR_Events_27 {
struct BSTEventSinkBGSRadiationDamageEvent;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSRadiationDamageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSRadiationDamageEvent>*, BSTEventSink<BGSRadiationDamageEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSRadiationDamageEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSRadiationDamageEvent* a, const BSTEventSinkBGSRadiationDamageEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_27(BSTEventSinkBGSRadiationDamageEventPtrArray& array, BSTEventSinkBGSRadiationDamageEvent*& key, BSTEventSinkBGSRadiationDamageEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSRadiationDamageEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_27

// @f4 0x14043ddb0
namespace ns_IsInArray_TESObjectREFR_Events_28 {
struct BSTEventSinkBGSRadiationDamageEvent;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSRadiationDamageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_28(BSTEventSinkBGSRadiationDamageEventPtrArray& array, BSTEventSinkBGSRadiationDamageEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSRadiationDamageEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_28

// @f4 0x14043de10
namespace ns_IsInArray_TESObjectREFR_Events_29 {
struct BSTEventSinkHolotapeChatterEvent;  // BSTEventSink<HolotapeChatterEvent>

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeChatterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HolotapeChatterEvent>*, BSTEventSink<HolotapeChatterEvent>*>: tells whether two items are the same.
struct BSTEventSinkHolotapeChatterEventEqualFunctor {
    bool operator()(const BSTEventSinkHolotapeChatterEvent* a, const BSTEventSinkHolotapeChatterEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_29(BSTEventSinkHolotapeChatterEventPtrArray& array, BSTEventSinkHolotapeChatterEvent*& key, BSTEventSinkHolotapeChatterEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHolotapeChatterEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_29

// @f4 0x14043de70
namespace ns_IsInArray_TESObjectREFR_Events_30 {
struct BSTEventSinkHolotapeChatterEvent;  // BSTEventSink<HolotapeChatterEvent>

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeChatterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_30(BSTEventSinkHolotapeChatterEventPtrArray& array, BSTEventSinkHolotapeChatterEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHolotapeChatterEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_30

// @f4 0x14043ded0
namespace ns_IsInArray_TESObjectREFR_Events_31 {
struct BSTEventSinkHolotapePlayEvent;  // BSTEventSink<HolotapePlayEvent>

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapePlayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HolotapePlayEvent>*, BSTEventSink<HolotapePlayEvent>*>: tells whether two items are the same.
struct BSTEventSinkHolotapePlayEventEqualFunctor {
    bool operator()(const BSTEventSinkHolotapePlayEvent* a, const BSTEventSinkHolotapePlayEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_31(BSTEventSinkHolotapePlayEventPtrArray& array, BSTEventSinkHolotapePlayEvent*& key, BSTEventSinkHolotapePlayEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHolotapePlayEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_31

// @f4 0x14043df30
namespace ns_IsInArray_TESObjectREFR_Events_32 {
struct BSTEventSinkHolotapePlayEvent;  // BSTEventSink<HolotapePlayEvent>

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapePlayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_32(BSTEventSinkHolotapePlayEventPtrArray& array, BSTEventSinkHolotapePlayEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHolotapePlayEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_32

// @f4 0x14043df90
namespace ns_IsInArray_TESObjectREFR_Events_33 {
struct BSTEventSinkTESActivateEvent;  // BSTEventSink<TESActivateEvent>

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActivateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESActivateEvent>*, BSTEventSink<TESActivateEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESActivateEventEqualFunctor {
    bool operator()(const BSTEventSinkTESActivateEvent* a, const BSTEventSinkTESActivateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_33(BSTEventSinkTESActivateEventPtrArray& array, BSTEventSinkTESActivateEvent*& key, BSTEventSinkTESActivateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESActivateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_33

// @f4 0x14043dff0
namespace ns_IsInArray_TESObjectREFR_Events_34 {
struct BSTEventSinkTESActivateEvent;  // BSTEventSink<TESActivateEvent>

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActivateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_34(BSTEventSinkTESActivateEventPtrArray& array, BSTEventSinkTESActivateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESActivateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_34

// @f4 0x14043e050
namespace ns_IsInArray_TESObjectREFR_Events_35 {
struct BSTEventSinkTESActiveEffectApplyRemoveEvent;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTEventSink<TESActiveEffectApplyRemoveEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESActiveEffectApplyRemoveEventEqualFunctor {
    bool operator()(const BSTEventSinkTESActiveEffectApplyRemoveEvent* a, const BSTEventSinkTESActiveEffectApplyRemoveEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_35(BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray& array, BSTEventSinkTESActiveEffectApplyRemoveEvent*& key, BSTEventSinkTESActiveEffectApplyRemoveEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESActiveEffectApplyRemoveEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_35

// @f4 0x14043e0b0
namespace ns_IsInArray_TESObjectREFR_Events_36 {
struct BSTEventSinkTESActiveEffectApplyRemoveEvent;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_36(BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray& array, BSTEventSinkTESActiveEffectApplyRemoveEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESActiveEffectApplyRemoveEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_36

// @f4 0x14043e110
namespace ns_IsInArray_TESObjectREFR_Events_37 {
struct BSTEventSinkTESActorLocationChangeEvent;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActorLocationChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESActorLocationChangeEvent>*, BSTEventSink<TESActorLocationChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESActorLocationChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkTESActorLocationChangeEvent* a, const BSTEventSinkTESActorLocationChangeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_37(BSTEventSinkTESActorLocationChangeEventPtrArray& array, BSTEventSinkTESActorLocationChangeEvent*& key, BSTEventSinkTESActorLocationChangeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESActorLocationChangeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_37

// @f4 0x14043e170
namespace ns_IsInArray_TESObjectREFR_Events_38 {
struct BSTEventSinkTESActorLocationChangeEvent;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActorLocationChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_38(BSTEventSinkTESActorLocationChangeEventPtrArray& array, BSTEventSinkTESActorLocationChangeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESActorLocationChangeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_38

// @f4 0x14043e1d0
namespace ns_IsInArray_TESObjectREFR_Events_39 {
struct BSTEventSinkTESBookReadEvent;  // BSTEventSink<TESBookReadEvent>

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESBookReadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESBookReadEvent>*, BSTEventSink<TESBookReadEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESBookReadEventEqualFunctor {
    bool operator()(const BSTEventSinkTESBookReadEvent* a, const BSTEventSinkTESBookReadEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_39(BSTEventSinkTESBookReadEventPtrArray& array, BSTEventSinkTESBookReadEvent*& key, BSTEventSinkTESBookReadEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESBookReadEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_39

// @f4 0x14043e230
namespace ns_IsInArray_TESObjectREFR_Events_40 {
struct BSTEventSinkTESBookReadEvent;  // BSTEventSink<TESBookReadEvent>

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESBookReadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_40(BSTEventSinkTESBookReadEventPtrArray& array, BSTEventSinkTESBookReadEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESBookReadEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_40

// @f4 0x14043e290
namespace ns_IsInArray_TESObjectREFR_Events_41 {
struct BSTEventSinkTESCellAttachDetachEvent;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCellAttachDetachEvent>*, BSTEventSink<TESCellAttachDetachEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCellAttachDetachEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCellAttachDetachEvent* a, const BSTEventSinkTESCellAttachDetachEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_41(BSTEventSinkTESCellAttachDetachEventPtrArray& array, BSTEventSinkTESCellAttachDetachEvent*& key, BSTEventSinkTESCellAttachDetachEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCellAttachDetachEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_41

// @f4 0x14043e2f0
namespace ns_IsInArray_TESObjectREFR_Events_42 {
struct BSTEventSinkTESCellAttachDetachEvent;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_42(BSTEventSinkTESCellAttachDetachEventPtrArray& array, BSTEventSinkTESCellAttachDetachEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCellAttachDetachEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_42

// @f4 0x14043e350
namespace ns_IsInArray_TESObjectREFR_Events_43 {
struct BSTEventSinkTESCellFullyLoadedEvent;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellFullyLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCellFullyLoadedEvent>*, BSTEventSink<TESCellFullyLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCellFullyLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCellFullyLoadedEvent* a, const BSTEventSinkTESCellFullyLoadedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_43(BSTEventSinkTESCellFullyLoadedEventPtrArray& array, BSTEventSinkTESCellFullyLoadedEvent*& key, BSTEventSinkTESCellFullyLoadedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCellFullyLoadedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_43

// @f4 0x14043e3b0
namespace ns_IsInArray_TESObjectREFR_Events_44 {
struct BSTEventSinkTESCellFullyLoadedEvent;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellFullyLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_44(BSTEventSinkTESCellFullyLoadedEventPtrArray& array, BSTEventSinkTESCellFullyLoadedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCellFullyLoadedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_44

// @f4 0x14043e410
namespace ns_IsInArray_TESObjectREFR_Events_45 {
struct BSTEventSinkTESCellReadyToApplyDecalsEvent;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTEventSink<TESCellReadyToApplyDecalsEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCellReadyToApplyDecalsEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCellReadyToApplyDecalsEvent* a, const BSTEventSinkTESCellReadyToApplyDecalsEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_45(BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray& array, BSTEventSinkTESCellReadyToApplyDecalsEvent*& key, BSTEventSinkTESCellReadyToApplyDecalsEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCellReadyToApplyDecalsEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_45

// @f4 0x14043e470
namespace ns_IsInArray_TESObjectREFR_Events_46 {
struct BSTEventSinkTESCellReadyToApplyDecalsEvent;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_46(BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray& array, BSTEventSinkTESCellReadyToApplyDecalsEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCellReadyToApplyDecalsEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_46

// @f4 0x14043e4d0
namespace ns_IsInArray_TESObjectREFR_Events_47 {
struct BSTEventSinkTESCombatEvent;  // BSTEventSink<TESCombatEvent>

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCombatEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCombatEvent>*, BSTEventSink<TESCombatEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCombatEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCombatEvent* a, const BSTEventSinkTESCombatEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_47(BSTEventSinkTESCombatEventPtrArray& array, BSTEventSinkTESCombatEvent*& key, BSTEventSinkTESCombatEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCombatEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_47

// @f4 0x14043e530
namespace ns_IsInArray_TESObjectREFR_Events_48 {
struct BSTEventSinkTESCombatEvent;  // BSTEventSink<TESCombatEvent>

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCombatEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_48(BSTEventSinkTESCombatEventPtrArray& array, BSTEventSinkTESCombatEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCombatEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_48

// @f4 0x14043e590
namespace ns_IsInArray_TESObjectREFR_Events_49 {
struct BSTEventSinkTESCommandModeCompleteCommandEvent;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeCompleteCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTEventSink<TESCommandModeCompleteCommandEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeCompleteCommandEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeCompleteCommandEvent* a, const BSTEventSinkTESCommandModeCompleteCommandEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_49(BSTEventSinkTESCommandModeCompleteCommandEventPtrArray& array, BSTEventSinkTESCommandModeCompleteCommandEvent*& key, BSTEventSinkTESCommandModeCompleteCommandEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCommandModeCompleteCommandEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_49

// @f4 0x14043e5f0
namespace ns_IsInArray_TESObjectREFR_Events_50 {
struct BSTEventSinkTESCommandModeCompleteCommandEvent;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeCompleteCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_50(BSTEventSinkTESCommandModeCompleteCommandEventPtrArray& array, BSTEventSinkTESCommandModeCompleteCommandEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeCompleteCommandEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_50

// @f4 0x14043e650
namespace ns_IsInArray_TESObjectREFR_Events_51 {
struct BSTEventSinkTESCommandModeEnterEvent;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeEnterEvent>*, BSTEventSink<TESCommandModeEnterEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeEnterEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeEnterEvent* a, const BSTEventSinkTESCommandModeEnterEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_51(BSTEventSinkTESCommandModeEnterEventPtrArray& array, BSTEventSinkTESCommandModeEnterEvent*& key, BSTEventSinkTESCommandModeEnterEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCommandModeEnterEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_51

// @f4 0x14043e6b0
namespace ns_IsInArray_TESObjectREFR_Events_52 {
struct BSTEventSinkTESCommandModeEnterEvent;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_52(BSTEventSinkTESCommandModeEnterEventPtrArray& array, BSTEventSinkTESCommandModeEnterEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeEnterEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_52

// @f4 0x14043e710
namespace ns_IsInArray_TESObjectREFR_Events_53 {
struct BSTEventSinkTESCommandModeExitEvent;  // BSTEventSink<TESCommandModeExitEvent>

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeExitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeExitEvent>*, BSTEventSink<TESCommandModeExitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeExitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeExitEvent* a, const BSTEventSinkTESCommandModeExitEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_53(BSTEventSinkTESCommandModeExitEventPtrArray& array, BSTEventSinkTESCommandModeExitEvent*& key, BSTEventSinkTESCommandModeExitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCommandModeExitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_53

// @f4 0x14043e770
namespace ns_IsInArray_TESObjectREFR_Events_54 {
struct BSTEventSinkTESCommandModeExitEvent;  // BSTEventSink<TESCommandModeExitEvent>

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeExitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_54(BSTEventSinkTESCommandModeExitEventPtrArray& array, BSTEventSinkTESCommandModeExitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeExitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_54

// @f4 0x14043e7d0
namespace ns_IsInArray_TESObjectREFR_Events_55 {
struct BSTEventSinkTESCommandModeGiveCommandEvent;  // BSTEventSink<TESCommandModeGiveCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeGiveCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTEventSink<TESCommandModeGiveCommandEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeGiveCommandEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeGiveCommandEvent* a, const BSTEventSinkTESCommandModeGiveCommandEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_55(BSTEventSinkTESCommandModeGiveCommandEventPtrArray& array, BSTEventSinkTESCommandModeGiveCommandEvent*& key, BSTEventSinkTESCommandModeGiveCommandEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCommandModeGiveCommandEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_55

// @f4 0x14043e830
namespace ns_IsInArray_TESObjectREFR_Events_56 {
struct BSTEventSinkTESCommandModeGiveCommandEvent;  // BSTEventSink<TESCommandModeGiveCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeGiveCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_56(BSTEventSinkTESCommandModeGiveCommandEventPtrArray& array, BSTEventSinkTESCommandModeGiveCommandEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeGiveCommandEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_56

// @f4 0x14043e890
namespace ns_IsInArray_TESObjectREFR_Events_57 {
struct BSTEventSinkTESConsciousnessEvent;  // BSTEventSink<TESConsciousnessEvent>

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESConsciousnessEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESConsciousnessEvent>*, BSTEventSink<TESConsciousnessEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESConsciousnessEventEqualFunctor {
    bool operator()(const BSTEventSinkTESConsciousnessEvent* a, const BSTEventSinkTESConsciousnessEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_57(BSTEventSinkTESConsciousnessEventPtrArray& array, BSTEventSinkTESConsciousnessEvent*& key, BSTEventSinkTESConsciousnessEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESConsciousnessEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_57

// @f4 0x14043e8f0
namespace ns_IsInArray_TESObjectREFR_Events_58 {
struct BSTEventSinkTESConsciousnessEvent;  // BSTEventSink<TESConsciousnessEvent>

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESConsciousnessEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_58(BSTEventSinkTESConsciousnessEventPtrArray& array, BSTEventSinkTESConsciousnessEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESConsciousnessEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_58

// @f4 0x14043e950
namespace ns_IsInArray_TESObjectREFR_Events_59 {
struct HeapAllocator64 // src: reasoned
{
    uint64_t* data;
    uint32_t capacity;
};

struct SmallSetArray64 // src: reasoned
{
    HeapAllocator64 allocator;
    uint32_t size;

    bool IsInArray_TESObjectREFR_Events_59( const uint64_t& item ) const;
};

bool SmallSetArray64::IsInArray_TESObjectREFR_Events_59( const uint64_t& item ) const
{
    int32_t found = -1;
    uint32_t count = size;
    for ( uint32_t i = 0; i < count; ++i )
    {
        if ( found != -1 )
        {
            break;
        }
        if ( allocator.data[i] == item )
        {
            found = static_cast<int32_t>( i );
        }
    }
    return found != -1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_59

// @f4 0x14043e9b0
namespace ns_IsInArray_TESObjectREFR_Events_60 {
struct BSTEventSinkTESContainerChangedEvent;  // BSTEventSink<TESContainerChangedEvent>

// BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESContainerChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_60(BSTEventSinkTESContainerChangedEventPtrArray& array, BSTEventSinkTESContainerChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESContainerChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_60

// @f4 0x14043ea10
namespace ns_IsInArray_TESObjectREFR_Events_61 {
struct BSTEventSinkTESDeathEvent;  // BSTEventSink<TESDeathEvent>

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDeathEvent>*, BSTEventSink<TESDeathEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDeathEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDeathEvent* a, const BSTEventSinkTESDeathEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_61(BSTEventSinkTESDeathEventPtrArray& array, BSTEventSinkTESDeathEvent*& key, BSTEventSinkTESDeathEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESDeathEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_61

// @f4 0x14043ea70
namespace ns_IsInArray_TESObjectREFR_Events_62 {
struct BSTEventSinkTESDeathEvent;  // BSTEventSink<TESDeathEvent>

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_62(BSTEventSinkTESDeathEventPtrArray& array, BSTEventSinkTESDeathEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDeathEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_62

// @f4 0x14043ead0
namespace ns_IsInArray_TESObjectREFR_Events_63 {
struct BSTEventSinkTESDeferredKillEvent;  // BSTEventSink<TESDeferredKillEvent>

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeferredKillEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDeferredKillEvent>*, BSTEventSink<TESDeferredKillEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDeferredKillEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDeferredKillEvent* a, const BSTEventSinkTESDeferredKillEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_63(BSTEventSinkTESDeferredKillEventPtrArray& array, BSTEventSinkTESDeferredKillEvent*& key, BSTEventSinkTESDeferredKillEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESDeferredKillEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_63

// @f4 0x14043eb30
namespace ns_IsInArray_TESObjectREFR_Events_64 {
struct BSTEventSinkTESDeferredKillEvent;  // BSTEventSink<TESDeferredKillEvent>

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeferredKillEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_64(BSTEventSinkTESDeferredKillEventPtrArray& array, BSTEventSinkTESDeferredKillEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDeferredKillEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_64

// @f4 0x14043eb90
namespace ns_IsInArray_TESObjectREFR_Events_65 {
struct BSTEventSinkTESDestructionStageChangedEvent;  // BSTEventSink<TESDestructionStageChangedEvent>

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDestructionStageChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDestructionStageChangedEvent>*, BSTEventSink<TESDestructionStageChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDestructionStageChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDestructionStageChangedEvent* a, const BSTEventSinkTESDestructionStageChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_65(BSTEventSinkTESDestructionStageChangedEventPtrArray& array, BSTEventSinkTESDestructionStageChangedEvent*& key, BSTEventSinkTESDestructionStageChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESDestructionStageChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_65

// @f4 0x14043ebf0
namespace ns_IsInArray_TESObjectREFR_Events_66 {
struct BSTEventSinkTESDestructionStageChangedEvent;  // BSTEventSink<TESDestructionStageChangedEvent>

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDestructionStageChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_66(BSTEventSinkTESDestructionStageChangedEventPtrArray& array, BSTEventSinkTESDestructionStageChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDestructionStageChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_66

// @f4 0x14043ec50
namespace ns_IsInArray_TESObjectREFR_Events_67 {
struct BSTEventSinkTESEnterBleedoutEvent;  // BSTEventSink<TESEnterBleedoutEvent>

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterBleedoutEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEnterBleedoutEvent>*, BSTEventSink<TESEnterBleedoutEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEnterBleedoutEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEnterBleedoutEvent* a, const BSTEventSinkTESEnterBleedoutEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_67(BSTEventSinkTESEnterBleedoutEventPtrArray& array, BSTEventSinkTESEnterBleedoutEvent*& key, BSTEventSinkTESEnterBleedoutEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESEnterBleedoutEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_67

// @f4 0x14043ecb0
namespace ns_IsInArray_TESObjectREFR_Events_68 {
struct BSTEventSinkTESEnterBleedoutEvent;  // BSTEventSink<TESEnterBleedoutEvent>

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterBleedoutEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_68(BSTEventSinkTESEnterBleedoutEventPtrArray& array, BSTEventSinkTESEnterBleedoutEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEnterBleedoutEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_68

// @f4 0x14043ed10
namespace ns_IsInArray_TESObjectREFR_Events_69 {
struct BSTEventSinkTESEnterSneakingEvent;  // BSTEventSink<TESEnterSneakingEvent>

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterSneakingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEnterSneakingEvent>*, BSTEventSink<TESEnterSneakingEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEnterSneakingEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEnterSneakingEvent* a, const BSTEventSinkTESEnterSneakingEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_69(BSTEventSinkTESEnterSneakingEventPtrArray& array, BSTEventSinkTESEnterSneakingEvent*& key, BSTEventSinkTESEnterSneakingEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESEnterSneakingEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_69

// @f4 0x14043ed70
namespace ns_IsInArray_TESObjectREFR_Events_70 {
struct BSTEventSinkTESEnterSneakingEvent;  // BSTEventSink<TESEnterSneakingEvent>

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterSneakingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_70(BSTEventSinkTESEnterSneakingEventPtrArray& array, BSTEventSinkTESEnterSneakingEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEnterSneakingEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_70

// @f4 0x14043edd0
namespace ns_IsInArray_TESObjectREFR_Events_71 {
struct BSTEventSinkTESEquipEvent;  // BSTEventSink<TESEquipEvent>

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEquipEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEquipEvent>*, BSTEventSink<TESEquipEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEquipEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEquipEvent* a, const BSTEventSinkTESEquipEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_71(BSTEventSinkTESEquipEventPtrArray& array, BSTEventSinkTESEquipEvent*& key, BSTEventSinkTESEquipEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESEquipEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_71

// @f4 0x14043ee30
namespace ns_IsInArray_TESObjectREFR_Events_72 {
struct BSTEventSinkTESEquipEvent;  // BSTEventSink<TESEquipEvent>

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEquipEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_72(BSTEventSinkTESEquipEventPtrArray& array, BSTEventSinkTESEquipEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEquipEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_72

// @f4 0x14043ee90
namespace ns_IsInArray_TESObjectREFR_Events_73 {
struct BSTEventSinkTESEscortWaitStartEvent;  // BSTEventSink<TESEscortWaitStartEvent>

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEscortWaitStartEvent>*, BSTEventSink<TESEscortWaitStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEscortWaitStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEscortWaitStartEvent* a, const BSTEventSinkTESEscortWaitStartEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_73(BSTEventSinkTESEscortWaitStartEventPtrArray& array, BSTEventSinkTESEscortWaitStartEvent*& key, BSTEventSinkTESEscortWaitStartEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESEscortWaitStartEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_73

// @f4 0x14043eef0
namespace ns_IsInArray_TESObjectREFR_Events_74 {
struct BSTEventSinkTESEscortWaitStartEvent;  // BSTEventSink<TESEscortWaitStartEvent>

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_74(BSTEventSinkTESEscortWaitStartEventPtrArray& array, BSTEventSinkTESEscortWaitStartEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEscortWaitStartEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_74

// @f4 0x14043ef50
namespace ns_IsInArray_TESObjectREFR_Events_75 {
struct BSTEventSinkTESEscortWaitStopEvent;  // BSTEventSink<TESEscortWaitStopEvent>

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEscortWaitStopEvent>*, BSTEventSink<TESEscortWaitStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEscortWaitStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEscortWaitStopEvent* a, const BSTEventSinkTESEscortWaitStopEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_75(BSTEventSinkTESEscortWaitStopEventPtrArray& array, BSTEventSinkTESEscortWaitStopEvent*& key, BSTEventSinkTESEscortWaitStopEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESEscortWaitStopEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_75

// @f4 0x14043efb0
namespace ns_IsInArray_TESObjectREFR_Events_76 {
struct BSTEventSinkTESEscortWaitStopEvent;  // BSTEventSink<TESEscortWaitStopEvent>

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_76(BSTEventSinkTESEscortWaitStopEventPtrArray& array, BSTEventSinkTESEscortWaitStopEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEscortWaitStopEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_76

// @f4 0x14043f010
namespace ns_IsInArray_TESObjectREFR_Events_77 {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESExitFurnitureEvent>*, BSTEventSink<TESExitFurnitureEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESExitFurnitureEventEqualFunctor {
    bool operator()(const BSTEventSinkTESExitFurnitureEvent* a, const BSTEventSinkTESExitFurnitureEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_77(BSTEventSinkTESExitFurnitureEventPtrArray& array, BSTEventSinkTESExitFurnitureEvent*& key, BSTEventSinkTESExitFurnitureEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESExitFurnitureEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_77

// @f4 0x14043f070
namespace ns_IsInArray_TESObjectREFR_Events_78 {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_78(BSTEventSinkTESExitFurnitureEventPtrArray& array, BSTEventSinkTESExitFurnitureEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESExitFurnitureEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_78

// @f4 0x14043f0d0
namespace ns_IsInArray_TESObjectREFR_Events_79 {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFormDeleteEvent>*, BSTEventSink<TESFormDeleteEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFormDeleteEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFormDeleteEvent* a, const BSTEventSinkTESFormDeleteEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_79(BSTEventSinkTESFormDeleteEventPtrArray& array, BSTEventSinkTESFormDeleteEvent*& key, BSTEventSinkTESFormDeleteEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESFormDeleteEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_79

// @f4 0x14043f130
namespace ns_IsInArray_TESObjectREFR_Events_80 {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_80(BSTEventSinkTESFormDeleteEventPtrArray& array, BSTEventSinkTESFormDeleteEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFormDeleteEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_80

// @f4 0x14043f190
namespace ns_IsInArray_TESObjectREFR_Events_81 {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFormIDRemapEvent>*, BSTEventSink<TESFormIDRemapEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFormIDRemapEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFormIDRemapEvent* a, const BSTEventSinkTESFormIDRemapEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_81(BSTEventSinkTESFormIDRemapEventPtrArray& array, BSTEventSinkTESFormIDRemapEvent*& key, BSTEventSinkTESFormIDRemapEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESFormIDRemapEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_81

// @f4 0x14043f1f0
namespace ns_IsInArray_TESObjectREFR_Events_82 {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_82(BSTEventSinkTESFormIDRemapEventPtrArray& array, BSTEventSinkTESFormIDRemapEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFormIDRemapEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_82

// @f4 0x14043f250
namespace ns_IsInArray_TESObjectREFR_Events_83 {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFurnitureEvent>*, BSTEventSink<TESFurnitureEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFurnitureEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFurnitureEvent* a, const BSTEventSinkTESFurnitureEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_83(BSTEventSinkTESFurnitureEventPtrArray& array, BSTEventSinkTESFurnitureEvent*& key, BSTEventSinkTESFurnitureEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESFurnitureEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_83

// @f4 0x14043f2b0
namespace ns_IsInArray_TESObjectREFR_Events_84 {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_84(BSTEventSinkTESFurnitureEventPtrArray& array, BSTEventSinkTESFurnitureEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFurnitureEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_84

// @f4 0x14043f310
namespace ns_IsInArray_TESObjectREFR_Events_85 {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESGrabReleaseEvent>*, BSTEventSink<TESGrabReleaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESGrabReleaseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESGrabReleaseEvent* a, const BSTEventSinkTESGrabReleaseEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_85(BSTEventSinkTESGrabReleaseEventPtrArray& array, BSTEventSinkTESGrabReleaseEvent*& key, BSTEventSinkTESGrabReleaseEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESGrabReleaseEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_85

// @f4 0x14043f370
namespace ns_IsInArray_TESObjectREFR_Events_86 {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_86(BSTEventSinkTESGrabReleaseEventPtrArray& array, BSTEventSinkTESGrabReleaseEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESGrabReleaseEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_86

// @f4 0x14043f3d0
namespace ns_IsInArray_TESObjectREFR_Events_87 {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESInitScriptEvent>*, BSTEventSink<TESInitScriptEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESInitScriptEventEqualFunctor {
    bool operator()(const BSTEventSinkTESInitScriptEvent* a, const BSTEventSinkTESInitScriptEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_87(BSTEventSinkTESInitScriptEventPtrArray& array, BSTEventSinkTESInitScriptEvent*& key, BSTEventSinkTESInitScriptEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESInitScriptEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_87

// @f4 0x14043f430
namespace ns_IsInArray_TESObjectREFR_Events_88 {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_88(BSTEventSinkTESInitScriptEventPtrArray& array, BSTEventSinkTESInitScriptEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESInitScriptEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_88

// @f4 0x14043f490
namespace ns_IsInArray_TESObjectREFR_Events_89 {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLimbCrippleEvent>*, BSTEventSink<TESLimbCrippleEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLimbCrippleEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLimbCrippleEvent* a, const BSTEventSinkTESLimbCrippleEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_89(BSTEventSinkTESLimbCrippleEventPtrArray& array, BSTEventSinkTESLimbCrippleEvent*& key, BSTEventSinkTESLimbCrippleEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLimbCrippleEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_89

// @f4 0x14043f4f0
namespace ns_IsInArray_TESObjectREFR_Events_90 {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_90(BSTEventSinkTESLimbCrippleEventPtrArray& array, BSTEventSinkTESLimbCrippleEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLimbCrippleEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_90

// @f4 0x14043f550
namespace ns_IsInArray_TESObjectREFR_Events_91 {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLoadGameEvent>*, BSTEventSink<TESLoadGameEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLoadGameEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLoadGameEvent* a, const BSTEventSinkTESLoadGameEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_91(BSTEventSinkTESLoadGameEventPtrArray& array, BSTEventSinkTESLoadGameEvent*& key, BSTEventSinkTESLoadGameEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLoadGameEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_91

// @f4 0x14043f5b0
namespace ns_IsInArray_TESObjectREFR_Events_92 {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_92(BSTEventSinkTESLoadGameEventPtrArray& array, BSTEventSinkTESLoadGameEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLoadGameEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_92

// @f4 0x14043f610
namespace ns_IsInArray_TESObjectREFR_Events_93 {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLocationClearedEvent>*, BSTEventSink<TESLocationClearedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLocationClearedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLocationClearedEvent* a, const BSTEventSinkTESLocationClearedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_93(BSTEventSinkTESLocationClearedEventPtrArray& array, BSTEventSinkTESLocationClearedEvent*& key, BSTEventSinkTESLocationClearedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLocationClearedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_93

// @f4 0x14043f670
namespace ns_IsInArray_TESObjectREFR_Events_94 {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_94(BSTEventSinkTESLocationClearedEventPtrArray& array, BSTEventSinkTESLocationClearedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLocationClearedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_94

// @f4 0x14043f6d0
namespace ns_IsInArray_TESObjectREFR_Events_95 {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLockChangedEvent>*, BSTEventSink<TESLockChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLockChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLockChangedEvent* a, const BSTEventSinkTESLockChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_95(BSTEventSinkTESLockChangedEventPtrArray& array, BSTEventSinkTESLockChangedEvent*& key, BSTEventSinkTESLockChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLockChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_95

// @f4 0x14043f730
namespace ns_IsInArray_TESObjectREFR_Events_96 {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_96(BSTEventSinkTESLockChangedEventPtrArray& array, BSTEventSinkTESLockChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLockChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_96

// @f4 0x14043f790
namespace ns_IsInArray_TESObjectREFR_Events_97 {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESMagicEffectApplyEvent>*, BSTEventSink<TESMagicEffectApplyEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESMagicEffectApplyEventEqualFunctor {
    bool operator()(const BSTEventSinkTESMagicEffectApplyEvent* a, const BSTEventSinkTESMagicEffectApplyEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_97(BSTEventSinkTESMagicEffectApplyEventPtrArray& array, BSTEventSinkTESMagicEffectApplyEvent*& key, BSTEventSinkTESMagicEffectApplyEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESMagicEffectApplyEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_97

// @f4 0x14043f7f0
namespace ns_IsInArray_TESObjectREFR_Events_98 {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_98(BSTEventSinkTESMagicEffectApplyEventPtrArray& array, BSTEventSinkTESMagicEffectApplyEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESMagicEffectApplyEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_98

// @f4 0x14043f850
namespace ns_IsInArray_TESObjectREFR_Events_99 {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESMagicWardHitEvent>*, BSTEventSink<TESMagicWardHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESMagicWardHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESMagicWardHitEvent* a, const BSTEventSinkTESMagicWardHitEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_99(BSTEventSinkTESMagicWardHitEventPtrArray& array, BSTEventSinkTESMagicWardHitEvent*& key, BSTEventSinkTESMagicWardHitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESMagicWardHitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_99

// @f4 0x14043f8b0
namespace ns_IsInArray_TESObjectREFR_Events_100 {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_100(BSTEventSinkTESMagicWardHitEventPtrArray& array, BSTEventSinkTESMagicWardHitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESMagicWardHitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_100

// @f4 0x14043f910
namespace ns_IsInArray_TESObjectREFR_Events_101 {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESObjectLoadedEvent>*, BSTEventSink<TESObjectLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESObjectLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESObjectLoadedEvent* a, const BSTEventSinkTESObjectLoadedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_101(BSTEventSinkTESObjectLoadedEventPtrArray& array, BSTEventSinkTESObjectLoadedEvent*& key, BSTEventSinkTESObjectLoadedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESObjectLoadedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_101

// @f4 0x14043f970
namespace ns_IsInArray_TESObjectREFR_Events_102 {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_102(BSTEventSinkTESObjectLoadedEventPtrArray& array, BSTEventSinkTESObjectLoadedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESObjectLoadedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_102

// @f4 0x14043f9d0
namespace ns_IsInArray_TESObjectREFR_Events_103 {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTEventSink<TESObjectREFRTranslationEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESObjectREFRTranslationEventEqualFunctor {
    bool operator()(const BSTEventSinkTESObjectREFRTranslationEvent* a, const BSTEventSinkTESObjectREFRTranslationEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_103(BSTEventSinkTESObjectREFRTranslationEventPtrArray& array, BSTEventSinkTESObjectREFRTranslationEvent*& key, BSTEventSinkTESObjectREFRTranslationEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESObjectREFRTranslationEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_103

// @f4 0x14043fa30
namespace ns_IsInArray_TESObjectREFR_Events_104 {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_104(BSTEventSinkTESObjectREFRTranslationEventPtrArray& array, BSTEventSinkTESObjectREFRTranslationEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESObjectREFRTranslationEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_104

// @f4 0x14043fa90
namespace ns_IsInArray_TESObjectREFR_Events_105 {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTEventSink<TESOnPCDialogueTargetEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESOnPCDialogueTargetEventEqualFunctor {
    bool operator()(const BSTEventSinkTESOnPCDialogueTargetEvent* a, const BSTEventSinkTESOnPCDialogueTargetEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_105(BSTEventSinkTESOnPCDialogueTargetEventPtrArray& array, BSTEventSinkTESOnPCDialogueTargetEvent*& key, BSTEventSinkTESOnPCDialogueTargetEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESOnPCDialogueTargetEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_105

// @f4 0x14043faf0
namespace ns_IsInArray_TESObjectREFR_Events_106 {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_106(BSTEventSinkTESOnPCDialogueTargetEventPtrArray& array, BSTEventSinkTESOnPCDialogueTargetEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESOnPCDialogueTargetEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_106

// @f4 0x14043fb50
namespace ns_IsInArray_TESObjectREFR_Events_107 {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESOpenCloseEvent>*, BSTEventSink<TESOpenCloseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESOpenCloseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESOpenCloseEvent* a, const BSTEventSinkTESOpenCloseEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_107(BSTEventSinkTESOpenCloseEventPtrArray& array, BSTEventSinkTESOpenCloseEvent*& key, BSTEventSinkTESOpenCloseEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESOpenCloseEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_107

// @f4 0x14043fbb0
namespace ns_IsInArray_TESObjectREFR_Events_108 {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_108(BSTEventSinkTESOpenCloseEventPtrArray& array, BSTEventSinkTESOpenCloseEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESOpenCloseEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_108

// @f4 0x14043fc10
namespace ns_IsInArray_TESObjectREFR_Events_109 {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPackageEvent>*, BSTEventSink<TESPackageEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPackageEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPackageEvent* a, const BSTEventSinkTESPackageEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_109(BSTEventSinkTESPackageEventPtrArray& array, BSTEventSinkTESPackageEvent*& key, BSTEventSinkTESPackageEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPackageEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_109

// @f4 0x14043fc70
namespace ns_IsInArray_TESObjectREFR_Events_110 {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_110(BSTEventSinkTESPackageEventPtrArray& array, BSTEventSinkTESPackageEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPackageEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_110

// @f4 0x14043fcd0
namespace ns_IsInArray_TESObjectREFR_Events_111 {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPerkEntryRunEvent>*, BSTEventSink<TESPerkEntryRunEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPerkEntryRunEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPerkEntryRunEvent* a, const BSTEventSinkTESPerkEntryRunEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_111(BSTEventSinkTESPerkEntryRunEventPtrArray& array, BSTEventSinkTESPerkEntryRunEvent*& key, BSTEventSinkTESPerkEntryRunEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPerkEntryRunEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_111

// @f4 0x14043fd30
namespace ns_IsInArray_TESObjectREFR_Events_112 {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_112(BSTEventSinkTESPerkEntryRunEventPtrArray& array, BSTEventSinkTESPerkEntryRunEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPerkEntryRunEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_112

// @f4 0x14043fd90
namespace ns_IsInArray_TESObjectREFR_Events_113 {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPickNewIdleEvent>*, BSTEventSink<TESPickNewIdleEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPickNewIdleEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPickNewIdleEvent* a, const BSTEventSinkTESPickNewIdleEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_113(BSTEventSinkTESPickNewIdleEventPtrArray& array, BSTEventSinkTESPickNewIdleEvent*& key, BSTEventSinkTESPickNewIdleEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPickNewIdleEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_113

// @f4 0x14043fdf0
namespace ns_IsInArray_TESObjectREFR_Events_114 {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_114(BSTEventSinkTESPickNewIdleEventPtrArray& array, BSTEventSinkTESPickNewIdleEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPickNewIdleEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_114

// @f4 0x14043fe50
namespace ns_IsInArray_TESObjectREFR_Events_115 {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPickpocketFailedEvent>*, BSTEventSink<TESPickpocketFailedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPickpocketFailedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPickpocketFailedEvent* a, const BSTEventSinkTESPickpocketFailedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_115(BSTEventSinkTESPickpocketFailedEventPtrArray& array, BSTEventSinkTESPickpocketFailedEvent*& key, BSTEventSinkTESPickpocketFailedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPickpocketFailedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_115

// @f4 0x14043feb0
namespace ns_IsInArray_TESObjectREFR_Events_116 {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_116(BSTEventSinkTESPickpocketFailedEventPtrArray& array, BSTEventSinkTESPickpocketFailedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPickpocketFailedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_116

// @f4 0x14043ff10
namespace ns_IsInArray_TESObjectREFR_Events_117 {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestInitEvent>*, BSTEventSink<TESQuestInitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestInitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestInitEvent* a, const BSTEventSinkTESQuestInitEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_117(BSTEventSinkTESQuestInitEventPtrArray& array, BSTEventSinkTESQuestInitEvent*& key, BSTEventSinkTESQuestInitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestInitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_117

// @f4 0x14043ff70
namespace ns_IsInArray_TESObjectREFR_Events_118 {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_118(BSTEventSinkTESQuestInitEventPtrArray& array, BSTEventSinkTESQuestInitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestInitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_118

// @f4 0x14043ffd0
namespace ns_IsInArray_TESObjectREFR_Events_119 {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStageEvent>*, BSTEventSink<TESQuestStageEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStageEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStageEvent* a, const BSTEventSinkTESQuestStageEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_119(BSTEventSinkTESQuestStageEventPtrArray& array, BSTEventSinkTESQuestStageEvent*& key, BSTEventSinkTESQuestStageEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestStageEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_119

// @f4 0x140440030
namespace ns_IsInArray_TESObjectREFR_Events_120 {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_120(BSTEventSinkTESQuestStageEventPtrArray& array, BSTEventSinkTESQuestStageEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStageEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_120

// @f4 0x140440090
namespace ns_IsInArray_TESObjectREFR_Events_121 {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTEventSink<TESQuestStageItemDoneEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStageItemDoneEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStageItemDoneEvent* a, const BSTEventSinkTESQuestStageItemDoneEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_121(BSTEventSinkTESQuestStageItemDoneEventPtrArray& array, BSTEventSinkTESQuestStageItemDoneEvent*& key, BSTEventSinkTESQuestStageItemDoneEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestStageItemDoneEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_121

// @f4 0x1404400f0
namespace ns_IsInArray_TESObjectREFR_Events_122 {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_122(BSTEventSinkTESQuestStageItemDoneEventPtrArray& array, BSTEventSinkTESQuestStageItemDoneEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStageItemDoneEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_122

// @f4 0x140440150
namespace ns_IsInArray_TESObjectREFR_Events_123 {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStartStopEvent>*, BSTEventSink<TESQuestStartStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStartStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStartStopEvent* a, const BSTEventSinkTESQuestStartStopEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_123(BSTEventSinkTESQuestStartStopEventPtrArray& array, BSTEventSinkTESQuestStartStopEvent*& key, BSTEventSinkTESQuestStartStopEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestStartStopEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_123

// @f4 0x1404401b0
namespace ns_IsInArray_TESObjectREFR_Events_124 {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_124(BSTEventSinkTESQuestStartStopEventPtrArray& array, BSTEventSinkTESQuestStartStopEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStartStopEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_124

// @f4 0x140440210
namespace ns_IsInArray_TESObjectREFR_Events_125 {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESResetEvent>*, BSTEventSink<TESResetEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESResetEventEqualFunctor {
    bool operator()(const BSTEventSinkTESResetEvent* a, const BSTEventSinkTESResetEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_125(BSTEventSinkTESResetEventPtrArray& array, BSTEventSinkTESResetEvent*& key, BSTEventSinkTESResetEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESResetEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_125

// @f4 0x140440270
namespace ns_IsInArray_TESObjectREFR_Events_126 {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_126(BSTEventSinkTESResetEventPtrArray& array, BSTEventSinkTESResetEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESResetEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_126

// @f4 0x1404402d0
namespace ns_IsInArray_TESObjectREFR_Events_127 {
struct ArrayAlloc {  // src: reasoned
    uint64_t* data;
    uint32_t capacity;
};

struct PtrArray {  // src: reasoned
    ArrayAlloc alloc;
    uint32_t count;

    bool IsInArray_TESObjectREFR_Events_127(const uint64_t& item) const;  // src: reasoned
};

bool PtrArray::IsInArray_TESObjectREFR_Events_127(const uint64_t& item) const {
    int32_t found = -1;
    uint32_t countVal = count;
    for (uint32_t i = 0; i < countVal && found == -1; ++i) {
        if (alloc.data[i] == item) {
            found = static_cast<int32_t>(i);
        }
    }
    return found != -1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_127

// @f4 0x140440330
namespace ns_IsInArray_TESObjectREFR_Events_128 {
struct BSTEventSinkTESResolveNPCTemplatesEvent;  // BSTEventSink<TESResolveNPCTemplatesEvent>

// BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResolveNPCTemplatesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_128(BSTEventSinkTESResolveNPCTemplatesEventPtrArray& array, BSTEventSinkTESResolveNPCTemplatesEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESResolveNPCTemplatesEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_128

// @f4 0x140440390
namespace ns_IsInArray_TESObjectREFR_Events_129 {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSceneActionEvent>*, BSTEventSink<TESSceneActionEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSceneActionEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSceneActionEvent* a, const BSTEventSinkTESSceneActionEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_129(BSTEventSinkTESSceneActionEventPtrArray& array, BSTEventSinkTESSceneActionEvent*& key, BSTEventSinkTESSceneActionEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSceneActionEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_129

// @f4 0x1404403f0
namespace ns_IsInArray_TESObjectREFR_Events_130 {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_130(BSTEventSinkTESSceneActionEventPtrArray& array, BSTEventSinkTESSceneActionEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSceneActionEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_130

// @f4 0x140440450
namespace ns_IsInArray_TESObjectREFR_Events_131 {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSceneEvent>*, BSTEventSink<TESSceneEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSceneEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSceneEvent* a, const BSTEventSinkTESSceneEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_131(BSTEventSinkTESSceneEventPtrArray& array, BSTEventSinkTESSceneEvent*& key, BSTEventSinkTESSceneEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSceneEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_131

// @f4 0x1404404b0
namespace ns_IsInArray_TESObjectREFR_Events_132 {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_132(BSTEventSinkTESSceneEventPtrArray& array, BSTEventSinkTESSceneEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSceneEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_132

// @f4 0x140440510
namespace ns_IsInArray_TESObjectREFR_Events_133 {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESScenePhaseEvent>*, BSTEventSink<TESScenePhaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESScenePhaseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESScenePhaseEvent* a, const BSTEventSinkTESScenePhaseEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_133(BSTEventSinkTESScenePhaseEventPtrArray& array, BSTEventSinkTESScenePhaseEvent*& key, BSTEventSinkTESScenePhaseEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESScenePhaseEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_133

// @f4 0x140440570
namespace ns_IsInArray_TESObjectREFR_Events_134 {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_134(BSTEventSinkTESScenePhaseEventPtrArray& array, BSTEventSinkTESScenePhaseEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESScenePhaseEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_134

// @f4 0x1404405d0
namespace ns_IsInArray_TESObjectREFR_Events_135 {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSellEvent>*, BSTEventSink<TESSellEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSellEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSellEvent* a, const BSTEventSinkTESSellEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_135(BSTEventSinkTESSellEventPtrArray& array, BSTEventSinkTESSellEvent*& key, BSTEventSinkTESSellEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSellEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_135

// @f4 0x140440630
namespace ns_IsInArray_TESObjectREFR_Events_136 {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_136(BSTEventSinkTESSellEventPtrArray& array, BSTEventSinkTESSellEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSellEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_136

// @f4 0x140440690
namespace ns_IsInArray_TESObjectREFR_Events_137 {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSleepStartEvent>*, BSTEventSink<TESSleepStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSleepStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSleepStartEvent* a, const BSTEventSinkTESSleepStartEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_137(BSTEventSinkTESSleepStartEventPtrArray& array, BSTEventSinkTESSleepStartEvent*& key, BSTEventSinkTESSleepStartEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSleepStartEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_137

// @f4 0x1404406f0
namespace ns_IsInArray_TESObjectREFR_Events_138 {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_138(BSTEventSinkTESSleepStartEventPtrArray& array, BSTEventSinkTESSleepStartEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSleepStartEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_138

// @f4 0x140440750
namespace ns_IsInArray_TESObjectREFR_Events_139 {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSleepStopEvent>*, BSTEventSink<TESSleepStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSleepStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSleepStopEvent* a, const BSTEventSinkTESSleepStopEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_139(BSTEventSinkTESSleepStopEventPtrArray& array, BSTEventSinkTESSleepStopEvent*& key, BSTEventSinkTESSleepStopEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSleepStopEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_139

// @f4 0x1404407b0
namespace ns_IsInArray_TESObjectREFR_Events_140 {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_140(BSTEventSinkTESSleepStopEventPtrArray& array, BSTEventSinkTESSleepStopEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSleepStopEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_140

// @f4 0x140440810
namespace ns_IsInArray_TESObjectREFR_Events_141 {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSpellCastEvent>*, BSTEventSink<TESSpellCastEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSpellCastEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSpellCastEvent* a, const BSTEventSinkTESSpellCastEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_141(BSTEventSinkTESSpellCastEventPtrArray& array, BSTEventSinkTESSpellCastEvent*& key, BSTEventSinkTESSpellCastEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSpellCastEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_141

// @f4 0x140440870
namespace ns_IsInArray_TESObjectREFR_Events_142 {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_142(BSTEventSinkTESSpellCastEventPtrArray& array, BSTEventSinkTESSpellCastEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSpellCastEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_142

// @f4 0x1404408d0
namespace ns_IsInArray_TESObjectREFR_Events_143 {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTEventSink<TESSwitchRaceCompleteEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSwitchRaceCompleteEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSwitchRaceCompleteEvent* a, const BSTEventSinkTESSwitchRaceCompleteEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_143(BSTEventSinkTESSwitchRaceCompleteEventPtrArray& array, BSTEventSinkTESSwitchRaceCompleteEvent*& key, BSTEventSinkTESSwitchRaceCompleteEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSwitchRaceCompleteEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_143

// @f4 0x140440930
namespace ns_IsInArray_TESObjectREFR_Events_144 {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_144(BSTEventSinkTESSwitchRaceCompleteEventPtrArray& array, BSTEventSinkTESSwitchRaceCompleteEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSwitchRaceCompleteEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_144

// @f4 0x140440990
namespace ns_IsInArray_TESObjectREFR_Events_145 {
struct BSTEventSinkTESTopicInfoEvent;  // BSTEventSink<TESTopicInfoEvent>

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTopicInfoEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTopicInfoEvent>*, BSTEventSink<TESTopicInfoEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTopicInfoEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTopicInfoEvent* a, const BSTEventSinkTESTopicInfoEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_145(BSTEventSinkTESTopicInfoEventPtrArray& array, BSTEventSinkTESTopicInfoEvent*& key, BSTEventSinkTESTopicInfoEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTopicInfoEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_145

// @f4 0x1404409f0
namespace ns_IsInArray_TESObjectREFR_Events_146 {
struct BSTEventSinkTESTopicInfoEvent;  // BSTEventSink<TESTopicInfoEvent>

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTopicInfoEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_146(BSTEventSinkTESTopicInfoEventPtrArray& array, BSTEventSinkTESTopicInfoEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTopicInfoEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_146

// @f4 0x140440a50
namespace ns_IsInArray_TESObjectREFR_Events_147 {
struct BSTEventSinkTESTrackedStatsEvent;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrackedStatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTrackedStatsEvent>*, BSTEventSink<TESTrackedStatsEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTrackedStatsEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTrackedStatsEvent* a, const BSTEventSinkTESTrackedStatsEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_147(BSTEventSinkTESTrackedStatsEventPtrArray& array, BSTEventSinkTESTrackedStatsEvent*& key, BSTEventSinkTESTrackedStatsEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTrackedStatsEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_147

// @f4 0x140440ab0
namespace ns_IsInArray_TESObjectREFR_Events_148 {
struct BSTEventSinkTESTrackedStatsEvent;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrackedStatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_148(BSTEventSinkTESTrackedStatsEventPtrArray& array, BSTEventSinkTESTrackedStatsEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTrackedStatsEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_148

// @f4 0x140440b10
namespace ns_IsInArray_TESObjectREFR_Events_149 {
struct BSTEventSinkTESTrapHitEvent;  // BSTEventSink<TESTrapHitEvent>

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrapHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTrapHitEvent>*, BSTEventSink<TESTrapHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTrapHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTrapHitEvent* a, const BSTEventSinkTESTrapHitEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_149(BSTEventSinkTESTrapHitEventPtrArray& array, BSTEventSinkTESTrapHitEvent*& key, BSTEventSinkTESTrapHitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTrapHitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_149

// @f4 0x140440b70
namespace ns_IsInArray_TESObjectREFR_Events_150 {
struct BSTEventSinkTESTrapHitEvent;  // BSTEventSink<TESTrapHitEvent>

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrapHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_150(BSTEventSinkTESTrapHitEventPtrArray& array, BSTEventSinkTESTrapHitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTrapHitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_150

// @f4 0x140440bd0
namespace ns_IsInArray_TESObjectREFR_Events_151 {
struct BSTEventSinkTESTriggerEnterEvent;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerEnterEvent>*, BSTEventSink<TESTriggerEnterEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerEnterEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerEnterEvent* a, const BSTEventSinkTESTriggerEnterEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_151(BSTEventSinkTESTriggerEnterEventPtrArray& array, BSTEventSinkTESTriggerEnterEvent*& key, BSTEventSinkTESTriggerEnterEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTriggerEnterEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_151

// @f4 0x140440c30
namespace ns_IsInArray_TESObjectREFR_Events_152 {
struct BSTEventSinkTESTriggerEnterEvent;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_152(BSTEventSinkTESTriggerEnterEventPtrArray& array, BSTEventSinkTESTriggerEnterEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerEnterEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_152

// @f4 0x140440c90
namespace ns_IsInArray_TESObjectREFR_Events_153 {
struct BSTEventSinkTESTriggerEvent;  // BSTEventSink<TESTriggerEvent>

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerEvent>*, BSTEventSink<TESTriggerEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerEvent* a, const BSTEventSinkTESTriggerEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_153(BSTEventSinkTESTriggerEventPtrArray& array, BSTEventSinkTESTriggerEvent*& key, BSTEventSinkTESTriggerEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTriggerEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_153

// @f4 0x140440cf0
namespace ns_IsInArray_TESObjectREFR_Events_154 {
struct BSTEventSinkTESTriggerEvent;  // BSTEventSink<TESTriggerEvent>

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_154(BSTEventSinkTESTriggerEventPtrArray& array, BSTEventSinkTESTriggerEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_154

// @f4 0x140440d50
namespace ns_IsInArray_TESObjectREFR_Events_155 {
struct BSTEventSinkTESTriggerLeaveEvent;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerLeaveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerLeaveEvent>*, BSTEventSink<TESTriggerLeaveEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerLeaveEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerLeaveEvent* a, const BSTEventSinkTESTriggerLeaveEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_155(BSTEventSinkTESTriggerLeaveEventPtrArray& array, BSTEventSinkTESTriggerLeaveEvent*& key, BSTEventSinkTESTriggerLeaveEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTriggerLeaveEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_155

// @f4 0x140440db0
namespace ns_IsInArray_TESObjectREFR_Events_156 {
struct BSTEventSinkTESTriggerLeaveEvent;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerLeaveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_156(BSTEventSinkTESTriggerLeaveEventPtrArray& array, BSTEventSinkTESTriggerLeaveEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerLeaveEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_156

// @f4 0x140440e10
namespace ns_IsInArray_TESObjectREFR_Events_157 {
struct BSTEventSinkTESUniqueIDChangeEvent;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESUniqueIDChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESUniqueIDChangeEvent>*, BSTEventSink<TESUniqueIDChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESUniqueIDChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkTESUniqueIDChangeEvent* a, const BSTEventSinkTESUniqueIDChangeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_157(BSTEventSinkTESUniqueIDChangeEventPtrArray& array, BSTEventSinkTESUniqueIDChangeEvent*& key, BSTEventSinkTESUniqueIDChangeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESUniqueIDChangeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_157

// @f4 0x140440e70
namespace ns_IsInArray_TESObjectREFR_Events_158 {
struct BSTEventSinkTESUniqueIDChangeEvent;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESUniqueIDChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_158(BSTEventSinkTESUniqueIDChangeEventPtrArray& array, BSTEventSinkTESUniqueIDChangeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESUniqueIDChangeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_158

// @f4 0x140440ed0
namespace ns_IsInArray_TESObjectREFR_Events_159 {
struct BSTEventSinkTESWaitStartEvent;  // BSTEventSink<TESWaitStartEvent>

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESWaitStartEvent>*, BSTEventSink<TESWaitStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESWaitStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESWaitStartEvent* a, const BSTEventSinkTESWaitStartEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_159(BSTEventSinkTESWaitStartEventPtrArray& array, BSTEventSinkTESWaitStartEvent*& key, BSTEventSinkTESWaitStartEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESWaitStartEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_159

// @f4 0x140440f30
namespace ns_IsInArray_TESObjectREFR_Events_160 {
struct BSTEventSinkTESWaitStartEvent;  // BSTEventSink<TESWaitStartEvent>

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_160(BSTEventSinkTESWaitStartEventPtrArray& array, BSTEventSinkTESWaitStartEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESWaitStartEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_160

// @f4 0x140440f90
namespace ns_IsInArray_TESObjectREFR_Events_161 {
struct BSTEventSinkTESWaitStopEvent;  // BSTEventSink<TESWaitStopEvent>

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESWaitStopEvent>*, BSTEventSink<TESWaitStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESWaitStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESWaitStopEvent* a, const BSTEventSinkTESWaitStopEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_161(BSTEventSinkTESWaitStopEventPtrArray& array, BSTEventSinkTESWaitStopEvent*& key, BSTEventSinkTESWaitStopEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESWaitStopEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_161

// @f4 0x140440ff0
namespace ns_IsInArray_TESObjectREFR_Events_162 {
struct BSTEventSinkTESWaitStopEvent;  // BSTEventSink<TESWaitStopEvent>

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_162(BSTEventSinkTESWaitStopEventPtrArray& array, BSTEventSinkTESWaitStopEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESWaitStopEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_162

// @f4 0x140441050
namespace ns_IsInArray_TESObjectREFR_Events_163 {
struct BSTEventSinkTerminalMenuItemRunEvent;  // BSTEventSink<TerminalMenuItemRunEvent>

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalMenuItemRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TerminalMenuItemRunEvent>*, BSTEventSink<TerminalMenuItemRunEvent>*>: tells whether two items are the same.
struct BSTEventSinkTerminalMenuItemRunEventEqualFunctor {
    bool operator()(const BSTEventSinkTerminalMenuItemRunEvent* a, const BSTEventSinkTerminalMenuItemRunEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_163(BSTEventSinkTerminalMenuItemRunEventPtrArray& array, BSTEventSinkTerminalMenuItemRunEvent*& key, BSTEventSinkTerminalMenuItemRunEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTerminalMenuItemRunEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_163

// @f4 0x1404410b0
namespace ns_IsInArray_TESObjectREFR_Events_164 {
struct BSTEventSinkTerminalMenuItemRunEvent;  // BSTEventSink<TerminalMenuItemRunEvent>

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalMenuItemRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_164(BSTEventSinkTerminalMenuItemRunEventPtrArray& array, BSTEventSinkTerminalMenuItemRunEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTerminalMenuItemRunEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_164

// @f4 0x140441110
namespace ns_IsInArray_TESObjectREFR_Events_165 {
struct BSTEventSinkWorkshopNPCTransferEvent;  // BSTEventSink<WorkshopNPCTransferEvent>

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshopNPCTransferEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WorkshopNPCTransferEvent>*, BSTEventSink<WorkshopNPCTransferEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshopNPCTransferEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshopNPCTransferEvent* a, const BSTEventSinkWorkshopNPCTransferEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_165(BSTEventSinkWorkshopNPCTransferEventPtrArray& array, BSTEventSinkWorkshopNPCTransferEvent*& key, BSTEventSinkWorkshopNPCTransferEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshopNPCTransferEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_165

// @f4 0x140441170
namespace ns_IsInArray_TESObjectREFR_Events_166 {
struct BSTEventSinkWorkshopNPCTransferEvent;  // BSTEventSink<WorkshopNPCTransferEvent>

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshopNPCTransferEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_166(BSTEventSinkWorkshopNPCTransferEventPtrArray& array, BSTEventSinkWorkshopNPCTransferEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshopNPCTransferEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_166

// @f4 0x1404411d0
namespace ns_IsInArray_TESObjectREFR_Events_167 {
struct BSTEventSinkTESHitEvent;  // BSTEventSink<TESHitEvent>

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESHitEvent>*, BSTEventSink<TESHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESHitEvent* a, const BSTEventSinkTESHitEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Events_167(BSTEventSinkTESHitEventPtrArray& array, BSTEventSinkTESHitEvent*& key, BSTEventSinkTESHitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESHitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_167

// @f4 0x140441230
namespace ns_IsInArray_TESObjectREFR_Events_168 {
struct BSTEventSinkTESHitEvent;  // BSTEventSink<TESHitEvent>

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Events_168(BSTEventSinkTESHitEventPtrArray& array, BSTEventSinkTESHitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESHitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Events_168

// @f4 0x140441290
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSEventProcessedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSEventProcessedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_BGSEventProcessedEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSEventProcessedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_BGSEventProcessedEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_BGSEventProcessedEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_BGSEventProcessedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events);
    }
    return &anonymous_namespace_QSource_BGSEventProcessedEvent_eventSource;
}
}   // namespace ns_QSource_BGSEventProcessedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441330
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSLocationLoadedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSLocationLoadedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_BGSLocationLoadedEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_2();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSLocationLoadedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_BGSLocationLoadedEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_BGSLocationLoadedEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_BGSLocationLoadedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_2);
    }
    return &anonymous_namespace_QSource_BGSLocationLoadedEvent_eventSource;
}
}   // namespace ns_QSource_BGSLocationLoadedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404413d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerCompanionDismiss {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerCompanionDismiss_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_13;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_3();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerCompanionDismiss()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_13 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_13 |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerCompanionDismiss_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_3);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerCompanionDismiss_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerCompanionDismiss
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441470
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerCreateRobotEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerCreateRobotEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_16;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_4();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerCreateRobotEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_16 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_16 |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerCreateRobotEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_4);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerCreateRobotEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerCreateRobotEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441510
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerEnterVertibirdEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerEnterVertibirdEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_18;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_5();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerEnterVertibirdEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_18 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_18 |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerEnterVertibirdEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_5);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerEnterVertibirdEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerEnterVertibirdEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404415b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerFallLongDistances {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerFallLongDistances_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_14;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_6();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerFallLongDistances()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_14 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_14 |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerFallLongDistances_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_6);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerFallLongDistances_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerFallLongDistances
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441650
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerFireWeaponEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerFireWeaponEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_17;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_7();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerFireWeaponEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_17 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_17 |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerFireWeaponEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_7);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerFireWeaponEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerFireWeaponEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404416f0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerHealTeammateEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerHealTeammateEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_12;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_8();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerHealTeammateEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_12 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_12 |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerHealTeammateEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_8);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerHealTeammateEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerHealTeammateEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441790
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerModArmorWeaponEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerModArmorWeaponEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_15;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_9();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerModArmorWeaponEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_15 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_15 |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerModArmorWeaponEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_9);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerModArmorWeaponEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerModArmorWeaponEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441830
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerModRobotEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerModRobotEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_BGSOnPlayerModRobotEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_10();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerModRobotEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_BGSOnPlayerModRobotEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_BGSOnPlayerModRobotEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerModRobotEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_10);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerModRobotEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerModRobotEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404418d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerSwimmingEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerSwimmingEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_BGSOnPlayerSwimmingEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_11();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerSwimmingEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_BGSOnPlayerSwimmingEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_BGSOnPlayerSwimmingEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerSwimmingEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_11);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerSwimmingEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerSwimmingEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441970
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerUseWorkBenchEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerUseWorkBenchEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_19;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_12();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerUseWorkBenchEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_19 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_19 |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerUseWorkBenchEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_12);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerUseWorkBenchEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerUseWorkBenchEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441a10
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnSpeechChallengeAvailable {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnSpeechChallengeAvailable_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_20;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_13();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnSpeechChallengeAvailable()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_20 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_20 |= initialized;
        anonymous_namespace_QSource_BGSOnSpeechChallengeAvailable_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_13);
    }
    return &anonymous_namespace_QSource_BGSOnSpeechChallengeAvailable_eventSource;
}
}   // namespace ns_QSource_BGSOnSpeechChallengeAvailable
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441ab0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSRadiationDamageEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSRadiationDamageEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_BGSRadiationDamageEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_14();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSRadiationDamageEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_BGSRadiationDamageEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_BGSRadiationDamageEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_BGSRadiationDamageEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_14);
    }
    return &anonymous_namespace_QSource_BGSRadiationDamageEvent_eventSource;
}
}   // namespace ns_QSource_BGSRadiationDamageEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441b50
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_HolotapeChatterEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_HolotapeChatterEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_HolotapeChatterEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_15();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_HolotapeChatterEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_HolotapeChatterEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_HolotapeChatterEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_HolotapeChatterEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_15);
    }
    return &anonymous_namespace_QSource_HolotapeChatterEvent_eventSource;
}
}   // namespace ns_QSource_HolotapeChatterEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441bf0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_HolotapePlayEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_HolotapePlayEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_HolotapePlayEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_16();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_HolotapePlayEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_HolotapePlayEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_HolotapePlayEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_HolotapePlayEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_16);
    }
    return &anonymous_namespace_QSource_HolotapePlayEvent_eventSource;
}
}   // namespace ns_QSource_HolotapePlayEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441c90
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESActivateEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESActivateEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESActivateEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_17();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESActivateEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESActivateEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESActivateEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESActivateEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_17);
    }
    return &anonymous_namespace_QSource_TESActivateEvent_eventSource;
}
}   // namespace ns_QSource_TESActivateEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441d30
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESActiveEffectApplyRemoveEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESActiveEffectApplyRemoveEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_18();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESActiveEffectApplyRemoveEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESActiveEffectApplyRemoveEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_18);
    }
    return &anonymous_namespace_QSource_TESActiveEffectApplyRemoveEvent_eventSource;
}
}   // namespace ns_QSource_TESActiveEffectApplyRemoveEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441dd0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESActorLocationChangeEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESActorLocationChangeEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_2;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_19();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESActorLocationChangeEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_2 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_2 |= initialized;
        anonymous_namespace_QSource_TESActorLocationChangeEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_19);
    }
    return &anonymous_namespace_QSource_TESActorLocationChangeEvent_eventSource;
}
}   // namespace ns_QSource_TESActorLocationChangeEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441e70
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESBookReadEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESBookReadEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESBookReadEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_20();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESBookReadEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESBookReadEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESBookReadEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESBookReadEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_20);
    }
    return &anonymous_namespace_QSource_TESBookReadEvent_eventSource;
}
}   // namespace ns_QSource_TESBookReadEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441f10
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCellAttachDetachEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESCellAttachDetachEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESCellAttachDetachEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_21();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCellAttachDetachEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESCellAttachDetachEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESCellAttachDetachEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESCellAttachDetachEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_21);
    }
    return &anonymous_namespace_QSource_TESCellAttachDetachEvent_eventSource;
}
}   // namespace ns_QSource_TESCellAttachDetachEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441fb0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCellFullyLoadedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESCellFullyLoadedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESCellFullyLoadedEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_22();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCellFullyLoadedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESCellFullyLoadedEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESCellFullyLoadedEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESCellFullyLoadedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_22);
    }
    return &anonymous_namespace_QSource_TESCellFullyLoadedEvent_eventSource;
}
}   // namespace ns_QSource_TESCellFullyLoadedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442050
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCellReadyToApplyDecalsEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESCellReadyToApplyDecalsEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_3;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_23();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCellReadyToApplyDecalsEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_3 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_3 |= initialized;
        anonymous_namespace_QSource_TESCellReadyToApplyDecalsEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_23);
    }
    return &anonymous_namespace_QSource_TESCellReadyToApplyDecalsEvent_eventSource;
}
}   // namespace ns_QSource_TESCellReadyToApplyDecalsEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404420f0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCombatEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESCombatEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESCombatEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_24();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCombatEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESCombatEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESCombatEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESCombatEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_24);
    }
    return &anonymous_namespace_QSource_TESCombatEvent_eventSource;
}
}   // namespace ns_QSource_TESCombatEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442190
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCommandModeCompleteCommandEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_5;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_25();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCommandModeCompleteCommandEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_5 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_5 |= initialized;
        anonymous_namespace_QSource_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_25);
    }
    return &anonymous_namespace_QSource_eventSource;
}
}   // namespace ns_QSource_TESCommandModeCompleteCommandEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442230
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCommandModeEnterEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESCommandModeEnterEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESCommandModeEnterEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_26();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCommandModeEnterEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESCommandModeEnterEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESCommandModeEnterEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESCommandModeEnterEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_26);
    }
    return &anonymous_namespace_QSource_TESCommandModeEnterEvent_eventSource;
}
}   // namespace ns_QSource_TESCommandModeEnterEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404422d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCommandModeExitEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESCommandModeExitEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESCommandModeExitEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_27();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCommandModeExitEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESCommandModeExitEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESCommandModeExitEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESCommandModeExitEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_27);
    }
    return &anonymous_namespace_QSource_TESCommandModeExitEvent_eventSource;
}
}   // namespace ns_QSource_TESCommandModeExitEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442370
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCommandModeGiveCommandEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESCommandModeGiveCommandEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_6;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_28();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCommandModeGiveCommandEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_6 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_6 |= initialized;
        anonymous_namespace_QSource_TESCommandModeGiveCommandEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_28);
    }
    return &anonymous_namespace_QSource_TESCommandModeGiveCommandEvent_eventSource;
}
}   // namespace ns_QSource_TESCommandModeGiveCommandEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442410
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESConsciousnessEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESConsciousnessEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESConsciousnessEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_29();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESConsciousnessEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESConsciousnessEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESConsciousnessEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESConsciousnessEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_29);
    }
    return &anonymous_namespace_QSource_TESConsciousnessEvent_eventSource;
}
}   // namespace ns_QSource_TESConsciousnessEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404424b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESContainerChangedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESContainerChangedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESContainerChangedEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_30();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESContainerChangedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESContainerChangedEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESContainerChangedEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESContainerChangedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_30);
    }
    return &anonymous_namespace_QSource_TESContainerChangedEvent_eventSource;
}
}   // namespace ns_QSource_TESContainerChangedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442550
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESDeathEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESDeathEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESDeathEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_31();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESDeathEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESDeathEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESDeathEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESDeathEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_31);
    }
    return &anonymous_namespace_QSource_TESDeathEvent_eventSource;
}
}   // namespace ns_QSource_TESDeathEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404425f0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESDeferredKillEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESDeferredKillEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESDeferredKillEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_32();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESDeferredKillEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESDeferredKillEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESDeferredKillEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESDeferredKillEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_32);
    }
    return &anonymous_namespace_QSource_TESDeferredKillEvent_eventSource;
}
}   // namespace ns_QSource_TESDeferredKillEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442690
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESDestructionStageChangedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESDestructionStageChangedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_4;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_33();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESDestructionStageChangedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_4 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_4 |= initialized;
        anonymous_namespace_QSource_TESDestructionStageChangedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_33);
    }
    return &anonymous_namespace_QSource_TESDestructionStageChangedEvent_eventSource;
}
}   // namespace ns_QSource_TESDestructionStageChangedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442730
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESEnterBleedoutEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESEnterBleedoutEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESEnterBleedoutEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_34();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESEnterBleedoutEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESEnterBleedoutEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESEnterBleedoutEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESEnterBleedoutEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_34);
    }
    return &anonymous_namespace_QSource_TESEnterBleedoutEvent_eventSource;
}
}   // namespace ns_QSource_TESEnterBleedoutEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404427d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESEnterSneakingEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESEnterSneakingEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESEnterSneakingEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_35();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESEnterSneakingEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESEnterSneakingEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESEnterSneakingEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESEnterSneakingEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_35);
    }
    return &anonymous_namespace_QSource_TESEnterSneakingEvent_eventSource;
}
}   // namespace ns_QSource_TESEnterSneakingEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442870
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESEquipEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESEquipEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESEquipEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_36();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESEquipEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESEquipEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESEquipEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESEquipEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_36);
    }
    return &anonymous_namespace_QSource_TESEquipEvent_eventSource;
}
}   // namespace ns_QSource_TESEquipEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442910
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESEscortWaitStartEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESEscortWaitStartEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESEscortWaitStartEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_37();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESEscortWaitStartEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESEscortWaitStartEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESEscortWaitStartEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESEscortWaitStartEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_37);
    }
    return &anonymous_namespace_QSource_TESEscortWaitStartEvent_eventSource;
}
}   // namespace ns_QSource_TESEscortWaitStartEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404429b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESEscortWaitStopEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESEscortWaitStopEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESEscortWaitStopEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_38();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESEscortWaitStopEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESEscortWaitStopEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESEscortWaitStopEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESEscortWaitStopEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_38);
    }
    return &anonymous_namespace_QSource_TESEscortWaitStopEvent_eventSource;
}
}   // namespace ns_QSource_TESEscortWaitStopEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442a50
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESExitFurnitureEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESExitFurnitureEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESExitFurnitureEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_39();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESExitFurnitureEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESExitFurnitureEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESExitFurnitureEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESExitFurnitureEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_39);
    }
    return &anonymous_namespace_QSource_TESExitFurnitureEvent_eventSource;
}
}   // namespace ns_QSource_TESExitFurnitureEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442af0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESFormDeleteEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESFormDeleteEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESFormDeleteEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_40();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESFormDeleteEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESFormDeleteEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESFormDeleteEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESFormDeleteEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_40);
    }
    return &anonymous_namespace_QSource_TESFormDeleteEvent_eventSource;
}
}   // namespace ns_QSource_TESFormDeleteEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442b90
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESFormIDRemapEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESFormIDRemapEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESFormIDRemapEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_41();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESFormIDRemapEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESFormIDRemapEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESFormIDRemapEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESFormIDRemapEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_41);
    }
    return &anonymous_namespace_QSource_TESFormIDRemapEvent_eventSource;
}
}   // namespace ns_QSource_TESFormIDRemapEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442c30
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESFurnitureEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESFurnitureEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESFurnitureEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_42();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESFurnitureEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESFurnitureEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESFurnitureEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESFurnitureEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_42);
    }
    return &anonymous_namespace_QSource_TESFurnitureEvent_eventSource;
}
}   // namespace ns_QSource_TESFurnitureEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442cd0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESGrabReleaseEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESGrabReleaseEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESGrabReleaseEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_43();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESGrabReleaseEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESGrabReleaseEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESGrabReleaseEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESGrabReleaseEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_43);
    }
    return &anonymous_namespace_QSource_TESGrabReleaseEvent_eventSource;
}
}   // namespace ns_QSource_TESGrabReleaseEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442d70
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESInitScriptEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESInitScriptEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESInitScriptEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_44();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESInitScriptEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESInitScriptEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESInitScriptEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESInitScriptEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_44);
    }
    return &anonymous_namespace_QSource_TESInitScriptEvent_eventSource;
}
}   // namespace ns_QSource_TESInitScriptEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442e10
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESLimbCrippleEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESLimbCrippleEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESLimbCrippleEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_45();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESLimbCrippleEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESLimbCrippleEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESLimbCrippleEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESLimbCrippleEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_45);
    }
    return &anonymous_namespace_QSource_TESLimbCrippleEvent_eventSource;
}
}   // namespace ns_QSource_TESLimbCrippleEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442eb0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESLoadGameEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESLoadGameEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESLoadGameEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_46();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESLoadGameEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESLoadGameEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESLoadGameEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESLoadGameEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_46);
    }
    return &anonymous_namespace_QSource_TESLoadGameEvent_eventSource;
}
}   // namespace ns_QSource_TESLoadGameEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442f50
namespace ns_QSource_TESLocationClearedEvent {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140442f50 {
public:
    BSTEventSource_140442f50() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t anonymous_namespace_QSource_TESLocationClearedEvent_local_static_guard;
extern BSTEventSource_140442f50 anonymous_namespace_QSource_TESLocationClearedEvent_eventSource;
void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_47();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140442f50* GetEventSource()
{
    if (!(anonymous_namespace_QSource_TESLocationClearedEvent_local_static_guard & 1)) {
        anonymous_namespace_QSource_TESLocationClearedEvent_local_static_guard |= 1;
        anonymous_namespace_QSource_TESLocationClearedEvent_eventSource.BSTEventSource_140442f50::BSTEventSource_140442f50();
        atexit_atonexit(atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_47);
    }
    return &anonymous_namespace_QSource_TESLocationClearedEvent_eventSource;
}
}   // namespace ns_QSource_TESLocationClearedEvent

// @f4 0x140442ff0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESLockChangedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESLockChangedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESLockChangedEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_48();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESLockChangedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESLockChangedEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESLockChangedEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESLockChangedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_48);
    }
    return &anonymous_namespace_QSource_TESLockChangedEvent_eventSource;
}
}   // namespace ns_QSource_TESLockChangedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443090
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESMagicEffectApplyEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESMagicEffectApplyEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESMagicEffectApplyEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_49();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESMagicEffectApplyEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESMagicEffectApplyEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESMagicEffectApplyEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESMagicEffectApplyEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_49);
    }
    return &anonymous_namespace_QSource_TESMagicEffectApplyEvent_eventSource;
}
}   // namespace ns_QSource_TESMagicEffectApplyEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443130
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESMagicWardHitEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESMagicWardHitEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESMagicWardHitEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_50();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESMagicWardHitEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESMagicWardHitEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESMagicWardHitEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESMagicWardHitEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_50);
    }
    return &anonymous_namespace_QSource_TESMagicWardHitEvent_eventSource;
}
}   // namespace ns_QSource_TESMagicWardHitEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404431d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESObjectLoadedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESObjectLoadedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESObjectLoadedEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_51();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESObjectLoadedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESObjectLoadedEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESObjectLoadedEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESObjectLoadedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_51);
    }
    return &anonymous_namespace_QSource_TESObjectLoadedEvent_eventSource;
}
}   // namespace ns_QSource_TESObjectLoadedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443270
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESObjectREFRTranslationEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESObjectREFRTranslationEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_9;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_52();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESObjectREFRTranslationEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_9 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_9 |= initialized;
        anonymous_namespace_QSource_TESObjectREFRTranslationEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_52);
    }
    return &anonymous_namespace_QSource_TESObjectREFRTranslationEvent_eventSource;
}
}   // namespace ns_QSource_TESObjectREFRTranslationEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443310
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESOnPCDialogueTargetEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESOnPCDialogueTargetEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_11;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_53();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESOnPCDialogueTargetEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_11 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_11 |= initialized;
        anonymous_namespace_QSource_TESOnPCDialogueTargetEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_53);
    }
    return &anonymous_namespace_QSource_TESOnPCDialogueTargetEvent_eventSource;
}
}   // namespace ns_QSource_TESOnPCDialogueTargetEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404433b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESOpenCloseEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESOpenCloseEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESOpenCloseEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_54();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESOpenCloseEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESOpenCloseEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESOpenCloseEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESOpenCloseEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_54);
    }
    return &anonymous_namespace_QSource_TESOpenCloseEvent_eventSource;
}
}   // namespace ns_QSource_TESOpenCloseEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443450
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESPackageEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESPackageEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESPackageEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_55();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESPackageEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESPackageEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESPackageEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESPackageEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_55);
    }
    return &anonymous_namespace_QSource_TESPackageEvent_eventSource;
}
}   // namespace ns_QSource_TESPackageEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404434f0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESPerkEntryRunEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESPerkEntryRunEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESPerkEntryRunEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_56();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESPerkEntryRunEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESPerkEntryRunEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESPerkEntryRunEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESPerkEntryRunEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_56);
    }
    return &anonymous_namespace_QSource_TESPerkEntryRunEvent_eventSource;
}
}   // namespace ns_QSource_TESPerkEntryRunEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443590
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESPickNewIdleEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESPickNewIdleEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESPickNewIdleEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_57();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESPickNewIdleEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESPickNewIdleEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESPickNewIdleEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESPickNewIdleEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_57);
    }
    return &anonymous_namespace_QSource_TESPickNewIdleEvent_eventSource;
}
}   // namespace ns_QSource_TESPickNewIdleEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443630
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESPickpocketFailedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESPickpocketFailedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESPickpocketFailedEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_58();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESPickpocketFailedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESPickpocketFailedEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESPickpocketFailedEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESPickpocketFailedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_58);
    }
    return &anonymous_namespace_QSource_TESPickpocketFailedEvent_eventSource;
}
}   // namespace ns_QSource_TESPickpocketFailedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404436d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESQuestInitEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESQuestInitEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESQuestInitEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_59();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESQuestInitEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESQuestInitEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESQuestInitEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESQuestInitEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_59);
    }
    return &anonymous_namespace_QSource_TESQuestInitEvent_eventSource;
}
}   // namespace ns_QSource_TESQuestInitEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443770
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESQuestStageEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESQuestStageEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESQuestStageEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_60();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESQuestStageEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESQuestStageEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESQuestStageEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESQuestStageEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_60);
    }
    return &anonymous_namespace_QSource_TESQuestStageEvent_eventSource;
}
}   // namespace ns_QSource_TESQuestStageEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443810
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESQuestStageItemDoneEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESQuestStageItemDoneEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_7;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_61();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESQuestStageItemDoneEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_7 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_7 |= initialized;
        anonymous_namespace_QSource_TESQuestStageItemDoneEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_61);
    }
    return &anonymous_namespace_QSource_TESQuestStageItemDoneEvent_eventSource;
}
}   // namespace ns_QSource_TESQuestStageItemDoneEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404438b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESQuestStartStopEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESQuestStartStopEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESQuestStartStopEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_62();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESQuestStartStopEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESQuestStartStopEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESQuestStartStopEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESQuestStartStopEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_62);
    }
    return &anonymous_namespace_QSource_TESQuestStartStopEvent_eventSource;
}
}   // namespace ns_QSource_TESQuestStartStopEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443950
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESResetEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESResetEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESResetEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_63();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESResetEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESResetEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESResetEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESResetEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_63);
    }
    return &anonymous_namespace_QSource_TESResetEvent_eventSource;
}
}   // namespace ns_QSource_TESResetEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404439f0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESResolveNPCTemplatesEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESResolveNPCTemplatesEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_8;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_64();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESResolveNPCTemplatesEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_8 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_8 |= initialized;
        anonymous_namespace_QSource_TESResolveNPCTemplatesEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_64);
    }
    return &anonymous_namespace_QSource_TESResolveNPCTemplatesEvent_eventSource;
}
}   // namespace ns_QSource_TESResolveNPCTemplatesEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443a90
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESSceneActionEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESSceneActionEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESSceneActionEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_65();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESSceneActionEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESSceneActionEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESSceneActionEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESSceneActionEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_65);
    }
    return &anonymous_namespace_QSource_TESSceneActionEvent_eventSource;
}
}   // namespace ns_QSource_TESSceneActionEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443b30
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESSceneEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESSceneEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESSceneEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_66();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESSceneEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESSceneEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESSceneEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESSceneEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_66);
    }
    return &anonymous_namespace_QSource_TESSceneEvent_eventSource;
}
}   // namespace ns_QSource_TESSceneEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443bd0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESScenePhaseEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESScenePhaseEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESScenePhaseEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_67();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESScenePhaseEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESScenePhaseEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESScenePhaseEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESScenePhaseEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_67);
    }
    return &anonymous_namespace_QSource_TESScenePhaseEvent_eventSource;
}
}   // namespace ns_QSource_TESScenePhaseEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443c70
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESSellEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESSellEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESSellEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_68();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESSellEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESSellEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESSellEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESSellEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_68);
    }
    return &anonymous_namespace_QSource_TESSellEvent_eventSource;
}
}   // namespace ns_QSource_TESSellEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443d10
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESSleepStartEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESSleepStartEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESSleepStartEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_69();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESSleepStartEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESSleepStartEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESSleepStartEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESSleepStartEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_69);
    }
    return &anonymous_namespace_QSource_TESSleepStartEvent_eventSource;
}
}   // namespace ns_QSource_TESSleepStartEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443db0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESSleepStopEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESSleepStopEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESSleepStopEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_70();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESSleepStopEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESSleepStopEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESSleepStopEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESSleepStopEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_70);
    }
    return &anonymous_namespace_QSource_TESSleepStopEvent_eventSource;
}
}   // namespace ns_QSource_TESSleepStopEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443e50
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESSpellCastEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESSpellCastEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESSpellCastEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_71();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESSpellCastEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESSpellCastEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESSpellCastEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESSpellCastEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_71);
    }
    return &anonymous_namespace_QSource_TESSpellCastEvent_eventSource;
}
}   // namespace ns_QSource_TESSpellCastEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443ef0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESSwitchRaceCompleteEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESSwitchRaceCompleteEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_10;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_72();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESSwitchRaceCompleteEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_10 & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_10 |= initialized;
        anonymous_namespace_QSource_TESSwitchRaceCompleteEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_72);
    }
    return &anonymous_namespace_QSource_TESSwitchRaceCompleteEvent_eventSource;
}
}   // namespace ns_QSource_TESSwitchRaceCompleteEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443f90
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESTopicInfoEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESTopicInfoEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESTopicInfoEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_73();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESTopicInfoEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESTopicInfoEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESTopicInfoEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESTopicInfoEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_73);
    }
    return &anonymous_namespace_QSource_TESTopicInfoEvent_eventSource;
}
}   // namespace ns_QSource_TESTopicInfoEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444030
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESTrackedStatsEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESTrackedStatsEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESTrackedStatsEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_74();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESTrackedStatsEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESTrackedStatsEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESTrackedStatsEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESTrackedStatsEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_74);
    }
    return &anonymous_namespace_QSource_TESTrackedStatsEvent_eventSource;
}
}   // namespace ns_QSource_TESTrackedStatsEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404440d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESTrapHitEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESTrapHitEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESTrapHitEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_75();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESTrapHitEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESTrapHitEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESTrapHitEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESTrapHitEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_75);
    }
    return &anonymous_namespace_QSource_TESTrapHitEvent_eventSource;
}
}   // namespace ns_QSource_TESTrapHitEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444170
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESTriggerEnterEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESTriggerEnterEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESTriggerEnterEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_76();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESTriggerEnterEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESTriggerEnterEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESTriggerEnterEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESTriggerEnterEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_76);
    }
    return &anonymous_namespace_QSource_TESTriggerEnterEvent_eventSource;
}
}   // namespace ns_QSource_TESTriggerEnterEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444210
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESTriggerEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESTriggerEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESTriggerEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_77();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESTriggerEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESTriggerEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESTriggerEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESTriggerEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_77);
    }
    return &anonymous_namespace_QSource_TESTriggerEvent_eventSource;
}
}   // namespace ns_QSource_TESTriggerEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404442b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESTriggerLeaveEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESTriggerLeaveEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESTriggerLeaveEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_78();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESTriggerLeaveEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESTriggerLeaveEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESTriggerLeaveEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESTriggerLeaveEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_78);
    }
    return &anonymous_namespace_QSource_TESTriggerLeaveEvent_eventSource;
}
}   // namespace ns_QSource_TESTriggerLeaveEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444350
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESUniqueIDChangeEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESUniqueIDChangeEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESUniqueIDChangeEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_79();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESUniqueIDChangeEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESUniqueIDChangeEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESUniqueIDChangeEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESUniqueIDChangeEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_79);
    }
    return &anonymous_namespace_QSource_TESUniqueIDChangeEvent_eventSource;
}
}   // namespace ns_QSource_TESUniqueIDChangeEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404443f0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESWaitStartEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESWaitStartEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESWaitStartEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_80();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESWaitStartEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESWaitStartEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESWaitStartEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESWaitStartEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_80);
    }
    return &anonymous_namespace_QSource_TESWaitStartEvent_eventSource;
}
}   // namespace ns_QSource_TESWaitStartEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444490
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESWaitStopEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESWaitStopEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESWaitStopEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_81();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESWaitStopEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESWaitStopEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESWaitStopEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESWaitStopEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_81);
    }
    return &anonymous_namespace_QSource_TESWaitStopEvent_eventSource;
}
}   // namespace ns_QSource_TESWaitStopEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444530
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TerminalMenuItemRunEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TerminalMenuItemRunEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TerminalMenuItemRunEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_82();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TerminalMenuItemRunEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TerminalMenuItemRunEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TerminalMenuItemRunEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TerminalMenuItemRunEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_82);
    }
    return &anonymous_namespace_QSource_TerminalMenuItemRunEvent_eventSource;
}
}   // namespace ns_QSource_TerminalMenuItemRunEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404445d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_WorkshopNPCTransferEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_WorkshopNPCTransferEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_WorkshopNPCTransferEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_83();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_WorkshopNPCTransferEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_WorkshopNPCTransferEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_WorkshopNPCTransferEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_WorkshopNPCTransferEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_83);
    }
    return &anonymous_namespace_QSource_WorkshopNPCTransferEvent_eventSource;
}
}   // namespace ns_QSource_WorkshopNPCTransferEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444670
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESHitEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESHitEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESHitEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_84();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESHitEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESHitEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESHitEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESHitEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFR_Events_84);
    }
    return &anonymous_namespace_QSource_TESHitEvent_eventSource;
}
}   // namespace ns_QSource_TESHitEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444710
namespace ns_BSStorage_Read_unsigned_short {
// A source object whose virtual reader fills a caller-supplied buffer and
// returns zero on success.
struct DataSource {
    virtual int first() = 0;
    virtual int second() = 0;
    virtual int third() = 0;
    virtual int fourth() = 0;
    virtual int read(uint32_t count, void* out) = 0;
};

// BSStorage_Read_unsigned_short: read a 16-bit value from the source into *out.
int BSStorage_Read_unsigned_short(DataSource* source, uint16_t* out) {
    uint16_t value;
    int result = source->read(2, &value);
    if (result == 0)
        *out = value;
    return result;
}
}   // namespace ns_BSStorage_Read_unsigned_short

// @f4 0x140444740
namespace ns_BSStorage_Read_unsigned_int {
// A vtable-shaped interface whose fifth virtual slot is queried below.
struct IValueSource {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual int ReadValue(uint32_t index, uint32_t* value) = 0;
};

// BSStorage_Read_unsigned_int: ask the source for value 4 and, when the query fails,
// return the value it wrote into the local out-parameter.
int BSStorage_Read_unsigned_int(IValueSource* source, uint32_t* result)
{
    uint32_t value;
    int ok = source->ReadValue(4, &value);
    if (!ok) {
        *result = value;
    }
    return ok;
}
}   // namespace ns_BSStorage_Read_unsigned_int

// @f4 0x140444770
namespace ns_BSStorage_Write_unsigned_short {
// src: PC_PDB_2019 0x140444770
namespace BSStorageDefs {
enum ErrorCode { kErrorNone = 0 };

struct StreamBuffer {
    char pad_00[0x10];
    unsigned char* cursor;
};
}  // namespace BSStorageDefs

class BSStorage {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned int size, const void* data);

    template <typename T>
    BSStorageDefs::ErrorCode Write(T akValue);

    char pad_08[8];
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(BSStorage* self, unsigned int size);

template <>
BSStorageDefs::ErrorCode BSStorage::Write<unsigned short>(unsigned short akValue) {
    if (UseStreamBuffer && upStreamBuffer) {
        BSStorageDefs::ErrorCode err = BSStorage_PrepareStreamBuffer(this, 2);
        if (err == BSStorageDefs::kErrorNone) {
            BSStorageDefs::StreamBuffer* buf = upStreamBuffer.get();
            *reinterpret_cast<unsigned short*>(buf->cursor) = akValue;
            buf->cursor += 2;
        }
        return err;
    }
    return WriteBytes(2, &akValue);
}
}   // namespace ns_BSStorage_Write_unsigned_short

// @f4 0x1404447e0
namespace ns_BSStorage_Write_unsigned_int {
namespace BSStorageDefs
{
    enum ErrorCode { kNone = 0, kFail = 1 };
    struct StreamBuffer
    {
        unsigned long long unk00;
        unsigned long long unk08;
        char* pCursor;
    };
}
class BSStorage
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual BSStorageDefs::ErrorCode WriteImpl(unsigned long long aulSize, const void* apData);
    unsigned long long unk08;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
    template <class T> BSStorageDefs::ErrorCode Write(T akValue);
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned long long aulSize) throw();
};
// src: PC_PDB_2019 0x1404447e0
template <>
BSStorageDefs::ErrorCode BSStorage::Write<unsigned int>(unsigned int akValue)
{
    if (UseStreamBuffer && upStreamBuffer)
    {
        BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(4);
        if (eResult == BSStorageDefs::kNone)
        {
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            *(unsigned int*)pBuffer->pCursor = akValue;
            pBuffer->pCursor += 4;
        }
        return eResult;
    }
    return WriteImpl(4, &akValue);
}
}   // namespace ns_BSStorage_Write_unsigned_int

// @f4 0x140444860
namespace ns_BSTArray_BSTEventSink_BGSEventProcessedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_BGSEventProcessedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSEventProcessedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444880
namespace ns_BSTArray_BSTEventSink_BGSLocationLoadedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_BGSLocationLoadedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSLocationLoadedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1404448a0
namespace ns_BSTArray_ctor_TESObjectREFR_Events {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events

// @f4 0x1404448c0
namespace ns_BSTArray_ctor_TESObjectREFR_Events_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_2

// @f4 0x1404448e0
namespace ns_BSTArray_ctor_TESObjectREFR_Events_3 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_3

// @f4 0x140444900
namespace ns_BSTArray_ctor_TESObjectREFR_Events_4 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_4

// @f4 0x140444920
namespace ns_BSTArray_ctor_TESObjectREFR_Events_5 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_5

// @f4 0x140444940
namespace ns_BSTArray_ctor_TESObjectREFR_Events_6 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_6

// @f4 0x140444960
namespace ns_BSTArray_ctor_TESObjectREFR_Events_7 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_7(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_7

// @f4 0x140444980
namespace ns_BSTArray_ctor_TESObjectREFR_Events_8 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_8(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_8

// @f4 0x1404449a0
namespace ns_BSTArray_ctor_TESObjectREFR_Events_9 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_9(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_9

// @f4 0x1404449c0
namespace ns_BSTArray_ctor_TESObjectREFR_Events_10 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_10(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_10

// @f4 0x1404449e0
namespace ns_BSTArray_ctor_TESObjectREFR_Events_11 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_11(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_11

// @f4 0x140444a00
namespace ns_BSTArray_BSTEventSink_BGSRadiationDamageEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_BGSRadiationDamageEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSRadiationDamageEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444a20
namespace ns_BSTArray_BSTEventSink_HolotapeChatterEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HolotapeChatterEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HolotapeChatterEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444a40
namespace ns_BSTArray_BSTEventSink_HolotapePlayEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HolotapePlayEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HolotapePlayEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444a60
namespace ns_BSTArray_BSTEventSink_TESActivateEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESActivateEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESActivateEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444a80
namespace ns_BSTArray_ctor_TESObjectREFR_Events_12 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_12(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_12

// @f4 0x140444aa0
namespace ns_BSTArray_ctor_TESObjectREFR_Events_13 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_13(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_13

// @f4 0x140444ac0
namespace ns_BSTArray_BSTEventSink_TESBookReadEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESBookReadEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESBookReadEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444ae0
namespace ns_BSTArray_ctor_TESObjectREFR_Events_14 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_14(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_14

// @f4 0x140444b00
namespace ns_BSTArray_BSTEventSink_TESCellFullyLoadedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESCellFullyLoadedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESCellFullyLoadedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444b20
namespace ns_BSTArray_ctor_TESObjectREFR_Events_15 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_15(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_15

// @f4 0x140444b40
namespace ns_BSTArray_BSTEventSink_TESCombatEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESCombatEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESCombatEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444b60
namespace ns_BSTArray_ctor_TESObjectREFR_Events_16 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_16(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_16

// @f4 0x140444b80
namespace ns_BSTArray_ctor_TESObjectREFR_Events_17 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_17(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_17

// @f4 0x140444ba0
namespace ns_BSTArray_BSTEventSink_TESCommandModeExitEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESCommandModeExitEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESCommandModeExitEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444bc0
namespace ns_BSTArray_ctor_TESObjectREFR_Events_18 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_18(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_18

// @f4 0x140444be0
namespace ns_BSTArray_BSTEventSink_TESConsciousnessEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESConsciousnessEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESConsciousnessEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444c00
namespace ns_BSTArray_ctor_TESObjectREFR_Events_19 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_19(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_19

// @f4 0x140444c20
namespace ns_BSTArray_BSTEventSink_TESDeathEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESDeathEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESDeathEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444c40
namespace ns_BSTArray_BSTEventSink_TESDeferredKillEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESDeferredKillEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESDeferredKillEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444c60
namespace ns_BSTArray_ctor_TESObjectREFR_Events_20 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_20(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_20

// @f4 0x140444c80
namespace ns_BSTArray_BSTEventSink_TESEnterBleedoutEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESEnterBleedoutEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESEnterBleedoutEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444ca0
namespace ns_BSTArray_BSTEventSink_TESEnterSneakingEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESEnterSneakingEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESEnterSneakingEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444cc0
namespace ns_BSTArray_BSTEventSink_TESEquipEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESEquipEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESEquipEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444ce0
namespace ns_BSTArray_BSTEventSink_TESEscortWaitStartEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESEscortWaitStartEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESEscortWaitStartEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444d00
namespace ns_BSTArray_BSTEventSink_TESEscortWaitStopEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESEscortWaitStopEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESEscortWaitStopEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444d20
namespace ns_BSTArray_BSTEventSink_TESExitFurnitureEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESExitFurnitureEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESExitFurnitureEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444d40
namespace ns_BSTArray_BSTEventSink_TESFormDeleteEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESFormDeleteEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESFormDeleteEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444d60
namespace ns_BSTArray_BSTEventSink_TESFormIDRemapEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESFormIDRemapEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESFormIDRemapEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444d80
namespace ns_BSTArray_BSTEventSink_TESFurnitureEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESFurnitureEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESFurnitureEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444da0
namespace ns_BSTArray_BSTEventSink_TESGrabReleaseEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESGrabReleaseEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESGrabReleaseEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444dc0
namespace ns_BSTArray_BSTEventSink_TESInitScriptEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESInitScriptEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESInitScriptEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444de0
namespace ns_BSTArray_BSTEventSink_TESLimbCrippleEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESLimbCrippleEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESLimbCrippleEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444e00
namespace ns_BSTArray_BSTEventSink_TESLoadGameEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESLoadGameEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESLoadGameEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444e20
namespace ns_BSTArray_BSTEventSink_TESLocationClearedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESLocationClearedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESLocationClearedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444e40
namespace ns_BSTArray_BSTEventSink_TESLockChangedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESLockChangedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESLockChangedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444e60
namespace ns_BSTArray_ctor_TESObjectREFR_Events_21 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_21(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_21

// @f4 0x140444e80
namespace ns_BSTArray_BSTEventSink_TESMagicWardHitEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESMagicWardHitEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESMagicWardHitEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444ea0
namespace ns_BSTArray_BSTEventSink_TESObjectLoadedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESObjectLoadedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESObjectLoadedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444ec0
namespace ns_BSTArray_ctor_TESObjectREFR_Events_22 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_22(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_22

// @f4 0x140444ee0
namespace ns_BSTArray_ctor_TESObjectREFR_Events_23 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_23(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_23

// @f4 0x140444f00
namespace ns_BSTArray_BSTEventSink_TESOpenCloseEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESOpenCloseEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESOpenCloseEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444f20
namespace ns_BSTArray_BSTEventSink_TESPackageEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESPackageEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESPackageEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444f40
namespace ns_BSTArray_BSTEventSink_TESPerkEntryRunEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESPerkEntryRunEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESPerkEntryRunEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444f60
namespace ns_BSTArray_BSTEventSink_TESPickNewIdleEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESPickNewIdleEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESPickNewIdleEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444f80
namespace ns_BSTArray_ctor_TESObjectREFR_Events_24 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_24(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_24

// @f4 0x140444fa0
namespace ns_BSTArray_BSTEventSink_TESQuestInitEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESQuestInitEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESQuestInitEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444fc0
namespace ns_BSTArray_BSTEventSink_TESQuestStageEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESQuestStageEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESQuestStageEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444fe0
namespace ns_BSTArray_ctor_TESObjectREFR_Events_25 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_25(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_25

// @f4 0x140445000
namespace ns_BSTArray_BSTEventSink_TESQuestStartStopEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESQuestStartStopEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESQuestStartStopEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445020
namespace ns_BSTArray_BSTEventSink_TESResetEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESResetEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESResetEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445040
namespace ns_BSTArray_ctor_TESObjectREFR_Events_26 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_26(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_26

// @f4 0x140445060
namespace ns_BSTArray_BSTEventSink_TESSceneActionEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESSceneActionEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSceneActionEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445080
namespace ns_BSTArray_BSTEventSink_TESSceneEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESSceneEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSceneEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1404450a0
namespace ns_BSTArray_BSTEventSink_TESScenePhaseEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESScenePhaseEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESScenePhaseEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1404450c0
namespace ns_BSTArray_BSTEventSink_TESSellEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESSellEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSellEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1404450e0
namespace ns_BSTArray_BSTEventSink_TESSleepStartEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESSleepStartEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSleepStartEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445100
namespace ns_BSTArray_BSTEventSink_TESSleepStopEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESSleepStopEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSleepStopEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445120
namespace ns_BSTArray_BSTEventSink_TESSpellCastEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESSpellCastEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSpellCastEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445140
namespace ns_BSTArray_ctor_TESObjectREFR_Events_27 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_27(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_27

// @f4 0x140445160
namespace ns_BSTArray_BSTEventSink_TESTopicInfoEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESTopicInfoEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTopicInfoEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445180
namespace ns_BSTArray_BSTEventSink_TESTrackedStatsEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESTrackedStatsEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTrackedStatsEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1404451a0
namespace ns_BSTArray_BSTEventSink_TESTrapHitEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESTrapHitEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTrapHitEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1404451c0
namespace ns_BSTArray_BSTEventSink_TESTriggerEnterEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESTriggerEnterEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTriggerEnterEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1404451e0
namespace ns_BSTArray_BSTEventSink_TESTriggerEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESTriggerEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTriggerEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445200
namespace ns_BSTArray_BSTEventSink_TESTriggerLeaveEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESTriggerLeaveEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTriggerLeaveEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445220
namespace ns_BSTArray_BSTEventSink_TESUniqueIDChangeEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESUniqueIDChangeEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESUniqueIDChangeEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445240
namespace ns_BSTArray_BSTEventSink_TESWaitStartEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESWaitStartEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESWaitStartEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445260
namespace ns_BSTArray_BSTEventSink_TESWaitStopEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESWaitStopEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESWaitStopEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445280
namespace ns_BSTArray_ctor_TESObjectREFR_Events_28 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_28(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_28

// @f4 0x1404452a0
namespace ns_BSTArray_ctor_TESObjectREFR_Events_29 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_Events_29(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_Events_29

// @f4 0x1404452c0
namespace ns_BSTArray_BSTEventSink_TESHitEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESHitEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESHitEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445d60
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSEventProcessedEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSEventProcessedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSEventProcessedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140445dd0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSLocationLoadedEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSLocationLoadedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSLocationLoadedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140445e40
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerCompanionDismiss_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerCompanionDismiss_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerCompanionDismiss_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140445eb0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerCreateRobotEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerCreateRobotEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerCreateRobotEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140445f20
namespace ns_BSTEventSource_BGSOnPlayerEnterVertibirdEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140445f20 {
public:
    BSTEventSource_140445f20();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140445f20::BSTEventSource_140445f20() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_BGSOnPlayerEnterVertibirdEvent_ctor

// @f4 0x140445f90
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerFallLongDistances_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerFallLongDistances_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerFallLongDistances_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446000
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerFireWeaponEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerFireWeaponEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerFireWeaponEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446070
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerHealTeammateEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerHealTeammateEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerHealTeammateEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404460e0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerModArmorWeaponEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerModArmorWeaponEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerModArmorWeaponEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446150
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerModRobotEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerModRobotEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerModRobotEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404461c0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerSwimmingEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerSwimmingEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerSwimmingEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446230
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerUseWorkBenchEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerUseWorkBenchEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerUseWorkBenchEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404462a0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnSpeechChallengeAvailable_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnSpeechChallengeAvailable_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnSpeechChallengeAvailable_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446310
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSRadiationDamageEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSRadiationDamageEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSRadiationDamageEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446380
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_HolotapeChatterEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_HolotapeChatterEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_HolotapeChatterEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404463f0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_HolotapePlayEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_HolotapePlayEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_HolotapePlayEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446460
namespace ns_BSTEventSource_TESActivateEvent_ctor {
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
struct LockedLists {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists();
};

// Starts unlocked with empty lists.
LockedLists::LockedLists() : flag(false)
{
}
}   // namespace ns_BSTEventSource_TESActivateEvent_ctor

// @f4 0x1404464d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_TESActiveEffectApplyRemoveEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_TESActiveEffectApplyRemoveEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_TESActiveEffectApplyRemoveEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446540
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_TESActorLocationChangeEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_TESActorLocationChangeEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_TESActorLocationChangeEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404465b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_TESBookReadEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_TESBookReadEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_TESBookReadEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446620
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_TESCellAttachDetachEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_TESCellAttachDetachEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_TESCellAttachDetachEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446690
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_TESCellFullyLoadedEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_TESCellFullyLoadedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_TESCellFullyLoadedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446700
namespace ns_BSTEventSource_TESCellReadyToApplyDecalsEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Thread-safe event source constructor initializing lock state and three sink arrays.
// src: reasoned name
struct SpinLockState {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    SpinLockState() : owningThread(0), lockCount(0) {}
};

struct EventSinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    SpinLockState lock;
    EventSinkArray sinks;
    EventSinkArray addBuffer;
    EventSinkArray removeBuffer;
    bool notifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    notifying = false;
}
}   // namespace ns_BSTEventSource_TESCellReadyToApplyDecalsEvent_ctor

// @f4 0x140446770
namespace ns_BSTEventSource_TESCombatEvent_ctor {
struct ArrayStorage
{
    void* data;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

struct WorkArray
{
    ArrayStorage storage;
    ArraySize size;
};

struct QueueLock
{
    uint32_t owner;
    volatile uint32_t depth;

    QueueLock() : owner(0), depth(0) {}
};

struct WorkQueues
{
    QueueLock lock;
    WorkArray pending;
    WorkArray running;
    WorkArray completed;
    bool stopped;

    WorkQueues();
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);

inline void InitializeArray(WorkArray& array)
{
    BSTArrayHeapAllocator_ctor(&array.storage);
    BSTArrayBase_ctor(&array.size);
}

WorkQueues::WorkQueues()
{
    InitializeArray(pending);
    InitializeArray(running);
    InitializeArray(completed);
    stopped = false;
}

WorkQueues* BSTEventSource_TESCombatEvent_ctor(WorkQueues* queues)
{
    queues->WorkQueues::WorkQueues();
    return queues;
}
}   // namespace ns_BSTEventSource_TESCombatEvent_ctor

// @f4 0x1404467e0
namespace ns_BSTEventSource_TESCommandModeCompleteCommandEvent_ctor {
struct ArrayStorage
{
    void* data;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

struct WorkArray
{
    ArrayStorage storage;
    ArraySize size;
};

struct QueueLock
{
    uint32_t owner;
    volatile uint32_t depth;

    QueueLock() : owner(0), depth(0) {}
};

struct WorkQueues
{
    QueueLock lock;
    WorkArray pending;
    WorkArray running;
    WorkArray completed;
    bool stopped;

    WorkQueues();
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);

inline void InitializeArray(WorkArray& array)
{
    BSTArrayHeapAllocator_ctor(&array.storage);
    BSTArrayBase_ctor(&array.size);
}

WorkQueues::WorkQueues()
{
    InitializeArray(pending);
    InitializeArray(running);
    InitializeArray(completed);
    stopped = false;
}

WorkQueues* BSTEventSource_TESCommandModeCompleteCommandEvent_ctor(WorkQueues* queues)
{
    queues->WorkQueues::WorkQueues();
    return queues;
}
}   // namespace ns_BSTEventSource_TESCommandModeCompleteCommandEvent_ctor

// @f4 0x140446850
namespace ns_BSTEventSource_TESCommandModeEnterEvent_ctor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t size;
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage) throw();
ArrayCount* BSTArrayBase_ctor(ArrayCount* count) throw();

struct GuardedArrays
{
    struct Lock
    {
        struct State
        {
            uint32_t owner;
            uint32_t depth;
        };

        union
        {
            volatile State state;
            volatile uint64_t status;
        };

        Lock()
        {
            state.owner = 0;
            state.depth = 0;
            (void)status;
        }
    };

    struct Array
    {
        ArrayStorage storage;
        ArrayCount count;

        Array() throw()
        {
            BSTArrayHeapAllocator_ctor(&storage);
            BSTArrayBase_ctor(&count);
        }
    };

    Lock lock;
    Array pending;
    Array active;
    Array completed;
    bool processing;

    __forceinline GuardedArrays() throw() : processing(false) {}
    GuardedArrays* BSTEventSource_TESCommandModeEnterEvent_ctor();
};

GuardedArrays* GuardedArrays::BSTEventSource_TESCommandModeEnterEvent_ctor()
{
    this->GuardedArrays::GuardedArrays();
    return this;
}
}   // namespace ns_BSTEventSource_TESCommandModeEnterEvent_ctor

// @f4 0x1404468c0
namespace ns_BSTEventSource_TESCommandModeExitEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_1404468c0 {
public:
    BSTEventSource_1404468c0();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_1404468c0::BSTEventSource_1404468c0() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_TESCommandModeExitEvent_ctor

// @f4 0x140446930
namespace ns_BSTEventSource_TESCommandModeGiveCommandEvent_ctor {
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
    EventLock lock;
    SinkArray sinks;
    SinkArray addBuffer;
    SinkArray removeBuffer;
    bool notifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    notifying = false;
}
}   // namespace ns_BSTEventSource_TESCommandModeGiveCommandEvent_ctor

// @f4 0x1404469a0
namespace ns_BSTEventSource_TESConsciousnessEvent_ctor {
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
struct LockedLists1404469A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1404469A0();
};

// Starts unlocked with empty lists.
LockedLists1404469A0::LockedLists1404469A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_TESConsciousnessEvent_ctor

// @f4 0x140446a10
namespace ns_BSTEventSource_TESContainerChangedEvent_ctor {
struct ArrayStorage {
    void* entries;
    uint32_t capacity;
};

struct ArraySize {
    uint32_t count;
};

extern "C" {
    void BSTArrayHeapAllocator_ctor(ArrayStorage*);
    void BSTArrayBase_ctor(ArraySize*);
}

struct WorkArray {
    ArrayStorage storage;
    ArraySize size;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&size);
    }
};

union QueueLock {
    struct {
        volatile uint32_t owner;
        volatile uint32_t depth;
    } counters;
    uint64_t state;

    uint64_t Read() const volatile { return state; }

    void Initialize()
    {
        counters.owner = 0;
        counters.depth = 0;
        (void)Read();
    }
};

struct WorkQueues {
    QueueLock lock;
    WorkArray pending;
    WorkArray active;
    WorkArray completed;
    bool stopped;
};

WorkQueues* BSTEventSource_TESContainerChangedEvent_ctor(WorkQueues* queues)
{
    queues->lock.Initialize();
    queues->pending.Initialize();
    queues->active.Initialize();
    queues->completed.Initialize();
    queues->stopped = false;
    return queues;
}
}   // namespace ns_BSTEventSource_TESContainerChangedEvent_ctor

// @f4 0x140446a80
namespace ns_BSTEventSource_TESDeathEvent_ctor {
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
    EventLock lock;
    SinkArray sinks;
    SinkArray addBuffer;
    SinkArray removeBuffer;
    bool notifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    notifying = false;
}
}   // namespace ns_BSTEventSource_TESDeathEvent_ctor

// @f4 0x140446af0
namespace ns_BSTEventSource_TESDeferredKillEvent_ctor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t size;
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage) throw();
ArrayCount* BSTArrayBase_ctor(ArrayCount* count) throw();

struct GuardedArrays
{
    struct Lock
    {
        struct State
        {
            uint32_t owner;
            uint32_t depth;
        };

        union
        {
            volatile State state;
            volatile uint64_t status;
        };

        Lock()
        {
            state.owner = 0;
            state.depth = 0;
            (void)status;
        }
    };

    struct Array
    {
        ArrayStorage storage;
        ArrayCount count;

        Array() throw()
        {
            BSTArrayHeapAllocator_ctor(&storage);
            BSTArrayBase_ctor(&count);
        }
    };

    Lock lock;
    Array pending;
    Array active;
    Array completed;
    bool processing;

    __forceinline GuardedArrays() throw() : processing(false) {}
    GuardedArrays* BSTEventSource_TESDeferredKillEvent_ctor();
};

GuardedArrays* GuardedArrays::BSTEventSource_TESDeferredKillEvent_ctor()
{
    this->GuardedArrays::GuardedArrays();
    return this;
}
}   // namespace ns_BSTEventSource_TESDeferredKillEvent_ctor

// @f4 0x140446b60
namespace ns_BSTEventSource_TESDestructionStageChangedEvent_ctor {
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
struct LockedLists140446B60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140446B60();
};

// Starts unlocked with empty lists.
LockedLists140446B60::LockedLists140446B60() : flag(false)
{
}
}   // namespace ns_BSTEventSource_TESDestructionStageChangedEvent_ctor

// @f4 0x140446bd0
namespace ns_BSTEventSource_TESEnterBleedoutEvent_ctor {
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
    EventLock lock;
    SinkArray sinks;
    SinkArray addBuffer;
    SinkArray removeBuffer;
    bool notifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    notifying = false;
}
}   // namespace ns_BSTEventSource_TESEnterBleedoutEvent_ctor

// @f4 0x140446c40
namespace ns_BSTEventSource_TESEnterSneakingEvent_ctor {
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
struct LockedLists140446C40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140446C40();
};

// Starts unlocked with empty lists.
LockedLists140446C40::LockedLists140446C40() : flag(false)
{
}
}   // namespace ns_BSTEventSource_TESEnterSneakingEvent_ctor

// @f4 0x140446cb0
namespace ns_BSTEventSource_TESEquipEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140446cb0 {
public:
    BSTEventSource_140446cb0();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140446cb0::BSTEventSource_140446cb0() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_TESEquipEvent_ctor

// @f4 0x140446d20
namespace ns_BSTEventSource_TESEscortWaitStartEvent_ctor {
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
    EventLock lock;
    SinkArray sinks;
    SinkArray addBuffer;
    SinkArray removeBuffer;
    bool notifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    notifying = false;
}
}   // namespace ns_BSTEventSource_TESEscortWaitStartEvent_ctor

// @f4 0x140446d90
namespace ns_BSTEventSource_TESEscortWaitStopEvent_ctor {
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
struct LockedLists140446D90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140446D90();
};

// Starts unlocked with empty lists.
LockedLists140446D90::LockedLists140446D90() : flag(false)
{
}
}   // namespace ns_BSTEventSource_TESEscortWaitStopEvent_ctor
