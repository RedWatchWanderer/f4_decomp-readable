// Functions of game/script/BGSGameScriptProfiler in the original source (src: PDB 1.10.155).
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
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSLog_AlwaysMatchFunctor {
struct BSTScatterTableEntry_unsigned_int_BSLog_ptr
{
    uint32_t Key;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* pNext;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, BSTScatterTableEntry_unsigned_int_BSLog_ptr* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_BSLog_ptr* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry_unsigned_int_BSLog_ptr* pprev = 0;
            do {
                if (pentry->Key == *arKey) {
                    removed = true;
                    BSTScatterTableEntry_unsigned_int_BSLog_ptr* pfree = pentry->pNext;
                    if (pfree == table->sentinel) {
                        if (pprev)
                            pprev->pNext = table->sentinel;
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->pNext = 0;
                    }
                    ++table->free;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSLog_AlwaysMatchFunctor

// @f4 0x141345260  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSLog {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/dtor names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
    const char* pData;
};

struct BSTScatterTableEntry_BSFixedString_BSLog_ptr
{
    BSFixedString Key;
    uint64_t Value;
    BSTScatterTableEntry_BSFixedString_BSLog_ptr* pNext;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    BSTScatterTableEntry_BSFixedString_BSLog_ptr* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by BSFixedString: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, BSTScatterTableEntry_BSFixedString_BSLog_ptr* apTable, uint32_t auiHashValue, const BSFixedString* arKey)
{
    bool bresult = false;
    if (apTable) {
        BSTScatterTableEntry_BSFixedString_BSLog_ptr* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry_BSFixedString_BSLog_ptr* previous = 0;
            do {
                if (pentry->Key == *arKey) {
                    bresult = true;
                    BSTScatterTableEntry_BSFixedString_BSLog_ptr* pfree = pentry->pNext;
                    if (pfree == table->sentinel) {
                        if (previous)
                            previous->pNext = table->sentinel;
                        pentry->pNext = 0;
                        pentry->Key.~BSFixedString();
                    } else {
                        pentry->pNext = 0;
                        pentry->Key.~BSFixedString();
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->pNext = 0;
                    }
                    ++table->free;
                } else {
                    previous = pentry;
                    pentry = pentry->pNext;
                }
            } while (!bresult && pentry != table->sentinel);
        }
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSLog

// @f4 0x141345360  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSLog {

// The part of the engine's scatter table (hash map) that does not depend on the allocator.
// Layout src: modding community (BSTScatterTable).
struct ScatterTableBase
{
    bool BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSLog(ScatterTableEntry* entries, uint32_t hash, const uint64_t& key);

    uint32_t                 pad00;
    uint32_t                 capacity; // a power of two
    uint32_t                 free;
    uint32_t                 good;
    const ScatterTableEntry* sentinel;
};

// Removes the entry with the given key from its chain; returns whether it was there.
bool ScatterTableBase::BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSLog(ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t& arKey)
{
    bool removed = false;
    if (apTable)
    {
        ScatterTableEntry* pentry = &apTable[auiHashValue & (capacity - 1)];
        if (pentry->next)
        {
            ScatterTableEntry* pprev = NULL;
            do
            {
                if (pentry->key == arKey)
                {
                    ScatterTableEntry* pfree = pentry->next;
                    removed = true;
                    if (pfree == sentinel)
                    {
                        if (pprev)
                            pprev->next = const_cast<ScatterTableEntry*>(sentinel);
                        pentry->next = NULL;
                    }
                    else
                    {
                        pentry->next = NULL;
                        memcpy_s(pentry, sizeof(ScatterTableEntry), pfree, sizeof(ScatterTableEntry));
                        pfree->next = NULL;
                    }
                    ++free;
                }
                else
                {
                    pprev = pentry;
                    pentry = pentry->next;
                }
            } while (!removed && pentry != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSLog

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
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler {
struct BSTScatterTableEntry_unsigned_int_BSLog_ptr
{
	uint32_t Key;
	void* Value;
	BSTScatterTableEntry_unsigned_int_BSLog_ptr* pNext;
};

struct BSTScatterTableKernel
{
	uint32_t unk00;
	uint32_t uiSize;
	uint64_t unk08;
	BSTScatterTableEntry_unsigned_int_BSLog_ptr* pTerminator;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSGameScriptProfiler(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BSLog_ptr* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	BSTScatterTableEntry_unsigned_int_BSLog_ptr* found = NULL;
	if (apTable)
	{
		BSTScatterTableEntry_unsigned_int_BSLog_ptr* entry = &apTable[auiHashValue & (table->uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->pNext;
			} while (entry && entry != table->pTerminator);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->Value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler

// @f4 0x141345840  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSLog_BGSGameScriptProfiler {
struct BSTScatterTableEntry_BSFixedString_BSLog_ptr {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry_BSFixedString_BSLog_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    BSTScatterTableEntry_BSFixedString_BSLog_ptr* pTerminator;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSLog_BGSGameScriptProfiler(BSTScatterTableEntry_BSFixedString_BSLog_ptr* buckets, uint32_t hash, const BSFixedString* key, uint64_t* outVal);
};

bool BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSLog_BGSGameScriptProfiler(BSTScatterTableEntry_BSFixedString_BSLog_ptr* apTable, uint32_t auiHashValue, const BSFixedString* aKey, uint64_t* aValue) {
    BSTScatterTableEntry_BSFixedString_BSLog_ptr* found = 0;
    if (apTable) {
        BSTScatterTableEntry_BSFixedString_BSLog_ptr* nd = &apTable[(uiSize - 1) & auiHashValue];
        if (nd && nd->pNext) {
            do {
                if (nd->Key == reinterpret_cast<uint64_t>(aKey->pData)) {
                    found = nd;
                    break;
                }
                nd = nd->pNext;
            } while (nd && nd != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSLog_BGSGameScriptProfiler

// @f4 0x1413458b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSLog_BGSGameScriptProfiler {
struct BSTScatterTableEntry_unsigned___int64_BSLog_ptr {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* pTerminator;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSLog_BGSGameScriptProfiler(BSTScatterTableEntry_unsigned___int64_BSLog_ptr* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSLog_BGSGameScriptProfiler(BSTScatterTableEntry_unsigned___int64_BSLog_ptr* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* found = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned___int64_BSLog_ptr* nd = &apTable[(uiSize - 1) & auiHashValue];
        if (nd && nd->pNext) {
            do {
                if (nd->Key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->pNext;
            } while (nd && nd != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSLog_BGSGameScriptProfiler

// @f4 0x141345920  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_BSLog {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_uint_BSLog(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSLog

// @f4 0x1413459e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BSLog {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* field_18;
    Slot* pTable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedString_BSLog(BSTScatterTableBase* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* pentry = container->pTable;
    if (pentry) {
        uint32_t uisize = container->uiSize;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->field_10) {
                    aFunctor(pentry, &pentry->field_08);
                    pentry->field_10 = 0;
                    BSFixedString_dtor(pentry);
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* memory = container->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->uiSize = 0;
            container->pTable = 0;
        }
    } else {
        container->uiSize = 0;
    }
    container->uiFree = container->uiSize;
    container->uiLastFree = container->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BSLog

// @f4 0x141345aa0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint64_BSLog_BSTScatterTableHeapAllocator {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_uint64_BSLog_BSTScatterTableHeapAllocator(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint64_BSLog_BSTScatterTableHeapAllocator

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
namespace ns_BSTScatterTableKernel_SetAt_BSLog_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_unsigned_int_BSLog_ptr
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_BSLog_ptr* BSTScatterTableKernel_GetNewEntry_uint_BSLog(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BSLog_ptr* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned_int_BSLog_ptr* entry, BSTScatterTableEntry_unsigned_int_BSLog_ptr* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned_int_BSLog_ptr* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BSLog_ptr* start, const uint32_t* key)
{
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSLog_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BSLog_ptr* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_BSLog_ptr* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_BSLog_ptr* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_BSLog_ptr* pentry = BSTScatterTableKernel_GetNewEntry_uint_BSLog(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_BSLog_ptr* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSLog_NoOpPreviousValueFunctor

// @f4 0x141345fd0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BSLog_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* pData;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct BSTScatterTableEntry_BSFixedString_BSLog_ptr
{
	BSFixedString Key;           // 00
	void* Value;                 // 08
	BSTScatterTableEntry_BSFixedString_BSLog_ptr* pNext;     // 10

	BSTScatterTableEntry_BSFixedString_BSLog_ptr(const BSFixedString& a_key, void* const& a_value, BSTScatterTableEntry_BSFixedString_BSLog_ptr* a_next) :
		Key(a_key), Value(a_value), pNext(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BSLog(BSTScatterTableEntry_BSFixedString_BSLog_ptr* a_entry, BSTScatterTableEntry_BSFixedString_BSLog_ptr* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	BSTScatterTableEntry_BSFixedString_BSLog_ptr* m_eolPtr;   // 10

	BSTScatterTableEntry_BSFixedString_BSLog_ptr* BSTScatterTableKernel_GetNewEntry_BSFixedString_BSLog(BSTScatterTableEntry_BSFixedString_BSLog_ptr* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	BSTScatterTableEntry_BSFixedString_BSLog_ptr* Find(BSTScatterTableEntry_BSFixedString_BSLog_ptr* a_start, const BSFixedString& a_key) const
	{
		BSTScatterTableEntry_BSFixedString_BSLog_ptr* iter = a_start;
		do {
			if (iter->Key.pData == a_key.pData) {
				return iter;
			}
			iter = iter->pNext;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_BSLog_NoOpPreviousValueFunctor(BSTScatterTableEntry_BSFixedString_BSLog_ptr* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_BSLog_NoOpPreviousValueFunctor(BSTScatterTableEntry_BSFixedString_BSLog_ptr* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		BSTScatterTableEntry_BSFixedString_BSLog_ptr* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->pNext) {
			new (entry) BSTScatterTableEntry_BSFixedString_BSLog_ptr(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			BSTScatterTableEntry_BSFixedString_BSLog_ptr* found = Find(entry, aKey);
			if (found) {
				found->Value = aValue;
				inserted = true;
			} else {
				BSTScatterTableEntry_BSFixedString_BSLog_ptr* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_BSLog(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->Key.pData, 0);
					BSTScatterTableEntry_BSFixedString_BSLog_ptr* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BSLog(freeEntry, entry->pNext, aKey, aValue);
						entry->pNext = freeEntry;
					} else {
						BSTScatterTableEntry_BSFixedString_BSLog_ptr* prev = home;
						while (prev->pNext != entry) {
							prev = prev->pNext;
						}
						memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_BSFixedString_BSLog_ptr), entry, sizeof(BSTScatterTableEntry_BSFixedString_BSLog_ptr));
						prev->pNext = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BSLog(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BSLog_NoOpPreviousValueFunctor

// @f4 0x141346140  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_uint64_BSLog_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_uint64_BSLog(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_uint64_BSLog_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_uint64_BSLog_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->next) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = phead;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint64_BSLog(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->key, 0);
                    ScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->next);
                        phead->next = freeEntry;
                    } else {
                        while (pcoll->next != phead) {
                            pcoll = pcoll->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            phead,
                            sizeof(ScatterTableEntry));
                        pcoll->next = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_BSLog_NoOpPreviousValueFunctor

// @f4 0x1413462b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSLog_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSLog_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_BSLog(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BSLog_BSTScatterTableKernel(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSLog_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_BSLog(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSLog_BSTScatterTableKernel

// @f4 0x141346340  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSLog_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSFixedString_BSLog(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_BSLog_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_BSLog_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BSLog_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFixedString_BSLog(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSLog_BSTScatterTableKernel

// @f4 0x1413463d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSLog_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_uint64_BSLog(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_uint64_BSLog_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_uint64_BSLog_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_BSLog_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_uint64_BSLog(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSLog_BSTScatterTableKernel

// @f4 0x1413464f0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_ctor {
struct BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_ptr { char pad00[0x8]; BSLog* Value; };   // the members used here

void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_ctor(BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_ptr* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    apArg1->Value = reinterpret_cast<BSLog*>(*(void**)(aValue));
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_ctor

// @f4 0x141346560  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t Value;
    uint64_t pNext;

    PairItem* BSTScatterTableEntry_ctor_BSLog(uint64_t apNext, const void* aKey, const uint64_t& aValue);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BSLog(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    Value = aValue;
    pNext = apNext;
    return this;
}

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
namespace ns_BSTScatterTableBase_dtor_uint_BSLog {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint_BSLog(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint_BSLog(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint_BSLog(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_BSLog

// @f4 0x141346a20  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedString_BSLog {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct BSTScatterTableBase
{
    uint32_t unknown000;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unknown010[0x10];
    TableEntry* pTable;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSLog(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BSFixedString_BSLog(BSTScatterTableBase* table)
{
    TableEntry* entry = table->pTable;
    if (entry != NULL)
    {
        uint32_t remaining = table->uiSize;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSLog(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->pTable);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = NULL;
        table->uiLastFree = 0;
    }
    else
    {
        table->uiSize = 0;
        table->uiFree = 0;
        table->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_BSLog

// @f4 0x141346af0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint64_BSLog {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint64_BSLog(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint64_BSLog(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint64_BSLog(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint64_BSLog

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
namespace ns_BSTArray_AddUninitialized_BSFixedString_uint64 {
struct BSTTupleBSFixedStringUInt64;  // BSTTuple<BSFixedString,unsigned___int64>

// BSTArray<BSTTuple<BSFixedString,unsigned___int64>, BSTArrayHeapAllocator>
struct BSTTupleBSFixedStringUInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSFixedStringUInt64Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSFixedString,unsigned___int64>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSFixedString_uint64

// @f4 0x141347310  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSLog_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSLog_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSLog_BSTScatterTableDefaultKVStorage

// @f4 0x141347360  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_BSLog {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSFixedString_BSLog(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_BSLog

// @f4 0x1413473b0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_uint64_BSLog {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_uint64_BSLog(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_uint64_BSLog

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
namespace ns_BSTScatterTableKernel_ConstructEntry_BSLog {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BSLog(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSLog

// @f4 0x1413477b0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BSLog {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_BSLog(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BSLog

// @f4 0x1413477f0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_BSLog {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedString_BSLog(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_BSLog

// @f4 0x141347830  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint64_BSLog {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint64_BSLog(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint64_BSLog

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
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_2 {
struct BSTScatterTableEntry_unsigned_int_BSLog_ptr {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* pTerminator;

    BSTScatterTableEntry_unsigned_int_BSLog_ptr* BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_2(BSTScatterTableEntry_unsigned_int_BSLog_ptr* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry_unsigned_int_BSLog_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_2(BSTScatterTableEntry_unsigned_int_BSLog_ptr* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* presult = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_BSLog_ptr* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_2

// @f4 0x141347a30  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSLog_BGSGameScriptProfiler_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSLog_BGSGameScriptProfiler_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSLog_BGSGameScriptProfiler_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSLog_BGSGameScriptProfiler_2

// @f4 0x141347a90  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSLog_BGSGameScriptProfiler_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSLog_BGSGameScriptProfiler_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSLog_BGSGameScriptProfiler_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSLog_BGSGameScriptProfiler_2

// @f4 0x141347af0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSLog {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashMapEntry* pTerminator;
    uint64_t unk18;
    HashMapEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_uint_BSLog(const BSTScatterTableBase* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->pTable) {
        const HashMapEntry* entry = &a_map->pTable[hash & (a_map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->pTerminator);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSLog

// @f4 0x141347b80  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BSLog {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t unk18;
    HashEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_BSFixedString_BSLog(BSTScatterTableBase* map, const BSFixedString* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, reinterpret_cast<uint64_t>(aKey->pData), 0);
    HashEntry* found = nullptr;
    if (map->pTable) {
        HashEntry* entry = &map->pTable[hash & (map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == reinterpret_cast<uint64_t>(aKey->pData)) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->pTerminator);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BSLog

// @f4 0x141347c20  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint64_BSLog {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t unk18;
    HashEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_uint64_BSLog(BSTScatterTableBase* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->pTable) {
        HashEntry* entry = &map->pTable[hash & (map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->pTerminator);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint64_BSLog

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
    const uint64_t value161 = self->iHighPrecisionInitTime;
    const uint64_t value261 = BSTimer_uiFrequency;
    return (((callResult91 - value161) * 0xf4240) / value261);
}
}   // namespace ns_BSTimer_GetHighPrecisionTickCountMicroseconds

// @f4 0x141347d30  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSLog {
// BSTScatterTableEntry<uint, BSLog*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_BSLog_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* pNext;
};

// BSTScatterTableKernel for keys uint and values BSLog*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* GetNewEntry(BSTScatterTableEntry_unsigned_int_BSLog_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned_int_BSLog_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_unsigned_int_BSLog_ptr* apTable)
{
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSLog

// @f4 0x141347d90  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_BSLog {
// BSTScatterTableEntry<BSFixedString, BSLog*>: one slot of the hash table.
struct BSTScatterTableEntry_BSFixedString_BSLog_ptr {
    void* Key;
    void* Value;
    BSTScatterTableEntry_BSFixedString_BSLog_ptr* pNext;
};

// BSTScatterTableKernel for keys BSFixedString and values BSLog*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_BSFixedString_BSLog_ptr* GetNewEntry(BSTScatterTableEntry_BSFixedString_BSLog_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_BSFixedString_BSLog_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_BSFixedString_BSLog_ptr* apTable)
{
    BSTScatterTableEntry_BSFixedString_BSLog_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_BSLog

// @f4 0x141347df0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint64_BSLog {
// BSTScatterTableEntry<unsigned___int64, BSLog*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned___int64_BSLog_ptr {
    uint64_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* pNext;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSLog*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* GetNewEntry(BSTScatterTableEntry_unsigned___int64_BSLog_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned___int64_BSLog_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_unsigned___int64_BSLog_ptr* apTable)
{
    BSTScatterTableEntry_unsigned___int64_BSLog_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint64_BSLog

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
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler(layout::BSTScatterTableKernel_unsigned_int_BSLog* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = rcx->uiSize;

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x141347f70  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_2(layout::BSTScatterTableKernel_unsigned_int_BSLog* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = rcx->uiSize;

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x141347f90  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_BSLog_BGSGameScriptProfiler(layout::BSTScatterTableKernel_BSFixedString_BSLog* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = rcx->uiSize;

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x141347fb0  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_BSLog_BGSGameScriptProfiler_2(layout::BSTScatterTableKernel_BSFixedString_BSLog* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = rcx->uiSize;

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x141347fd0  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_uint64_BSLog_BGSGameScriptProfiler(layout::BSTScatterTableKernel_unsigned_int64_BSLog* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = rcx->uiSize;

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x141347ff0  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_uint64_BSLog_BGSGameScriptProfiler_2(layout::BSTScatterTableKernel_unsigned_int64_BSLog* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = rcx->uiSize;

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x141348010  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSLog_BSTScatterTableHeapAllocator(layout::BSTScatterTableKernel_unsigned_int_BSLog* ring, unsigned int auiHashValue)
{
    return (ring->uiSize - 1) & auiHashValue;
}

// @f4 0x141348020  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSFixedString_BSLog(layout::BSTScatterTableKernel_BSFixedString_BSLog* ring, unsigned int auiHashValue)
{
    return (ring->uiSize - 1) & auiHashValue;
}

// @f4 0x141348030  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_uint64_BSLog(layout::BSTScatterTableKernel_unsigned_int64_BSLog* ring, unsigned int auiHashValue)
{
    return (ring->uiSize - 1) & auiHashValue;
}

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
struct ArrayObject
{
    int32_t unk0;
    int32_t uiSize;
};

void BSTScatterTableKernel_InitializeTable_uint_BSLog(ArrayObject* obj, void** apTable)
{
    if (!apTable)
        return;
    if (obj->uiSize == 0)
        return;

    void** p = (void**)((uint8_t*)apTable + 0x10);
    unsigned int uisize = obj->uiSize;
    while (uisize--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x141348080  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_BSFixedString_BSLog {
// BSTScatterTableKernel_InitializeTable_BSFixedString_BSLog: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct BSTScatterTableEntry_BSFixedString_BSLog_ptr {
    uint64_t Key;  // 00
    uint64_t Value;  // 08
    void*    pNext;  // 10
};
struct BSTScatterTableKernel {
    uint32_t unk00;  // 00
    uint32_t uiSize;  // 04

    void BSTScatterTableKernel_InitializeTable_BSFixedString_BSLog(BSTScatterTableEntry_BSFixedString_BSLog_ptr* a_entries);
};

void BSTScatterTableKernel::BSTScatterTableKernel_InitializeTable_BSFixedString_BSLog(BSTScatterTableEntry_BSFixedString_BSLog_ptr* apTable)
{
    if (apTable) {
        for (uint32_t uisize = uiSize; uisize; --uisize, ++apTable) {
            apTable->pNext = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSFixedString_BSLog

// @f4 0x1413480a0  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_uint64_BSLog {
// BSTScatterTableKernel_InitializeTable_uint64_BSLog: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct BSTScatterTableEntry_unsigned___int64_BSLog_ptr {
    uint64_t Key;  // 00
    uint64_t Value;  // 08
    void*    pNext;  // 10
};
struct BSTScatterTableKernel {
    uint32_t unk00;  // 00
    uint32_t uiSize;  // 04

    void BSTScatterTableKernel_InitializeTable_uint64_BSLog(BSTScatterTableEntry_unsigned___int64_BSLog_ptr* a_entries);
};

void BSTScatterTableKernel::BSTScatterTableKernel_InitializeTable_uint64_BSLog(BSTScatterTableEntry_unsigned___int64_BSLog_ptr* apTable)
{
    if (apTable) {
        for (uint32_t uisize = uiSize; uisize; --uisize, ++apTable) {
            apTable->pNext = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_uint64_BSLog

// @f4 0x1413480c0  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10(uint8_t* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, aiDestIndex, aiSrcIndex, aiCount, 0x10);
}

// @f4 0x1413480f0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSLog {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_BSLog()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSLog

// @f4 0x141348100  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSLog {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSLog()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSLog

// @f4 0x141348110  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint64_BSLog {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint64_BSLog()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint64_BSLog

// @f4 0x141348120  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_unsigned_int_BSLog_QKey(void* value)
{
    return value;
}

// @f4 0x141348130  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_QKey(void* value)
{
    return value;
}

// @f4 0x141348140  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_unsigned_int64_BSLog_QKey(void* value)
{
    return value;
}

// @f4 0x141348150  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_uint_BSLog(void* value)
{
    return value;
}

// @f4 0x141348160  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BSFixedString_BSLog(void* value)
{
    return value;
}

// @f4 0x141348170  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_uint64_BSLog(void* value)
{
    return value;
}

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
namespace ns_BSTHashMapBase_QSize_BSFixedString_BSLog {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_BSFixedString_BSLog(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_BSFixedString_BSLog

// @f4 0x1413481b0  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_uint64_BSLog {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_uint64_BSLog(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_uint64_BSLog

// @f4 0x1413481c0  bscore/BSTScatterTable.h:1243
// Counter of total and used slots.
struct SlotCounter
{
    uint32_t id;     // 0x00
    uint32_t total;  // 0x04
    uint32_t used;   // 0x08

    uint32_t BSTScatterTableBase_QSizeImpl_BSFixedString_BSLog() const;
};

// Number of slots still free.
uint32_t SlotCounter::BSTScatterTableBase_QSizeImpl_BSFixedString_BSLog() const
{
    return total - used;
}

// @f4 0x1413481d0  bscore/BSTScatterTable.h:1243
struct Record
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_uint64_BSLog(const Record* record)
{
    return record->uiSize - record->uiFree;
}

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
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSLog_QValue {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_BSLog_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSLog_QValue

// @f4 0x141348230  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_QValue {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_QValue

// @f4 0x141348240  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_BSLog_QValue {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int64_BSLog_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_BSLog_QValue

// @f4 0x141348250  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_uint_BSLog {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_uint_BSLog(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint_BSLog

// @f4 0x141348260  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSFixedString_BSLog {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_BSFixedString_BSLog(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSFixedString_BSLog

// @f4 0x141348270  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_uint64_BSLog {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_uint64_BSLog(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint64_BSLog

// @f4 0x141348280  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint_BSLog {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry_unsigned_int_BSLog_ptr
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* pNext;
};

struct Table_BSTScatterTableBase_Rehash_uint_BSLog
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* entries;
};

void BSTScatterTableKernel_SetAt_BSLog_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_uint_BSLog* table, BSTScatterTableEntry_unsigned_int_BSLog_ptr* entries, unsigned int hash, BSTScatterTableEntry_unsigned_int_BSLog_ptr* source);

void BSTScatterTableBase_Rehash_uint_BSLog(Table_BSTScatterTableBase_Rehash_uint_BSLog* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_unsigned_int_BSLog_ptr* entries = (BSTScatterTableEntry_unsigned_int_BSLog_ptr*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_unsigned_int_BSLog_ptr), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry_unsigned_int_BSLog_ptr* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSLog_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_BSLog

// @f4 0x141348390  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_BSLog {

struct BSTScatterTableEntry_BSFixedString_BSLog_ptr
{
	void* Key;
	void* Value;
	BSTScatterTableEntry_BSFixedString_BSLog_ptr* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry_BSFixedString_BSLog_ptr* pTerminator;
	void* unk18;
	BSTScatterTableEntry_BSFixedString_BSLog_ptr* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSFixedString_BSLog_BSTScatterTableHeapAllocator(BSTScatterTableBase* table, BSTScatterTableEntry_BSFixedString_BSLog_ptr* entries, uint32_t hash, BSTScatterTableEntry_BSFixedString_BSLog_ptr* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSFixedString_BSLog(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry_BSFixedString_BSLog_ptr* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry_BSFixedString_BSLog_ptr* entries = static_cast<BSTScatterTableEntry_BSFixedString_BSLog_ptr*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry_BSFixedString_BSLog_ptr), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry_BSFixedString_BSLog_ptr* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry_BSFixedString_BSLog_ptr* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BSFixedString_BSLog_BSTScatterTableHeapAllocator(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_BSLog

// @f4 0x1413484a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint64_BSLog {

struct BSTScatterTableEntry_unsigned___int64_BSLog_ptr
{
	void* Key;
	void* Value;
	BSTScatterTableEntry_unsigned___int64_BSLog_ptr* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry_unsigned___int64_BSLog_ptr* pTerminator;
	void* unk18;
	BSTScatterTableEntry_unsigned___int64_BSLog_ptr* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_uint64_BSLog_BSTScatterTableHeapAllocator(BSTScatterTableBase* table, BSTScatterTableEntry_unsigned___int64_BSLog_ptr* entries, uint32_t hash, BSTScatterTableEntry_unsigned___int64_BSLog_ptr* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_uint64_BSLog(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry_unsigned___int64_BSLog_ptr* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry_unsigned___int64_BSLog_ptr* entries = static_cast<BSTScatterTableEntry_unsigned___int64_BSLog_ptr*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry_unsigned___int64_BSLog_ptr), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry_unsigned___int64_BSLog_ptr* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry_unsigned___int64_BSLog_ptr* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_uint64_BSLog_BSTScatterTableHeapAllocator(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint64_BSLog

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
namespace ns_BSTHashMapBase_Remove_uint_BSLog {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSLog_AlwaysMatchFunctor(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_uint_BSLog(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSLog_AlwaysMatchFunctor(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_uint_BSLog

// @f4 0x1413486e0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSFixedString_BSLog {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSLog(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSFixedString_BSLog(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSLog(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSFixedString_BSLog

// @f4 0x141348730  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_uint64_BSLog {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSLog(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_uint64_BSLog(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSLog(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_uint64_BSLog

// @f4 0x141348780  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSLog_BSTScatterTableDefaultKVStorage {
struct ScatterTable;
struct ScatterEntry;
struct MappedValue;

struct ScatterValue {
    uint32_t key;
    MappedValue* value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BSLog_AlwaysMatchFunctor(ScatterTable* table, ScatterEntry* buckets, uint32_t hash,
    const uint32_t& key, ScatterValue* scratch);

bool BSTScatterTableKernel_Remove_BSLog_BSTScatterTableDefaultKVStorage(ScatterTable* table, ScatterEntry* apTable, uint32_t auiHashValue,
    const uint32_t& aKey)
{
    ScatterValue functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSLog_AlwaysMatchFunctor(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSLog_BSTScatterTableDefaultKVStorage

// @f4 0x1413487a0  bscore/BSTScatterTable.h:691
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSLog(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSFixedString_BSLog(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSLog(self, apTable, auiHashValue, aKey, functor);
}

// @f4 0x1413487c0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_uint64_BSLog {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSLog(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_uint64_BSLog(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSLog(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_uint64_BSLog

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
namespace ns_BSTScatterTableBase_RemoveImpl_uint_BSLog {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSLog_AlwaysMatchFunctor(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_uint_BSLog(BSTScatterTableBase* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSLog_AlwaysMatchFunctor(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_uint_BSLog

// @f4 0x1413489c0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSFixedString_BSLog {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSLog(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSFixedString_BSLog(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_BSLog(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSFixedString_BSLog

// @f4 0x141348a10  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_uint64_BSLog {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSLog(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_uint64_BSLog(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSLog(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_uint64_BSLog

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
namespace ns_BSTScatterTableKernel_SetAt_BSLog_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BSLog(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSLog_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_uint_BSLog(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSLog_BSTScatterTableHeapAllocator

// @f4 0x141348e40  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BSLog_BSTScatterTableHeapAllocator {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_BSLog(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSFixedString_BSLog_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSFixedString_BSLog(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BSLog_BSTScatterTableHeapAllocator

// @f4 0x141348f90  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_uint64_BSLog_BSTScatterTableHeapAllocator {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint64_BSLog(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_uint64_BSLog_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_uint64_BSLog(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_BSLog_BSTScatterTableHeapAllocator

// @f4 0x1413490e0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSLog_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSLog_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_BSLog(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSLog_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSLog_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_uint_BSLog(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSLog_BSTScatterTableHeapAllocator

// @f4 0x141349170  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSLog_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_BSLog_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedString_BSLog(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BSLog_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BSLog_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedString_BSLog(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSLog_BSTScatterTableHeapAllocator

// @f4 0x141349200  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSLog_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_uint64_BSLog_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_uint64_BSLog(HashMap* map);

void BSTScatterTableBase_SetAtImpl_uint64_BSLog_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_BSLog_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_uint64_BSLog(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSLog_BSTScatterTableHeapAllocator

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
