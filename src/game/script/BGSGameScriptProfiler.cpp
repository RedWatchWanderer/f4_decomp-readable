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

// @f4 0x1413422f0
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

struct ScriptProfiler
{
    const void* dispatch;
    void* profileOutput;
    void* recordingState;
    uint64_t sampleCount;
    ProfileTable scripts;
    ProfileTable functions;
    ProfileMap events;
    ProfileNameArray names;
};

extern const void* const GameScript_Profiler_vftable[];
void GameScript_Profiler_DropAllRunningData(ScriptProfiler* profiler);
void BSTScatterTableBase_dtor_BGSGameScriptProfiler_3(ProfileMap* events);
void BSTScatterTableBase_dtor_BGSGameScriptProfiler_2(ProfileTable* functions);
void BSTScatterTableBase_dtor_BGSGameScriptProfiler(ProfileTable* scripts);
void BSScript_IProfilePolicy_dtor(ScriptProfiler* profiler);

void GameScript_Profiler_dtor(ScriptProfiler* profiler)
{
    profiler->dispatch = GameScript_Profiler_vftable;
    GameScript_Profiler_DropAllRunningData(profiler);
    profiler->names.Destroy();
    BSTScatterTableBase_dtor_BGSGameScriptProfiler_3(&profiler->events);
    BSTScatterTableBase_dtor_BGSGameScriptProfiler_2(&profiler->functions);
    BSTScatterTableBase_dtor_BGSGameScriptProfiler(&profiler->scripts);
    return BSScript_IProfilePolicy_dtor(profiler);
}
}   // namespace ns_GameScript_Profiler_dtor

// @f4 0x141342630
namespace ns_GameScript_Profiler_GlobalProfiling {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj_1342630 {
    uint8_t unk00[8];
    BSSpinLock lock;
    void* log;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern "C" void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* pState);
extern "C" void* __fastcall MemoryManager_Allocate(void* mgr, uint32_t size, uint32_t a3, uint32_t a4);
extern "C" void* __fastcall BSLog_ctor(void* mem, const char* name, const char* path, uint32_t a4, uint32_t a5, uint32_t a6);
extern "C" void __fastcall BSLog_dtor(void* log);
extern "C" void __fastcall MemoryManager_Deallocate(void* mgr, void* p, uint32_t a3);

void __fastcall target_141342630(Obj_1342630* self, uint8_t flag) {
    LockGuard guard(&self->lock);
    if (flag) {
        if (!self->log) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, 0);
            self->log = mem ? BSLog_ctor(mem, "Global", "Logs/Script/Profiling", 0, 4, 0x800) : 0;
        }
    } else {
        void* log = self->log;
        if (log) {
            BSLog_dtor(log);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, log, 0);
        }
        self->log = 0;
    }
}
}   // namespace ns_GameScript_Profiler_GlobalProfiling

// @f4 0x141342760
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

struct Owner
{
    bool GameScript_Profiler_IsGlobalProfiling();

    uint64_t   unk00;
    BSSpinLock lock;  // 0x08
    void*      value; // 0x10
};

// Reports, under the lock, whether a value is set.
bool Owner::GameScript_Profiler_IsGlobalProfiling()
{
    Locker locker(&lock);
    bool result = value != NULL;
    locker.Release();
    return result;
}
}   // namespace ns_GameScript_Profiler_IsGlobalProfiling

// @f4 0x141342ad0
namespace ns_GameScript_Profiler_UnregisterStackForProfile {
// src: PC_PDB_2019 0x141342ad0
// GameScript::Profiler::UnregisterStackForProfile(unsigned int)

extern "C" {
    void BSStringT_char_36_FixedLengthMemoryManagementPol_SPrintF(void* buffer, const char* format, uint64_t value, uint32_t id);
    void MemoryManager_Deallocate(void* manager, void* block, bool release);
    void MemoryManager_UpdateInitState(void* manager, unsigned int* fence);
    void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& crc, uint32_t id, uint32_t seed);
    long long BSTimer_GetHighPrecisionTime(const void* timer);
    void BSLog_dtor(void* log);
    bool BSLog_WriteEntry(void* log, const char* category, bool flush);

    extern uint64_t BSTimer_uiFrequency;
    extern char string_2[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

struct BSLogEntry
{
    unsigned int id;
    void* log;
    BSLogEntry* next;
};

struct SBuffer
{
    char text[40];
    const char* name;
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
    unsigned int tableSize;
    unsigned int modificationCount;
    unsigned char pad1[4];
    void* pListEnd;
    unsigned char pad2[4];
    BSLogEntry* pTable;
    unsigned char pad3[0x78];
    long long lastTime;
};

void Profiler::UnregisterStackForProfile(unsigned int auiStackID)
{
    BSAutoLock<BSSpinLock> guard(kDataLock);

    uint32_t crc;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, auiStackID, 0);

    BSLogEntry* found = 0;
    BSLogEntry* table = pTable;
    if (table)
    {
        size_t slot = (size_t)(tableSize - 1) & (size_t)crc;
        BSLogEntry* node = table + slot;
        if (node && node->next)
        {
            do
            {
                if (node->id == auiStackID)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != (BSLogEntry*)pListEnd);
        }
    }

    bool bFound = (found != 0);
    if (bFound && bFound)
    {
        void* log = found->log;
        if (log)
        {
            SBuffer buffer;
            buffer.name = 0;
            buffer.flag = 0;

            long long now = BSTimer_GetHighPrecisionTime(&lastTime);
            unsigned long long elapsed = (unsigned long long)(now - lastTime) * 1000000ULL / BSTimer_uiFrequency;
            BSStringT_char_36_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%I64u^DONE^%u", elapsed, auiStackID);
            BSLog_WriteEntry(log, buffer.name ? buffer.name : string_2, false);
            BSLog_dtor(log);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, log, false);
        }

        uint32_t crc2;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(crc2, auiStackID, 0);
        BSLogEntry* table2 = pTable;
        if (table2)
        {
            size_t slot2 = (size_t)(tableSize - 1) & (size_t)crc2;
            BSLogEntry* node2 = table2 + slot2;
            if (node2->next)
            {
                BSLogEntry* prev = 0;
                do
                {
                    if (node2->id == auiStackID)
                    {
                        BSLogEntry* nextNode = node2->next;
                        if (nextNode == (BSLogEntry*)pListEnd)
                        {
                            if (prev)
                                prev->next = (BSLogEntry*)pListEnd;
                            node2->next = 0;
                        }
                        else
                        {
                            node2->next = 0;
                            memcpy_s(node2, 0x18, nextNode, 0x18);
                            nextNode->next = 0;
                        }
                        ++modificationCount;
                        break;
                    }
                    prev = node2;
                    node2 = node2->next;
                } while (node2 != (BSLogEntry*)pListEnd);
            }
        }
    }


}

} // namespace GameScript
}   // namespace ns_GameScript_Profiler_UnregisterStackForProfile

// @f4 0x141343680
namespace ns_GameScript_Profiler_UnregisterObjectForProfile {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& crc, const void* key, uint32_t seed);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct TrackedObject {
    void BSLog_dtor();
};

struct TrackedEntry {
    const void* key;
    TrackedObject* value;
    TrackedEntry* next;
};

struct TrackedTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    TrackedEntry* sentinel;
    void* unk18;
    TrackedEntry* entries;

    bool Find(const void* key, TrackedObject*& value)
    {
        uint32_t crc;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, key, 0);
        TrackedEntry* found = 0;
        if (entries) {
            TrackedEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
            value = found->value;
        return ok;
    }
};

struct SpinLockScope {
    BSSpinLock* lock;
};

struct TrackedObjectMap {
    void* unk00;
    BSSpinLock lock;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    TrackedTable table;

    void GameScript_Profiler_UnregisterObjectForProfile(const void* key);
};

void TrackedObjectMap::GameScript_Profiler_UnregisterObjectForProfile(const void* key)
{
    SpinLockScope scope = { &lock };
    BSSpinLock_Lock(scope.lock, 0);
    TrackedObject* object;
    if (table.Find(key, object)) {
        if (object) {
            object->BSLog_dtor();
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(object, false);
        }
        uint32_t crc;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, key, 0);
        if (table.entries) {
            TrackedEntry* entry = &table.entries[crc & (table.capacity - 1)];
            if (entry->next) {
                TrackedEntry* previous = 0;
                bool removed = false;
                do {
                    if (entry->key == key) {
                        TrackedEntry* next = entry->next;
                        if (next == table.sentinel) {
                            if (previous)
                                previous->next = table.sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(TrackedEntry), next, sizeof(TrackedEntry));
                            next->next = 0;
                        }
                        ++table.free;
                        removed = true;
                    } else {
                        previous = entry;
                        entry = entry->next;
                    }
                } while (!removed && entry != table.sentinel);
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

// @f4 0x141343a10
namespace ns_GameScript_Profiler_VMPaused {
struct BSLog;
struct ScrapHeap {
  void Deallocate(void *);
};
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
  char *&buffer;
  const char *&message;
  Profiler *profiler;
  void lambda_4b4d6ab8_operator_call(BSLog *);
};
struct Profiler {
  void *methods;
  BSSpinLock dataLock;
  BSLog *globalProfilingLog;
  LogMap<unsigned> watchedStacks;
  LogMap<const char *> watchedScripts;
  LogMap<size_t> watchedObjects;
  void VMPaused(bool paused);
};

void Profiler::VMPaused(bool paused) {
  char *buffer = 0;
  const char *message = paused ? "VM_PAUSE" : "VM_RESUME";
  ProfileEvent event = {buffer, message, this};
  ProfileLock guard(dataLock);
  if (globalProfilingLog)
    event.lambda_4b4d6ab8_operator_call(globalProfilingLog);
  for (const auto &entry : watchedStacks) {
    if (entry.log)
      event.lambda_4b4d6ab8_operator_call(entry.log);
  }
  for (const auto &entry : watchedScripts) {
    if (entry.log)
      event.lambda_4b4d6ab8_operator_call(entry.log);
  }
  for (const auto &entry : watchedObjects) {
    if (entry.log)
      event.lambda_4b4d6ab8_operator_call(entry.log);
  }
  guard.release();
  if (buffer) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.GetThreadScrapHeap()->Deallocate(buffer);
  }
}
}   // namespace ns_GameScript_Profiler_VMPaused

// @f4 0x141343db0
namespace ns_GameScript_Profiler_StackFramePushed {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Sub_1343db0 {
    uint64_t raw;
    uint64_t c;
    Sub_1343db0() : raw(0) {
        *reinterpret_cast<uint32_t*>(&raw) = 0;
        c = 0;
    }
};

struct Pack_1343db0 {
    void* vtbl;
    Sub_1343db0 sub;
    uint64_t s1;
    uint64_t s2;
    uint64_t s3;
};

struct Obj_1343db0 {
    uint8_t unk00[8];
    BSSpinLock lock;
};

extern uint8_t GameScript_RawProfileCallQuery_vftable;
extern "C" void __fastcall BSScript_Variable_Assign(void* dst, void* arg4);
extern "C" void __fastcall BSFixedString_ctor_BSFixedString(uint64_t* dst, void* src);
extern "C" uint8_t __fastcall GameScript_Profiler_MatchesStackRoots(Obj_1343db0* self, Pack_1343db0* pack);
extern "C" void __fastcall GameScript_Profiler_RegisterStackForProfile(Obj_1343db0* self, uint32_t a2);
extern "C" void __fastcall GameScript_Profiler_EvaluateStackMessage(Obj_1343db0* self, const char* name, uint32_t a2, uint32_t a3, Pack_1343db0* pack);
extern "C" void __fastcall BSFixedString_dtor(uint64_t* s);
extern "C" void __fastcall BSScript_Variable_Cleanup(void* p);

void __fastcall target_141343db0(Obj_1343db0* self, uint32_t a2, uint32_t a3, void* a4, void* a5, void* a6, void* a7) {
    Pack_1343db0 pack;
    pack.vtbl = &GameScript_RawProfileCallQuery_vftable;
    BSScript_Variable_Assign(&pack.sub, a4);
    BSFixedString_ctor_BSFixedString(&pack.s1, a5);
    BSFixedString_ctor_BSFixedString(&pack.s2, a6);
    BSFixedString_ctor_BSFixedString(&pack.s3, a7);
    {
        LockGuard guard(&self->lock);
        if (a3 == 0 && GameScript_Profiler_MatchesStackRoots(self, &pack)) {
            GameScript_Profiler_RegisterStackForProfile(self, a2);
        }
        GameScript_Profiler_EvaluateStackMessage(self, "PUSH", a2, a3, &pack);
    }
    BSFixedString_dtor(&pack.s3);
    BSFixedString_dtor(&pack.s2);
    BSFixedString_dtor(&pack.s1);
    BSScript_Variable_Cleanup(&pack.sub);
}
}   // namespace ns_GameScript_Profiler_StackFramePushed

// @f4 0x141343ef0
namespace ns_GameScript_Profiler_StackFramePopQueued {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Sub_1343ef0 {
    uint64_t raw;
    uint64_t c;
    Sub_1343ef0() : raw(0) {
        *reinterpret_cast<uint32_t*>(&raw) = 0;
        c = 0;
    }
};

struct Pack_1343ef0 {
    void* vtbl;
    Sub_1343ef0 sub;
    uint64_t s1;
    uint64_t s2;
    uint64_t s3;
};

struct Obj_1343ef0 {
    uint8_t unk00[8];
    BSSpinLock lock;
};

extern uint8_t GameScript_RawProfileCallQuery_vftable;
extern "C" void __fastcall BSScript_Variable_Assign(void* dst, void* arg4);
extern "C" void __fastcall BSFixedString_ctor_BSFixedString(uint64_t* dst, void* src);
extern "C" void __fastcall GameScript_Profiler_EvaluateStackMessage(Obj_1343ef0* self, const char* name, uint32_t a2, uint32_t a3, Pack_1343ef0* pack);
extern "C" void __fastcall BSFixedString_dtor(uint64_t* s);
extern "C" void __fastcall BSScript_Variable_Cleanup(void* p);

void __fastcall target_141343ef0(Obj_1343ef0* self, uint32_t a2, uint32_t a3, void* a4, void* a5, void* a6, void* a7) {
    Pack_1343ef0 pack;
    pack.vtbl = &GameScript_RawProfileCallQuery_vftable;
    BSScript_Variable_Assign(&pack.sub, a4);
    BSFixedString_ctor_BSFixedString(&pack.s1, a5);
    BSFixedString_ctor_BSFixedString(&pack.s2, a6);
    BSFixedString_ctor_BSFixedString(&pack.s3, a7);
    {
        LockGuard guard(&self->lock);
        GameScript_Profiler_EvaluateStackMessage(self, "QUEUE_POP", a2, a3, &pack);
    }
    BSFixedString_dtor(&pack.s3);
    BSFixedString_dtor(&pack.s2);
    BSFixedString_dtor(&pack.s1);
    BSScript_Variable_Cleanup(&pack.sub);
}
}   // namespace ns_GameScript_Profiler_StackFramePopQueued

// @f4 0x141344ab0
namespace ns_GameScript_FixupFilename {
// GameScript_FixupFilename
void GameScript_FixupFilename(char* name, uint32_t length)
{
    if (length >= 0x24) {
        name[0x24] = 0;
        length = 0x24;
    }
    for (uint32_t i = 0; i < length; ++i) {
        char c = name[i];
        if (c != '_' && !isalnum(c)) {
            name[i] = '_';
        }
    }
}
}   // namespace ns_GameScript_FixupFilename

// @f4 0x141344ca0
namespace ns_lambda_9744c104_operator_call {
void lambda_4b4d6ab8_operator_call(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_9744c104_operator_call(char* arg0, char* arg1, char* arg2)
{
    if (arg2 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        lambda_4b4d6ab8_operator_call(value1, arg2);
    }
    return 1;
}
}   // namespace ns_lambda_9744c104_operator_call

// @f4 0x141344ce0
namespace ns_lambda_626e4db4_operator_call {
extern "C" {
    void lambda_4b4d6ab8_operator_call(void* param_rcx, void* param_rdx);
}

struct TargetContainer {
    void* unk_field_0;
};

int32_t lambda_626e4db4_operator_call(TargetContainer* self, void* param_rdx, void* param_r8)
{
    if (param_r8 != nullptr)
    {
        lambda_4b4d6ab8_operator_call(self->unk_field_0, param_r8);
    }

    return 1;
}
}   // namespace ns_lambda_626e4db4_operator_call

// @f4 0x141344d20
namespace ns_lambda_047ca443_operator_call {
extern "C" {
    void lambda_4b4d6ab8_operator_call(void* param_rcx, void* param_rdx);
}

struct TargetContainer {
    void* unk_field_0;
};

int32_t lambda_047ca443_operator_call(TargetContainer* self, void* param_rdx, void* param_r8)
{
    if (param_r8 != nullptr)
    {
        lambda_4b4d6ab8_operator_call(self->unk_field_0, param_r8);
    }

    return 1;
}
}   // namespace ns_lambda_047ca443_operator_call

// @f4 0x141344d50
namespace ns_lambda_19d7f555_ctor {
uint64_t BSFixedString_ctor_BSFixedString();

uint64_t lambda_19d7f555_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    BSFixedString_ctor_BSFixedString();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value4;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg5;
    return arg1;
}
}   // namespace ns_lambda_19d7f555_ctor

// @f4 0x141344e20
namespace ns_lambda_be08c49b_operator_call {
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
        Variable() : type(0), value(0) {}

        TypeInfo type;      // 0x00
        uint64_t value;     // 0x08
    };
}

void BSScript_Variable_Cleanup(BSScript::Variable* variable);

class Source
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

class Lambda_lambda_be08c49b_operator_call
{
public:
    void* lambda_be08c49b_operator_call(void* out);

    Key** key;            // 0x00
    Source** source;      // 0x08
    void* target;                   // 0x10
    uint64_t* value;                // 0x18
    uint32_t* first;                // 0x20
    uint32_t* second;               // 0x28
};

void* Lambda_lambda_be08c49b_operator_call::lambda_be08c49b_operator_call(void* out)
{
    if (*key == 0)
    {
        BSScript::Variable var;
        (*source)->Fill(&var);
        GameScript_Profiler_CreateLogEntry(target, *value, *first, *second, &var, (*source)->Get8(), (*source)->Get10(), (*source)->Get18(), key);
        BSScript_Variable_Cleanup(&var);
    }
    return BSLog_WriteEntry(out, *key, 0);
}
}   // namespace ns_lambda_be08c49b_operator_call

// @f4 0x141344f30
namespace ns_AddUnique_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator {
struct Key
{
    uint64_t lo;
    uint64_t hi;

    bool operator==(const Key& other) const { return lo == other.lo && hi == other.hi; }
};

class KeyArray
{
public:
    uint32_t AddUnique_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator(const Key* key);

    Key* data;        // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10
};

uint32_t BSTArray_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator_Add(KeyArray* array, const Key* key);

uint32_t KeyArray::AddUnique_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator(const Key* key)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < base.size && found == 0xffffffff; ++i)
    {
        if (data[i] == *key)
            found = i;
    }
    uint32_t result = found;
    if (found == 0xffffffff)
        result = BSTArray_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator_Add(this, key);
    return result;
}
}   // namespace ns_AddUnique_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator

// @f4 0x141345190
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler

// @f4 0x141345260
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_2 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/dtor names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by BSFixedString: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const BSFixedString* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_2

// @f4 0x141345360
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_3 {
// One slot of a scatter table whose key and value are 8 bytes each.
struct ScatterTableEntry
{
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next; // NULL when the slot is free, the table's sentinel at the end of a chain
};

// The part of the engine's scatter table (hash map) that does not depend on the allocator.
// Layout src: modding community (BSTScatterTable).
struct ScatterTableBase
{
    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_3(ScatterTableEntry* entries, uint32_t hash, const uint64_t& key);

    uint32_t                 pad00;
    uint32_t                 capacity; // a power of two
    uint32_t                 free;
    uint32_t                 good;
    const ScatterTableEntry* sentinel;
};

// Removes the entry with the given key from its chain; returns whether it was there.
bool ScatterTableBase::BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_3(ScatterTableEntry* entries, uint32_t hash, const uint64_t& key)
{
    bool removed = false;
    if (entries)
    {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (entry->next)
        {
            ScatterTableEntry* previous = NULL;
            do
            {
                if (entry->key == key)
                {
                    ScatterTableEntry* next = entry->next;
                    removed = true;
                    if (next == sentinel)
                    {
                        if (previous)
                            previous->next = const_cast<ScatterTableEntry*>(sentinel);
                        entry->next = NULL;
                    }
                    else
                    {
                        entry->next = NULL;
                        memcpy_s(entry, sizeof(ScatterTableEntry), next, sizeof(ScatterTableEntry));
                        next->next = NULL;
                    }
                    ++free;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_3

// @f4 0x141345430
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSTTuple_BSFixedString_u_int64 {
class BSFixedString;
extern void BSFixedString_ctor_BSFixedString(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_BSFixedString(this, other); }
private:
    const char* data;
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
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<ProfileEntry, BSTArrayHeapAllocator>::ConstructItems<const ProfileEntry&>(
    unsigned, unsigned, const ProfileEntry&);
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSTTuple_BSFixedString_u_int64

// @f4 0x141345490
namespace ns_Find_BGSGameScriptProfiler {
struct PairKey
{
    uint64_t first;
    uint64_t second;
};

struct PairArray
{
    PairKey* data;
    uint64_t unk08;
    uint32_t size;
};

uint32_t Find_BGSGameScriptProfiler(PairArray* array, const PairKey* key, uint32_t startIndex)
{
    uint32_t found = UINT32_MAX;
    uint32_t size = array->size;
    uint32_t index = startIndex;

    if (startIndex < size)
    {
        uint64_t offset = static_cast<uint64_t>(startIndex) << 4;
        do
        {
            if (found != UINT32_MAX)
                break;

            PairKey* data = array->data;
            if (data[index].first == key->first && data[index].second == key->second)
                found = index;

            ++index;
            offset += 0x10;
        } while (index < size);
    }

    return found;
}
}   // namespace ns_Find_BGSGameScriptProfiler

// @f4 0x1413454e0
namespace ns_Find_BGSGameScriptProfiler_2 {
struct PairKey {
    void* first;
    void* second;
};

struct PairArray {
    PairKey* items;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

uint32_t Find_BGSGameScriptProfiler_2(PairArray* array, const PairKey* key)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < array->size && found == UINT32_MAX; ++index)
    {
        if (array->items[index].first == key->first && array->items[index].second == key->second)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BGSGameScriptProfiler_2

// @f4 0x1413455f0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_047ca443 {
// BSTScatterTableBase_ForEachImpl_lambda_047ca443: walks a sparse array of 0x18-byte entries, calling a
// callback for every occupied entry that has a value.

void lambda_4b4d6ab8_operator_call(void* owner, void* item);

struct Entry {
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

static bool IsEmpty(const Entry* cur, const Entry* end)
{
    return cur < end && cur->unk10 == 0;
}

struct EntryArray {
    uint32_t unk00;
    uint32_t count;
    uint8_t unk08[0x18];
    Entry* data;

    Entry* begin() const { return data ? data : 0; }
    Entry* end() const { return data ? data + count : 0; }
};

void BSTScatterTableBase_ForEachImpl_lambda_047ca443(EntryArray* array, void** context)
{
    Entry* it = 0;
    Entry* end = 0;
    if (array->data) {
        it = array->data;
        end = array->data + array->count;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    Entry* last = array->end();
    while (it != last) {
        if (it->unk08) {
            lambda_4b4d6ab8_operator_call(*context, it->unk08);
        }
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_047ca443

// @f4 0x141345690
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_626e4db4 {
// BSTScatterTableBase_ForEachImpl_lambda_626e4db4: walks a sparse array of 0x18-byte entries, calling a
// callback for every occupied entry that has a value.

void lambda_4b4d6ab8_operator_call(void* owner, void* item);

struct Entry {
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

static bool IsEmpty(const Entry* cur, const Entry* end)
{
    return cur < end && cur->unk10 == 0;
}

struct EntryArray {
    uint32_t unk00;
    uint32_t count;
    uint8_t unk08[0x18];
    Entry* data;

    Entry* begin() const { return data ? data : 0; }
    Entry* end() const { return data ? data + count : 0; }
};

void BSTScatterTableBase_ForEachImpl_lambda_626e4db4(EntryArray* array, void** context)
{
    Entry* it = 0;
    Entry* end = 0;
    if (array->data) {
        it = array->data;
        end = array->data + array->count;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    Entry* last = array->end();
    while (it != last) {
        if (it->unk08) {
            lambda_4b4d6ab8_operator_call(*context, it->unk08);
        }
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_626e4db4

// @f4 0x141345730
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9744c104 {
// BSTScatterTableBase_ForEachImpl_lambda_9744c104: walks a sparse array of 0x18-byte entries, calling a
// callback for every occupied entry that has a value.

void lambda_4b4d6ab8_operator_call(void* owner, void* item);

struct Entry {
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

static bool IsEmpty(const Entry* cur, const Entry* end)
{
    return cur < end && cur->unk10 == 0;
}

struct EntryArray {
    uint32_t unk00;
    uint32_t count;
    uint8_t unk08[0x18];
    Entry* data;

    Entry* begin() const { return data ? data : 0; }
    Entry* end() const { return data ? data + count : 0; }
};

void BSTScatterTableBase_ForEachImpl_lambda_9744c104(EntryArray* array, void** context)
{
    Entry* it = 0;
    Entry* end = 0;
    if (array->data) {
        it = array->data;
        end = array->data + array->count;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    Entry* last = array->end();
    while (it != last) {
        if (it->unk08) {
            lambda_4b4d6ab8_operator_call(*context, it->unk08);
        }
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9744c104

// @f4 0x1413457d0
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSGameScriptProfiler(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler

// @f4 0x141345840
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_2 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_2

// @f4 0x1413458b0
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_3 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_3(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_3(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_3

// @f4 0x141345920
namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSLog_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_u_int_BSLog_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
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
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSLog_bool

// @f4 0x1413459e0
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BSLog_bool {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_void_BSFixedString_BSLog_bool(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BSLog_bool

// @f4 0x141345aa0
namespace ns_BSTScatterTableBase_KillTable_void_u_int64_BSLog_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_u_int64_BSLog_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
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
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int64_BSLog_bool

// @f4 0x141345b60
namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BSLog_bool {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BSLog_dtor(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BSLog_bool(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BSLog_dtor(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BSLog_bool

// @f4 0x141345c60
namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_BSFixedString_BSLog_bool {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

class BSFixedString
{
public:
    ~BSFixedString();

    void* data;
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

// A named slot; the slot is in use while unk10 is set.
struct Entry
{
    BSFixedString name;
    EntryData* data;
    uint64_t unk10;
};

struct EntryTable
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

void BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_BSFixedString_BSLog_bool(EntryTable* a_this, void* a_unused, bool a_freeMemory)
{
    Entry* entry = a_this->entries;
    if (entry) {
        for (uint32_t remaining = a_this->count; remaining; ) {
            --remaining;
            if (entry->unk10) {
                EntryData* data = entry->data;
                if (data) {
                    BSLog_dtor(data);
                    HeapFree(data);
                }
                entry->unk10 = 0;
                entry->name.~BSFixedString();
            }
            ++entry;
        }
        if (a_freeMemory) {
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
}   // namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_BSFixedString_BSLog_bool

// @f4 0x141345d60
namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int64_BSLog_bool {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BSLog_dtor(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int64_BSLog_bool(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BSLog_dtor(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int64_BSLog_bool

// @f4 0x141345e60
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptProfiler {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSGameScriptProfiler(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptProfiler

// @f4 0x141345fd0
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_2 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BGSGameScriptProfiler(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler_2(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_2(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_2(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler_2(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BGSGameScriptProfiler(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BGSGameScriptProfiler(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_2

// @f4 0x141346140
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_3 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler_3(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_3(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_3(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_3

// @f4 0x1413462b0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptProfiler {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSGameScriptProfiler(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSGameScriptProfiler(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSGameScriptProfiler(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptProfiler(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSGameScriptProfiler(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptProfiler

// @f4 0x141346340
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptProfiler_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSGameScriptProfiler_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSGameScriptProfiler_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSGameScriptProfiler_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptProfiler_2

// @f4 0x1413463d0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptProfiler_3 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSGameScriptProfiler_3(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSGameScriptProfiler_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSGameScriptProfiler_3(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptProfiler_3

// @f4 0x1413464f0
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_ctor {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_ctor

// @f4 0x141346560
namespace ns_BSTScatterTableEntry_ctor_BGSGameScriptProfiler {
extern "C" {
void BSFixedString_ctor_BSFixedString(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BGSGameScriptProfiler(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BGSGameScriptProfiler(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_BSFixedString(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSGameScriptProfiler

// @f4 0x1413465e0
namespace ns_BSTTuple_BSFixedString_unsigned_int64_ctor_BSTTuple_BSFixedString_u_int64 {
void BSFixedString_ctor_BSFixedString(void*);
void* BSTTuple_BSFixedString_unsigned_int64_ctor_BSTTuple_BSFixedString_u_int64(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_BSFixedString(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BSTTuple_BSFixedString_unsigned_int64_ctor_BSTTuple_BSFixedString_u_int64

// @f4 0x141346610
namespace ns_BSTTuple_BSFixedString_unsigned_int64_ctor_BSFixedString_u_int64 {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* BSTTuple_BSFixedString_unsigned_int64_ctor_BSFixedString_u_int64(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTTuple_BSFixedString_unsigned_int64_ctor_BSFixedString_u_int64

// @f4 0x1413466a0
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

// @f4 0x141346710
namespace ns_GameScript_RawProfileCallQuery_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char GameScript_RawProfileCallQuery_vftable[];
void BSFixedString_ctor_BSFixedString(void*, void*);
void BSScript_Variable_Assign(Object2*, void*, void*, void*);

void* GameScript_RawProfileCallQuery_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    apArg1->m0 = GameScript_RawProfileCallQuery_vftable;
    Object2* sub = (Object2*)&apArg1->m8;
    sub->m0 = 0;
    (*(int*)&sub->m0) = 0;
    (&sub->m8)[0] = 0;
    BSScript_Variable_Assign(sub, apArg2, apArg3, apArg4);
    BSFixedString_ctor_BSFixedString(&apArg1->m18, apArg3);
    BSFixedString_ctor_BSFixedString(&apArg1->m20, apArg4);
    BSFixedString_ctor_BSFixedString(&apArg1->m28, apArg5);
    return apArg1;
}
}   // namespace ns_GameScript_RawProfileCallQuery_ctor

// @f4 0x141346810
namespace ns_BSTArray_dtor_BGSGameScriptProfiler {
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
void BSTArray_dtor_BGSGameScriptProfiler(PairedStringArray* array)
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
}   // namespace ns_BSTArray_dtor_BGSGameScriptProfiler

// @f4 0x141346960
namespace ns_BSTScatterTableBase_dtor_BGSGameScriptProfiler {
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

void BSTScatterTableKernel_NoOpFunctor_u_int_BSLog(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSGameScriptProfiler(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BSLog(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSGameScriptProfiler

// @f4 0x141346a20
namespace ns_BSTScatterTableBase_dtor_BGSGameScriptProfiler_2 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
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
void BSTScatterTableBase_dtor_BGSGameScriptProfiler_2(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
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

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSGameScriptProfiler_2

// @f4 0x141346af0
namespace ns_BSTScatterTableBase_dtor_BGSGameScriptProfiler_3 {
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

void BSTScatterTableKernel_NoOpFunctor_u_int64_BSLog(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSGameScriptProfiler_3(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int64_BSLog(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSGameScriptProfiler_3

// @f4 0x141346cd0
namespace ns_GameScript_ProfileCallQueryTranslator_dtor {
struct SharedResource
{
    virtual void Destroy(uint32_t deleteStorage);
    long referenceCount;
};

struct ResourceValue
{
    uint32_t type;
    uintptr_t payload;
};

struct StringHandle
{
    const char* text;
};

struct ResourceRecord
{
    uintptr_t unknown00;
    SharedResource* resource;
    uintptr_t unknown10;
    ResourceValue value;
    StringHandle name;
    StringHandle path;
    StringHandle category;
};

void BSFixedString_dtor(StringHandle* string);
void BSScript_Variable_Cleanup(ResourceValue* value);

void GameScript_ProfileCallQueryTranslator_dtor(ResourceRecord* record)
{
    BSFixedString_dtor(&record->category);
    BSFixedString_dtor(&record->path);
    BSFixedString_dtor(&record->name);
    BSScript_Variable_Cleanup(&record->value);

    SharedResource* resource = record->resource;
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0)
        resource->Destroy(1);
}
}   // namespace ns_GameScript_ProfileCallQueryTranslator_dtor

// @f4 0x141346d30
namespace ns_GameScript_RawProfileCallQuery_dtor {
void BSFixedString_dtor(char*);
void BSScript_Variable_Cleanup(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_RawProfileCallQuery_dtor(char* p0)
{
    BSFixedString_dtor((p0 + 0x28));
    BSFixedString_dtor((p0 + 0x20));
    BSFixedString_dtor((p0 + 0x18));
    BSScript_Variable_Cleanup((p0 + 0x8));
}
}   // namespace ns_GameScript_RawProfileCallQuery_dtor

// @f4 0x141346f40
namespace ns_BSContainer_HashMapDeleter_unsigned_int_BSLog_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLog_dtor(void*, void*, void*);

int BSContainer_HashMapDeleter_unsigned_int_BSLog_operator_call(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSLog_dtor(apArg3, apArg2, apArg3);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg3, 0);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_unsigned_int_BSLog_operator_call

// @f4 0x141346f90
namespace ns_BSContainer_HashMapDeleter_BSFixedString_BSLog_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLog_dtor(void*, void*, void*);

int BSContainer_HashMapDeleter_BSFixedString_BSLog_operator_call(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSLog_dtor(apArg3, apArg2, apArg3);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg3, 0);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_BSFixedString_BSLog_operator_call

// @f4 0x141346fe0
namespace ns_BSContainer_HashMapDeleter_unsigned_int64_BSLog_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLog_dtor(void*, void*, void*);

int BSContainer_HashMapDeleter_unsigned_int64_BSLog_operator_call(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSLog_dtor(apArg3, apArg2, apArg3);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg3, 0);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_unsigned_int64_BSLog_operator_call

// @f4 0x141347060
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptProfiler {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptProfiler(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptProfiler

// @f4 0x1413470b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptProfiler_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptProfiler_2(void* apArg1, int apArg2)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptProfiler_2

// @f4 0x141347110
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptProfiler_3 {
struct BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptProfiler_3_Object {
    uint8_t base[0x10];
    void* data;
};

void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Scalar deleting destructor: clears the data pointer and releases the object on request.
BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptProfiler_3_Object* BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptProfiler_3(BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptProfiler_3_Object* object, uint32_t flags)
{
    object->data = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptProfiler_3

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

// @f4 0x141347230
namespace ns_BSTArray_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void BSFixedString_ctor_BSFixedString(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor {
    void* vftable;
    void* m_pArray;
};

struct Elem {
    uint64_t m_o0;
    uint64_t m_o8;
};

struct Array {
    void* m_o0;
    uint32_t m_o8;
    uint8_t m_oC[0x4];
    uint8_t m_o10[0x8];
};

uint32_t BSTArray_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator_Add(Array* pThis, const Elem* pSrc) {
    BSTArrayAllocatorFunctor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_pArray = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o10, &functor, pThis->m_o8, 0x10);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if (idx != 0xFFFFFFFFu) {
        Elem* pElem = reinterpret_cast<Elem*>(
            reinterpret_cast<uint8_t*>(pThis->m_o0) + (static_cast<size_t>(idx) << 4));
        if (pElem != nullptr) {
            BSFixedString_ctor_BSFixedString(pElem, pSrc);
            pElem->m_o8 = pSrc->m_o8;
        }
    }

    return idx;
}
}   // namespace ns_BSTArray_BSTTuple_BSFixedString_unsigned_int64_BSTArrayHeapAllocator_Add

// @f4 0x1413472d0
namespace ns_BSTArray_AddUninitialized_BGSGameScriptProfiler {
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
}   // namespace ns_BSTArray_AddUninitialized_BGSGameScriptProfiler

// @f4 0x141347310
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptProfiler {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSGameScriptProfiler(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptProfiler

// @f4 0x141347360
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptProfiler_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSGameScriptProfiler_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptProfiler_2

// @f4 0x1413473b0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptProfiler_3 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSGameScriptProfiler_3(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptProfiler_3

// @f4 0x1413474e0
namespace ns_BSScript_Object_BoundCObjectToString {
extern "C" void* BSScript_Object_GetHandle(void* self);
extern "C" void* BSScript_Object_pHandlePolicy;

extern "C" void BSScript_Object_BoundCObjectToString(void* self, void* arg)
{
    void* global = BSScript_Object_pHandlePolicy;
    void* obj = *reinterpret_cast<void**>(global);
    void* result = BSScript_Object_GetHandle(self);
    void* target = BSScript_Object_pHandlePolicy;
    void* fn = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x78);
    reinterpret_cast<void(*)(void*, void*, void*)>(fn)(target, result, arg);
}
}   // namespace ns_BSScript_Object_BoundCObjectToString

// @f4 0x141347520
namespace ns_GameScript_ProfileCallQueryTranslator_CallQuery {
// src: PC_PDB_2019 0x141347520

extern "C" {
extern char sUnknownStateC[];
void BSTArrayBase_ctor(BSTArrayBase* p);
void BSTArrayBase_dtor(BSTArrayBase* p);
void BSScrapArrayAllocator_Deallocate(void* p);
void BSFixedString_operator_assign_BSFixedString(void* dst, const void* src);
void BSScript_Variable_Cleanup(void* p);
}

struct ScriptVariable {
    unsigned char storage[0x10];
};

struct ScrapArgs {
    void* allocator;
    ScriptVariable* data;
    uint32_t field10;
    uint32_t field14;
    BSTArrayBase count;
};

struct TypeObject {
    void** vtable;              // +0x00
    long refCount;              // +0x08
    uint32_t pad;               // +0x0c
    char name[0x08];            // +0x10
};

struct QueryInterface {
    virtual void Reserved() = 0;
    virtual bool Query(void* a, void** b, void* c, void* d, void* e) = 0;
};

struct Translator {
    void* vtable;               // +0x00
    QueryInterface* iface;      // +0x08
    uint8_t done;               // +0x10
    unsigned char pad0[7];      // +0x11
    void* field18;              // +0x18
    unsigned char pad20[0x08];  // +0x20
    char destString1[0x08];     // +0x28
    char destString2[0x08];     // +0x30
    uint32_t field38;           // +0x38
};

void GameScript_ProfileCallQueryTranslator_CallQuery(Translator* self)
{
    if (self->done)
        return;
    if (!self->iface)
        return;
    self->done = 1;

    uint32_t ecallType;
    TypeObject* pobjType = nullptr;
    ScrapArgs akArgs;
    akArgs.allocator = nullptr;
    akArgs.data = nullptr;
    akArgs.field10 = 0;
    BSTArrayBase_ctor(&akArgs.count);

    bool ok = self->iface->Query(&ecallType, (void**)&pobjType, &self->field38, &self->field18, &akArgs);
    if (ok) {
        BSFixedString_operator_assign_BSFixedString(&self->destString1, &pobjType->name);
        BSFixedString_operator_assign_BSFixedString(&self->destString2, &sUnknownStateC);
    }

    ScriptVariable* p = akArgs.data;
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
            ((void (*)(TypeObject*, int))obj->vtable[0])(obj, 1);
    }
}
}   // namespace ns_GameScript_ProfileCallQueryTranslator_CallQuery

// @f4 0x141347630
namespace ns_BSTArray_Clear_BGSGameScriptProfiler {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_BGSGameScriptProfiler(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedString_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSGameScriptProfiler

// @f4 0x1413476c0
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSGameScriptProfiler {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_BSFixedString(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BGSGameScriptProfiler(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_BSFixedString(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSGameScriptProfiler

// @f4 0x1413477b0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptProfiler {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptProfiler(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptProfiler

// @f4 0x1413477f0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptProfiler_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptProfiler_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptProfiler_2

// @f4 0x141347830
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptProfiler_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptProfiler_3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptProfiler_3

// @f4 0x1413478c0
namespace ns_BSTArray_DestructItems_BGSGameScriptProfiler {
void BSFixedString_dtor(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_DestructItems_BGSGameScriptProfiler(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSFixedString_dtor(entry);
        ++entry;
    }
}
}   // namespace ns_BSTArray_DestructItems_BGSGameScriptProfiler

// @f4 0x1413479d0
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_4 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_4(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_4(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_4

// @f4 0x141347a30
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_5 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_5(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_5(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_5

// @f4 0x141347a90
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_6 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_6(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_6(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptProfiler_6

// @f4 0x141347af0
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSLog {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_u_int_BSLog(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSLog

// @f4 0x141347b80
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BSLog {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BSFixedString_BSLog(HashMap* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BSLog

// @f4 0x141347c20
namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_BSLog {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_u_int64_BSLog(HashMap* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_BSLog

// @f4 0x141347cc0
namespace ns_GameScript_ProfileCallQueryTranslator_GetFunctionName {
void GameScript_ProfileCallQueryTranslator_CallQuery(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_ProfileCallQueryTranslator_GetFunctionName(char* p0)
{
    GameScript_ProfileCallQueryTranslator_CallQuery(p0);
    return (p0 + 0x38);
}
}   // namespace ns_GameScript_ProfileCallQueryTranslator_GetFunctionName

// @f4 0x141347ce0
namespace ns_GameScript_RawProfileCallQuery_GetFunctionName {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* GameScript_RawProfileCallQuery_GetFunctionName(UnkObject* self) {
    return &self->unk28;
}
}   // namespace ns_GameScript_RawProfileCallQuery_GetFunctionName

// @f4 0x141347cf0
namespace ns_BSTimer_GetHighPrecisionTickCountMicroseconds {
uint64_t BSTimer_GetHighPrecisionTime();

extern uint64_t BSTimer_uiFrequency;

uint64_t BSTimer_GetHighPrecisionTickCountMicroseconds(uint64_t arg1)
{
    const uint64_t callResult91 = BSTimer_GetHighPrecisionTime();
    const uint64_t value161 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value261 = BSTimer_uiFrequency;
    return (((callResult91 - value161) * 0xf4240) / value261);
}
}   // namespace ns_BSTimer_GetHighPrecisionTickCountMicroseconds

// @f4 0x141347d30
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler {
// BSTScatterTableEntry<uint, BSLog*>: one slot of the hash table.
struct UintBSLogEntry {
    uint32_t key;
    void* value;
    UintBSLogEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSLog*: the counts of a hash table.
struct UintBSLogEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSLogEntry* GetNewEntry(UintBSLogEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSLogEntry* UintBSLogEntryKernel::GetNewEntry(UintBSLogEntry* entries)
{
    UintBSLogEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler

// @f4 0x141347d90
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler_2 {
// BSTScatterTableEntry<BSFixedString, BSLog*>: one slot of the hash table.
struct BSFixedStringBSLogEntry {
    void* key;
    void* value;
    BSFixedStringBSLogEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSLog*: the counts of a hash table.
struct BSFixedStringBSLogEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSLogEntry* GetNewEntry(BSFixedStringBSLogEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSLogEntry* BSFixedStringBSLogEntryKernel::GetNewEntry(BSFixedStringBSLogEntry* entries)
{
    BSFixedStringBSLogEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler_2

// @f4 0x141347df0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler_3 {
// BSTScatterTableEntry<unsigned___int64, BSLog*>: one slot of the hash table.
struct UInt64BSLogEntry {
    uint64_t key;
    void* value;
    UInt64BSLogEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSLog*: the counts of a hash table.
struct UInt64BSLogEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSLogEntry* GetNewEntry(UInt64BSLogEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSLogEntry* UInt64BSLogEntryKernel::GetNewEntry(UInt64BSLogEntry* entries)
{
    UInt64BSLogEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler_3

// @f4 0x141347eb0
namespace ns_GameScript_ProfileCallQueryTranslator_GetScriptName {
void GameScript_ProfileCallQueryTranslator_CallQuery(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_ProfileCallQueryTranslator_GetScriptName(char* p0)
{
    GameScript_ProfileCallQueryTranslator_CallQuery(p0);
    return (p0 + 0x28);
}
}   // namespace ns_GameScript_ProfileCallQueryTranslator_GetScriptName

// @f4 0x141347ed0
namespace ns_GameScript_RawProfileCallQuery_GetScriptName {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* GameScript_RawProfileCallQuery_GetScriptName(UnkObject* self) {
    return &self->unk18;
}
}   // namespace ns_GameScript_RawProfileCallQuery_GetScriptName

// @f4 0x141347ee0
namespace ns_GameScript_ProfileCallQueryTranslator_GetSelfVariable {
extern "C" {
    void GameScript_ProfileCallQueryTranslator_CallQuery(void* param1);
    void BSScript_Variable_Assign(void* param1, void* param2);
}

void GameScript_ProfileCallQueryTranslator_GetSelfVariable(void* param_rcx, void* param_rdx) {
    void* param_rbx = param_rcx;
    void* param_rdi = param_rdx;

    GameScript_ProfileCallQueryTranslator_CallQuery(param_rbx);

    void* arg_rdx = (uint8_t*)param_rbx + 0x18;
    void* arg_rcx = param_rdi;

    BSScript_Variable_Assign(arg_rcx, arg_rdx);
}
}   // namespace ns_GameScript_ProfileCallQueryTranslator_GetSelfVariable

// @f4 0x141347f10
namespace ns_GameScript_RawProfileCallQuery_GetSelfVariable {
struct Obj {
    char m_pad_0[0x8];
    char m_arr[1];
};

extern "C" void BSScript_Variable_Assign(unsigned __int64, void*);
void GameScript_RawProfileCallQuery_GetSelfVariable(Obj* self, unsigned __int64 a) { BSScript_Variable_Assign(a, self->m_arr); }
}   // namespace ns_GameScript_RawProfileCallQuery_GetSelfVariable

// @f4 0x141347f20
namespace ns_GameScript_ProfileCallQueryTranslator_GetStateName {
void GameScript_ProfileCallQueryTranslator_CallQuery(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_ProfileCallQueryTranslator_GetStateName(char* p0)
{
    GameScript_ProfileCallQueryTranslator_CallQuery(p0);
    return (p0 + 0x30);
}
}   // namespace ns_GameScript_ProfileCallQueryTranslator_GetStateName

// @f4 0x141347f40
namespace ns_GameScript_RawProfileCallQuery_GetStateName {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* GameScript_RawProfileCallQuery_GetStateName(UnkObject* self) {
    return &self->unk20;
}
}   // namespace ns_GameScript_RawProfileCallQuery_GetStateName

// @f4 0x141347f50
namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler

// @f4 0x141347f70
namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_2

// @f4 0x141347f90
namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_3 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_3(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_3

// @f4 0x141347fb0
namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_4 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_4(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_4

// @f4 0x141347fd0
namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_5 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_5(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_5

// @f4 0x141347ff0
namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_6 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_6(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptProfiler_6

// @f4 0x141348010
namespace ns_BSTScatterTableKernel_HashToIndex_BGSGameScriptProfiler {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSGameScriptProfiler(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BGSGameScriptProfiler

// @f4 0x141348020
namespace ns_BSTScatterTableKernel_HashToIndex_BGSGameScriptProfiler_2 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSGameScriptProfiler_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BGSGameScriptProfiler_2

// @f4 0x141348030
namespace ns_BSTScatterTableKernel_HashToIndex_BGSGameScriptProfiler_3 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSGameScriptProfiler_3(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BGSGameScriptProfiler_3

// @f4 0x141348040
namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_Init {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields28And30(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint32_t*>(fields + 48) = 0;
}
}   // namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_Init

// @f4 0x141348050
namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_Init {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields28And30(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint32_t*>(fields + 48) = 0;
}
}   // namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_Init

// @f4 0x141348060
namespace ns_BSTScatterTableKernel_InitializeTable_BGSGameScriptProfiler {
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BGSGameScriptProfiler(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BGSGameScriptProfiler

// @f4 0x141348080
namespace ns_BSTScatterTableKernel_InitializeTable_BGSGameScriptProfiler_2 {
// BSTScatterTableKernel_InitializeTable_BGSGameScriptProfiler_2: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_BGSGameScriptProfiler_2(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_BGSGameScriptProfiler_2(Entry* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BGSGameScriptProfiler_2

// @f4 0x1413480a0
namespace ns_BSTScatterTableKernel_InitializeTable_BGSGameScriptProfiler_3 {
// BSTScatterTableKernel_InitializeTable_BGSGameScriptProfiler_3: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_BGSGameScriptProfiler_3(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_BGSGameScriptProfiler_3(Entry* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BGSGameScriptProfiler_3

// @f4 0x1413480c0
namespace ns_BSTArray_MoveItems_BGSGameScriptProfiler {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}
}   // namespace ns_BSTArray_MoveItems_BGSGameScriptProfiler

// @f4 0x1413480f0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSLog {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_BSLog()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSLog

// @f4 0x141348100
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSLog {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSLog()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSLog

// @f4 0x141348110
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_BSLog {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int64_BSLog()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_BSLog

// @f4 0x141348120
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSLog_QKey {
void* BSTScatterTableDefaultKVStorage_unsigned_int_BSLog_QKey(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSLog_QKey

// @f4 0x141348130
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_QKey {
void* BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_QKey(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_QKey

// @f4 0x141348140
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_BSLog_QKey {
void* BSTScatterTableDefaultKVStorage_unsigned_int64_BSLog_QKey(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_BSLog_QKey

// @f4 0x141348150
namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptProfiler {
void* BSTScatterTableEntry_QKey_BGSGameScriptProfiler(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptProfiler

// @f4 0x141348160
namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptProfiler_2 {
void* BSTScatterTableEntry_QKey_BGSGameScriptProfiler_2(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptProfiler_2

// @f4 0x141348170
namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptProfiler_3 {
void* BSTScatterTableEntry_QKey_BGSGameScriptProfiler_3(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptProfiler_3

// @f4 0x141348180
namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_QMaxLength {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint16_t unk32;
};

unsigned int BSStringT_char_36_FixedLengthMemoryManagementPol_QMaxLength(UnkObject* self) {
    return self->unk32;
}
}   // namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_QMaxLength

// @f4 0x141348190
namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_QMaxLength {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint16_t unk32;
};

unsigned int BSStringT_char_37_FixedLengthMemoryManagementPol_QMaxLength(UnkObject* self) {
    return self->unk32;
}
}   // namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_QMaxLength

// @f4 0x1413481a0
namespace ns_BSTHashMapBase_QSize_BGSGameScriptProfiler {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BGSGameScriptProfiler(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BGSGameScriptProfiler

// @f4 0x1413481b0
namespace ns_BSTHashMapBase_QSize_BGSGameScriptProfiler_2 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BGSGameScriptProfiler_2(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BGSGameScriptProfiler_2

// @f4 0x1413481c0
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptProfiler {
// Counter of total and used slots.
struct SlotCounter
{
    uint32_t id;     // 0x00
    uint32_t total;  // 0x04
    uint32_t used;   // 0x08

    uint32_t BSTScatterTableBase_QSizeImpl_BGSGameScriptProfiler() const;
};

// Number of slots still free.
uint32_t SlotCounter::BSTScatterTableBase_QSizeImpl_BGSGameScriptProfiler() const
{
    return total - used;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptProfiler

// @f4 0x1413481d0
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptProfiler_2 {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSGameScriptProfiler_2(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptProfiler_2

// @f4 0x1413481e0
namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_QString {
// BSStringT_char_36_FixedLengthMemoryManagementPol_QString: returns the name string stored at +0x28, or "" when none is set.

struct NamedEntry
{
    const char* BSStringT_char_36_FixedLengthMemoryManagementPol_QString() const;

    unsigned char pad00[0x28];
    const char* name;
};

const char* NamedEntry::BSStringT_char_36_FixedLengthMemoryManagementPol_QString() const
{
    return name ? name : "";
}
}   // namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_QString

// @f4 0x141348200
namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_QString {
extern unsigned char string_2[];

struct Object
{
    uint8_t unknown000[0x28];
    unsigned char* unknown028;
};

unsigned char* BSStringT_char_37_FixedLengthMemoryManagementPol_QString(Object* object)
{
    return object->unknown028 ? object->unknown028 : string_2;
}
}   // namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_QString

// @f4 0x141348220
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSLog_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_BSLog_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSLog_QValue

// @f4 0x141348230
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSLog_QValue

// @f4 0x141348240
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_BSLog_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int64_BSLog_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_BSLog_QValue

// @f4 0x141348250
namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptProfiler {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSGameScriptProfiler(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptProfiler

// @f4 0x141348260
namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptProfiler_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSGameScriptProfiler_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptProfiler_2

// @f4 0x141348270
namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptProfiler_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSGameScriptProfiler_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptProfiler_3

// @f4 0x141348280
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptProfiler {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BGSGameScriptProfiler
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_BGSGameScriptProfiler* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSGameScriptProfiler
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BGSGameScriptProfiler* entries;
};

void BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_4(Table_BSTScatterTableBase_Rehash_BGSGameScriptProfiler* table, Entry_BSTScatterTableBase_Rehash_BGSGameScriptProfiler* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BGSGameScriptProfiler* source);

void BSTScatterTableBase_Rehash_BGSGameScriptProfiler(Table_BSTScatterTableBase_Rehash_BGSGameScriptProfiler* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BGSGameScriptProfiler* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BGSGameScriptProfiler* entries = (Entry_BSTScatterTableBase_Rehash_BGSGameScriptProfiler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSGameScriptProfiler), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BGSGameScriptProfiler* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_4(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptProfiler

// @f4 0x141348390
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptProfiler_2 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameScriptProfiler_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_5(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptProfiler_2

// @f4 0x1413484a0
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptProfiler_3 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameScriptProfiler_3(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_6(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptProfiler_3

// @f4 0x1413485d0
namespace ns_BSTArray_Remove_BGSGameScriptProfiler {
// BSTArray_Remove_BGSGameScriptProfiler: removes a run of pairs from an array of string-keyed pairs: a run as long as the array just empties it;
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
    void BSTArray_Remove_BGSGameScriptProfiler(uint32_t index, uint32_t count);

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

void StringPairArray::BSTArray_Remove_BGSGameScriptProfiler(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        clear();
    }
    else
    {
        StringPair* first = data() + index;
        DestroyPairs(first, count);
        base.MoveItems(allocator.data, index, index + count, base.size - index - count, sizeof(StringPair));
        base.size -= count;
    }
}
}   // namespace ns_BSTArray_Remove_BGSGameScriptProfiler

// @f4 0x141348690
namespace ns_BSTHashMapBase_Remove_u_int_BGSGameScriptProfiler {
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

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_u_int_BGSGameScriptProfiler(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_u_int_BGSGameScriptProfiler

// @f4 0x1413486e0
namespace ns_BSTHashMapBase_Remove_BSFixedString_BGSGameScriptProfiler {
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

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_2(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSFixedString_BGSGameScriptProfiler(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_2(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSFixedString_BGSGameScriptProfiler

// @f4 0x141348730
namespace ns_BSTHashMapBase_Remove_u_int64_BGSGameScriptProfiler {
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

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_3(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_u_int64_BGSGameScriptProfiler(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_3(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_u_int64_BGSGameScriptProfiler

// @f4 0x141348780
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptProfiler {
struct ScatterTable;
struct ScatterEntry;
struct MappedValue;

struct ScatterValue {
    uint32_t key;
    MappedValue* value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler(ScatterTable* table, ScatterEntry* buckets, uint32_t hash,
    const uint32_t& key, ScatterValue* scratch);

bool BSTScatterTableKernel_Remove_BGSGameScriptProfiler(ScatterTable* table, ScatterEntry* buckets, uint32_t hash,
    const uint32_t& key)
{
    ScatterValue scratch;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler(table, buckets, hash, key, &scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptProfiler

// @f4 0x1413487a0
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptProfiler_2 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSGameScriptProfiler_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_2(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptProfiler_2

// @f4 0x1413487c0
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptProfiler_3 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSGameScriptProfiler_3(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_3(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptProfiler_3

// @f4 0x1413487e0
namespace ns_BSTArray_RemoveAt_BSTArrayIterator_BSTTuple_BSFixedString_u_int64 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator BSTArray_RemoveAt_BSTArrayIterator_BSTTuple_BSFixedString_u_int64(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_Remove_BGSGameScriptProfiler(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::BSTArray_RemoveAt_BSTArrayIterator_BSTTuple_BSFixedString_u_int64(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    BSTArray_Remove_BGSGameScriptProfiler(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveAt_BSTArrayIterator_BSTTuple_BSFixedString_u_int64

// @f4 0x141348850
namespace ns_BSTArray_RemoveFast_BSTArrayIterator_BSTTuple_BSFixedString_u_int64 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator BSTArray_RemoveFast_BSTArrayIterator_BSTTuple_BSFixedString_u_int64(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_RemoveFast_BGSGameScriptProfiler(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::BSTArray_RemoveFast_BSTArrayIterator_BSTTuple_BSFixedString_u_int64(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    BSTArray_RemoveFast_BGSGameScriptProfiler(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTArrayIterator_BSTTuple_BSFixedString_u_int64

// @f4 0x1413488c0
namespace ns_BSTArray_RemoveFast_BGSGameScriptProfiler {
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
void BSTArray_RemoveFast_BGSGameScriptProfiler(ItemArray* self, uint32_t index, uint32_t count) {
    uint32_t tail = self->base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;
    Item* item = static_cast<Item*>(self->allocator.data) + index;
    for (uint32_t i = 0; i < count; ++i) {
        BSFixedString_dtor(item);
        ++item;
    }
    self->base.MoveItems(self->allocator.data, index, self->base.size - moveCount, moveCount, sizeof(Item));
    self->base.size -= count;
}

}   // namespace ns_BSTArray_RemoveFast_BGSGameScriptProfiler

// @f4 0x141348970
namespace ns_BSTScatterTableBase_RemoveImpl_u_int_BGSGameScriptProfiler {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_u_int_BGSGameScriptProfiler(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_u_int_BGSGameScriptProfiler

// @f4 0x1413489c0
namespace ns_BSTScatterTableBase_RemoveImpl_BSFixedString_BGSGameScriptProfiler {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_2(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSFixedString_BGSGameScriptProfiler(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSFixedString_BGSGameScriptProfiler

// @f4 0x141348a10
namespace ns_BSTScatterTableBase_RemoveImpl_u_int64_BGSGameScriptProfiler {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_3(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_u_int64_BGSGameScriptProfiler(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptProfiler_3(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_u_int64_BGSGameScriptProfiler

// @f4 0x141348a60
namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_SPrintF {
void BSStringT_char_36_FixedLengthMemoryManagementPol_VSPrintF(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BSStringT_char_36_FixedLengthMemoryManagementPol_VSPrintF: it packs its arguments into a va_list and forwards them).
void BSStringT_char_36_FixedLengthMemoryManagementPol_SPrintF(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSStringT_char_36_FixedLengthMemoryManagementPol_VSPrintF(target, format, args);
    va_end(args);
}
}   // namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x141348a90
namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_SPrintF {
void BSStringT_char_37_FixedLengthMemoryManagementPol_VSPrintF(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BSStringT_char_37_FixedLengthMemoryManagementPol_VSPrintF: it packs its arguments into a va_list and forwards them).
void BSStringT_char_37_FixedLengthMemoryManagementPol_SPrintF(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSStringT_char_37_FixedLengthMemoryManagementPol_VSPrintF(target, format, args);
    va_end(args);
}
}   // namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x141348ac0
namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_Set {
struct _141348ac0_StaticString {
    char buf[0x24];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool _141348ac0_StaticString::Set(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x24;
        if (maxLen > 0x24) {
            maxLen = 0x24;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_Set

// @f4 0x141348bc0
namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_Set {
struct _141348bc0_StaticString {
    char buf[0x25];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool _141348bc0_StaticString::Set(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x25;
        if (maxLen > 0x25) {
            maxLen = 0x25;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_Set

// @f4 0x141348cf0
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_4 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_4

// @f4 0x141348e40
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_5 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_5

// @f4 0x141348f90
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_6 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptProfiler_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_6

// @f4 0x1413490e0
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSLog {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptProfiler(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSGameScriptProfiler(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_BSLog(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptProfiler(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSGameScriptProfiler(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSLog

// @f4 0x141349170
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSLog {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSGameScriptProfiler_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BSLog(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSGameScriptProfiler_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSLog

// @f4 0x141349200
namespace ns_BSTScatterTableBase_SetAtImpl_u_int64_BSLog {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSGameScriptProfiler_3(HashMap* map);

void BSTScatterTableBase_SetAtImpl_u_int64_BSLog(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptProfiler_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSGameScriptProfiler_3(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int64_BSLog

// @f4 0x1413493a0
namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_VSPrintF {
struct FixedString {
    uint64_t b000;
    uint64_t b008;
    uint64_t b010;
    uint64_t b018;
    uint32_t b020;
    char* data;
    uint16_t size;
    uint16_t capacity;

    int BSStringT_char_36_FixedLengthMemoryManagementPol_VSPrintF(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int FixedString::BSStringT_char_36_FixedLengthMemoryManagementPol_VSPrintF(char* fmt, va_list args) {
    char buf[4096];
    if (strlen(fmt) > 4096) {
        fmt[4095] = '\0';
    }
    int res = vsprintf_s(buf, sizeof(buf), fmt, args);
    size_t len = strlen(buf);
    size_t needed = len + 1;
    size_t curCap = capacity;
    if (needed > curCap) {
        data = reinterpret_cast<char*>(this);
        capacity = 36;
        if (needed > 36) {
            needed = 36;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (data) {
        uint16_t cap16 = capacity;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (buf + len > data && data + copyLen > buf) {
                memmove_s(data, copyLen, buf, len);
            } else {
                memcpy_s(data, copyLen, buf, len);
            }
            data[len] = '\0';
            size = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            size = 0;
        }
    }
    return res;
}
}   // namespace ns_BSStringT_char_36_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x1413494c0
namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_VSPrintF {
struct FixedString {
    uint64_t b000;
    uint64_t b008;
    uint64_t b010;
    uint64_t b018;
    uint32_t b020;
    uint8_t b024;
    char* data;
    uint16_t size;
    uint16_t capacity;

    int BSStringT_char_37_FixedLengthMemoryManagementPol_VSPrintF(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int FixedString::BSStringT_char_37_FixedLengthMemoryManagementPol_VSPrintF(char* fmt, va_list args) {
    char buf[4096];
    if (strlen(fmt) > 4096) {
        fmt[4095] = '\0';
    }
    int res = vsprintf_s(buf, sizeof(buf), fmt, args);
    size_t len = strlen(buf);
    size_t needed = len + 1;
    size_t curCap = capacity;
    if (needed > curCap) {
        data = reinterpret_cast<char*>(this);
        capacity = 37;
        if (needed > 37) {
            needed = 37;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (data) {
        uint16_t cap16 = capacity;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (buf + len > data && data + copyLen > buf) {
                memmove_s(data, copyLen, buf, len);
            } else {
                memcpy_s(data, copyLen, buf, len);
            }
            data[len] = '\0';
            size = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            size = 0;
        }
    }
    return res;
}
}   // namespace ns_BSStringT_char_37_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x142ad4020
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

// @f4 0x142ad4050
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptProfiler {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSGameScriptProfiler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptProfiler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptProfiler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptProfiler, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptProfiler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptProfiler

// @f4 0x142ad4080
namespace ns_init_GameScript_sNoneC {
class BSFixedString;
extern BSFixedString sNoneC_BGSGameScriptProfiler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sNoneC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sNoneC()
{
    BSFixedString_ctor_char(&sNoneC_BGSGameScriptProfiler, "None");
    atexit_atonexit(atexit_GameScript_sNoneC);
}
}   // namespace ns_init_GameScript_sNoneC

// @f4 0x142ad40b0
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

// @f4 0x142ad40e0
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

// @f4 0x142ad4110
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptProfiler {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptProfiler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptProfiler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptProfiler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptProfiler, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptProfiler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptProfiler

// @f4 0x142ad4140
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

// @f4 0x142ad4170
namespace ns_init_GameScript_sUnknownStateC {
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
}   // namespace ns_init_GameScript_sUnknownStateC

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
extern BSFixedString sNoneC_BGSGameScriptProfiler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "None" is the initial value of the static released by atexit_GameScript_sNoneC.
void atexit_GameScript_sNoneC()
{
    BSFixedString_dtor(&sNoneC_BGSGameScriptProfiler);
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
