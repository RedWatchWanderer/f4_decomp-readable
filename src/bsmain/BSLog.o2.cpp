// Functions of bsmain/BSLog in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "Setting.h"

// @f4 0x141cf37d0
namespace ns_localtime_s {
extern void (*imp_localtime64_s)(void);

void localtime_s_BSLog(void)
{
    imp_localtime64_s();
    return;
}
}   // namespace ns_localtime_s

// @f4 0x141cf37e0
namespace ns_time_BSLog {
extern void (*imp_time64)(void);

void time_BSLog(void)
{
    imp_time64();
    return;
}
}   // namespace ns_time_BSLog

// @f4 0x141cf38f0
namespace ns_BSLog_dtor {
struct BSFixedString { void* data; ~BSFixedString(); };
struct PoolState { int state; };
struct MemoryManager { unsigned char pad[0x10]; void Deallocate(void*, bool); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, PoolState*);
struct Stream { unsigned int state; void* data; void BSSystemFile_dtor(); };
struct Registry { void LogWriteThread_RemoveLog(void*); };
Registry* BSTSingletonImplicit_LogWriteThread_QInstance();
extern char string_1957;
struct ScriptObj {
    BSFixedString name;
    BSFixedString type;
    char pad[0x10];
    void* buffer;
    char pad2[8];
    void* a;
    void* b;
    char pad3[8];
    Stream stream;
    void BSLog_WriteEntry(const char*, bool);
    void BSLog_dtor();
};
void ScriptObj::BSLog_dtor() {
    if (buffer) BSTSingletonImplicit_LogWriteThread_QInstance()->LogWriteThread_RemoveLog(this);
    BSLog_WriteEntry(&string_1957, true);
    void* p = buffer;
    if (MemoryManager_Instance_uiinitFence.state != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(p, false);
    buffer = 0;
    a = 0;
    b = 0;
    stream.BSSystemFile_dtor();
    type.~BSFixedString();
    name.~BSFixedString();
}
}   // namespace ns_BSLog_dtor

// @f4 0x141cf3fc0
namespace ns_BSLog_MakeLogPath {
struct FixedString;
extern char BSUtilities_pPersonalPath[];

void PathConcat_char_u_int_char(char* path, uint32_t capacity, const char* suffix);
void BSFixedString_operator_shl(FixedString* output, const char* path);

void BSLog_MakeLogPath(const char* suffix, FixedString* output)
{
    char path[260];
    strcpy_s(path, sizeof(path), BSUtilities_pPersonalPath);
    PathConcat_char_u_int_char(path, sizeof(path), suffix ? suffix : "");
    for (char* cursor = path; cursor != path + sizeof(path); ++cursor)
    {
        const char current = *cursor;
        if (!current)
            break;
        if (current == '/')
            *cursor = '\\';
    }
    BSFixedString_operator_shl(output, path);
}
}   // namespace ns_BSLog_MakeLogPath

// @f4 0x141cf50a0
namespace ns_BSTArray_BSLog_BSTArrayHeapAllocator_Remove {
void BSTArray_BSLog_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_BSLog_BSTArrayHeapAllocator_Remove

// @f4 0x142bfebc0
namespace ns_atexit_BSTSingletonImplicit_instance_BSLog {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_LogWriteThread_QInstance_instance;
void LogWriteThread_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_BSLog() { LogWriteThread_dtor(&BSTSingletonImplicit_LogWriteThread_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BSLog
