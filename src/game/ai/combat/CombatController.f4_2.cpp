// Functions of game/ai/combat/CombatController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x1408a00c0  game/ai/combat/CombatController.cpp:1054
struct CombatAimController;

// Stand-in for the owning object: only the members this function touches, at their real offsets.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct CombatController {
    char pad_head[0x30];
    BSSpinLock Lock;
    char pad_mid[0x98 - 0x38];
    PointerArray aimControllers;
};

// Scoped guard: takes the lock now and releases it when the scope ends.
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

// Locks the owner, appends the controller to its array under the lock.
void CombatController_AddAimController(CombatController* self, CombatAimController* apAimController) {
    SpinLockGuard guard(&self->Lock);
    PointerArray* array = &self->aimControllers;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = apAimController;
        }
    }
}

// @f4 0x1408a5b50  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatActorHitEvent {
struct CombatDelegateBase;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatActorHitEvent(CombatEventSource* table, CombatDelegateBase* callback);

extern uint32_t CombatEventT_CombatActorHitEvent_uiEventID;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct CombatDelegateBase {
    void* pObjectPtr_pPointer;
    void* field_08;
    void (*pFunction)(CombatDelegateBase* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct BSTSmallArray_CombatDelegateBase_16 {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            CombatDelegateBase* heap;
            CombatDelegateBase buffer[16];
        };
    };

    BSTSmallArray_CombatDelegateBase_16() { BSTArrayBase_ctor(&base); }

    ~BSTSmallArray_CombatDelegateBase_16()
    {
        if (data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&ExtendedBuffer);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    CombatDelegateBase* data() { return ExtendedBuffer.local ? ExtendedBuffer.buffer : ExtendedBuffer.heap; }

    Allocator ExtendedBuffer;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    BSTScatterTableEntry* entry;
    bool found;
};

struct CombatEventSource {
    uint8_t field_00[0xc];
    uint32_t Map_uiSize;
    uint8_t field_10[0x8];
    BSTScatterTableEntry* Map_pTerminator;
    uint8_t field_20[0x8];
    BSTScatterTableEntry* Map_pTable;
    BSSpinLock Lock;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;

    BSTScatterTableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        BSTScatterTableEntry* result = NULL;
        if (Map_pTable) {
            BSTScatterTableEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != Map_pTerminator);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
    bool NotifyInternal(void* argument);
};

// Calls every callback registered under the current key, under the table's lock.
bool CombatEventSource::NotifyInternal(void* arEvent)
{
    bool called = false;
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatActorHitEvent_uiEventID)) > 0) {
        ScopedLock guard(&Lock);

        uint32_t key = CombatEventT_CombatActorHitEvent_uiEventID;
        uint32_t stamp = uiModifiedCount;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);

        TableLookup found = find(key, hash);
        if (found.found) {
            void* parray = found.entry->Value;
            BSTSmallArray_CombatDelegateBase_16 arrayCopy;
            BSTArray_CopyTo_CombatDelegateBase(parray, &arrayCopy);

            for (uint32_t i = 0; i < arrayCopy.base.size; ++i) {
                CombatDelegateBase* callback = &arrayCopy.data()[i];
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatActorHitEvent(this, callback)) {
                    callback->pFunction(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatActorHitEvent

// @f4 0x1408a5d40  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatAreaChangedEvent {
struct CombatDelegateBase;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatAreaChangedEvent(CombatEventSource* table, CombatDelegateBase* callback);

extern uint32_t CombatEventT_CombatAreaChangedEvent_uiEventID;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct CombatDelegateBase {
    void* pObjectPtr_pPointer;
    void* field_08;
    void (*pFunction)(CombatDelegateBase* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct BSTSmallArray_CombatDelegateBase_16 {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            CombatDelegateBase* heap;
            CombatDelegateBase buffer[16];
        };
    };

    BSTSmallArray_CombatDelegateBase_16() { BSTArrayBase_ctor(&base); }

    ~BSTSmallArray_CombatDelegateBase_16()
    {
        if (data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&ExtendedBuffer);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    CombatDelegateBase* data() { return ExtendedBuffer.local ? ExtendedBuffer.buffer : ExtendedBuffer.heap; }

    Allocator ExtendedBuffer;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    BSTScatterTableEntry* entry;
    bool found;
};

struct CombatEventSource {
    uint8_t field_00[0xc];
    uint32_t Map_uiSize;
    uint8_t field_10[0x8];
    BSTScatterTableEntry* Map_pTerminator;
    uint8_t field_20[0x8];
    BSTScatterTableEntry* Map_pTable;
    BSSpinLock Lock;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;

    BSTScatterTableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        BSTScatterTableEntry* result = NULL;
        if (Map_pTable) {
            BSTScatterTableEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != Map_pTerminator);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
    bool NotifyInternal(void* argument);
};

// Calls every callback registered under the current key, under the table's lock.
bool CombatEventSource::NotifyInternal(void* arEvent)
{
    bool called = false;
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatAreaChangedEvent_uiEventID)) > 0) {
        ScopedLock guard(&Lock);

        uint32_t key = CombatEventT_CombatAreaChangedEvent_uiEventID;
        uint32_t stamp = uiModifiedCount;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);

        TableLookup found = find(key, hash);
        if (found.found) {
            void* parray = found.entry->Value;
            BSTSmallArray_CombatDelegateBase_16 arrayCopy;
            BSTArray_CopyTo_CombatDelegateBase(parray, &arrayCopy);

            for (uint32_t i = 0; i < arrayCopy.base.size; ++i) {
                CombatDelegateBase* callback = &arrayCopy.data()[i];
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatAreaChangedEvent(this, callback)) {
                    callback->pFunction(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatAreaChangedEvent

// @f4 0x1408a5f30  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatMeleeAttackEvent {
struct CombatDelegateBase;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatMeleeAttackEvent(CombatEventSource* table, CombatDelegateBase* callback);

extern uint32_t CombatEventT_CombatMeleeAttackEvent_uiEventID;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct CombatDelegateBase {
    void* pObjectPtr_pPointer;
    void* field_08;
    void (*pFunction)(CombatDelegateBase* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct BSTSmallArray_CombatDelegateBase_16 {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            CombatDelegateBase* heap;
            CombatDelegateBase buffer[16];
        };
    };

    BSTSmallArray_CombatDelegateBase_16() { BSTArrayBase_ctor(&base); }

    ~BSTSmallArray_CombatDelegateBase_16()
    {
        if (data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&ExtendedBuffer);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    CombatDelegateBase* data() { return ExtendedBuffer.local ? ExtendedBuffer.buffer : ExtendedBuffer.heap; }

    Allocator ExtendedBuffer;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    BSTScatterTableEntry* entry;
    bool found;
};

struct CombatEventSource {
    uint8_t field_00[0xc];
    uint32_t Map_uiSize;
    uint8_t field_10[0x8];
    BSTScatterTableEntry* Map_pTerminator;
    uint8_t field_20[0x8];
    BSTScatterTableEntry* Map_pTable;
    BSSpinLock Lock;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;

    BSTScatterTableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        BSTScatterTableEntry* result = NULL;
        if (Map_pTable) {
            BSTScatterTableEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != Map_pTerminator);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
    bool NotifyInternal(void* argument);
};

// Calls every callback registered under the current key, under the table's lock.
bool CombatEventSource::NotifyInternal(void* arEvent)
{
    bool called = false;
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatMeleeAttackEvent_uiEventID)) > 0) {
        ScopedLock guard(&Lock);

        uint32_t key = CombatEventT_CombatMeleeAttackEvent_uiEventID;
        uint32_t stamp = uiModifiedCount;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);

        TableLookup found = find(key, hash);
        if (found.found) {
            void* parray = found.entry->Value;
            BSTSmallArray_CombatDelegateBase_16 arrayCopy;
            BSTArray_CopyTo_CombatDelegateBase(parray, &arrayCopy);

            for (uint32_t i = 0; i < arrayCopy.base.size; ++i) {
                CombatDelegateBase* callback = &arrayCopy.data()[i];
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatMeleeAttackEvent(this, callback)) {
                    callback->pFunction(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatMeleeAttackEvent

// @f4 0x1408a6120  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatProjectileFiredEvent {
struct CombatDelegateBase;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatProjectileFiredEvent(CombatEventSource* table, CombatDelegateBase* callback);

extern uint32_t CombatEventT_CombatProjectileFiredEvent_uiEventID;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct CombatDelegateBase {
    void* pObjectPtr_pPointer;
    void* field_08;
    void (*pFunction)(CombatDelegateBase* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct BSTSmallArray_CombatDelegateBase_16 {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            CombatDelegateBase* heap;
            CombatDelegateBase buffer[16];
        };
    };

    BSTSmallArray_CombatDelegateBase_16() { BSTArrayBase_ctor(&base); }

    ~BSTSmallArray_CombatDelegateBase_16()
    {
        if (data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&ExtendedBuffer);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    CombatDelegateBase* data() { return ExtendedBuffer.local ? ExtendedBuffer.buffer : ExtendedBuffer.heap; }

    Allocator ExtendedBuffer;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    BSTScatterTableEntry* entry;
    bool found;
};

struct CombatEventSource {
    uint8_t field_00[0xc];
    uint32_t Map_uiSize;
    uint8_t field_10[0x8];
    BSTScatterTableEntry* Map_pTerminator;
    uint8_t field_20[0x8];
    BSTScatterTableEntry* Map_pTable;
    BSSpinLock Lock;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;

    BSTScatterTableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        BSTScatterTableEntry* result = NULL;
        if (Map_pTable) {
            BSTScatterTableEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != Map_pTerminator);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
    bool NotifyInternal(void* argument);
};

// Calls every callback registered under the current key, under the table's lock.
bool CombatEventSource::NotifyInternal(void* arEvent)
{
    bool called = false;
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatProjectileFiredEvent_uiEventID)) > 0) {
        ScopedLock guard(&Lock);

        uint32_t key = CombatEventT_CombatProjectileFiredEvent_uiEventID;
        uint32_t stamp = uiModifiedCount;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);

        TableLookup found = find(key, hash);
        if (found.found) {
            void* parray = found.entry->Value;
            BSTSmallArray_CombatDelegateBase_16 arrayCopy;
            BSTArray_CopyTo_CombatDelegateBase(parray, &arrayCopy);

            for (uint32_t i = 0; i < arrayCopy.base.size; ++i) {
                CombatDelegateBase* callback = &arrayCopy.data()[i];
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatProjectileFiredEvent(this, callback)) {
                    callback->pFunction(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatProjectileFiredEvent
