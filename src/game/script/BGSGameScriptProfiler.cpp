// Functions of game/script/BGSGameScriptProfiler in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <ctype.h>
#include <stdint.h>
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include "shared/ChainTarget.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapEntry.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"
#include "shared/StringHandle.h"
#include "types/BSLog.h"
#include "types/ScrapHeap.h"
#include "types/BSTimer.h"
#include "enums/BSContainer.h"
#include "types/BSScript_ObjectTypeInfo.h"
#include "BSFixedString.h"
#include "layout/BSTScatterTableKernel_BSFixedString_BSLog.h"
#include "layout/BSTScatterTableKernel_unsigned_int64_BSLog.h"
#include "layout/BSTScatterTableKernel_unsigned_int_BSLog.h"
#include "shared/BSTTuple.h"
#include "BSTArray.inl"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

template <class L, class R> struct ArrayEqualFunctor;
template <class T0, class T1> struct BSTTuple;

// @f4 0x1413422f0  game/script/BGSGameScriptProfiler.cpp:156
namespace ns_GameScript_Profiler_dtor {
struct ProfileName
{
    const char* text;
    uint64_t token;
};

struct ProfileNameArray;
void BSFixedString_dtor(ProfileName* name);
void BSTArrayHeapAllocator_Deallocate(ProfileNameArray* array);
void BSTArrayHeapAllocator_dtor(ProfileNameArray* array);
void BSTArrayBase_dtor(uint32_t* count);

struct ProfileNameArray
{
    ProfileName* names;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void Destroy()
    {
        ProfileName* name = names;
        if (name)
        {
            if (count)
            {
                size_t remaining = count;
                do
                {
                    BSFixedString_dtor(name);
                    ++name;
                } while (--remaining);
            }
            BSTArrayHeapAllocator_Deallocate(this);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct ProfileTable
{
    void* dispatch;
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const void* chainEnd;
    void* allocator;
    void* entries;
};

struct ProfileMap
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const void* chainEnd;
    void* allocator;
    void* entries;
};

struct Profiler
{
    const void* dispatch;
    void* profileOutput;
    void* pGlobalProfilingLog;
    uint64_t sampleCount;
    ProfileTable scripts;
    ProfileTable functions;
    ProfileMap events;
    ProfileNameArray WatchedStackRoots;
};

extern const void* const GameScript_Profiler_vftable[];
void GameScript_Profiler_DropAllRunningData(Profiler* profiler);
void BSTScatterTableBase_dtor_uint64_BSLog(ProfileMap* events);
void BSTScatterTableBase_dtor_BSFixedString_BSLog(ProfileTable* functions);
void BSTScatterTableBase_dtor_uint_BSLog(ProfileTable* scripts);
void BSScript_IProfilePolicy_dtor(Profiler* profiler);

void GameScript_Profiler_dtor(Profiler* profiler)
{
    profiler->dispatch = GameScript_Profiler_vftable;
    GameScript_Profiler_DropAllRunningData(profiler);
    profiler->WatchedStackRoots.Destroy();
    BSTScatterTableBase_dtor_uint64_BSLog(&profiler->events);
    BSTScatterTableBase_dtor_BSFixedString_BSLog(&profiler->functions);
    BSTScatterTableBase_dtor_uint_BSLog(&profiler->scripts);
    return BSScript_IProfilePolicy_dtor(profiler);
}
}   // namespace ns_GameScript_Profiler_dtor

// @f4 0x141342630  game/script/BGSGameScriptProfiler.cpp:175
namespace ns_GameScript_Profiler_GlobalProfiling {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct GameScript_Profiler {
    uint8_t unk00[8];
    BSSpinLock kDataLock;
    void* pGlobalProfilingLog;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern "C" void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* pState);
extern "C" void* __fastcall MemoryManager_Allocate(void* mgr, uint32_t size, uint32_t a3, uint32_t a4);
extern "C" void* __fastcall BSLog_ctor(void* mem, const char* name, const char* path, uint32_t a4, uint32_t a5, uint32_t a6);
extern "C" void __fastcall BSLog_dtor(void* log);
extern "C" void __fastcall MemoryManager_Deallocate(void* mgr, void* p, uint32_t a3);

void __fastcall LocalTarget(GameScript_Profiler* self, uint8_t abProfile) {
    LockGuard guard(&self->kDataLock);
    if (abProfile) {
        if (!self->pGlobalProfilingLog) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, 0);
            self->pGlobalProfilingLog = mem ? BSLog_ctor(mem, "Global", "Logs/Script/Profiling", 0, 4, 0x800) : 0;
        }
    } else {
        void* log = self->pGlobalProfilingLog;
        if (log) {
            BSLog_dtor(log);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, log, 0);
        }
        self->pGlobalProfilingLog = 0;
    }
}
}   // namespace ns_GameScript_Profiler_GlobalProfiling

// @f4 0x141342760  game/script/BGSGameScriptProfiler.cpp:192
namespace ns_GameScript_Profiler_IsGlobalProfiling {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name); // lock

// Holds a spin lock until released.
struct Locker
{
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }
    void Release()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Profiler
{
    bool GameScript_Profiler_IsGlobalProfiling();

    uint64_t   unk00;
    BSSpinLock kDataLock;  // 0x08
    void*      pGlobalProfilingLog; // 0x10
};

// Reports, under the lock, whether a value is set.
bool Profiler::GameScript_Profiler_IsGlobalProfiling()
{
    Locker locker(&kDataLock);
    bool result = pGlobalProfilingLog != NULL;
    locker.Release();
    return result;
}
}   // namespace ns_GameScript_Profiler_IsGlobalProfiling

// @f4 0x141342ad0  game/script/BGSGameScriptProfiler.cpp:223
namespace ns_GameScript_Profiler_UnregisterStackForProfile {
// src: PC_PDB_2019 0x141342ad0
// GameScript::Profiler::UnregisterStackForProfile(unsigned int)

extern "C" {
    void BSStringT_char_36_FixedLengthMemoryManagementPol_SPrintF(void* buffer, const char* format, uint64_t value, uint32_t id);
    void MemoryManager_Deallocate(void* manager, void* block, bool release);
    void MemoryManager_UpdateInitState(void* manager, unsigned int* fence);
    void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t id, uint32_t seed);
    long long BSTimer_GetHighPrecisionTime(const void* timer);
    void BSLog_dtor(void* log);
    bool BSLog_WriteEntry(void* log, const char* category, bool flush);

    extern uint64_t BSTimer_uiFrequency;
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

struct BSTScatterTableEntry_unsigned_int_BSLog_ptr
{
    unsigned int Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* pNext;
};

struct BSStaticStringT_36
{
    char text[40];
    const char* pString;
    int flag;
};

namespace GameScript
{

class Profiler
{
public:
    void UnregisterStackForProfile(unsigned int auiStackID);

private:
    void* vtable;
    BSSpinLock kDataLock;
    void* pGlobalProfilingLog;
    unsigned char pad0[0xc];
    unsigned int kWatchedStacks_uiSize;
    unsigned int kWatchedStacks_uiFree;
    unsigned char pad1[4];
    void* kWatchedStacks_pTerminator;
    unsigned char pad2[4];
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* pTable;
    unsigned char pad3[0x78];
    long long ktimer_iHighPrecisionInitTime;
};

void Profiler::UnregisterStackForProfile(unsigned int auiStackID)
{
    BSAutoLock<BSSpinLock> klock(kDataLock);

    uint32_t crc;
    BSCRC32_GenerateCRC_2(crc, auiStackID, 0);

    BSTScatterTableEntry_unsigned_int_BSLog_ptr* found = 0;
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* table = pTable;
    if (table)
    {
        size_t slot = (size_t)(kWatchedStacks_uiSize - 1) & (size_t)crc;
        BSTScatterTableEntry_unsigned_int_BSLog_ptr* node = table + slot;
        if (node && node->pNext)
        {
            do
            {
                if (node->Key == auiStackID)
                {
                    found = node;
                    break;
                }
                node = node->pNext;
            } while (node && node != kWatchedStacks_pTerminator);
        }
    }

    bool bFound = (found != 0);
    if (bFound && bFound)
    {
        void* plog = found->Value;
        if (plog)
        {
            BSStaticStringT_36 sbuffer;
            sbuffer.pString = 0;
            sbuffer.flag = 0;

            long long now = BSTimer_GetHighPrecisionTime(&ktimer_iHighPrecisionInitTime);
            unsigned long long elapsed = (unsigned long long)(now - ktimer_iHighPrecisionInitTime) * 1000000ULL / BSTimer_uiFrequency;
            BSStringT_char_36_FixedLengthMemoryManagementPol_SPrintF(&sbuffer, "%I64u^DONE^%u", elapsed, auiStackID);
            BSLog_WriteEntry(plog, sbuffer.pString ? sbuffer.pString : "", false);
            BSLog_dtor(plog);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, plog, false);
        }

        uint32_t crc2;
        BSCRC32_GenerateCRC_2(crc2, auiStackID, 0);
        BSTScatterTableEntry_unsigned_int_BSLog_ptr* table2 = pTable;
        if (table2)
        {
            size_t slot2 = (size_t)(kWatchedStacks_uiSize - 1) & (size_t)crc2;
            BSTScatterTableEntry_unsigned_int_BSLog_ptr* node2 = table2 + slot2;
            if (node2->pNext)
            {
                BSTScatterTableEntry_unsigned_int_BSLog_ptr* prev = 0;
                do
                {
                    if (node2->Key == auiStackID)
                    {
                        BSTScatterTableEntry_unsigned_int_BSLog_ptr* nextNode = node2->pNext;
                        if (nextNode == kWatchedStacks_pTerminator)
                        {
                            if (prev)
                                prev->pNext = (BSTScatterTableEntry_unsigned_int_BSLog_ptr*)kWatchedStacks_pTerminator;
                            node2->pNext = 0;
                        }
                        else
                        {
                            node2->pNext = 0;
                            memcpy_s(node2, 0x18, nextNode, 0x18);
                            nextNode->pNext = 0;
                        }
                        ++kWatchedStacks_uiFree;
                        break;
                    }
                    prev = node2;
                    node2 = node2->pNext;
                } while (node2 != kWatchedStacks_pTerminator);
            }
        }
    }


}

} // namespace GameScript
}   // namespace ns_GameScript_Profiler_UnregisterStackForProfile

// @f4 0x141343680  game/script/BGSGameScriptProfiler.cpp:333
namespace ns_GameScript_Profiler_UnregisterObjectForProfile {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void BSCRC32_GenerateCRC_uint64(uint32_t& crc, const void* key, uint32_t seed);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct TrackedObject {
    void BSLog_dtor();
};

struct BSTScatterTableEntry_unsigned___int64_BSLog_ptr {
    const void* Key;
    TrackedObject* Value;
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* pNext;
};

struct BSTDefaultScatterTable_unsigned___int64_BSLog_ptr {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* pTerminator;
    void* unk18;
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* pTable;

    bool Find(const void* key, TrackedObject*& value)
    {
        uint32_t crc;
        BSCRC32_GenerateCRC_uint64(crc, key, 0);
        BSTScatterTableEntry_unsigned___int64_BSLog_ptr* found = 0;
        if (pTable) {
            BSTScatterTableEntry_unsigned___int64_BSLog_ptr* entry = &pTable[crc & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        bool ok = found != 0;
        if (ok)
            value = found->Value;
        return ok;
    }
};

struct SpinLockScope {
    BSSpinLock* lock;
};

struct Profiler {
    void* unk00;
    BSSpinLock kDataLock;
    void* pGlobalProfilingLog;
    void* unk18;
    void* unk20;
    void* unk28;
    void* kWatchedStacks_pTerminator;
    void* unk38;
    void* kWatchedStacks_pTable;
    void* unk48;
    void* unk50;
    void* unk58;
    void* kWatchedScripts_pTerminator;
    void* unk68;
    void* kWatchedScripts_pTable;
    void* unk78;
    BSTDefaultScatterTable_unsigned___int64_BSLog_ptr table;

    void GameScript_Profiler_UnregisterObjectForProfile(const void* key);
};

void Profiler::GameScript_Profiler_UnregisterObjectForProfile(const void* ahCObj)
{
    SpinLockScope scope = { &kDataLock };
    BSSpinLock_Lock(scope.lock, 0);
    TrackedObject* plog;
    if (table.Find(ahCObj, plog)) {
        if (plog) {
            plog->BSLog_dtor();
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(plog, false);
        }
        uint32_t crc;
        BSCRC32_GenerateCRC_uint64(crc, ahCObj, 0);
        if (table.pTable) {
            BSTScatterTableEntry_unsigned___int64_BSLog_ptr* entry = &table.pTable[crc & (table.uiSize - 1)];
            if (entry->pNext) {
                BSTScatterTableEntry_unsigned___int64_BSLog_ptr* previous = 0;
                bool removed = false;
                do {
                    if (entry->Key == ahCObj) {
                        BSTScatterTableEntry_unsigned___int64_BSLog_ptr* next = entry->pNext;
                        if (next == table.pTerminator) {
                            if (previous)
                                previous->pNext = table.pTerminator;
                            entry->pNext = 0;
                        } else {
                            entry->pNext = 0;
                            memcpy_s(entry, sizeof(BSTScatterTableEntry_unsigned___int64_BSLog_ptr), next, sizeof(BSTScatterTableEntry_unsigned___int64_BSLog_ptr));
                            next->pNext = 0;
                        }
                        ++table.uiFree;
                        removed = true;
                    } else {
                        previous = entry;
                        entry = entry->pNext;
                    }
                } while (!removed && entry != table.pTerminator);
            }
        }
    }
    if (scope.lock) {
        uint32_t count = scope.lock->lockCount;
        if (count - 1 == 0) {
            scope.lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&scope.lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&scope.lock->lockCount);
        }
    }
}
}   // namespace ns_GameScript_Profiler_UnregisterObjectForProfile

// @f4 0x141343a10  game/script/BGSGameScriptProfiler.cpp:363
namespace ns_GameScript_Profiler_VMPaused {
struct MemoryManager {
  void MemoryManager_UpdateInitState(int *);
  ScrapHeap *GetThreadScrapHeap();
};
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void BSSpinLock_Lock(BSSpinLock *, const char *);

struct ProfileLock {
  BSSpinLock *lock;
  ProfileLock(BSSpinLock &value) : lock(&value) { BSSpinLock_Lock(lock, 0); }
  void release() {
    if (lock) {
      long count = lock->lockCount;
      long remaining = count - 1;
      if (!remaining) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount,
                                    remaining, count);
      } else {
        _InterlockedDecrement((long*)&lock->lockCount);
      }
    }
  }
};
template <class Key> struct LogMap {
  struct Entry {
    Key key;
    BSLog *log;
    Entry *next;
  };
  struct Iterator {
    enum Position { First, End };
    Entry *current;
    Entry *limit;
    bool atOccupiedOrEnd() const { return current >= limit || current->next; }
    void skip() {
      while (!atOccupiedOrEnd())
        ++current;
    }
    Iterator(const LogMap &map, Position position) : current(0), limit(0) {
      if (position == First) {
        if (map.entries) {
          limit = map.entries + map.capacity;
          current = map.entries;
          skip();
        }
      } else {
        current = map.entries ? map.entries + map.capacity : 0;
        limit = current;
      }
    }
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
    const Entry &operator*() const { return *current; }
    Iterator &operator++() {
      do {
        ++current;
      } while (current < limit && !current->next);
      return *this;
    }
  };
  unsigned long long allocatorState;
  unsigned state, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Iterator begin() const { return Iterator(*this, Iterator::First); }
  Iterator end() const { return Iterator(*this, Iterator::End); }
};
struct Profiler;
struct ProfileEvent {
  char *&slogLine;
  const char *&ptagString;
  Profiler *__this;
  void BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(BSLog *);
};
struct Profiler {
  void *methods;
  BSSpinLock kDataLock;
  BSLog *pGlobalProfilingLog;
  LogMap<unsigned> kWatchedStacks;
  LogMap<const char *> kWatchedScripts;
  LogMap<size_t> kWatchedObjects;
  void VMPaused(bool paused);
};

void Profiler::VMPaused(bool aPaused) {
  char *slogLine = 0;
  const char *ptagString = aPaused ? "VM_PAUSE" : "VM_RESUME";
  ProfileEvent logEvent = {slogLine, ptagString, this};
  ProfileLock guard(kDataLock);
  if (pGlobalProfilingLog)
    logEvent.BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(pGlobalProfilingLog);
  for (const auto &entry : kWatchedStacks) {
    if (entry.log)
      logEvent.BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(entry.log);
  }
  for (const auto &entry : kWatchedScripts) {
    if (entry.log)
      logEvent.BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(entry.log);
  }
  for (const auto &entry : kWatchedObjects) {
    if (entry.log)
      logEvent.BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(entry.log);
  }
  guard.release();
  if (slogLine) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.GetThreadScrapHeap()->Deallocate(slogLine);
  }
}
}   // namespace ns_GameScript_Profiler_VMPaused

// @f4 0x141343db0  game/script/BGSGameScriptProfiler.cpp:446
namespace ns_GameScript_Profiler_StackFramePushed {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct BSScript_Variable {
    uint64_t VarType;
    uint64_t uiValue;
    BSScript_Variable() : VarType(0) {
        *reinterpret_cast<uint32_t*>(&VarType) = 0;
        uiValue = 0;
    }
};

struct Pack_1343db0 {
    void* vtbl;
    BSScript_Variable kSelfVar;
    uint64_t sScriptName;
    uint64_t sStateName;
    uint64_t sFunctionName;
};

struct Profiler {
    uint8_t unk00[8];
    BSSpinLock kDataLock;
};

extern uint8_t GameScript_RawProfileCallQuery_vftable;
extern "C" void __fastcall BSScript_Variable_Assign(void* dst, void* arg4);
extern "C" void __fastcall BSFixedString_ctor_2(uint64_t* dst, void* src);
extern "C" uint8_t __fastcall GameScript_Profiler_MatchesStackRoots(Profiler* self, Pack_1343db0* pack);
extern "C" void __fastcall GameScript_Profiler_RegisterStackForProfile(Profiler* self, uint32_t a2);
extern "C" void __fastcall GameScript_Profiler_EvaluateStackMessage(Profiler* self, const char* name, uint32_t a2, uint32_t a3, Pack_1343db0* pack);
extern "C" void __fastcall BSFixedString_dtor(uint64_t* s);
extern "C" void __fastcall BSScript_Variable_Cleanup(void* p);

void __fastcall LocalTarget(Profiler* self, uint32_t aStackID, uint32_t aFrameNumber, void* aSelf, void* aScriptName, void* aStateName, void* aFunctionName) {
    Pack_1343db0 query;
    query.vtbl = &GameScript_RawProfileCallQuery_vftable;
    BSScript_Variable_Assign(&query.kSelfVar, aSelf);
    BSFixedString_ctor_2(&query.sScriptName, aScriptName);
    BSFixedString_ctor_2(&query.sStateName, aStateName);
    BSFixedString_ctor_2(&query.sFunctionName, aFunctionName);
    {
        LockGuard guard(&self->kDataLock);
        if (aFrameNumber == 0 && GameScript_Profiler_MatchesStackRoots(self, &query)) {
            GameScript_Profiler_RegisterStackForProfile(self, aStackID);
        }
        GameScript_Profiler_EvaluateStackMessage(self, "PUSH", aStackID, aFrameNumber, &query);
    }
    BSFixedString_dtor(&query.sFunctionName);
    BSFixedString_dtor(&query.sStateName);
    BSFixedString_dtor(&query.sScriptName);
    BSScript_Variable_Cleanup(&query.kSelfVar);
}
}   // namespace ns_GameScript_Profiler_StackFramePushed

// @f4 0x141343ef0  game/script/BGSGameScriptProfiler.cpp:468
namespace ns_GameScript_Profiler_StackFramePopQueued {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct BSScript_Variable {
    uint64_t VarType;
    uint64_t uiValue;
    BSScript_Variable() : VarType(0) {
        *reinterpret_cast<uint32_t*>(&VarType) = 0;
        uiValue = 0;
    }
};

struct Pack_1343ef0 {
    void* vtbl;
    BSScript_Variable kSelfVar;
    uint64_t sScriptName;
    uint64_t sStateName;
    uint64_t sFunctionName;
};

struct Profiler {
    uint8_t unk00[8];
    BSSpinLock kDataLock;
};

extern uint8_t GameScript_RawProfileCallQuery_vftable;
extern "C" void __fastcall BSScript_Variable_Assign(void* dst, void* arg4);
extern "C" void __fastcall BSFixedString_ctor_2(uint64_t* dst, void* src);
extern "C" void __fastcall GameScript_Profiler_EvaluateStackMessage(Profiler* self, const char* name, uint32_t a2, uint32_t a3, Pack_1343ef0* pack);
extern "C" void __fastcall BSFixedString_dtor(uint64_t* s);
extern "C" void __fastcall BSScript_Variable_Cleanup(void* p);

void __fastcall LocalTarget(Profiler* self, uint32_t auiStackID, uint32_t auiFrameNumber, void* akSelf, void* asScriptName, void* asStateName, void* asFunctionName) {
    Pack_1343ef0 kquery;
    kquery.vtbl = &GameScript_RawProfileCallQuery_vftable;
    BSScript_Variable_Assign(&kquery.kSelfVar, akSelf);
    BSFixedString_ctor_2(&kquery.sScriptName, asScriptName);
    BSFixedString_ctor_2(&kquery.sStateName, asStateName);
    BSFixedString_ctor_2(&kquery.sFunctionName, asFunctionName);
    {
        LockGuard guard(&self->kDataLock);
        GameScript_Profiler_EvaluateStackMessage(self, "QUEUE_POP", auiStackID, auiFrameNumber, &kquery);
    }
    BSFixedString_dtor(&kquery.sFunctionName);
    BSFixedString_dtor(&kquery.sStateName);
    BSFixedString_dtor(&kquery.sScriptName);
    BSScript_Variable_Cleanup(&kquery.kSelfVar);
}
}   // namespace ns_GameScript_Profiler_StackFramePopQueued

// @f4 0x141344ab0  game/script/BGSGameScriptProfiler.cpp:33
// GameScript_FixupFilename
void GameScript_FixupFilename(char* asFilenameBuffer, uint32_t auiStrLen)
{
    if (auiStrLen >= 0x24) {
        asFilenameBuffer[0x24] = 0;
        auiStrLen = 0x24;
    }
    for (uint32_t i = 0; i < auiStrLen; ++i) {
        char c = asFilenameBuffer[i];
        if (c != '_' && !isalnum(c)) {
            asFilenameBuffer[i] = '_';
        }
    }
}

// @f4 0x141344ca0  game/script/BGSGameScriptProfiler.cpp:388
namespace ns_BGSGameScriptProfiler_lambda_9744c104_operator_call {
void BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSGameScriptProfiler_lambda_9744c104_operator_call(char* self, char* arg1, char* apLog)
{
    if (apLog != 0) {
        char* value1 = *reinterpret_cast<char**>(self);
        BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(value1, apLog);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptProfiler_lambda_9744c104_operator_call

// @f4 0x141344ce0  game/script/BGSGameScriptProfiler.cpp:396
namespace ns_BGSGameScriptProfiler_lambda_626e4db4_operator_call {
extern "C" {
    void BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(void* param_rcx, void* param_rdx);
}

struct TargetContainer {
    void* logEvent;
};

int32_t BGSGameScriptProfiler_lambda_626e4db4_operator_call(TargetContainer* self, void* param_rdx, void* apLog)
{
    if (apLog != nullptr)
    {
        BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(self->logEvent, apLog);
    }

    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptProfiler_lambda_626e4db4_operator_call

// @f4 0x141344d20  game/script/BGSGameScriptProfiler.cpp:404
namespace ns_BGSGameScriptProfiler_lambda_047ca443_operator_call {
extern "C" {
    void BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(void* param_rcx, void* param_rdx);
}

struct TargetContainer {
    void* logEvent;
};

int32_t BGSGameScriptProfiler_lambda_047ca443_operator_call(TargetContainer* self, void* param_rdx, void* apLog)
{
    if (apLog != nullptr)
    {
        BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(self->logEvent, apLog);
    }

    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptProfiler_lambda_047ca443_operator_call

// @f4 0x141344d50  game/script/BGSGameScriptProfiler.cpp:524
namespace ns_BGSGameScriptProfiler_lambda_19d7f555_ctor {
uint64_t BSFixedString_ctor_2();

uint64_t BGSGameScriptProfiler_lambda_19d7f555_ctor(uint64_t self, uint64_t _ScriptName, uint64_t _EmptyHandle, uint64_t _SelfHandle, uint64_t _RetVal)
{
    BSFixedString_ctor_2();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(_EmptyHandle);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(_SelfHandle);
    *reinterpret_cast<uint64_t*>(self + 0x10) = value4;
    *reinterpret_cast<uint64_t*>(self + 0x18) = _RetVal;
    return self;
}
}   // namespace ns_BGSGameScriptProfiler_lambda_19d7f555_ctor

// @f4 0x141344e20  game/script/BGSGameScriptProfiler.cpp:539
namespace ns_BGSGameScriptProfiler_lambda_be08c49b_operator_call {
namespace BSScript
{
    struct TypeInfo
    {
        union
        {
            uint64_t raw;
            uint32_t type;
        };

        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }
    };

    struct Variable
    {
        Variable() : VarType(0), uiValue(0) {}

        TypeInfo VarType;      // 0x00
        uint64_t uiValue;     // 0x08
    };
}

void BSScript_Variable_Cleanup(BSScript::Variable* variable);

class IProfileCallQuery
{
public:
    virtual void Fill(BSScript::Variable* out);     // 0x00
    virtual uint64_t Get8();                        // 0x08
    virtual uint64_t Get10();                       // 0x10
    virtual uint64_t Get18();                       // 0x18
};

struct Key { void* value; };

void GameScript_Profiler_CreateLogEntry(void* a, uint64_t b, uint32_t c, uint32_t d, BSScript::Variable* var,
                   uint64_t e, uint64_t f, uint64_t g, Key** h);
void* BSLog_WriteEntry(void* out, Key* key, uint64_t flags);

class Lambda_BGSGameScriptProfiler_lambda_be08c49b_operator_call
{
public:
    void* BGSGameScriptProfiler_lambda_be08c49b_operator_call(void* out);

    Key** slogLine;            // 0x00
    IProfileCallQuery** apQuery;      // 0x08
    void* __this;                   // 0x10
    uint64_t* asPrefix;                // 0x18
    uint32_t* auiStackID;                // 0x20
    uint32_t* auiFrameNumber;               // 0x28
};

void* Lambda_BGSGameScriptProfiler_lambda_be08c49b_operator_call::BGSGameScriptProfiler_lambda_be08c49b_operator_call(void* arLog)
{
    if (*slogLine == 0)
    {
        BSScript::Variable self;
        (*apQuery)->Fill(&self);
        GameScript_Profiler_CreateLogEntry(__this, *asPrefix, *auiStackID, *auiFrameNumber, &self, (*apQuery)->Get8(), (*apQuery)->Get10(), (*apQuery)->Get18(), slogLine);
        BSScript_Variable_Cleanup(&self);
    }
    return BSLog_WriteEntry(arLog, *slogLine, 0);
}
}   // namespace ns_BGSGameScriptProfiler_lambda_be08c49b_operator_call

// @f4 0x141344f30  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator {
struct BSTTuple_BSFixedString_unsigned___int64
{
    uint64_t First;
    uint64_t Second;

    bool operator==(const BSTTuple_BSFixedString_unsigned___int64& other) const { return First == other.First && Second == other.Second; }
};

class BSTArray_BSTTuple_BSFixedString_unsigned___int64
{
public:
    uint32_t AddUnique_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator(const BSTTuple_BSFixedString_unsigned___int64* key);

    BSTTuple_BSFixedString_unsigned___int64* pBuffer;        // 0x00
    uint32_t iAllocSize;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10
};

uint32_t BSTArray_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator_Add(BSTArray_BSTTuple_BSFixedString_unsigned___int64* array, const BSTTuple_BSFixedString_unsigned___int64* key);

uint32_t BSTArray_BSTTuple_BSFixedString_unsigned___int64::AddUnique_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator(const BSTTuple_BSFixedString_unsigned___int64* arValue)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < base.size && found == 0xffffffff; ++i)
    {
        if (pBuffer[i] == *arValue)
            found = i;
    }
    uint32_t result = found;
    if (found == 0xffffffff)
        result = BSTArray_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator_Add(this, arValue);
    return result;
}
}   // namespace ns_AddUnique_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator

// @f4 0x141345190  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<unsigned int, BSLog*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<unsigned int, BSLog*>::TableEntry*, unsigned int, const unsigned int&, BSTDefaultScatterTable<unsigned int, BSLog*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x141345260  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry*, unsigned int, const BSFixedString&, BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x141345360  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableEntry*, unsigned int, const unsigned __int64&, BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x141345430  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFixedString_uint64 {
class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, other); }
private:
    const char* pData;
};

template<class A, class B>
struct BSTTuple {
    A first;
    B second;
};
typedef BSTTuple<BSFixedString, unsigned __int64> ProfileEntry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x141345430
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* ploc = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) T(aP0);
}

template void BSTArray<ProfileEntry, BSTArrayHeapAllocator>::ConstructItems<const ProfileEntry&>(
    unsigned, unsigned, const ProfileEntry&);
}   // namespace ns_BSTArray_ConstructItems_BSFixedString_uint64

// @f4 0x141345490  bscore/bstarrayalg.h:197
namespace ns_Find_BSTTuple_BSFixedString_uint64_ArrayEqualFunctor {
struct BSTTuple_BSFixedString_unsigned___int64
{
    uint64_t First;
    uint64_t Second;
};

struct BSTArray_BSTTuple_BSFixedString_unsigned___int64
{
    BSTTuple_BSFixedString_unsigned___int64* pBuffer;
    uint64_t unk08;
    uint32_t iSize;
};

uint32_t Find_BSTTuple_BSFixedString_uint64_ArrayEqualFunctor(BSTArray_BSTTuple_BSFixedString_unsigned___int64* arArray, const BSTTuple_BSFixedString_unsigned___int64* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTTuple<BSFixedString,unsigned __int64>,BSTTuple<BSFixedString,unsigned __int64> >& arFunctor)
{
    uint32_t found = UINT32_MAX;
    uint32_t isize = arArray->iSize;
    uint32_t index = aiStartIndex;

    if (aiStartIndex < isize)
    {
        uint64_t offset = static_cast<uint64_t>(aiStartIndex) << 4;
        do
        {
            if (found != UINT32_MAX)
                break;

            BSTTuple_BSFixedString_unsigned___int64* data = arArray->pBuffer;
            if (data[index].First == arValue->First && data[index].Second == arValue->Second)
                found = index;

            ++index;
            offset += 0x10;
        } while (index < isize);
    }

    return found;
}
}   // namespace ns_Find_BSTTuple_BSFixedString_uint64_ArrayEqualFunctor

// @f4 0x1413454e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTTuple_BSFixedString_uint64_BSTArray {
struct BSTTuple_BSFixedString_unsigned___int64 {
    void* First;
    void* Second;
};

struct BSTArray_BSTTuple_BSFixedString_unsigned___int64 {
    BSTTuple_BSFixedString_unsigned___int64* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk0c;
    uint32_t iSize;
};

uint32_t Find_BSTTuple_BSFixedString_uint64_BSTArray(BSTArray_BSTTuple_BSFixedString_unsigned___int64* arArray, const BSTTuple_BSFixedString_unsigned___int64* arValue)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < arArray->iSize && found == UINT32_MAX; ++index)
    {
        if (arArray->pBuffer[index].First == arValue->First && arArray->pBuffer[index].Second == arValue->Second)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BSTTuple_BSFixedString_uint64_BSTArray

// @f4 0x1413455f0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_047ca443 {
// BSTScatterTableBase_ForEachImpl_lambda_047ca443: walks a sparse array of 0x18-byte entries, calling a
// callback for every occupied entry that has a value.

void BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(void* owner, void* item);

struct BSTScatterTableEntry_unsigned___int64_BSLog_ptr {
    uint64_t Key;
    void* Value;
    uint64_t pNext;
};

static bool IsEmpty(const BSTScatterTableEntry_unsigned___int64_BSLog_ptr* cur, const BSTScatterTableEntry_unsigned___int64_BSLog_ptr* end)
{
    return cur < end && cur->pNext == 0;
}

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint8_t unk08[0x18];
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* pTable;

    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* begin() const { return pTable ? pTable : 0; }
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* end() const { return pTable ? pTable + uiSize : 0; }
};

void BSTScatterTableBase_ForEachImpl_lambda_047ca443(BSTScatterTableBase* array, void** aFunctor)
{
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* it = 0;
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* end = 0;
    if (array->pTable) {
        it = array->pTable;
        end = array->pTable + array->uiSize;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* last = array->end();
    while (it != last) {
        if (it->Value) {
            BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(*aFunctor, it->Value);
        }
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_047ca443

// @f4 0x141345690  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_626e4db4 {
// BSTScatterTableBase_ForEachImpl_lambda_626e4db4: walks a sparse array of 0x18-byte entries, calling a
// callback for every occupied entry that has a value.

void BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(void* owner, void* item);

struct BSTScatterTableEntry_BSFixedString_BSLog_ptr {
    uint64_t Key;
    void* Value;
    uint64_t pNext;
};

static bool IsEmpty(const BSTScatterTableEntry_BSFixedString_BSLog_ptr* cur, const BSTScatterTableEntry_BSFixedString_BSLog_ptr* end)
{
    return cur < end && cur->pNext == 0;
}

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint8_t unk08[0x18];
    BSTScatterTableEntry_BSFixedString_BSLog_ptr* pTable;

    BSTScatterTableEntry_BSFixedString_BSLog_ptr* begin() const { return pTable ? pTable : 0; }
    BSTScatterTableEntry_BSFixedString_BSLog_ptr* end() const { return pTable ? pTable + uiSize : 0; }
};

void BSTScatterTableBase_ForEachImpl_lambda_626e4db4(BSTScatterTableBase* array, void** aFunctor)
{
    BSTScatterTableEntry_BSFixedString_BSLog_ptr* it = 0;
    BSTScatterTableEntry_BSFixedString_BSLog_ptr* end = 0;
    if (array->pTable) {
        it = array->pTable;
        end = array->pTable + array->uiSize;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    BSTScatterTableEntry_BSFixedString_BSLog_ptr* last = array->end();
    while (it != last) {
        if (it->Value) {
            BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(*aFunctor, it->Value);
        }
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_626e4db4

// @f4 0x141345730  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9744c104 {
// BSTScatterTableBase_ForEachImpl_lambda_9744c104: walks a sparse array of 0x18-byte entries, calling a
// callback for every occupied entry that has a value.

void BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(void* owner, void* item);

struct BSTScatterTableEntry_unsigned_int_BSLog_ptr {
    uint64_t unk00;
    void* Value;
    uint64_t pNext;
};

static bool IsEmpty(const BSTScatterTableEntry_unsigned_int_BSLog_ptr* cur, const BSTScatterTableEntry_unsigned_int_BSLog_ptr* end)
{
    return cur < end && cur->pNext == 0;
}

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint8_t unk08[0x18];
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* pTable;

    BSTScatterTableEntry_unsigned_int_BSLog_ptr* begin() const { return pTable ? pTable : 0; }
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* end() const { return pTable ? pTable + uiSize : 0; }
};

void BSTScatterTableBase_ForEachImpl_lambda_9744c104(BSTScatterTableBase* array, void** aFunctor)
{
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* it = 0;
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* end = 0;
    if (array->pTable) {
        it = array->pTable;
        end = array->pTable + array->uiSize;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* last = array->end();
    while (it != last) {
        if (it->Value) {
            BGSGameScriptProfiler_lambda_4b4d6ab8_operator_call(*aFunctor, it->Value);
        }
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9744c104

// @f4 0x1413457d0  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<unsigned int, BSLog*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, BSLog*>::TableEntry*, unsigned int, const unsigned int&, BSLog*&) const;

// @f4 0x141345840  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry*, unsigned int, const BSFixedString&, BSLog*&) const;

// @f4 0x1413458b0  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableEntry*, unsigned int, const unsigned __int64&, BSLog*&) const;

// @f4 0x141345920  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<unsigned int, BSLog*>::TableBase::KillTable(void (&)(const unsigned int&, BSLog* const&), bool);

// @f4 0x1413459e0  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BSFixedString, BSLog*>::TableBase::KillTable(void (&)(const BSFixedString&, BSLog* const&), bool);

// @f4 0x141345aa0  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableBase::KillTable(void (&)(const unsigned __int64&, BSLog* const&), bool);

// @f4 0x141345b60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_BSLog_BSContainer_HashMapDeleter {
struct BSTScatterTableEntry_unsigned_int_BSLog_ptr {
    void* field_00;
    void* Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* field_18;
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* pTable;
};

extern void BSLog_dtor(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_uint_BSLog_BSContainer_HashMapDeleter(BSTScatterTableBase* container, int aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* entries = container->pTable;
    if (entries) {
        uint32_t uisize = container->uiSize;
        if (uisize != 0) {
            BSTScatterTableEntry_unsigned_int_BSLog_ptr* entry = entries;
            do {
                --uisize;
                if (entry->pNext) {
                    void* data = entry->Value;
                    if (data) {
                        BSLog_dtor(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->pNext = 0;
                }
                ++entry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* storage = container->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->uiSize = 0;
            container->pTable = 0;
        }
    } else {
        container->uiSize = 0;
    }
    container->uiFree = container->uiSize;
    container->uiLastFree = container->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSLog_BSContainer_HashMapDeleter

// @f4 0x141345c60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BSLog_BSContainer_HashMapDeleter {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

struct EntryData;
void BSLog_dtor(EntryData* a_data);

inline void HeapFree(void* a_ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(a_ptr, false);
}

// A named slot; the slot is in use while pNext is set.
struct BSTScatterTableEntry_BSFixedString_BSLog_ptr
{
    BSFixedString Key;
    EntryData* Value;
    uint64_t pNext;
};

struct EntryTable
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    BSTScatterTableEntry_BSFixedString_BSLog_ptr* entries;
};

void BSTScatterTableBase_KillTable_BSFixedString_BSLog_BSContainer_HashMapDeleter(EntryTable* a_this, void* aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry_BSFixedString_BSLog_ptr* pentry = a_this->entries;
    if (pentry) {
        for (uint32_t uisize = a_this->count; uisize; ) {
            --uisize;
            if (pentry->pNext) {
                EntryData* data = pentry->Value;
                if (data) {
                    BSLog_dtor(data);
                    HeapFree(data);
                }
                pentry->pNext = 0;
                pentry->Key.~BSFixedString();
            }
            ++pentry;
        }
        if (abFreeMemory) {
            HeapFree(a_this->entries);
            a_this->count = 0;
            a_this->entries = 0;
        }
    } else {
        a_this->count = 0;
    }
    a_this->unk08 = a_this->count;
    a_this->unk0C = a_this->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BSLog_BSContainer_HashMapDeleter

// @f4 0x141345d60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint64_BSLog_BSContainer {
struct BSTScatterTableEntry_unsigned___int64_BSLog_ptr {
    void* Key;
    void* Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* field_18;
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* pTable;
};

extern void BSLog_dtor(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_uint64_BSLog_BSContainer(BSTScatterTableBase* container, int aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* entries = container->pTable;
    if (entries) {
        uint32_t uisize = container->uiSize;
        if (uisize != 0) {
            BSTScatterTableEntry_unsigned___int64_BSLog_ptr* entry = entries;
            do {
                --uisize;
                if (entry->pNext) {
                    void* data = entry->Value;
                    if (data) {
                        BSLog_dtor(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->pNext = 0;
                }
                ++entry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* storage = container->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->uiSize = 0;
            container->pTable = 0;
        }
    } else {
        container->uiSize = 0;
    }
    container->uiFree = container->uiSize;
    container->uiLastFree = container->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint64_BSLog_BSContainer

// @f4 0x141345e60  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<unsigned int, BSLog*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, BSLog*>::TableEntry*, unsigned int, const unsigned int&, BSLog* const&, BSTDefaultScatterTable<unsigned int, BSLog*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141345fd0  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry*, unsigned int, const BSFixedString&, BSLog* const&, BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141346140  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableEntry*, unsigned int, const unsigned __int64&, BSLog* const&, BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1413462b0  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<unsigned int, BSLog*>::TableBase::SetAtImpl(const unsigned int&, BSLog* const&, BSTDefaultScatterTable<unsigned int, BSLog*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141346340  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BSFixedString, BSLog*>::TableBase::SetAtImpl(const BSFixedString&, BSLog* const&, BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1413463d0  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableBase::SetAtImpl(const unsigned __int64&, BSLog* const&, BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1413464f0  bscore/BSTScatterTable.h:1611
template BSTScatterTableDefaultKVStorage<BSFixedString, BSLog*>::BSTScatterTableDefaultKVStorage(const BSFixedString&, BSLog* const&);

// @f4 0x141346560  bscore/BSTScatterTable.h:70
template BSTScatterTableEntry<BSFixedString, BSLog*, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry*, const BSFixedString&, BSLog* const&);

// @f4 0x1413465e0  bscore/bsttuple.h:31
namespace ns_BSTTuple_BSFixedString_unsigned_int64_ctor_BGSGameScriptProfiler {
void BSFixedString_ctor_2(void*);
void* BSTTuple_BSFixedString_unsigned_int64_ctor_BGSGameScriptProfiler(void* apArg1, void* arOtherPair)
{
    BSFixedString_ctor_2(apArg1);
    void* value = *(void**)((uintptr_t)arOtherPair + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BSTTuple_BSFixedString_unsigned_int64_ctor_BGSGameScriptProfiler

// @f4 0x141346610  bscore/bsttuple.h:30
namespace ns_BSTTuple_BSFixedString_unsigned_int64_ctor_BGSGameScriptProfiler_2 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTTuple_BSFixedString_unsigned_int64_ctor_BGSGameScriptProfiler_2(void* apArg1, void* arFirst, void* arSecond)
{
    BSFixedString_ctor_2(apArg1, arFirst, arSecond);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(arSecond);
    return apArg1;
}
}   // namespace ns_BSTTuple_BSFixedString_unsigned_int64_ctor_BGSGameScriptProfiler_2

// @f4 0x1413466a0  game/script/BGSGameScriptProfiler.cpp:90
namespace ns_GameScript_ProfileCallQueryTranslator_ctor {
// GameScript::ProfileCallQueryTranslator::ProfileCallQueryTranslator
// src: PC_PDB_2019 0x1413466a0

extern "C" const unsigned char GameScript_ProfileCallQueryTranslator_vftable[];
extern "C" unsigned char sUninitializedC[];

namespace BSScript {

struct TypeInfo {
    union {
        int eRawType;
        void* pComplexTypeInfo;
    } uData;
};

struct Variable {
    Variable() {
        VarType.uData.pComplexTypeInfo = nullptr;
        VarType.uData.eRawType = 0;
        uiValue = 0;
    }

    TypeInfo VarType;
    unsigned __int64 uiValue;
};

namespace Internal {

struct IFuncCallQuery {
    void* __vftable;
    unsigned int uiRefCount;
    char pad[4];
};

}  // namespace Internal
}  // namespace BSScript

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr) {
        if (rhs.pPtr != nullptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&rhs.pPtr->uiRefCount));
    }

    T* pPtr;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);

    void* pData;
};

namespace GameScript {

struct ProfileCallQueryTranslator_vtbl;

class ProfileCallQueryTranslator {
public:
    ProfileCallQueryTranslator(const BSTSmartPointer<BSScript::Internal::IFuncCallQuery>& akQuery);

private:
    const ProfileCallQueryTranslator_vtbl* __vftable;
    BSTSmartPointer<BSScript::Internal::IFuncCallQuery> kQuery;
    bool bQueryCalled;
    BSScript::Variable kSelfVar;
    BSFixedString sScriptName;
    BSFixedString sStateName;
    BSFixedString sFunctionName;
};

ProfileCallQueryTranslator::ProfileCallQueryTranslator(
    const BSTSmartPointer<BSScript::Internal::IFuncCallQuery>& akQuery)
    : __vftable(reinterpret_cast<const ProfileCallQueryTranslator_vtbl*>(&GameScript_ProfileCallQueryTranslator_vftable)),
      kQuery(akQuery),
      bQueryCalled(false),
      kSelfVar(),
      sScriptName(*(const BSFixedString*)sUninitializedC),
      sStateName(*(const BSFixedString*)sUninitializedC),
      sFunctionName(*(const BSFixedString*)sUninitializedC)
{
}

}  // namespace GameScript
}   // namespace ns_GameScript_ProfileCallQueryTranslator_ctor

// @f4 0x141346710  game/script/BGSGameScriptProfiler.cpp:55
namespace ns_GameScript_RawProfileCallQuery_ctor {
struct RawProfileCallQuery;
struct Object2;

struct RawProfileCallQuery
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    void* sFunctionName; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char GameScript_RawProfileCallQuery_vftable[];
void BSFixedString_ctor_2(void*, void*);
void BSScript_Variable_Assign(Object2*, void*, void*, void*);

void* GameScript_RawProfileCallQuery_ctor(RawProfileCallQuery* apArg1, void* akSelfVar, void* asScriptName, void* asStateName, void* asFunctionName)
{
    apArg1->m0 = GameScript_RawProfileCallQuery_vftable;
    Object2* sub = (Object2*)&apArg1->m8;
    sub->m0 = 0;
    (*(int*)&sub->m0) = 0;
    (&sub->m8)[0] = 0;
    BSScript_Variable_Assign(sub, akSelfVar, asScriptName, asStateName);
    BSFixedString_ctor_2(&apArg1->m18, asScriptName);
    BSFixedString_ctor_2(&apArg1->m20, asStateName);
    BSFixedString_ctor_2(&apArg1->sFunctionName, asFunctionName);
    return apArg1;
}
}   // namespace ns_GameScript_RawProfileCallQuery_ctor

// @f4 0x141346810  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSFixedString_uint64 {
struct PairedStringEntry {
    char data[0x10];
};

struct PairedStringArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSFixedString_dtor(PairedStringEntry* entry);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys every element, frees the block and tears down the array
// src: reasoned name (BSTArray destructor)
void BSTArray_dtor_BSFixedString_uint64(PairedStringArray* array)
{
    PairedStringEntry* entry = static_cast<PairedStringEntry*>(array->allocator.data);
    if (entry) {
        uint32_t count = array->base.size;
        if (count) {
            uint64_t remaining = count;
            do {
                BSFixedString_dtor(entry);
                ++entry;
            } while (--remaining);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_BSFixedString_uint64

// @f4 0x141346960  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<unsigned int, BSLog*>::TableBase::~BSTScatterTableBase();

// @f4 0x141346a20  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BSFixedString, BSLog*>::TableBase::~BSTScatterTableBase();

// @f4 0x141346af0  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableBase::~BSTScatterTableBase();

// @f4 0x141346cd0
namespace ns_GameScript_ProfileCallQueryTranslator_dtor {
struct IFuncCallQuery
{
    virtual void Destroy(uint32_t deleteStorage);
    long uiRefCount;
};

struct Variable
{
    uint32_t VarType_uData_eRawType;
    uintptr_t uiValue;
};


struct ProfileCallQueryTranslator
{
    uintptr_t unknown00;
    IFuncCallQuery* kQuery;
    uintptr_t unknown10;
    Variable kSelfVar;
    StringHandle sScriptName;
    StringHandle sStateName;
    StringHandle sFunctionName;
};

void BSFixedString_dtor(StringHandle* string);
void BSScript_Variable_Cleanup(Variable* value);

void GameScript_ProfileCallQueryTranslator_dtor(ProfileCallQueryTranslator* record)
{
    BSFixedString_dtor(&record->sFunctionName);
    BSFixedString_dtor(&record->sStateName);
    BSFixedString_dtor(&record->sScriptName);
    BSScript_Variable_Cleanup(&record->kSelfVar);

    IFuncCallQuery* resource = record->kQuery;
    if (resource && _InterlockedDecrement(&resource->uiRefCount) == 0)
        resource->Destroy(1);
}
}   // namespace ns_GameScript_ProfileCallQueryTranslator_dtor

// @f4 0x141346d30
namespace ns_GameScript_RawProfileCallQuery_dtor {
void BSFixedString_dtor(char*);
void BSScript_Variable_Cleanup(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_RawProfileCallQuery_dtor(char* self)
{
    BSFixedString_dtor((self + 0x28));
    BSFixedString_dtor((self + 0x20));
    BSFixedString_dtor((self + 0x18));
    BSScript_Variable_Cleanup((self + 0x8));
}
}   // namespace ns_GameScript_RawProfileCallQuery_dtor

// @f4 0x141346f40  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_unsigned_int_BSLog_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLog_dtor(void*, void*, void*);

int BSContainer_HashMapDeleter_unsigned_int_BSLog_operator_call(void* apArg1, void* apArg2, void* apItem)
{
    if (apItem != 0)
    {
        BSLog_dtor(apItem, apArg2, apItem);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apItem, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_unsigned_int_BSLog_operator_call

// @f4 0x141346f90  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_BSFixedString_BSLog_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLog_dtor(void*, void*, void*);

int BSContainer_HashMapDeleter_BSFixedString_BSLog_operator_call(void* apArg1, void* apArg2, void* apItem)
{
    if (apItem != 0)
    {
        BSLog_dtor(apItem, apArg2, apItem);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apItem, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_BSFixedString_BSLog_operator_call

// @f4 0x141346fe0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_unsigned_int64_BSLog_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLog_dtor(void*, void*, void*);

int BSContainer_HashMapDeleter_unsigned_int64_BSLog_operator_call(void* apArg1, void* apArg2, void* apItem)
{
    if (apItem != 0)
    {
        BSLog_dtor(apItem, apArg2, apItem);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apItem, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_unsigned_int64_BSLog_operator_call

// @f4 0x141347060
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSLog_BSTScatterTableDefaultKVStorage {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSLog_BSTScatterTableDefaultKVStorage(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSLog_BSTScatterTableDefaultKVStorage

// @f4 0x1413470b0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_BSLog(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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

// @f4 0x141347110
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_uint64_BSLog {
struct BSTScatterTableEntry_unsigned___int64_BSLog_ptr {
    uint8_t base[0x10];
    void* pNext;
};

void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Scalar deleting destructor: clears the data pointer and releases the object on request.
BSTScatterTableEntry_unsigned___int64_BSLog_ptr* BSTScatterTableEntry_scalar_deleting_dtor_uint64_BSLog(BSTScatterTableEntry_unsigned___int64_BSLog_ptr* object, uint32_t flags)
{
    object->pNext = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_uint64_BSLog

// @f4 0x141347160
namespace ns_BSTTuple_BSFixedString_unsigned_int64_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_BSFixedString_unsigned_int64_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTTuple_BSFixedString_unsigned_int64_scalar_deleting_dtor

// @f4 0x1413471c0
namespace ns_GameScript_Profiler_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_Profiler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_Profiler_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_Profiler_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_Profiler_scalar_deleting_dtor

// @f4 0x141347230  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void BSFixedString_ctor_2(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor {
    void* vftable;
    void* m_pArray;
};

struct Elem {
    uint64_t m_o0;
    uint64_t m_o8;
};

struct BSTArray_BSTTuple_BSFixedString_unsigned___int64 {
    void* pBuffer;
    uint32_t iAllocSize;
    uint8_t m_oC[0x4];
    uint8_t m_o10[0x8];
};

uint32_t BSTArray_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator_Add(BSTArray_BSTTuple_BSFixedString_unsigned___int64* pThis, const Elem* aValue) {
    BSTArrayAllocatorFunctor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_pArray = pThis;

    uint32_t iindex = BSTArrayBase_AddUninitialized(&pThis->m_o10, &functor, pThis->iAllocSize, 0x10);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if (iindex != 0xFFFFFFFFu) {
        Elem* pElem = reinterpret_cast<Elem*>(
            reinterpret_cast<uint8_t*>(pThis->pBuffer) + (static_cast<size_t>(iindex) << 4));
        if (pElem != nullptr) {
            BSFixedString_ctor_2(pElem, aValue);
            pElem->m_o8 = aValue->m_o8;
        }
    }

    return iindex;
}
}   // namespace ns_BSTArray_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator_Add

// @f4 0x1413472d0  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSTTuple<BSFixedString,unsigned __int64>, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x141347310  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<unsigned int, BSLog*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSLog*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x141347360  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BSFixedString, BSLog*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSLog*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x1413473b0  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x1413474e0  bsscript/BSScriptObject.h:402
extern "C" void* BSScript_Object_GetHandle(void* self);
extern "C" void* BSScript_Object_pHandlePolicy;

extern "C" void BSScript_Object_BoundCObjectToString(void* self, void* arsString)
{
    void* global = BSScript_Object_pHandlePolicy;
    void* obj = *reinterpret_cast<void**>(global);
    void* result = BSScript_Object_GetHandle(self);
    void* target = BSScript_Object_pHandlePolicy;
    void* fn = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x78);
    reinterpret_cast<void(*)(void*, void*, void*)>(fn)(target, result, arsString);
}

// @f4 0x141347520  game/script/BGSGameScriptProfiler.cpp:130
namespace ns_GameScript_ProfileCallQueryTranslator_CallQuery {
// src: PC_PDB_2019 0x141347520

extern "C" {
extern char sUnknownStateC[];
void BSTArrayBase_ctor(BSTArrayBase* p);
void BSTArrayBase_dtor(BSTArrayBase* p);
void BSScrapArrayAllocator_Deallocate(void* p);
void BSFixedString_operator_assign(void* dst, const void* src);
void BSScript_Variable_Cleanup(void* p);
}

struct ScriptVariable {
    unsigned char storage[0x10];
};

struct BSScrapArray_BSScript_Variable {
    void* pScrapHeap;
    ScriptVariable* pBuffer;
    uint32_t uiAllocSize;
    uint32_t field14;
    BSTArrayBase count;
};

struct TypeObject {
    void** vtable;              // +0x00
    long refCount;              // +0x08
    uint32_t pad;               // +0x0c
    char name[0x08];            // +0x10
};

struct IFuncCallQuery {
    virtual void Reserved() = 0;
    virtual bool Query(void* a, void** b, void* c, void* d, void* e) = 0;
};

struct ProfileCallQueryTranslator {
    void* vtable;               // +0x00
    IFuncCallQuery* kQuery;      // +0x08
    uint8_t bQueryCalled;               // +0x10
    unsigned char pad0[7];      // +0x11
    void* kSelfVar_VarType;              // +0x18
    unsigned char pad20[0x08];  // +0x20
    char sScriptName[0x08];     // +0x28
    char sStateName[0x08];     // +0x30
    void* sFunctionName;           // +0x38
    void CallQuery();
};

void ProfileCallQueryTranslator::CallQuery()
{
    if (bQueryCalled)
        return;
    if (!kQuery)
        return;
    bQueryCalled = 1;

    uint32_t ecallType;
    TypeObject* pobjType = nullptr;
    BSScrapArray_BSScript_Variable akArgs;
    akArgs.pScrapHeap = nullptr;
    akArgs.pBuffer = nullptr;
    akArgs.uiAllocSize = 0;
    BSTArrayBase_ctor(&akArgs.count);

    bool ok = kQuery->Query(&ecallType, (void**)&pobjType, &sFunctionName, &kSelfVar_VarType, &akArgs);
    if (ok) {
        BSFixedString_operator_assign(&sScriptName, &pobjType->name);
        BSFixedString_operator_assign(&sStateName, &sUnknownStateC);
    }

    ScriptVariable* p = akArgs.pBuffer;
    if (p) {
        uint32_t n = akArgs.count.size;
        if (n) {
            ScriptVariable* q = p;
            size_t i = n;
            do {
                BSScript_Variable_Cleanup(q);
                ++q;
            } while (--i);
        }
        BSScrapArrayAllocator_Deallocate(&akArgs);
        akArgs.count.size = 0;
    }
    BSTArrayBase_dtor(&akArgs.count);

    TypeObject* obj = pobjType;
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0)
            delete (BSScript::ObjectTypeInfo *)obj;
    }
}
}   // namespace ns_GameScript_ProfileCallQueryTranslator_CallQuery

// @f4 0x141347630  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSFixedString_uint64 {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct BSTArray_BSTTuple_BSFixedString_unsigned___int64 {
    Elem* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk14;
    uint32_t iSize;
};
void BSTArray_Clear_BSFixedString_uint64(BSTArray_BSTTuple_BSFixedString_unsigned___int64* arr, bool abFreeMemory) {
    Elem* p = arr->pBuffer;
    if (p) {
        uint32_t n = arr->iSize;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedString_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->iSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSFixedString_uint64

// @f4 0x1413476c0  bscore/BSTScatterTable.h:209
template void BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::ConstructEntry(BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry*, BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry*, const BSFixedString&, BSLog* const&);

// @f4 0x1413477b0  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSLog*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BSLog*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1413477f0  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSLog*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BSLog*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x141347830  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1413478c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSFixedString_uint64 {
void BSFixedString_dtor(void* entry);

struct Entry
{
    void* First;
    void* Second;
};

struct BSTArray_BSTTuple_BSFixedString_unsigned___int64
{
    Entry* pBuffer;
};

void BSTArray_DestructItems_BSFixedString_uint64(BSTArray_BSTTuple_BSFixedString_unsigned___int64* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* ploc = &owner->pBuffer[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSFixedString_dtor(ploc);
        ++ploc;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSFixedString_uint64

// @f4 0x1413479d0  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<unsigned int, BSLog*>::TableEntry* BSTDefaultScatterTable<unsigned int, BSLog*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, BSLog*>::TableEntry*, unsigned int, const unsigned int&) const;

// @f4 0x141347a30  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry*, unsigned int, const BSFixedString&) const;

// @f4 0x141347a90  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableEntry* BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableEntry*, unsigned int, const unsigned __int64&) const;

// @f4 0x141347af0  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<unsigned int, BSLog*>::TableBase::GetAtImpl(const unsigned int&, BSLog*&) const;

// @f4 0x141347b80  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<BSFixedString, BSLog*>::TableBase::GetAtImpl(const BSFixedString&, BSLog*&) const;

// @f4 0x141347c20  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableBase::GetAtImpl(const unsigned __int64&, BSLog*&) const;

// @f4 0x141347cc0  game/script/BGSGameScriptProfiler.cpp:119
namespace ns_GameScript_ProfileCallQueryTranslator_GetFunctionName {
void GameScript_ProfileCallQueryTranslator_CallQuery(char*);

// src: PDB 1.10.155 (name); a short straight-line helper written out from its behaviour.
char* GameScript_ProfileCallQueryTranslator_GetFunctionName(char* self)
{
    GameScript_ProfileCallQueryTranslator_CallQuery(self);
    return (self + 0x38);
}
}   // namespace ns_GameScript_ProfileCallQueryTranslator_GetFunctionName

// @f4 0x141347ce0  game/script/BGSGameScriptProfiler.cpp:71
namespace ns_GameScript_RawProfileCallQuery_GetFunctionName {
struct RawProfileCallQuery {
    uint64_t unk00;
    uint64_t kSelfVar_VarType;
    uint64_t kSelfVar_uiValue;
    uint64_t sScriptName;
    uint64_t sStateName;
    void* sFunctionName;
    void* GetFunctionName();
};

void* RawProfileCallQuery::GetFunctionName() {
    return &sFunctionName;
}
}   // namespace ns_GameScript_RawProfileCallQuery_GetFunctionName

// @f4 0x141347cf0  bscore/BSTimer.h:100
namespace ns_BSTimer_GetHighPrecisionTickCountMicroseconds {
uint64_t BSTimer_GetHighPrecisionTime();

extern uint64_t BSTimer_uiFrequency;

uint64_t BSTimer_GetHighPrecisionTickCountMicroseconds(const BSTimer* self)
{
    const uint64_t callResult91 = BSTimer_GetHighPrecisionTime();
    const uint64_t highPrecisionInitTime = self->iHighPrecisionInitTime;
    const uint64_t value261 = BSTimer_uiFrequency;
    return (((callResult91 - highPrecisionInitTime) * 0xf4240) / value261);
}
}   // namespace ns_BSTimer_GetHighPrecisionTickCountMicroseconds

// @f4 0x141347d30  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<unsigned int, BSLog*>::TableEntry* BSTDefaultScatterTable<unsigned int, BSLog*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, BSLog*>::TableEntry*);

// @f4 0x141347d90  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry*);

// @f4 0x141347df0  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableEntry* BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableEntry*);

// @f4 0x141347eb0  game/script/BGSGameScriptProfiler.cpp:103
namespace ns_GameScript_ProfileCallQueryTranslator_GetScriptName {
void GameScript_ProfileCallQueryTranslator_CallQuery(char*);

// src: PDB 1.10.155 (name); a short straight-line helper written out from its behaviour.
char* GameScript_ProfileCallQueryTranslator_GetScriptName(char* self)
{
    GameScript_ProfileCallQueryTranslator_CallQuery(self);
    return (self + 0x28);
}
}   // namespace ns_GameScript_ProfileCallQueryTranslator_GetScriptName

// @f4 0x141347ed0  game/script/BGSGameScriptProfiler.cpp:63
namespace ns_GameScript_RawProfileCallQuery_GetScriptName {
struct RawProfileCallQuery {
    uint64_t unk00;
    uint64_t kSelfVar_VarType;
    uint64_t kSelfVar_uiValue;
    void* sScriptName;
    void* GetScriptName();
};

void* RawProfileCallQuery::GetScriptName() {
    return &sScriptName;
}
}   // namespace ns_GameScript_RawProfileCallQuery_GetScriptName

// @f4 0x141347ee0  game/script/BGSGameScriptProfiler.cpp:95
extern "C" {
    void GameScript_ProfileCallQueryTranslator_CallQuery(void* param1);
    void BSScript_Variable_Assign(void* param1, void* param2);
}

void GameScript_ProfileCallQueryTranslator_GetSelfVariable(void* self, void* arkVar) {
    void* param_rbx = self;
    void* param_rdi = arkVar;

    GameScript_ProfileCallQueryTranslator_CallQuery(param_rbx);

    void* arg_rdx = (uint8_t*)param_rbx + 0x18;
    void* arg_rcx = param_rdi;

    BSScript_Variable_Assign(arg_rcx, arg_rdx);
}

// @f4 0x141347f10  game/script/BGSGameScriptProfiler.cpp:59
namespace ns_GameScript_RawProfileCallQuery_GetSelfVariable {
struct RawProfileCallQuery {
    char m_pad_0[0x8];
    char m_arr[1];
    void GetSelfVariable(unsigned __int64 a);
};

extern "C" void BSScript_Variable_Assign(unsigned __int64, void*);
void RawProfileCallQuery::GetSelfVariable(unsigned __int64 arkVar) { BSScript_Variable_Assign(arkVar, m_arr); }
}   // namespace ns_GameScript_RawProfileCallQuery_GetSelfVariable

// @f4 0x141347f20  game/script/BGSGameScriptProfiler.cpp:111
namespace ns_GameScript_ProfileCallQueryTranslator_GetStateName {
void GameScript_ProfileCallQueryTranslator_CallQuery(char*);

// src: PDB 1.10.155 (name); a short straight-line helper written out from its behaviour.
char* GameScript_ProfileCallQueryTranslator_GetStateName(char* self)
{
    GameScript_ProfileCallQueryTranslator_CallQuery(self);
    return (self + 0x30);
}
}   // namespace ns_GameScript_ProfileCallQueryTranslator_GetStateName

// @f4 0x141347f40  game/script/BGSGameScriptProfiler.cpp:67
namespace ns_GameScript_RawProfileCallQuery_GetStateName {
struct RawProfileCallQuery {
    uint64_t unk00;
    uint64_t kSelfVar_VarType;
    uint64_t kSelfVar_uiValue;
    uint64_t sScriptName;
    void* sStateName;
    void* GetStateName();
};

void* RawProfileCallQuery::GetStateName() {
    return &sStateName;
}
}   // namespace ns_GameScript_RawProfileCallQuery_GetStateName

// @f4 0x141347f50  bscore/BSTScatterTable.h:217
template BSTDefaultScatterTable<unsigned int, BSLog*>::TableEntry* BSTDefaultScatterTable<unsigned int, BSLog*>::TableKernel::HashToEntry(BSTDefaultScatterTable<unsigned int, BSLog*>::TableEntry*, unsigned int);

// @f4 0x141347f70  bscore/BSTScatterTable.h:215
template const BSTDefaultScatterTable<unsigned int, BSLog*>::TableEntry* BSTDefaultScatterTable<unsigned int, BSLog*>::TableKernel::HashToEntry(const BSTDefaultScatterTable<unsigned int, BSLog*>::TableEntry*, unsigned int) const;

// @f4 0x141347f90  bscore/BSTScatterTable.h:217
template BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::HashToEntry(BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry*, unsigned int);

// @f4 0x141347fb0  bscore/BSTScatterTable.h:215
template const BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::HashToEntry(const BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry*, unsigned int) const;

// @f4 0x141347fd0  bscore/BSTScatterTable.h:217
template BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableEntry* BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableKernel::HashToEntry(BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableEntry*, unsigned int);

// @f4 0x141347ff0  bscore/BSTScatterTable.h:215
template const BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableEntry* BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableKernel::HashToEntry(const BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableEntry*, unsigned int) const;

// @f4 0x141348010  bscore/BSTScatterTable.h:213
template unsigned int BSTDefaultScatterTable<unsigned int, BSLog*>::TableKernel::HashToIndex(unsigned int) const;

// @f4 0x141348020  bscore/BSTScatterTable.h:213
template unsigned int BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::HashToIndex(unsigned int) const;

// @f4 0x141348030  bscore/BSTScatterTable.h:213
template unsigned int BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableKernel::HashToIndex(unsigned int) const;

// @f4 0x141348040  bscore/bsstring.h:910
namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_Init {
struct BSStringT_char_36_FixedLengthMemoryManagementPol { char pad00[0x28]; char* pString; };   // the members used here

// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields28And30(BSStringT_char_36_FixedLengthMemoryManagementPol* fields) {
    fields->pString = nullptr;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(fields) + 48) = 0;
}
}   // namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_Init

// @f4 0x141348050  bscore/bsstring.h:910
namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_Init {
struct BSStringT_char_37_FixedLengthMemoryManagementPol { char pad00[0x28]; char* pString; };   // the members used here

// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields28And30(BSStringT_char_37_FixedLengthMemoryManagementPol* fields) {
    fields->pString = nullptr;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(fields) + 48) = 0;
}
}   // namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_Init

// @f4 0x141348060  bscore/BSTScatterTable.h:701
template void BSTDefaultScatterTable<unsigned int, BSLog*>::TableKernel::InitializeTable(BSTDefaultScatterTable<unsigned int, BSLog*>::TableEntry*);

// @f4 0x141348080  bscore/BSTScatterTable.h:701
template void BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::InitializeTable(BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry*);

// @f4 0x1413480a0  bscore/BSTScatterTable.h:701
template void BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableKernel::InitializeTable(BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableEntry*);

// @f4 0x1413480c0  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
template void BSTArray<BSTTuple<BSFixedString,unsigned __int64>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1413480f0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<unsigned int, BSLog*>::TableKernel::NoOpFunctor(const unsigned int&, BSLog* const&);

// @f4 0x141348100  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::NoOpFunctor(const BSFixedString&, BSLog* const&);

// @f4 0x141348110  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableKernel::NoOpFunctor(const unsigned __int64&, BSLog* const&);

// @f4 0x141348120  bscore/BSTScatterTable.h:1615
template const unsigned int& BSTScatterTableDefaultKVStorage<unsigned int, BSLog*>::QKey() const;

// @f4 0x141348130  bscore/BSTScatterTable.h:1615
template const BSFixedString& BSTScatterTableDefaultKVStorage<BSFixedString, BSLog*>::QKey() const;

// @f4 0x141348140  bscore/BSTScatterTable.h:1615
template const unsigned __int64& BSTScatterTableDefaultKVStorage<unsigned __int64, BSLog*>::QKey() const;

// @f4 0x141348150  bscore/BSTScatterTable.h:77
template const unsigned int& BSTScatterTableEntry<unsigned int, BSLog*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x141348160  bscore/BSTScatterTable.h:77
template const BSFixedString& BSTScatterTableEntry<BSFixedString, BSLog*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x141348170  bscore/BSTScatterTable.h:77
template const unsigned __int64& BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x141348180  bscore/bsstring.h:516
namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_QMaxLength {
struct BSStringT_char_36_FixedLengthMemoryManagementPol {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

unsigned int BSStringT_char_36_FixedLengthMemoryManagementPol_QMaxLength(BSStringT_char_36_FixedLengthMemoryManagementPol* self) {
    return self->sMaxLen;
}
}   // namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_QMaxLength

// @f4 0x141348190  bscore/bsstring.h:516
namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_QMaxLength {
struct BSStringT_char_37_FixedLengthMemoryManagementPol {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

unsigned int BSStringT_char_37_FixedLengthMemoryManagementPol_QMaxLength(BSStringT_char_37_FixedLengthMemoryManagementPol* self) {
    return self->sMaxLen;
}
}   // namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_QMaxLength

// @f4 0x1413481a0  bscore/bsthashmap.h:309
template unsigned int BSTHashMap<BSFixedString, BSLog*>::MapBase::QSize() const;

// @f4 0x1413481b0  bscore/bsthashmap.h:309
template unsigned int BSTHashMap<unsigned __int64, BSLog*>::MapBase::QSize() const;

// @f4 0x1413481c0  bscore/BSTScatterTable.h:1243
template unsigned int BSTDefaultScatterTable<BSFixedString, BSLog*>::TableBase::QSizeImpl() const;

// @f4 0x1413481d0  bscore/BSTScatterTable.h:1243
template unsigned int BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableBase::QSizeImpl() const;

// @f4 0x1413481e0  bscore/bsstring.h:698
// BSStringT_char_36_FixedLengthMemoryManagementPol_QString: returns the name string stored at +0x28, or "" when none is set.

struct NamedEntry
{
    const char* BSStringT_char_36_FixedLengthMemoryManagementPol_QString() const;

    unsigned char pad00[0x28];
    const char* pString;
};

const char* NamedEntry::BSStringT_char_36_FixedLengthMemoryManagementPol_QString() const
{
    return pString ? pString : "";
}

// @f4 0x141348200  bscore/bsstring.h:698
namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_QString {
extern unsigned char str_empty[];

struct BSStringT_char_37_FixedLengthMemoryManagementPol
{
    uint8_t unknown000[0x28];
    unsigned char* pString;
};

unsigned char* BSStringT_char_37_FixedLengthMemoryManagementPol_QString(BSStringT_char_37_FixedLengthMemoryManagementPol* object)
{
    return object->pString ? object->pString : str_empty;
}
}   // namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_QString

// @f4 0x141348220  bscore/BSTScatterTable.h:1616
template BSLog* const& BSTScatterTableDefaultKVStorage<unsigned int, BSLog*>::QValue() const;

// @f4 0x141348230  bscore/BSTScatterTable.h:1616
template BSLog* const& BSTScatterTableDefaultKVStorage<BSFixedString, BSLog*>::QValue() const;

// @f4 0x141348240  bscore/BSTScatterTable.h:1616
template BSLog* const& BSTScatterTableDefaultKVStorage<unsigned __int64, BSLog*>::QValue() const;

// @f4 0x141348250  bscore/BSTScatterTable.h:78
template BSLog* const& BSTScatterTableEntry<unsigned int, BSLog*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x141348260  bscore/BSTScatterTable.h:78
template BSLog* const& BSTScatterTableEntry<BSFixedString, BSLog*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x141348270  bscore/BSTScatterTable.h:78
template BSLog* const& BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x141348280  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<unsigned int, BSLog*>::TableBase::Rehash();

// @f4 0x141348390  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BSFixedString, BSLog*>::TableBase::Rehash();

// @f4 0x1413484a0  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableBase::Rehash();

// @f4 0x1413485d0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_uint64 {
// BSTArray_Remove_uint64: removes a run of pairs from an array of string-keyed pairs: a run as long as the array just empties it;
// otherwise the run's pairs are destroyed and the pairs after them move down. The array uses include/ BSTArray.h;
// BSFixedString's destructor is bound by name; the pair and the owning struct are private stand-ins in own words.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

struct StringPair
{
    BSFixedString key;
    void* value;
};

static inline void DestroyPairs(StringPair* first, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        first[i].~StringPair();
}

struct StringPairArray
{
    void BSTArray_Remove_uint64(uint32_t index, uint32_t count);

    StringPair* data() { return static_cast<StringPair*>(allocator.data); }

    void clear()
    {
        if (allocator.data)
        {
            DestroyPairs(data(), base.size);
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void StringPairArray::BSTArray_Remove_uint64(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        clear();
    }
    else
    {
        StringPair* first = data() + aiIndex;
        DestroyPairs(first, aiHowMany);
        base.MoveItems(allocator.data, aiIndex, aiIndex + aiHowMany, base.size - aiIndex - aiHowMany, sizeof(StringPair));
        base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_uint64

// @f4 0x141348690  bscore/bsthashmap.h:238
template bool BSTHashMap<unsigned int, BSLog*>::MapBase::Remove(const unsigned int&);

// @f4 0x1413486e0  bscore/bsthashmap.h:238
template bool BSTHashMap<BSFixedString, BSLog*>::MapBase::Remove(const BSFixedString&);

// @f4 0x141348730  bscore/bsthashmap.h:238
template bool BSTHashMap<unsigned __int64, BSLog*>::MapBase::Remove(const unsigned __int64&);

// @f4 0x141348780  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<unsigned int, BSLog*>::TableKernel::Remove(BSTDefaultScatterTable<unsigned int, BSLog*>::TableEntry*, unsigned int, const unsigned int&);

// @f4 0x1413487a0  bscore/BSTScatterTable.h:691
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSLog(void* self, void* a, void* b, void* c, void* scratch);
template bool BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::Remove(BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry*, unsigned int, const BSFixedString&);

// @f4 0x1413487c0  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableKernel::Remove(BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableEntry*, unsigned int, const unsigned __int64&);

// @f4 0x1413487e0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_uint64 {
struct Entry {
    void* First;
    void* Second;
};

struct BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64 {
    BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64(Entry* p) : pCurrent(p) {}
    BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64(const BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64() {}

    Entry* pCurrent;
};

struct EntryArray {
    BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64 BSTArray_RemoveAt_BSFixedString(BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64 pos);

    uint32_t IndexOf(BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64 it) { return (uint32_t)(it.pCurrent - Data()); }
    void BSTArray_Remove_uint64(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64 EntryArray::BSTArray_RemoveAt_BSFixedString(BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64 aWhere)
{
    uint32_t index = IndexOf(aWhere);
    BSTArray_Remove_uint64(index, 1);
    if (base.size == 0) {
        return BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64(0);
    }
    return BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64(Data() + index);
}
}   // namespace ns_BSTArray_RemoveAt_uint64

// @f4 0x141348850  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTTuple_BSFixedString_uint64_BSTArrayIterator {
struct Entry {
    void* First;
    void* Second;
};

struct BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64 {
    BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64(Entry* p) : pCurrent(p) {}
    BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64(const BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64() {}

    Entry* pCurrent;
};

struct EntryArray {
    BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64 BSTArray_RemoveFast_BSTTuple_BSFixedString_uint64_BSTArrayIterator(BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64 pos);

    uint32_t IndexOf(BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64 it) { return (uint32_t)(it.pCurrent - Data()); }
    void BSTArray_RemoveFast_BSTTuple_BSFixedString_uint64_uint(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64 EntryArray::BSTArray_RemoveFast_BSTTuple_BSFixedString_uint64_BSTArrayIterator(BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64 aWhere)
{
    uint32_t index = IndexOf(aWhere);
    BSTArray_RemoveFast_BSTTuple_BSFixedString_uint64_uint(index, 1);
    if (base.size == 0) {
        return BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64(0);
    }
    return BSTArrayIterator_BSTTuple_BSFixedString_unsigned___int64(Data() + index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_BSFixedString_uint64_BSTArrayIterator

// @f4 0x1413488c0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTTuple_BSFixedString_uint64_uint {
// Elements of this array are 16 bytes and are destroyed through an out-of-line helper.
struct Item {
    void* key;
    void* value;
};

extern void BSFixedString_dtor(void* item);

// A growable array: the heap block first, then the element count.
class ItemArray {
public:
    BSTArrayHeapAllocator allocator;  // data at +0x00, capacity at +0x08
    BSTArrayBase base;                // size at +0x10
};

// Removes count elements starting at index: destroys them, slides the rest of
// the block into place and shrinks the array.
void BSTArray_RemoveFast_BSTTuple_BSFixedString_uint64_uint(ItemArray* self, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t tail = self->base.size - aiIndex - aiHowMany;
    uint32_t iitemsToMove = tail < aiHowMany ? tail : aiHowMany;
    Item* item = static_cast<Item*>(self->allocator.data) + aiIndex;
    for (uint32_t i = 0; i < aiHowMany; ++i) {
        BSFixedString_dtor(item);
        ++item;
    }
    self->base.MoveItems(self->allocator.data, aiIndex, self->base.size - iitemsToMove, iitemsToMove, sizeof(Item));
    self->base.size -= aiHowMany;
}

}   // namespace ns_BSTArray_RemoveFast_BSTTuple_BSFixedString_uint64_uint

// @f4 0x141348970  bscore/BSTScatterTable.h:1159
template bool BSTDefaultScatterTable<unsigned int, BSLog*>::TableBase::RemoveImpl(const unsigned int&);

// @f4 0x1413489c0  bscore/BSTScatterTable.h:1159
template bool BSTDefaultScatterTable<BSFixedString, BSLog*>::TableBase::RemoveImpl(const BSFixedString&);

// @f4 0x141348a10  bscore/BSTScatterTable.h:1159
template bool BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableBase::RemoveImpl(const unsigned __int64&);

// @f4 0x141348a60  bscore/bsstring.h:813
namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_SPrintF {
void BSStringT_char_36_FixedLengthMemoryManagementPol_VSPrintF(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BSStringT_char_36_FixedLengthMemoryManagementPol_VSPrintF: it packs its arguments into a va_list and forwards them).
void BSStringT_char_36_FixedLengthMemoryManagementPol_SPrintF(void* target, const char* apFormat, ...)
{
    va_list args;
    va_start(args, apFormat);
    BSStringT_char_36_FixedLengthMemoryManagementPol_VSPrintF(target, apFormat, args);
    va_end(args);
}
}   // namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x141348a90  bscore/bsstring.h:813
namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_SPrintF {
void BSStringT_char_37_FixedLengthMemoryManagementPol_VSPrintF(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BSStringT_char_37_FixedLengthMemoryManagementPol_VSPrintF: it packs its arguments into a va_list and forwards them).
void BSStringT_char_37_FixedLengthMemoryManagementPol_SPrintF(void* target, const char* apFormat, ...)
{
    va_list args;
    va_start(args, apFormat);
    BSStringT_char_37_FixedLengthMemoryManagementPol_VSPrintF(target, apFormat, args);
    va_end(args);
}
}   // namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x141348ac0  bscore/bsstring.h:717
namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_Set {
struct BSStringT_char_36_FixedLengthMemoryManagementPol {
    char pMemberString[0x24];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool BSStringT_char_36_FixedLengthMemoryManagementPol::Set(const char* apString, size_t auiMaxLen) {
    size_t slen = apString ? strlen(apString) : 0;
    if (!auiMaxLen) {
        auiMaxLen = slen + 1;
    } else {
        ++auiMaxLen;
    }
    if (auiMaxLen > sMaxLen) {
        pString = pMemberString;
        sMaxLen = 0x24;
        if (auiMaxLen > 0x24) {
            auiMaxLen = 0x24;
        }
    }
    if (auiMaxLen <= slen) {
        slen = auiMaxLen - 1;
    }
    if (pString) {
        if (apString) {
            if (sMaxLen >= 1) {
                size_t copyCap = (sMaxLen < slen) ? sMaxLen : slen;
                if (apString + slen > pString && pString + copyCap > apString) {
                    memmove_s(pString, copyCap, apString, slen);
                } else {
                    memcpy_s(pString, copyCap, apString, slen);
                }
                pString[slen] = '\0';
                sLen = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                sLen = 0;
            }
        } else if (auiMaxLen) {
            *pString = '\0';
            sLen = 0;
        } else {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
    }
    return slen != 0;
}
}   // namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_Set

// @f4 0x141348bc0  bscore/bsstring.h:717
namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_Set {
struct BSStringT_char_37_FixedLengthMemoryManagementPol {
    char pMemberString[0x25];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool BSStringT_char_37_FixedLengthMemoryManagementPol::Set(const char* apString, size_t auiMaxLen) {
    size_t slen = apString ? strlen(apString) : 0;
    if (!auiMaxLen) {
        auiMaxLen = slen + 1;
    } else {
        ++auiMaxLen;
    }
    if (auiMaxLen > sMaxLen) {
        pString = pMemberString;
        sMaxLen = 0x25;
        if (auiMaxLen > 0x25) {
            auiMaxLen = 0x25;
        }
    }
    if (auiMaxLen <= slen) {
        slen = auiMaxLen - 1;
    }
    if (pString) {
        if (apString) {
            if (sMaxLen >= 1) {
                size_t copyCap = (sMaxLen < slen) ? sMaxLen : slen;
                if (apString + slen > pString && pString + copyCap > apString) {
                    memmove_s(pString, copyCap, apString, slen);
                } else {
                    memcpy_s(pString, copyCap, apString, slen);
                }
                pString[slen] = '\0';
                sLen = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                sLen = 0;
            }
        } else if (auiMaxLen) {
            *pString = '\0';
            sLen = 0;
        } else {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
    }
    return slen != 0;
}
}   // namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_Set

// @f4 0x141348cf0  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<unsigned int, BSLog*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, BSLog*>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned int, BSLog*>::TableEntry*);

// @f4 0x141348e40  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BSFixedString, BSLog*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BSFixedString, BSLog*>::TableEntry*);

// @f4 0x141348f90  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableEntry*);

// @f4 0x1413490e0  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<unsigned int, BSLog*>::TableBase::SetAtImpl(const unsigned int&, BSLog* const&);

// @f4 0x141349170  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BSFixedString, BSLog*>::TableBase::SetAtImpl(const BSFixedString&, BSLog* const&);

// @f4 0x141349200  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<unsigned __int64, BSLog*>::TableBase::SetAtImpl(const unsigned __int64&, BSLog* const&);

// @f4 0x1413493a0  bscore/bsstring.h:779
namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_VSPrintF {
struct BSStringT_char_36_FixedLengthMemoryManagementPol {
    uint64_t b000;
    uint64_t b008;
    uint64_t b010;
    uint64_t b018;
    uint32_t b020;
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    int BSStringT_char_36_FixedLengthMemoryManagementPol_VSPrintF(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int BSStringT_char_36_FixedLengthMemoryManagementPol::BSStringT_char_36_FixedLengthMemoryManagementPol_VSPrintF(char* apFormat, va_list aList) {
    char pstring[4096];
    if (strlen(apFormat) > 4096) {
        apFormat[4095] = '\0';
    }
    int res = vsprintf_s(pstring, sizeof(pstring), apFormat, aList);
    size_t len = strlen(pstring);
    size_t needed = len + 1;
    size_t curCap = sMaxLen;
    if (needed > curCap) {
        pString = reinterpret_cast<char*>(this);
        sMaxLen = 36;
        if (needed > 36) {
            needed = 36;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (pString) {
        uint16_t cap16 = sMaxLen;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (pstring + len > pString && pString + copyLen > pstring) {
                memmove_s(pString, copyLen, pstring, len);
            } else {
                memcpy_s(pString, copyLen, pstring, len);
            }
            pString[len] = '\0';
            sLen = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            sLen = 0;
        }
    }
    return res;
}
}   // namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x1413494c0  bscore/bsstring.h:779
namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_VSPrintF {
struct BSStringT_char_37_FixedLengthMemoryManagementPol {
    uint64_t b000;
    uint64_t b008;
    uint64_t b010;
    uint64_t b018;
    uint32_t b020;
    uint8_t b024;
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    int BSStringT_char_37_FixedLengthMemoryManagementPol_VSPrintF(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int BSStringT_char_37_FixedLengthMemoryManagementPol::BSStringT_char_37_FixedLengthMemoryManagementPol_VSPrintF(char* apFormat, va_list aList) {
    char pstring[4096];
    if (strlen(apFormat) > 4096) {
        apFormat[4095] = '\0';
    }
    int res = vsprintf_s(pstring, sizeof(pstring), apFormat, aList);
    size_t len = strlen(pstring);
    size_t needed = len + 1;
    size_t curCap = sMaxLen;
    if (needed > curCap) {
        pString = reinterpret_cast<char*>(this);
        sMaxLen = 37;
        if (needed > 37) {
            needed = 37;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (pString) {
        uint16_t cap16 = sMaxLen;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (pstring + len > pString && pString + copyLen > pstring) {
                memmove_s(pString, copyLen, pstring, len);
            } else {
                memcpy_s(pString, copyLen, pstring, len);
            }
            pString[len] = '\0';
            sLen = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            sLen = 0;
        }
    }
    return res;
}
}   // namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x142ad4020  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptProfiler {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptProfiler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptProfiler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptProfiler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptProfiler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptProfiler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptProfiler

// @f4 0x142ad4050  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptProfiler {
extern unsigned char sEmptyStateNameC_BGSGameScriptProfiler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptProfiler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptProfiler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptProfiler, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptProfiler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptProfiler

// @f4 0x142ad4080  game/script/BGSGameScriptProfiler.cpp:23
namespace ns_init_GameScript_sNoneC {
class BSFixedString;
extern BSFixedString sNoneC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sNoneC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sNoneC()
{
    BSFixedString_ctor_char(&sNoneC, "None");
    atexit_atonexit(atexit_GameScript_sNoneC);
}
}   // namespace ns_init_GameScript_sNoneC

// @f4 0x142ad40b0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptProfiler {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptProfiler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptProfiler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptProfiler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptProfiler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptProfiler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptProfiler

// @f4 0x142ad40e0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptProfiler {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptProfiler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptProfiler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptProfiler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptProfiler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptProfiler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptProfiler

// @f4 0x142ad4110  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptProfiler {
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptProfiler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptProfiler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptProfiler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptProfiler, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptProfiler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptProfiler

// @f4 0x142ad4140  game/script/BGSGameScriptProfiler.cpp:84
namespace ns_init_GameScript_sUninitializedC {
class BSFixedString;
extern BSFixedString sUninitializedC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sUninitializedC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sUninitializedC()
{
    BSFixedString_ctor_char(&sUninitializedC, "<uninitialized>");
    atexit_atonexit(atexit_GameScript_sUninitializedC);
}
}   // namespace ns_init_GameScript_sUninitializedC

// @f4 0x142ad4170  game/script/BGSGameScriptProfiler.cpp:22
class BSFixedString;
extern BSFixedString sUnknownStateC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sUnknownStateC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sUnknownStateC()
{
    BSFixedString_ctor_char(&sUnknownStateC, "??");
    atexit_atonexit(atexit_GameScript_sUnknownStateC);
}

// @f4 0x142bf7880
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptProfiler {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptProfiler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptProfiler.
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptProfiler()
{
    BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptProfiler);
}
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptProfiler

// @f4 0x142bf7890
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptProfiler {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_BGSGameScriptProfiler;

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptProfiler()
{
    BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptProfiler);
}
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptProfiler

// @f4 0x142bf78a0
namespace ns_atexit_GameScript_sNoneC {
class BSFixedString;
extern BSFixedString sNoneC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "None" is the initial value of the static released by atexit_GameScript_sNoneC.
void atexit_GameScript_sNoneC()
{
    BSFixedString_dtor(&sNoneC);
}
}   // namespace ns_atexit_GameScript_sNoneC

// @f4 0x142bf78b0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptProfiler {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptProfiler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptProfiler.
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptProfiler()
{
    BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptProfiler);
}
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptProfiler

// @f4 0x142bf78c0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptProfiler {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptProfiler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptProfiler.
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptProfiler()
{
    BSFixedString_dtor(&sStateVarNameC_BGSGameScriptProfiler);
}
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptProfiler

// @f4 0x142bf78d0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptProfiler {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_BGSGameScriptProfiler;

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptProfiler()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptProfiler);
}
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptProfiler

// @f4 0x142bf78e0
namespace ns_atexit_GameScript_sUninitializedC {
class BSFixedString;
extern BSFixedString sUninitializedC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "<uninitialized>" is the initial value of the static released by atexit_GameScript_sUninitializedC.
void DestroyUninitializedString()
{
    BSFixedString_dtor(&sUninitializedC);
}
}   // namespace ns_atexit_GameScript_sUninitializedC

// @f4 0x142bf78f0
namespace ns_atexit_GameScript_sUnknownStateC {
class BSFixedString;
extern BSFixedString sUnknownStateC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "??" is the initial value of the static released by atexit_GameScript_sUnknownStateC.
void atexit_GameScript_sUnknownStateC()
{
    BSFixedString_dtor(&sUnknownStateC);
}
}   // namespace ns_atexit_GameScript_sUnknownStateC
